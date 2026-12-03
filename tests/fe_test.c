/*
 * Ferric - LV2 test harness
 *
 * Loads the plugin with the raw LV2 C API and checks the documented
 * behaviour of the tape echo:
 *   - Fixed head A/B/C delays (50/150/300 ms at TIME 0, 250/750/1500 ms
 *     at TIME 10);
 *   - Multi head A/B/C pairs (240 ms - 1.2 s);
 *   - Single head A/B (25/50 ms at TIME 0, 770 ms / 1.5 s at TIME 10);
 *   - bypass is exact dry;
 *   - the MIX law puts 50/50 at 3 o'clock (pot 8);
 *   - TAPE AGE darkens the repeats;
 *   - timing is sample-rate independent (44.1 - 192 kHz);
 *   - output is independent of the host block size.
 *
 * Usage: ./fe_test /path/to/ferric.lv2/ferric_dsp.so
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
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

/* Minimal LV2 atom layout.  The harness deliberately does not include
   lv2.h (it declares its own descriptor above), so the two structs the
   MIDI test writes are spelled out: 16-byte headers, 8-byte event pad. */
typedef struct { uint32_t size, type; } TAtom;
typedef struct { TAtom atom; uint32_t unit, pad; } TSeq;
typedef struct { int64_t frames; TAtom body; } TEvent;

static uint8_t evbuf[4096] __attribute__((aligned(8)));
static uint32_t u_seq, u_midi, ev_used;

static void
midi_reset(void)
{
  if (!u_seq) {
    u_seq = host_map(NULL, "http://lv2plug.in/ns/ext/atom#Sequence");
    u_midi = host_map(NULL, "http://lv2plug.in/ns/ext/midi#MidiEvent");
  }
  TSeq *s = (TSeq *)evbuf;
  s->atom.type = u_seq;
  s->atom.size = sizeof(TSeq) - sizeof(TAtom);
  s->unit = 0;
  s->pad = 0;
  ev_used = sizeof(TSeq);
}

static void
midi_send(int64_t frame, const uint8_t *msg, uint32_t n)
{
  TEvent *e = (TEvent *)(evbuf + ev_used);
  e->frames = frame;
  e->body.size = n;
  e->body.type = u_midi;
  memcpy((uint8_t *)e + sizeof(TEvent), msg, n);
  ev_used += sizeof(TEvent) + ((n + 7u) & ~7u);
  ((TSeq *)evbuf)->atom.size = ev_used - sizeof(TAtom);
}

/* DPF port layout: stereo in/out, parameters, lv2:enabled */
enum { P_IN_L = 0, P_IN_R = 1, P_OUT_L = 2, P_OUT_R = 3, P_EVENTS = 4,
       P_TIME = 5, P_WOW, P_AGE, P_MIX, P_SPRING, P_REPEATS,
       P_BIAS, P_CRINKLE, P_LOWEND, P_BOOST, P_HEAD, P_MODE,
       P_SOS_LEN, P_SOS_CLEAR, P_TRAILS, P_CLOCK_SYNC, P_ENABLED };
enum { NCTRL = 16 };

#define BLOCK 512

static int failures = 0;
static const LV2_Descriptor *desc;
static float ctrl[NCTRL];
static float enabled = 1.0f;
static float inL[BLOCK], inR[BLOCK], outL[BLOCK], outR[BLOCK];

static void
check(int ok, const char *msg)
{
  printf("%s: %s\n", ok ? "PASS" : "FAIL", msg);
  if (!ok)
    ++failures;
}

static void
defaults(void)
{
  ctrl[0] = 5.0f;   /* time */
  ctrl[1] = 0.0f;   /* wow */
  ctrl[2] = 0.0f;   /* age */
  ctrl[3] = 10.0f;  /* mix */
  ctrl[4] = 0.0f;   /* spring */
  ctrl[5] = 0.0f;   /* repeats */
  ctrl[6] = 5.0f;   /* bias */
  ctrl[7] = 0.0f;   /* crinkle */
  ctrl[8] = 5.0f;   /* lowend */
  ctrl[9] = 5.0f;   /* boost */
  ctrl[10] = 0.0f;  /* head: fixed */
  ctrl[11] = 0.0f;  /* mode: A */
  ctrl[12] = 10.0f; /* SOS splice length (s) */
  ctrl[14] = 0.0f;  /* trails: off */
  ctrl[15] = 0.0f;  /* clock sync: off */
  ctrl[13] = 0.0f;  /* SOS clear */
}

static LV2_Handle
open_plugin(double sr)
{
  LV2_Handle h = desc->instantiate(desc, sr, NULL,
                                   (const void *const *)host_get_features(BLOCK));
  if (!h)
    return NULL;
  for (int i = 0; i < NCTRL; ++i)
    desc->connect_port(h, P_TIME + i, &ctrl[i]);
  enabled = 1.0f;
  desc->connect_port(h, P_ENABLED, &enabled);
  desc->connect_port(h, P_EVENTS, evbuf);
  desc->connect_port(h, P_IN_L, inL);
  desc->connect_port(h, P_IN_R, inR);
  desc->connect_port(h, P_OUT_L, outL);
  desc->connect_port(h, P_OUT_R, outR);
  desc->activate(h);
  return h;
}

static void
close_plugin(LV2_Handle h)
{
  desc->deactivate(h);
  desc->cleanup(h);
}

static double
db(double x)
{
  return 20.0 * log10(x + 1e-30);
}

/* Render `n` samples of silence to settle the smoothed controls and the
   delay lines. The controls ramp in from zero for about a second. */
static void
warm(LV2_Handle h, double sr, double secs)
{
  int n = (int)(secs * sr);
  memset(inL, 0, sizeof(inL));
  memset(inR, 0, sizeof(inR));
  while (n > 0) {
    int b = n > BLOCK ? BLOCK : n;
    desc->run(h, (uint32_t)b);
    n -= b;
  }
}

/* Feed one impulse and record `secs` of the left output. */
static float *
impulse_response(LV2_Handle h, double sr, double secs, double *out_sr)
{
  int total = (int)((1.2 + secs) * sr);
  int warmn = (int)(1.2 * sr);
  float *buf = (float *)calloc((size_t)total, sizeof(float));
  int pos = 0, first = 1;
  if (!buf)
    return NULL;
  while (pos < total) {
    int b = total - pos > BLOCK ? BLOCK : total - pos;
    memset(inL, 0, sizeof(float) * (size_t)b);
    memset(inR, 0, sizeof(float) * (size_t)b);
    if (first && pos <= warmn && warmn < pos + b) {
      inL[warmn - pos] = 0.2f;
      inR[warmn - pos] = 0.2f;
      first = 0;
    }
    desc->run(h, (uint32_t)b);
    memcpy(buf + pos, outL, sizeof(float) * (size_t)b);
    pos += b;
  }
  *out_sr = sr;
  return buf;
}

/* Peak time in [t0,t1] seconds after the impulse (warm 1.2 s). */
static double
peak_time(const float *buf, double sr, double t0, double t1, double *peak)
{
  int a = (int)((1.2 + t0) * sr);
  int b = (int)((1.2 + t1) * sr);
  int best = a;
  for (int i = a; i < b; ++i)
    if (fabsf(buf[i]) > fabsf(buf[best]))
      best = i;
  *peak = fabsf(buf[best]);
  return (best / sr) - 1.2;
}

static void
test_timing(double sr, int head, int mode, double time, double expect,
            const char *name, double tol)
{
  defaults();
  ctrl[0] = (float)time;
  ctrl[10] = (float)head;
  ctrl[11] = (float)mode;
  LV2_Handle h = open_plugin(sr);
  if (!h) { check(0, name); return; }
  warm(h, sr, 1.5);
  double sr2;
  float *buf = impulse_response(h, sr, expect + 0.4, &sr2);
  double pk;
  double t = peak_time(buf, sr, expect - 0.08, expect + 0.15, &pk);
  char msg[256];
  snprintf(msg, sizeof(msg), "%s: echo at %.1f ms (expected %.1f), %.1f dB",
           name, t * 1000.0, expect * 1000.0, db(pk));
  check(fabs(t - expect) <= tol && pk > 0.005, msg);
  free(buf);
  close_plugin(h);
}

static void
test_block_independence(void)
{
  const int pat[] = { 1, 3, 7, 64, 257, 13 };
  double sr = 48000.0;
  defaults();
  ctrl[2] = 2.0f; ctrl[5] = 4.0f;
  LV2_Handle h = open_plugin(sr);
  if (!h) { check(0, "block-size independence"); return; }
  warm(h, sr, 1.5);

  int total = (int)(2.0 * sr);
  float *a = (float *)calloc((size_t)total, sizeof(float));
  float *b = (float *)calloc((size_t)total, sizeof(float));
  int pos = 0, first = 1, k = 0;
  while (pos < total) {
    int n = total - pos > BLOCK ? BLOCK : total - pos;
    memset(inL, 0, sizeof(float) * (size_t)n);
    memset(inR, 0, sizeof(float) * (size_t)n);
    if (first) { inL[0] = 0.2f; inR[0] = 0.2f; first = 0; }
    desc->run(h, (uint32_t)n);
    memcpy(a + pos, outL, sizeof(float) * (size_t)n);
    pos += n;
  }
  /* rewind the plugin by reopening it and render the same signal with a
     ragged block pattern */
  close_plugin(h);
  h = open_plugin(sr);
  warm(h, sr, 1.5);
  pos = 0; first = 1;
  while (pos < total) {
    int n = pat[k++ % (int)(sizeof(pat) / sizeof(pat[0]))];
    if (n > total - pos) n = total - pos;
    memset(inL, 0, sizeof(float) * (size_t)n);
    memset(inR, 0, sizeof(float) * (size_t)n);
    if (first) { inL[0] = 0.2f; inR[0] = 0.2f; first = 0; }
    desc->run(h, (uint32_t)n);
    memcpy(b + pos, outL, sizeof(float) * (size_t)n);
    pos += n;
  }
  double maxd = 0.0;
  for (int i = 0; i < total; ++i) {
    double d = fabs((double)a[i] - (double)b[i]);
    if (d > maxd) maxd = d;
  }
  char msg[160];
  snprintf(msg, sizeof(msg), "block-size independence: max diff %.3g", maxd);
  check(maxd < 1e-6, msg);
  free(a); free(b);
  close_plugin(h);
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
  if (!get) { fprintf(stderr, "no lv2_descriptor\n"); return 2; }
  desc = get(0);
  if (!desc) { fprintf(stderr, "no descriptor 0\n"); return 2; }

  test_timing(48000, 0, 0, 0.0, 0.050, "Fixed A TIME 0", 0.008);
  test_timing(48000, 0, 1, 0.0, 0.150, "Fixed B TIME 0", 0.010);
  test_timing(48000, 0, 2, 0.0, 0.300, "Fixed C TIME 0", 0.012);
  test_timing(48000, 0, 2, 10.0, 1.500, "Fixed C TIME 10", 0.020);
  test_timing(48000, 1, 0, 0.0, 0.240, "Multi A TIME 0", 0.012);
  test_timing(48000, 2, 0, 0.0, 0.025, "Single A TIME 0", 0.006);
  test_timing(48000, 2, 1, 0.0, 0.050, "Single B TIME 0", 0.008);
  test_timing(48000, 2, 1, 10.0, 1.500, "Single B TIME 10", 0.020);

  test_timing(44100, 0, 0, 0.0, 0.050, "Fixed A at 44.1 kHz", 0.008);
  test_timing(96000, 0, 0, 0.0, 0.050, "Fixed A at 96 kHz", 0.008);
  test_timing(192000, 2, 1, 10.0, 1.500, "Single B TIME 10 at 192 kHz", 0.020);

  /* REPEATS must actually feed back: at 0 there is no second echo, at 8
     there is. (Faust 2.85 silently dropped this control when the loop used
     ~ 0.0 instead of ~ _, so this is the regression guard.) */
  {
    double e[2];
    for (int k = 0; k < 2; ++k) {
      defaults();
      ctrl[0] = 0.0f; ctrl[5] = k ? 8.0f : 0.0f;
      LV2_Handle h = open_plugin(48000);
      warm(h, 48000, 1.5);
      double sr2;
      float *buf = impulse_response(h, 48000, 0.3, &sr2);
      double pk;
      peak_time(buf, 48000, 0.095, 0.105, &pk);
      e[k] = pk;
      free(buf);
      close_plugin(h);
    }
    char msg[160];
    snprintf(msg, sizeof msg, "REPEATS feedback: no repeat %.1f dB, 8 repeats %.1f dB",
             db(e[0]), db(e[1]));
    check(e[0] < 0.005 && e[1] > 0.01, msg);
  }

  /* Single C: sound-on-sound loop with a 2 s splice (the TAP interval).
     An impulse written at t=0 comes back when the read head wraps. */
  {
    defaults();
    ctrl[0] = 0.0f; ctrl[10] = 2.0f; ctrl[11] = 2.0f; ctrl[12] = 2.0f;
    LV2_Handle h = open_plugin(48000);
    warm(h, 48000, 1.5);
    double sr2;
    float *buf = impulse_response(h, 48000, 2.6, &sr2);
    double pk;
    double t = peak_time(buf, 48000, 1.8, 2.5, &pk);
    char msg[160];
    snprintf(msg, sizeof(msg), "Single C SOS 2 s splice repeats at %.2f s (expected 2.0), %.1f dB",
             t, db(pk));
    check(fabs(t - 2.0) < 0.05 && pk > 0.005, msg);
    free(buf);
    close_plugin(h);
  }

  test_block_independence();

  /* bypass must be sample-exact dry */
  {
    defaults();
    LV2_Handle h = open_plugin(48000);
    enabled = 0.0f;
    double maxd = 0.0;
    for (int n = 0; n < 4000; ++n) {
      if (n == 0) {
        /* the bypass crossfade is 10 ms; settle it first */
        for (int k = 0; k < 4; ++k) {
          memset(inL, 0, sizeof(inL));
          memset(inR, 0, sizeof(inR));
          desc->run(h, BLOCK);
        }
      }
      int b = 64;
      for (int i = 0; i < b; ++i) {
        inL[i] = sinf(0.01f * (float)(n + i));
        inR[i] = inL[i];
      }
      desc->run(h, (uint32_t)b);
      for (int i = 0; i < b; ++i) {
        double d = fabs((double)outL[i] - (double)inL[i]);
        if (d > maxd) maxd = d;
        d = fabs((double)outR[i] - (double)inR[i]);
        if (d > maxd) maxd = d;
      }
      n += b - 1;
    }
    char msg[128];
    snprintf(msg, sizeof(msg), "bypass is exact dry: max diff %.3g", maxd);
    check(maxd < 1e-7, msg);
    close_plugin(h);
  }

  /* MIX law: the dry gain is (1-(mix/10)^3); at pot 8 that is 0.488,
     and a wet-path sine at mix 10 should be about unity, so pot 8 is
     50/50. */
  {
    double dry[3];
    const double pots[3] = { 0.0, 8.0, 10.0 };
    for (int k = 0; k < 3; ++k) {
      defaults();
      ctrl[3] = (float)pots[k];
      LV2_Handle h = open_plugin(48000);
      warm(h, 48000, 1.5);
      double sr2;
      float *buf = impulse_response(h, 48000, 0.4, &sr2);
      dry[k] = fabsf(buf[(int)(1.2 * 48000)]);
      free(buf);
      close_plugin(h);
    }
    char msg[200];
    snprintf(msg, sizeof(msg), "MIX dry gain: 0->%.3f, 8->%.3f (law 0.488), 10->%.3f",
             dry[0], dry[1], dry[2]);
    check(fabs(dry[0] - 0.2) < 0.01 && fabs(dry[1] - 0.2 * 0.488) < 0.01
          && dry[2] < 0.002, msg);

    /* wet path gain at mix 10, measured on a steady 100 Hz sine */
    defaults();
    ctrl[3] = 10.0f;
    ctrl[0] = 2.0f;
    LV2_Handle h = open_plugin(48000);
    warm(h, 48000, 1.5);
    double acc = 0.0, iacc = 0.0;
    int nacc = 0, icnt = 0, pos = 0;
    for (pos = 0; pos < 48000; ++pos) {
      int b = 256;
      for (int i = 0; i < b; ++i) {
        double t = (double)(pos + i) / 48000.0;
        inL[i] = inR[i] = (float)(0.2 * sin(2 * M_PI * 100.0 * t));
        iacc += inL[i] * inL[i];
        ++icnt;
      }
      desc->run(h, (uint32_t)b);
      if (pos > 12000)
        for (int i = 0; i < b; ++i) { acc += outL[i] * outL[i]; ++nacc; }
      pos += b - 1;
    }
    double wr = sqrt(acc / nacc), ir = sqrt(iacc / icnt);
    snprintf(msg, sizeof(msg), "MIX 10 wet path: %.1f dB (input %.1f dB)",
             db(wr), db(ir));
    check(fabs(db(wr / ir)) < 4.0, msg);
    close_plugin(h);
  }

  /* TAPE AGE darkens a 4 kHz echo */
  {
    double sr = 48000.0;
    double rms[2];
    for (int k = 0; k < 2; ++k) {
      defaults();
      ctrl[2] = k ? 10.0f : 0.0f;
      ctrl[10] = 0; ctrl[11] = 0; ctrl[0] = 2.0f;
      LV2_Handle h = open_plugin(sr);
      warm(h, sr, 1.5);
      int total = (int)(0.6 * sr), pos = 0;
      double acc = 0.0;
      int nacc = 0, first = 1;
      while (pos < total) {
        int b = total - pos > BLOCK ? BLOCK : total - pos;
        for (int i = 0; i < b; ++i) {
          double t = (double)(pos + i) / sr;
          inL[i] = (float)(0.2 * sin(2 * M_PI * 4000.0 * t));
          inR[i] = inL[i];
        }
        (void)first;
        desc->run(h, (uint32_t)b);
        /* measure only the first echo, 60..140 ms after the impulse */
        for (int i = 0; i < b; ++i) {
          double t = (double)(pos + i) / sr;
          if (t > 0.060 && t < 0.140 && fabsf(outL[i]) < 10.0f) {
            acc += outL[i] * outL[i];
            ++nacc;
          }
        }
        pos += b;
      }
      rms[k] = sqrt(acc / (nacc ? nacc : 1));
      close_plugin(h);
    }
    char msg[160];
    snprintf(msg, sizeof(msg), "TAPE AGE darkens the echo: fresh %.2f dB, worn %.2f dB",
             db(rms[0]), db(rms[1]));
    check(db(rms[1]) < db(rms[0]) - 3.0, msg);
  }

  /* WOW & FLUTTER: the pedal's depth laws (0.2 % wow, 0.1 % flutter at
     maximum) must produce modulation sidebands, and none with the knob
     at zero. Probes the flutter sideband at 1011 Hz (10.9 Hz rate). */
  {
    double sr = 48000.0;
    double sb[2];
    for (int k = 0; k < 2; ++k) {
      defaults();
      ctrl[1]  = k ? 10.0f : 0.0f;   /* wow */
      ctrl[0]  = 10.0f;              /* time */
      ctrl[3]  = 10.0f;              /* mix: wet only */
      ctrl[10] = 2.0f;               /* head: single */
      ctrl[11] = 1.0f;               /* mode B: 1.5 s */
      LV2_Handle h = open_plugin(sr);
      warm(h, sr, 1.5);
      int total = (int)(3.0 * sr), pos = 0;
      double rc = 0.0, ic = 0.0, rs = 0.0, is = 0.0;
      long nacc = 0;
      while (pos < total) {
        int b = total - pos > BLOCK ? BLOCK : total - pos;
        for (int i = 0; i < b; ++i) {
          double t = (double)(pos + i) / sr;
          inL[i] = inR[i] = (float)(0.2 * sin(2 * M_PI * 1000.0 * t));
        }
        desc->run(h, (uint32_t)b);
        for (int i = 0; i < b; ++i) {
          double t = (double)(pos + i) / sr;
          if (t < 1.8)
            continue;
          double a = 2 * M_PI * 1000.0 * t;
          double s = 2 * M_PI * 1011.0 * t;
          rc += outL[i] * cos(a);  ic += outL[i] * sin(a);
          rs += outL[i] * cos(s);  is += outL[i] * sin(s);
          ++nacc;
        }
        pos += b;
      }
      double car  = sqrt(rc * rc + ic * ic) / (nacc ? nacc : 1);
      double side = sqrt(rs * rs + is * is) / (nacc ? nacc : 1);
      sb[k] = db(side / (car > 1e-12 ? car : 1e-12));
      close_plugin(h);
    }
    char msg[160];
    snprintf(msg, sizeof(msg),
             "WOW & FLUTTER sidebands: off %.1f dB, max %.1f dB", sb[0], sb[1]);
    check(sb[1] > sb[0] + 20.0 && sb[1] > -30.0, msg);
  }

  /* MIDI: CC control, program change and tap tempo */
  {
    double sr2, pk, t;
    float *buf;
    char msg[192];

    /* CC 20 = TIME, on Fixed A */
    defaults();
    LV2_Handle h = open_plugin(48000);
    midi_reset();
    midi_send(0, (const uint8_t[]){ 0xB0, 20, 127 }, 3);
    desc->run(h, BLOCK);
    midi_reset();
    midi_send(0, (const uint8_t[]){ 0xB0, 20, 0 }, 3);
    desc->run(h, BLOCK);
    midi_reset();
    buf = impulse_response(h, 48000.0, 0.30, &sr2);
    t = peak_time(buf, 48000.0, 0.02, 0.20, &pk);
    snprintf(msg, sizeof(msg), "MIDI CC 20 sets TIME 0: echo at %.1f ms (expected 50.0)",
             t * 1000.0);
    check(fabs(t - 0.050) <= 0.008, msg);
    free(buf);
    close_plugin(h);

    /* program change: PC 1 = Slapback (TIME 2 on Fixed A -> 69 ms) */
    defaults();
    h = open_plugin(48000);
    midi_reset();
    midi_send(0, (const uint8_t[]){ 0xC0, 1 }, 2);
    desc->run(h, BLOCK);
    midi_reset();
    buf = impulse_response(h, 48000.0, 0.30, &sr2);
    t = peak_time(buf, 48000.0, 0.03, 0.20, &pk);
    snprintf(msg, sizeof(msg), "MIDI program change: echo at %.1f ms (expected 69.0)",
             t * 1000.0);
    check(fabs(t - 0.069) <= 0.010, msg);
    free(buf);
    close_plugin(h);

    /* tap tempo: two taps 0.5 s apart on Single B -> 500 ms */
    defaults();
    ctrl[10] = 2.0f;   /* Single */
    ctrl[11] = 1.0f;   /* mode B */
    h = open_plugin(48000);
    midi_reset();
    midi_send(0, (const uint8_t[]){ 0xB0, 93, 127 }, 3);
    desc->run(h, BLOCK);
    for (int n = 0; n < 48000 / 2; n += 480) {
      memset(inL, 0, sizeof(inL));
      memset(inR, 0, sizeof(inR));
      midi_reset();
      desc->run(h, 480);
    }
    midi_reset();
    midi_send(0, (const uint8_t[]){ 0xB0, 93, 127 }, 3);
    desc->run(h, BLOCK);
    midi_reset();
    buf = impulse_response(h, 48000.0, 1.00, &sr2);
    t = peak_time(buf, 48000.0, 0.40, 0.65, &pk);
    snprintf(msg, sizeof(msg), "MIDI tap tempo: echo at %.1f ms (expected 500.0)",
             t * 1000.0);
    check(fabs(t - 0.500) <= 0.020, msg);
    free(buf);
    close_plugin(h);
  }

  /* TRAILS: bypassing with trails on lets the repeats ring out */
  {
    double rms[2];
    for (int k = 0; k < 2; ++k) {
      defaults();
      ctrl[0] = 0.0f;                 /* TIME 0: 50 ms */
      ctrl[3] = 10.0f;                /* wet */
      ctrl[5] = 8.0f;                 /* repeats */
      ctrl[14] = k ? 1.0f : 0.0f;     /* trails */
      LV2_Handle h = open_plugin(48000);
      for (int n = 0; n < 19200; n += BLOCK) {
        int b = 19200 - n > BLOCK ? BLOCK : 19200 - n;
        for (int i = 0; i < b; ++i) inL[i] = inR[i] = 0.2f;
        desc->run(h, (uint32_t)b);
      }
      enabled = 0.0f;                 /* bypass */
      memset(inL, 0, sizeof(inL));
      memset(inR, 0, sizeof(inR));
      for (int n = 0; n < 960; n += 256)   /* settle the 10 ms fade */
        desc->run(h, 256);
      double acc = 0.0;
      int cnt = 0;
      for (int n = 0; n < 9600; n += BLOCK) {
        memset(inL, 0, sizeof(inL));
        memset(inR, 0, sizeof(inR));
        desc->run(h, BLOCK);
        for (int i = 0; i < BLOCK; ++i) { acc += outL[i] * outL[i]; ++cnt; }
      }
      rms[k] = sqrt(acc / (cnt ? cnt : 1));
      close_plugin(h);
    }
    char msg[160];
    snprintf(msg, sizeof(msg), "TRAILS ring out on bypass: off %.5f, on %.5f",
             rms[0], rms[1]);
    check(rms[1] > 0.005 && rms[0] < 1e-4, msg);
  }

  /* silence: with mix up and no input the output is only tape hiss */
  {
    defaults();
    ctrl[2] = 0.0f;
    LV2_Handle h = open_plugin(48000);
    warm(h, 48000, 2.0);
    double pk = 0.0;
    for (int i = 0; i < 48000; ++i) {
      int b = 256;
      desc->run(h, (uint32_t)b);
      for (int j = 0; j < b; ++j)
        if (fabsf(outL[j]) > pk) pk = fabsf(outL[j]);
      i += b - 1;
    }
    char msg[128];
    snprintf(msg, sizeof(msg), "idle output is hiss only: peak %.4f (%.1f dB)", pk, db(pk));
    check(pk < 0.01, msg);
    close_plugin(h);
  }

  printf("\n%d failure(s)\n", failures);
  return failures ? 1 : 0;
}
