# Ferric

<p align="center"><img src="screenshot.png" width="320" alt="Ferric pedal face"></p>

[![Test](https://github.com/dataforte-audio/ferric/actions/workflows/test.yml/badge.svg)](https://github.com/dataforte-audio/ferric/actions/workflows/test.yml)

**Ferric** is a tape echo with three virtual tape machines, each with three
modes: a fixed playback head, a multi-head pair, and a sliding single head.
It follows the documented control set and delay ranges of the Strymon
El Capistan v2, but the tape channel is our own physical model — no
firmware, code or preset data from the original is used.

Built with [DPF](https://github.com/DISTRHO/DPF) and Faust: one codebase
produces LV2 (with a scalable cairo UI and a static modgui), VST3, CLAP
and a JACK standalone app.

## Features

- **Three tape machines** (TAPE HEAD): Fixed, Multi, Single.
- **Three modes** per machine (MODE A/B/C), giving the nine combinations
  of the original: head 1/2/3, head pairs 1+2 / 2+3 / 1+3, or double
  speed / normal speed / sound-on-sound.
- **Single C sound-on-sound:** a tape loop with record always on,
  layering each pass. **TAP twice** to set the splice length (the interval
  between the taps, up to 10 s at double speed / 20 s at normal); CLEAR
  mutes the record head and erases the loop as it passes.
- Variable-speed tape transport with fractional-delay playback heads, so
  turning TIME while playing glides in pitch like a tape machine.
- Record and playback equalisation, tape saturation and bias, tape-age
  bandwidth loss that accumulates on every repeat, wow and flutter, tape
  crinkle, low-end contour, tape hiss.
- A dispersive spring reverb, an analogue-style dry/wet mix (50/50 at
  3 o'clock) and a ±3 dB output boost/cut.
- Stereo in / stereo out; a little width in multi-head mode.
- **CPU:** about 0.4 % of one x86-64 core at 48 kHz in 256-sample blocks
  (`make cpu`); a Pi 4 is roughly an order of magnitude slower, so still
  a few percent.

## Controls

| Control | Range | Notes |
|---|---|---|
| TIME | 0–10 | Delay time; changes tape speed in Fixed/Multi and record-head position in Single |
| WOW & FLUTTER | 0–10 | Slow wow, fast flutter and a filtered noise drift |
| TAPE AGE | 0–10 | Playback bandwidth from a fresh 18 kHz tape to a worn 2 kHz |
| MIX | 0–10 | Dry → wet; the law puts 50/50 at 3 o'clock (pot 8) |
| REPEATS | 0–10 | One repeat → saturated oscillation |
| SPRING | 0–10 | Spring reverb level |
| TAPE BIAS | 0–10 | Under-biased (bright, clean) → over-biased (darker, dirtier, quieter) |
| TAPE CRINKLE | 0–10 | Random level dips and crackle |
| LOW END | 0–10 | ±6 dB low shelf at 120 Hz, flat at noon |
| BOOST | 0–10 | ±3 dB output trim, unity at noon |
| TAPE HEAD | Fixed / Multi / Single | The three machines |
| MODE | A / B / C | Head selection or speed, per machine |
| TAP | — | Click twice: sets the delay time (Fixed/Multi/Single A/B) or, in Single C, the splice length |
| TRAILS | off/on | On bypass, let the repeats ring out instead of cutting them |
| CLOCK SYNC | off/on | Follow incoming MIDI clock (each beat sets the delay time) |
| SOS LENGTH | 0.5–20 s | The splice length, also exposed to the host for automation |
| SOS CLEAR | off/on | Single C only: mutes the record head, erasing the loop as the tape passes (hold for one loop length in the desktop UI) |

### Delay ranges (from the v2 manual)

| Machine | Mode A | Mode B | Mode C |
|---|---|---|---|
| Fixed | 50–250 ms | 150–750 ms | 300 ms–1.5 s |
| Multi | 240 ms–1.2 s (heads 1+2) | 240 ms–1.2 s (heads 2+3) | 240 ms–1.2 s (heads 1+3) |
| Single | 25–770 ms (double speed) | 50 ms–1.5 s (normal speed) | Sound-on-sound: tapped splice length, up to 10 s (double speed) / 20 s (normal) |

The fixed head spacings are in a 1:3:6 ratio; the single ranges are exactly
2× apart, matching the double-speed motor. The multi pair keeps the
classic 1:2, 2:3 and 1:3 spacings inside the documented 240 ms–1.2 s
window.

## Signal path

```
in ──► record EQ (25 Hz HP, bias shelf) ──► tape saturation
       ──► variable delay (wow/flutter) ──► per-pass tape-age low-pass
       ──► feedback (REPEATS) ──► playback EQ (head bump, bias, low end)
       ──► hiss + crinkle ──► spring tank ──► analogue-style mix ──► out
```

Each active playback head has its own delay line written with the same
record signal, so the multi mode produces two coherent echoes. The
feedback, saturation and age filter live inside each loop; the tone
controls sit outside so the loop cannot self-oscillate at 85 Hz.

## MIDI and tap tempo

The plugin takes MIDI from the host (LV2 atom, VST3 and CLAP events) on
every channel. The nine factory patches are programs, so a program change
recalls them.

| CC | Control | CC | Control |
|---|---|---|---|
| 20 | TIME | 26 | TAPE BIAS |
| 21 | WOW & FLUTTER | 27 | TAPE CRINKLE |
| 22 | TAPE AGE | 28 | LOW END |
| 23 | MIX | 29 | BOOST |
| 24 | SPRING | 30 | TAPE HEAD (0–2) |
| 25 | REPEATS | 31 | MODE (0–2) |
| | | 32 | SOS LENGTH (0.5–20 s) |

**CC 93 (≥ 64) taps the tempo**, and so does the faceplate TAP button.
Two taps convert the interval into the current machine's delay range
(Fixed 50–250 ms, Multi 240 ms–1.2 s, Single A 25–770 ms, Single B
50 ms–1.5 s); an interval outside that range is ignored. In Single C the
tap still sets the sound-on-sound splice length instead.

With **CLOCK SYNC** on, each incoming MIDI clock beat (24 ticks per
quarter note) is treated as a tap, so the echo follows the clock. Clock
start/continue/stop reset the tick counter.

## Presets

Nine house patches in `presets/ferric.json` (generated into
`plugins/Ferric/Presets.hpp`): Factory, Slapback, Dotted eighth, Tape
ballad, Multi rhythm, Worn machine, Spring wash, Infinite, Bright
under-bias. They are settings derived from the behaviour described in the
manual; no artist settings are published for this pedal, so none are
claimed.

## Building

```bash
git submodule update --init --recursive   # DPF
make                                      # LV2 + VST3 + CLAP + JACK into bin/
make NOUI=true                            # DSP only (no cairo)
make install INSTALL_DIR=~/.lv2
make install-all INSTALL_DIR=~/.lv2 VST3_DIR=~/.vst3 CLAP_DIR=~/.clap BIN_DIR=~/.local/bin
```

The checked-in `src/ferric.cc` is generated from `src/ferric.dsp` by the
guitarix `dsp2cc` wrapper (`make dsp`); `plugins/Ferric/Presets.hpp` is
generated from the JSON (`make presets`); `modgui/` is rendered from the
same cairo artwork as the UI (`make modgui`).

## Testing

```bash
make test-all
```

- `test` — raw LV2 harness: echo timing for every head/mode, bypass
  exactness, the mix law, REPEATS feedback, tape-age darkening, 44.1–192 kHz, odd block
  sizes, idle hiss, REPEATS feedback, and the Single C 2 s SOS splice.
- `test-clap` — load, activate, process, parameters, GUI extension.
- `test-ui` — real UI under Xvfb/XTest: host values, drags, wheel,
  double-click, lever clicks, footswitch, resizing, program repaint.
- `test-modgui` — headless Chrome vs the cairo artwork, per control,
  including the mod-ui drag-handle hit test.

## GUI

The desktop UI is cairo (`ui:X11UI`); on Wayland it runs through
XWayland, since LV2 has no Wayland UI type. The modgui is rendered from
the same `Artwork.hpp`, so the pedal face, the desktop window and the
modgui match. All positions are snapped to whole CSS pixels.

## Deviations and estimates

Documented honestly; the pedal's DSP is proprietary and was not copied.

- **Sound-on-sound (Single C)** uses a tapped splice length rather than
  two independent splice positions: TAP twice and the interval becomes
  the loop length. The loop runs at unity feedback without the pedal's
  double-speed pitch shift, and the A/B tape content is not carried into
  C (our A/B are echo paths, not a shared tape buffer). TAP is in the
  desktop UI; mod-ui users set `SOS LENGTH` in the settings panel. CLEAR
  mutes the record head while held (desktop UI) or toggled (modgui); it
  takes one full loop pass to erase. The pedal's third TAP (bulk erase)
  is the separate CLEAR button.
- The TIME law between the documented endpoints is exponential; the
  original's exact taper is not published.
- Wow and flutter use the pedal's two 11-point depth laws (0.2 % wow and
  0.1 % flutter at maximum, interpolated linearly in pot travel); the LFO
  rates, the slow drift and the crinkle behaviour remain original models.
- The spring tank's decay follows the recovered 1.1 s → 4.0 s curve with
  the SPRING control; the allpass/comb topology and the tank's voicing are
  our own model (the pedal's tank is not documented).
- TAPE AGE follows the eleven-step 18/15/12/10/8/6/5/4/3/2.4/2 kHz
  progression with linear interpolation in pot travel, i.e. the same
  piecewise-linear table shape the hardware uses for its knob laws.
- The mix law is cubic in the pot to place 50/50 at 3 o'clock; the
  original's analogue mix network is not traced.
- The input is a clean stereo buffer (no JFET preamp colouring); the
  output boost is a clean ±3 dB trim.
- No expression-pedal input yet (the nine factory patches above do ship
  as plugin programs).
- Mono sources are summed for the tape, while the dry signal keeps its
  stereo image; multi-head mode leans the two heads left/right.

## Sources

- Strymon El Capistan v2 User Manual, Rev C (control semantics and the
  delay-time table).
- Strymon, "DSP (Digital Signal Processing) Decrypted Part I" (the v1
  generation's SHARC platform and the v2's ARM/32-bit float direction).
- General tape-echo literature for the record/playback equalisation,
  head bump, bias and transport behaviour.

Ferric is an independent model. Strymon, El Capistan and dTape are
trademarks of their owner and are used here only to describe the pedal
whose behaviour inspired this plugin.

## Licence

GPL-2.0-or-later. The "dataforte" maker line is baked from Bitcount Grid
Double (OFL) — see `plugins/Ferric/fonts/OFL.txt`.
