# Ferric - tape echo with three virtual tape machines
#
# Built with DPF: one codebase -> LV2 (+ modgui), VST3, CLAP and a JACK
# standalone app. The DSP is the faust-generated class in src/.
#
# Targets:
#   make               build all formats into bin/
#   make NOUI=true     DSP only (build hosts without cairo/X11)
#   make FORMATS=vst3  only the listed formats, colon-separated (used by the
#                      CI releases: FORMATS=lv2_sep:vst3:clap / vst3 / au)
#   make install       install the LV2 bundle into $(INSTALL_DIR)
#   make install-all   also VST3 and CLAP into $(VST3_DIR) / $(CLAP_DIR)
#   make test          LV2 C-API test harness (DSP behaviour)
#   make test-ui       drive the real UI under Xvfb (needs xvfb-run, XTest)
#   make test-modgui   check the modgui in headless Chrome (needs PIL)
#   make test-clap     CLAP load/process smoke test
#   make test-all      all of the above
#   make dsp           regenerate src/ferric.cc from the .dsp
#   make tf            regenerate src/ferric_tf.lib (needs sympy)
#   make brand         regenerate plugins/Ferric/BrandPath.hpp (needs fontTools)
#   make presets       regenerate plugins/Ferric/Presets.hpp from presets/*.json
#   make screenshot    re-render screenshot.png (README image) from the artwork
#   make modgui        re-render the modgui images from the artwork
#   make clean

PLUG    := ferric
BUNDLE  := bin/$(PLUG).lv2
DSP     := src/$(PLUG).dsp
CC_GEN  := src/$(PLUG).cc

PREFIX      ?= /usr
INSTALL_DIR ?= $(PREFIX)/lib/lv2
VST3_DIR    ?= $(PREFIX)/lib/vst3
CLAP_DIR    ?= $(PREFIX)/lib/clap
BIN_DIR     ?= $(PREFIX)/bin

# Formats built into bin/ (passed to the plugin makefile). The default
# builds everything locally; the release workflow overrides it per
# platform with a colon-separated list, so the value needs no shell
# quoting: FORMATS=lv2_sep:vst3:clap (Linux), FORMATS=vst3 (Windows),
# FORMATS=au (macOS).
TARGETS ?= lv2_sep vst3 clap jack
ifneq ($(FORMATS),)
TARGETS := $(subst :, ,$(FORMATS))
endif
WITH_LV2 := $(if $(filter lv2 lv2_sep,$(TARGETS)),true,false)

# Path to the guitarix dsp2cc tool (used by 'make dsp' only; the
# checked-in generated C++ builds without it).
DSP2CC  ?= /home/tst/Fun/guitarix/trunk/tools/dsp2cc

TTL_GEN := dpf/utils/lv2_ttl_generator

.PHONY: screenshot all plugin ttl dsp brand presets modgui install install-all test test-clap test-ui test-modgui test-all cpu clean distclean

all: ttl

# queried by the CI action before building
features:
	@echo "features: LV2 (DSP+UI+modgui), VST3, CLAP, JACK standalone"

dpf/Makefile.plugins.mk:
	git submodule update --init --recursive

$(TTL_GEN): dpf/Makefile.plugins.mk
	$(MAKE) -C dpf/utils/lv2-ttl-generator

plugin: dpf/Makefile.plugins.mk
	$(MAKE) -C plugins/Ferric NOUI=$(NOUI) TARGETS="$(TARGETS)"

ifeq ($(WITH_LV2),true)
# generate the LV2 TTL (incl. presets.ttl from the plugin programs) and
# add the static modgui
ttl: plugin $(TTL_GEN)
	EXE_WRAPPER="$(EXE_WRAPPER)" dpf/utils/generate-ttl.sh bin
	# DPF prefixes audio port symbols with "lv2_"; restore the short
	# "in"/"out_l"/"out_r" symbols used by the artwork and pedalboards.
	# -i.bak works with both GNU sed (Linux) and BSD sed (macOS)
	sed -i.bak -e 's/lv2:symbol "lv2_in_l"/lv2:symbol "in_l"/' \
	           -e 's/lv2:symbol "lv2_in_r"/lv2:symbol "in_r"/' \
	           -e 's/lv2:symbol "lv2_out_l"/lv2:symbol "out_l"/' \
	           -e 's/lv2:symbol "lv2_out_r"/lv2:symbol "out_r"/' $(BUNDLE)/$(PLUG)_dsp.ttl
	rm -f $(BUNDLE)/$(PLUG)_dsp.ttl.bak
	rm -rf $(BUNDLE)/modgui
	if [ -f modgui/modgui.ttl ]; then \
	  cp -r modgui $(BUNDLE)/modgui; \
	  mv $(BUNDLE)/modgui/modgui.ttl $(BUNDLE)/modgui.ttl; \
	fi
else
ttl: plugin
	@echo "TARGETS=$(TARGETS): no LV2 bundle, skipping the TTL/modgui step"
endif

dsp:
	python3 $(DSP2CC) --init-type=plugin-lv2 -double -o $(CC_GEN) $(DSP)

brand:
	python3 tools/gen_brand.py

presets:
	python3 tools/gen_presets.py presets/ferric.json plugins/Ferric/Presets.hpp

build/render_modgui: tools/render_modgui.cpp plugins/Ferric/Artwork.hpp
	mkdir -p build
	$(CXX) -O2 -std=c++17 -Wall -o $@ $< $$(pkg-config --cflags --libs cairo)

modgui: build/render_modgui
	build/render_modgui modgui

# README image: the pedal at its default settings, 1.5x the design size
screenshot: build/render_modgui
	build/render_modgui --preview screenshot.png 1.5

install: ttl
	mkdir -p "$(DESTDIR)$(INSTALL_DIR)"
	rm -rf "$(DESTDIR)$(INSTALL_DIR)/$(PLUG).lv2"
	cp -r $(BUNDLE) "$(DESTDIR)$(INSTALL_DIR)/"

install-all: install
	mkdir -p "$(DESTDIR)$(VST3_DIR)" "$(DESTDIR)$(CLAP_DIR)" "$(DESTDIR)$(BIN_DIR)"
	rm -rf "$(DESTDIR)$(VST3_DIR)/$(PLUG).vst3"
	cp -r bin/$(PLUG).vst3 "$(DESTDIR)$(VST3_DIR)/"
	cp bin/$(PLUG).clap "$(DESTDIR)$(CLAP_DIR)/"
	cp bin/$(PLUG) "$(DESTDIR)$(BIN_DIR)/$(PLUG)"

test: ttl
	$(CC) -O2 -o build/fe_test tests/fe_test.c -ldl -lm
	build/fe_test $(CURDIR)/$(BUNDLE)/$(PLUG)_dsp.so

# Drives the real UI under Xvfb with XTest: host->UI values, knob drags,
# wheel, double-click reset, lever clicks, footswitch and resizing.
# Ports: in_l 0, in_r 1, out_l 2, out_r 3, time 4 ... mode 15, sos_len 16, sos_clear 17, lv2_enabled 18.
UI_SHOTS ?= build/ui-shots
test-ui: ttl
	mkdir -p build $(UI_SHOTS)
	$(CC) -O2 -o build/ui_test tests/ui_test.c -ldl -lm -lX11 -lXtst
	xvfb-run -a -s "-screen 0 1400x1400x24" build/ui_test \
	  $(CURDIR)/$(BUNDLE)/$(PLUG)_ui.so http://dataforte.net/plugins/$(PLUG) \
	  $(CURDIR)/$(BUNDLE)/ 320x560 portmap:lv2_enabled=21 \
	  size:320x560 shot:$(UI_SHOTS)/default.png \
	  set:5=5 set:6=0 set:7=0 set:8=5 set:9=0 set:10=3 set:11=5 set:12=5 set:13=5 set:14=5 set:15=0 set:16=0 set:17=10 set:18=0 set:19=0 set:20=0 set:21=0 shot:$(UI_SHOTS)/host-values.png \
	  drag:70,205,-50 expect:5\>7 \
	  wheel:160,205,5 expect:6=1 \
	  drag:160,205,60 expect:6\<1 dclick:160,205 expect:6=0 \
	  click:85,122.5 expect:15=1 \
	  click:85,122.5 expect:15=2 \
	  click:85,122.5 expect:15=0 \
	  click:235,122.5 expect:16=1 \
	  click:235,122.5 expect:16=2 \
	  click:235,122.5 expect:16=0 \
	  click:160,490 expect:21=1 \
	  resize:640x1120 size:640x1120 shot:$(UI_SHOTS)/640x1120.png \
	  drag:70,305,40 expect:8\<5 \
	  resize:480x300 shot:$(UI_SHOTS)/letterbox.png \
	  click:160,490 expect:21=0 \
	  program:0,1 shot:$(UI_SHOTS)/preset.png

# CLAP: load through the factory, activate, process, list parameters
test-clap: ttl
	mkdir -p build
	$(CC) -O2 -std=c11 -Idpf/distrho/src -o build/clap_check tests/clap_check.c -ldl -lm
	build/clap_check bin/$(PLUG).clap net.dataforte.$(PLUG) 17

test-all: test test-clap test-ui test-modgui

cpu: ttl
	$(CC) -O2 -o build/fe_cpu tests/fe_cpu.c -ldl -lm
	build/fe_cpu $(CURDIR)/$(BUNDLE)/$(PLUG)_dsp.so

# Renders the modgui in headless Chrome at the default values and checks
# every control against the cairo artwork (needs google-chrome + PIL).
test-modgui: build/render_modgui modgui
	build/render_modgui --preview build/modgui-ref.png 1.6 5.0 0 0 5.0 0 3.0 5.0 5.0 5.0 5.0 0 0 10 0 0 > /dev/null
	python3 tests/modgui_check.py modgui build build/modgui-ref.png \
	  time=5.0:0:10 wow=0:0:10 age=0:0:10 mix=5.0:0:10 spring=0:0:10 repeats=3.0:0:10 \
	  bias=5.0:0:10 crinkle=5.0:0:10 lowend=5.0:0:10 boost=5.0:0:10 head=0:0:2 mode=0:0:2 sos_len=10:0.5:20 sos_clear=0:0:1 led=on
	# a second render at head 2 / mode 1 checks the lever film frames
	build/render_modgui --preview build/modgui-ref2.png 1.6 5.0 0 0 5.0 0 3.0 5.0 5.0 5.0 5.0 2 1 10 0 0 > /dev/null
	python3 tests/modgui_check.py modgui build build/modgui-ref2.png \
	  time=5.0:0:10 wow=0:0:10 age=0:0:10 mix=5.0:0:10 spring=0:0:10 repeats=3.0:0:10 \
	  bias=5.0:0:10 crinkle=5.0:0:10 lowend=5.0:0:10 boost=5.0:0:10 head=2:0:2 mode=1:0:2 sos_len=10:0.5:20 sos_clear=0:0:1 led=on

clean:
	$(MAKE) -C plugins/Ferric clean
	rm -rf bin build

distclean: clean
	$(MAKE) -C dpf clean

# --- website fragment -------------------------------------------------------
# site/ holds the page data (plugin.json, body.md) plus a hero render and one
# image per preset, generated from the artwork. `make site-check` compares a
# digest of the inputs with site/.render-stamp, so a fragment that no longer
# matches its artwork fails CI without needing a renderer.
site: build/render_modgui
	python3 tools/gen_site.py

site-check:
	python3 tools/gen_site.py --check

.PHONY: site site-check
