#pragma once

#ifndef FE_FERRIC_H
#define FE_FERRIC_H

#define FEPLUGIN_URI "http://dataforte.net/plugins/ferric"

// Control ports in the order of the faust sliders in src/ferric.dsp
// (dsp2cc binds them by this enum) and of the DPF Parameters enum in
// plugins/Ferric/DistrhoPluginInfo.h.
typedef enum
{
  TIME,
  WOW,
  AGE,
  MIX,
  SPRING,
  REPEATS,
  BIAS,
  CRINKLE,
  LOWEND,
  BOOST,
  HEAD,
  MODE,
  SOS_LEN,
  SOS_CLEAR,
  EFFECTS_OUTPUT_L,
  EFFECTS_OUTPUT_R,
  EFFECTS_INPUT_L,
  EFFECTS_INPUT_R,
} PortIndex;

#endif // FE_FERRIC_H
