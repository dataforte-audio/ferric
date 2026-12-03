/*
 * Ferric - tape echo with three virtual tape machines
 * Copyright (C) 2026 Dataforte
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef DISTRHO_PLUGIN_INFO_H_INCLUDED
#define DISTRHO_PLUGIN_INFO_H_INCLUDED

#define DISTRHO_PLUGIN_BRAND   "Dataforte"
#define DISTRHO_PLUGIN_NAME    "Ferric"
#define DISTRHO_PLUGIN_URI     "http://dataforte.net/plugins/ferric"
#define DISTRHO_PLUGIN_CLAP_ID "net.dataforte.ferric"

#define DISTRHO_PLUGIN_BRAND_ID  Dfte
#define DISTRHO_PLUGIN_UNIQUE_ID Frrc

#define DISTRHO_PLUGIN_HAS_UI          1
#define DISTRHO_PLUGIN_IS_RT_SAFE      1
#define DISTRHO_PLUGIN_NUM_INPUTS      2
#define DISTRHO_PLUGIN_NUM_OUTPUTS     2
#define DISTRHO_PLUGIN_WANT_PROGRAMS   1
#define DISTRHO_PLUGIN_WANT_MIDI_INPUT 1
#define DISTRHO_PLUGIN_USES_MODGUI        1
#define DISTRHO_PLUGIN_USES_CUSTOM_MODGUI 1

#define DISTRHO_PLUGIN_LV2_CATEGORY    "lv2:DelayPlugin"
#define DISTRHO_PLUGIN_VST3_CATEGORIES "Fx|Delay|Stereo"
#define DISTRHO_PLUGIN_CLAP_FEATURES   "audio-effect", "delay", "stereo"

#define DISTRHO_UI_USE_CAIRO       1
#define DISTRHO_UI_USER_RESIZABLE  1
#define DISTRHO_UI_DEFAULT_WIDTH   320
#define DISTRHO_UI_DEFAULT_HEIGHT  560

// Parameter order matches PortIndex in src/ferric.h (the faust-generated
// DSP binds its controls by that enum); bypass is ours.
enum Parameters {
    kParamTime,
    kParamWow,
    kParamAge,
    kParamMix,
    kParamSpring,
    kParamRepeats,
    kParamBias,
    kParamCrinkle,
    kParamLowend,
    kParamBoost,
    kParamHead,
    kParamMode,
    kParamSosLen,
    kParamSosClear,
    kParamTrails,      // wrapper-only: let the tail ring out on bypass
    kParamClockSync,   // wrapper-only: follow incoming MIDI clock
    kParamBypass,
    kParamCount
};

// The first wrapper-only parameter; everything below it is a Faust control.
enum { kParamDspCount = kParamTrails };

#endif // DISTRHO_PLUGIN_INFO_H_INCLUDED
