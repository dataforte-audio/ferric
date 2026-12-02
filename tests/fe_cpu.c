/*
 * Ferric - CPU measurement.
 *
 * Loads the LV2 DSP, renders 60 s of audio in 256-sample blocks and
 * reports the percentage of one x86-64 core, for the default patch and
 * for a worst case (multi head, maximum wow/age/crinkle/spring/repeats).
 *
 * Usage: ./fe_cpu /path/to/ferric_dsp.so
 *
 * Copyright (C) 2026 Dataforte
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <dlfcn.h>

#include "lv2host.h"

typedef struct _LV2_Descriptor LV2_Descriptor;
typedef void *LV2_Handle;
struct _LV2_Descriptor {
  const char *plugin_uri;
  LV2_Handle (*instantiate)(const LV2_Descriptor *, double, const char *,
                            const void *const *);
  void (*connect_port)(LV2_Handle, unsigned int, void *);
  void (*activate)(LV2_Handle);
  void (*run)(LV2_Handle, unsigned int);
  void (*deactivate)(LV2_Handle);
  void (*cleanup)(LV2_Handle);
  void *reserved;
};

enum { P_IN_L = 0, P_IN_R = 1, P_OUT_L = 2, P_OUT_R = 3,
       P_TIME = 4, P_WOW, P_AGE, P_MIX, P_SPRING, P_REPEATS,
       P_BIAS, P_CRINKLE, P_LOWEND, P_BOOST, P_HEAD, P_MODE,
       P_ENABLED };
enum { NCTRL = 12 };

#define BLOCK 256
#define SECONDS 60

static float ctrl[NCTRL], enabled = 1.0f;
static float inL[BLOCK], inR[BLOCK], outL[BLOCK], outR[BLOCK];

static double
now_sec(void)
{
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return ts.tv_sec + ts.tv_nsec * 1e-9;
}

static double
run_case(const LV2_Descriptor *d, double sr, int worst)
{
  ctrl[0] = 5; ctrl[1] = worst ? 10 : 0; ctrl[2] = worst ? 10 : 0;
  ctrl[3] = 5; ctrl[4] = worst ? 10 : 0; ctrl[5] = worst ? 10 : 3;
  ctrl[6] = 5; ctrl[7] = worst ? 10 : 5; ctrl[8] = 5; ctrl[9] = 5;
  ctrl[10] = worst ? 1 : 0; ctrl[11] = 0;

  LV2_Handle h = d->instantiate(d, sr, NULL,
                                (const void *const *)host_get_features(BLOCK));
  if (!h) return -1;
  for (int i = 0; i < NCTRL; ++i)
    d->connect_port(h, P_TIME + i, &ctrl[i]);
  d->connect_port(h, P_ENABLED, &enabled);
  d->connect_port(h, P_IN_L, inL);
  d->connect_port(h, P_IN_R, inR);
  d->connect_port(h, P_OUT_L, outL);
  d->connect_port(h, P_OUT_R, outR);
  d->activate(h);

  for (int i = 0; i < BLOCK; ++i)
    inL[i] = inR[i] = 0.3f * sinf(2 * (float)M_PI * 220.0f * i / (float)sr);

  const int blocks = (int)(sr * SECONDS / BLOCK);
  const double t0 = now_sec();
  for (int b = 0; b < blocks; ++b)
    d->run(h, BLOCK);
  const double t1 = now_sec();

  d->deactivate(h);
  d->cleanup(h);
  return 100.0 * (t1 - t0) / SECONDS;
}

int
main(int argc, char **argv)
{
  if (argc < 2) {
    fprintf(stderr, "usage: %s <ferric_dsp.so>\n", argv[0]);
    return 2;
  }
  void *lib = dlopen(argv[1], RTLD_NOW);
  if (!lib) { fprintf(stderr, "dlopen: %s\n", dlerror()); return 2; }
  const LV2_Descriptor *(*get)(uint32_t) =
      (const LV2_Descriptor *(*)(uint32_t))dlsym(lib, "lv2_descriptor");
  const LV2_Descriptor *d = get ? get(0) : NULL;
  if (!d) { fprintf(stderr, "no descriptor\n"); return 2; }

  const double a = run_case(d, 48000, 0);
  const double b = run_case(d, 48000, 1);
  printf("Ferric CPU @48 kHz, 256-sample blocks, 60 s:\n");
  printf("  default patch: %.2f %% of one core\n", a);
  printf("  worst case:    %.2f %% of one core\n", b);
  return 0;
}
