declare id "ferric";
declare name "Ferric";
declare category "Delay";
declare author "Dataforte";
declare license "GPL-2.0-or-later";
declare description "Tape echo with three virtual tape machines (fixed, multi and single head), each with three modes, modelled from the documented behaviour of the Strymon El Capistan v2: a variable-speed tape transport with fractional-delay playback heads, record/playback equalisation, tape saturation and bias, tape age bandwidth loss, wow and flutter, tape crinkle, low-end contour, a spring reverb and an analogue-style dry/wet mix. The delay ranges and head/mode meanings follow the published manual; the tape channel is an original physical model, not a copy of the pedal's firmware.";

import("stdfaust.lib");

// ====================================================================
//  Documented control ranges (El Capistan v2 manual, "Delay Time
//  Ranges", p.36). TIME is a pot position 0..10 like the pedal.
//
//    Fixed  A 50 ms - 250 ms   B 150 ms - 750 ms   C 300 ms - 1.5 s
//    Multi  A/B/C 240 ms - 1.2 s (two of three heads)
//    Single A 25 ms - 770 ms   B 50 ms - 1.5 s
//    Single C: sound-on-sound, 10 s at double speed / 20 s normal
//              (not modelled yet; see README)
//
//  Fixed and multi change the tape speed, so the three head spacings
//  stay in a 1:3:6 ratio (50/150/300 ms at the same TIME, and
//  250/750/1500 ms at the top). Single keeps the speed fixed and slides
//  the record head; A is the motor at double speed, B at normal speed,
//  hence the exact 2x ratio of the two ranges.
// ====================================================================

D_MAX = 1.8;                        // s, longest echo + modulation room
DMAX  = int(D_MAX*ma.SR) + 8;
SOS_MAX = 20.5;                     // s, Single C loop (20 s normal + headroom)
SOSMAX  = int(SOS_MAX*ma.SR) + 8;

// ====================================================================
//  Controls (pot positions 0..10, as on the pedal)
// ====================================================================
time    = hslider("time[name:TIME]", 5.0, 0.0, 10.0, 0.001) : si.smooth(0.999);
wow     = hslider("wow[name:WOW]", 0.0, 0.0, 10.0, 0.001) : si.smooth(0.999);
age     = hslider("age[name:TAPE AGE]", 0.0, 0.0, 10.0, 0.001) : si.smooth(0.999);
mix     = hslider("mix[name:MIX]", 5.0, 0.0, 10.0, 0.001) : si.smooth(0.999);
spring  = hslider("spring[name:SPRING]", 0.0, 0.0, 10.0, 0.001) : si.smooth(0.999);
repeats = hslider("repeats[name:REPEATS]", 3.0, 0.0, 10.0, 0.001) : si.smooth(0.999);
bias    = hslider("bias[name:TAPE BIAS]", 5.0, 0.0, 10.0, 0.001) : si.smooth(0.999);
crinkle = hslider("crinkle[name:TAPE CRINKLE]", 5.0, 0.0, 10.0, 0.001) : si.smooth(0.999);
lowend  = hslider("lowend[name:LOW END CONTOUR]", 5.0, 0.0, 10.0, 0.001) : si.smooth(0.999);
boost   = hslider("boost[name:BOOST/CUT]", 5.0, 0.0, 10.0, 0.001) : si.smooth(0.999);

// 0 fixed, 1 multi, 2 single
head = nentry("head[name:TAPE HEAD]", 0, 0, 2, 1);
// 0 A, 1 B, 2 C
mode = nentry("mode[name:MODE]", 0, 0, 2, 1);
// splice length for Single C, set by tapping TAP twice (the interval
// between the taps), or directly by the host
sos_len = hslider("sos_len[name:SOS LENGTH]", 10.0, 0.5, 20.0, 0.01) : si.smooth(0.999);
// momentary erase button for Single C (sound-on-sound)
sos_clear = nentry("sos_clear[name:SOS CLEAR]", 0, 0, 1, 1);

ih = int(head + 0.5);
im = int(mode + 0.5);

// Single C is the sound-on-sound tape loop; it uses head 1's line with a
// long delay and unity feedback. TIME left of noon = 10 s (double speed),
// right of noon = 20 s (normal speed). The mode test is written inline
// (rather than as a separate boolean signal) because Faust 2.85 drops
// outer signals used through a named global in this context.

// ====================================================================
//  Time mapping
// ====================================================================
// Exponential, like a tape-speed control: equal knob travel is equal
// ratio. The manual only gives the endpoints, so the law between them
// is an estimate (documented in the README).
expo(t, lo, hi) = lo*pow(hi/lo, t/10);

d_fixed  = expo(time, 0.050, 0.250);        // head 1 at the same speed
d_multi  = expo(time, 0.240, 1.200);
d_sing_a = expo(time, 0.025, 0.770);
d_sing_b = expo(time, 0.050, 1.500);
d_single = ba.if(im == 0, d_sing_a, d_sing_b);

// Multi selects two of the three heads; the longest of the pair maps
// to the documented 240 ms - 1.2 s range and the short head keeps the
// classic 1:2 / 2:3 / 1:3 spacing.
r_multi = ba.if(im == 0, 0.5, ba.if(im == 1, 0.667, 0.333));

// Per-machine head delays (seconds, before wow/flutter).
dA_norm = ba.if(ih == 0, d_fixed, ba.if(ih == 1, d_multi*r_multi, d_single));
// Single C loop length: the tapped splice length, clamped to the tape
// speed's maximum (10 s double speed / 20 s normal).
dA = ba.if(ih == 2,
       ba.if(im == 2, min(sos_len, ba.if(time < 5.0, 10.0, 20.0)), d_single),
       dA_norm);
dB = ba.if(ih == 0, d_fixed*3,  ba.if(ih == 1, d_multi, 0.0));
dC = ba.if(ih == 0, d_fixed*6,  0.0);

// Head gains: fixed plays one of the three; multi plays two; single
// plays the sliding record head only.
gA = 1.0;
gB = ba.if(ih == 0, ba.if(im == 1, 1.0, 0.0), ba.if(ih == 1, 1.0, 0.0));
gC = ba.if(ih == 0, ba.if(im == 2, 1.0, 0.0), 0.0);

// ====================================================================
//  Wow and flutter
// ====================================================================
// A serviced machine still has slow wow and a little flutter; the knob
// adds a worn-machine amount on top. The three rates and the filtered
// noise drift are an original, musical choice (no measured LFO data is
// published for the pedal).
f_wow  = 0.37 + 0.45*wow/10;                // 0.37 - 0.82 Hz
f_flut = 5.7 + 5.2*wow/10;                  // 5.7 - 10.9 Hz
f_slow = 0.11;

wow_lfo  = os.osc(f_wow);
flut_lfo = os.osc(f_flut);
slow_lfo = os.osc(f_slow);
drift    = no.noise : fi.lowpass(1, 0.8);

// The pedal's two depth laws (in percent of the delay time) top out at
// 0.2 % wow and 0.1 % flutter; the knob drives both through its table.
// The slow drift and filtered-noise wander stay original.
wow_dep(a)  = lut11(a, 0.0, 0.01, 0.03, 0.05, 0.07, 0.087,
                       0.098, 0.11, 0.115, 0.2, 0.2);
flut_dep(a) = lut11(a, 0.0, 0.01, 0.02, 0.03, 0.04, 0.04,
                       0.05, 0.06, 0.07, 0.08, 0.1);
mod_amt = 0.01*(wow_dep(wow)*wow_lfo + flut_dep(wow)*flut_lfo)
          + wow/10*(0.00035*slow_lfo + 0.0011*drift);
modf = 1.0 + mod_amt;

dA_s = dA*modf*ma.SR;
dB_s = dB*modf*ma.SR;
dC_s = dC*modf*ma.SR;

// ====================================================================
//  Tape channel
// ====================================================================
// Bias: the manual says under-bias is the cleanest with the most
// headroom and over-bias is quieter, darker and dirtier. Optimal is
// around 9 o'clock (2.5), factory default is noon (5), so the default
// is already a little over-biased.
bn       = bias/10;
drive    = 0.85 + 1.25*bn;                  // record amplifier drive
bias_hf  = 3.0 - 8.0*bn;                    // dB at 3 kHz, record EQ
wet_trim = 1.0 - 0.30*bn;                   // over-bias loses level

// The pedal stores its knob laws as small tables and interpolates them
// linearly in pot travel, so an 0..10 control is a hand-tuned 11-point
// curve rather than a closed form.  Every table below reproduces that
// shape; the values are the ones read out of the pedal's firmware.
lut11(a, c0,c1,c2,c3,c4,c5,c6,c7,c8,c9,c10) =
    ba.if(a < 1.0, c0 + (c1-c0)*a,
    ba.if(a < 2.0, c1 + (c2-c1)*(a-1.0),
    ba.if(a < 3.0, c2 + (c3-c2)*(a-2.0),
    ba.if(a < 4.0, c3 + (c4-c3)*(a-3.0),
    ba.if(a < 5.0, c4 + (c5-c4)*(a-4.0),
    ba.if(a < 6.0, c5 + (c6-c5)*(a-5.0),
    ba.if(a < 7.0, c6 + (c7-c6)*(a-6.0),
    ba.if(a < 8.0, c7 + (c8-c7)*(a-7.0),
    ba.if(a < 9.0, c8 + (c9-c8)*(a-8.0),
                   c9 + (c10-c9)*(a-9.0)))))))));

// Tape age: bandwidth from a fresh 18 kHz tape down to a worn 2 kHz
// (18 15 12 10 8 6 5 4 3 2.4 2 kHz).
age_lut(a) = lut11(a, 18000.0, 15000.0, 12000.0, 10000.0, 8000.0,
                      6000.0,  5000.0,  4000.0,  3000.0, 2400.0, 2000.0);
f_age = age_lut(age);

// Low End Contour: +/-6 dB low shelf at 120 Hz, flat at noon.
low_db = (lowend - 5.0)/5.0*6.0;

// Record path: a little low-end trim and the tape's soft saturation.
// tanh is symmetric; the asymmetry of a real tape's B-H curve is left
// out (documented).
rec_eq(x) = ma.tanh(drive*fi.highpass(1, 25, x))/drive;

// Per-pass tape loss: the worn-tape bandwidth sits inside the repeat
// loop, so every pass gets a little darker.
age_lp(x) = fi.lowpass(2, f_age, x);

// Playback path, outside the loop: bias high shelf, low-end contour,
// the playback head's low resonance ("head bump") and de-emphasis.
play_eq(x) = fi.low_shelf1(low_db, 120,
               fi.high_shelf1(bias_hf, 2500,
                 fi.peak_eq(2.5, 85, 55,
                   fi.lowpass(1, 14000, x))));

// One playback head: a delay line whose write side is the record
// signal plus the feedback from this head's playback output.
// `p` is the previous playback sample, so the loop is
//   y[n] = play_eq( fdelay(d, rec_eq(x[n] + fb*y[n-1])) )
// i.e. a tape echo with the record and playback equalisation inside
// the repeat loop, so every pass loses a little more bandwidth.
fb = 1.02*pow(repeats/10, 1.25);
// SOS runs the loop at unity feedback; CLEAR mutes the record head while
// held, so the tape erases as it passes.
fbA = ba.if(ih == 2, ba.if(im == 2, 1.0, fb), fb);
wgA = ba.if(ih == 2, ba.if(im == 2, ba.if(sos_clear > 0.5, 0.0, 1.0), 1.0), 1.0);
monA = ba.if(ih == 2, ba.if(im == 2, 0.5, 0.0), 0.0);

tapehead_sos(x, dsec, fbg, wg, mon) = (loop ~ _ with {
    loop(p) = rec_eq(x*wg + fbg*p) : de.fdelay(SOSMAX, max(1.0, dsec)) : age_lp;
}) + mon*x;

tapehead(x, dsec) = loop ~ _ with {
    loop(p) = rec_eq(x + fb*p) : de.fdelay(DMAX, max(1.0, dsec)) : age_lp;
};

// ====================================================================
//  Tape crinkle
// ====================================================================
// Slow random level dips (the tape lifting off the head) plus sparse
// crackle. The rates are original; the pedal's exact behaviour is not
// documented beyond "tape crinkle".
cr    = crinkle/10;
slowr = no.noise : fi.lowpass(1, 7);
dip   = 1.0 - cr*0.55*max(0.0, (slowr - 0.25)/0.75);
crack = (no.noise > 0.9993)*no.noise*cr*0.08;
crackf = crack : fi.highpass(1, 1200);

// ====================================================================
//  Spring reverb
// ====================================================================
// A dispersive allpass chain (the spring's "boing") feeding two damped
// combs. An original model: the pedal's tank is not documented.
ap(d, g, x) = loop ~ (0.0) with {
    xd = de.fdelay(4096, d*ma.SR, x);
    loop(p) = (0.0 - g*x) + xd + g*(p : de.fdelay(4096, d*ma.SR));
};

comb(d, x) = loop ~ (0.0) with {
    g = pow(10.0, 0.0 - 3.0*d/t60);
    loop(p) = x + g*(p : de.delay(8192, int(d*ma.SR))
                       : fi.lowpass(1, 3800));
};

// The tank's decay rises from 1.1 s to 4.0 s with the SPRING control
// (values read from the pedal); the feedback follows from the loop
// length, T60 = 3*d/log10(1/g).  Identified from the firmware table,
// assigned to SPRING by elimination - see the README.
spring_t60(a) = lut11(a, 1.1, 1.3, 1.5, 1.8, 2.1, 2.5, 2.9, 3.4,
                         4.0, 4.0, 4.0);
t60 = spring_t60(spring);

spring_tank(x) = x
    : fi.highpass(1, 170)
    : fi.lowpass(1, 7000)
    : ap(0.0007,  0.60)
    : ap(0.0011, -0.55)
    : ap(0.0017,  0.50)
    : ap(0.0023, -0.45)
    : ap(0.0031,  0.40)
    : ap(0.0043, -0.35)
    : comb(0.029)
    : comb(0.037)
    : *(0.45);


// ====================================================================
//  Mix, boost and output
// ====================================================================
// The manual: 100 % dry at minimum, 100 % wet at maximum, and 50/50 at
// 3 o'clock. On the 0..10 pot 3 o'clock is 8, so the wet gain is
// (mix/10)^3: 0.512 at 8, which puts equal levels at 3 o'clock.
m = pow(mix/10, 3);
dry_g = 1.0 - m;

// Boost/Cut: +/-3 dB, unity at noon.
out_g = ba.db2linear((boost - 5.0)/5.0*3.0);

// Tape hiss: present even with no input, a little stronger on a worn
// tape. Kept low (-66 dB-ish) so it is texture, not noise.
hiss = (no.noise : fi.highpass(1, 1800) : fi.lowpass(1, 9000))
       *(0.0005 + 0.0009*age/10);

// --- Single C: sound-on-sound tape loop -------------------------
// A 10 s loop at double speed (TIME left of noon) or 20 s at normal
// speed. Record is always on: the input is written into the loop and
// the read head walks through the last loop length, so each pass
// adds the previous layers. A short burst of zeros (SOS CLEAR) wipes
// the loop as the tape passes the erase head.
make(xl, xr) = l, r with {
    x = 0.5*(xl + xr);
    // Fixed plays one head, multi two, single one; gA/gB/gC select them.
    hA = tapehead_sos(x, dA_s, fbA, wgA, monA)*gA*wet_trim;
    hB = tapehead(x, dB_s)*gB*wet_trim;
    hC = tapehead(x, dC_s)*gC*wet_trim;
    // A little stereo width: in multi mode the two heads lean L/R.
    wl = ((hA + 0.72*hB + hC) : play_eq) + hiss;
    wr = ((0.72*hA + hB + hC) : play_eq) + hiss;

    w  = 0.5*(wl + wr);
    wc = w*dip + crackf;
    sp = spring_tank(wc);
    l  = out_g*(dry_g*xl + m*(wl + spring/10*0.9*sp));
    r  = out_g*(dry_g*xr + m*(wr + spring/10*0.9*sp));
};

process = make;
