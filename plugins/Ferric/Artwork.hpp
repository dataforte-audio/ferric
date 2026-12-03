/*
 * Ferric - pedal artwork, drawn with cairo.
 *
 * Shared by the scalable plugin UI (UIFerric.cpp) and by the modgui
 * renderer (tools/render_modgui.cpp), so the desktop GUI and the modgui
 * look the same. Everything is drawn in a fixed design space of W x H
 * units; callers scale the cairo context.
 *
 * Our own trade dress: a deep blue-grey folded-steel enclosure with a
 * warm cream faceplate, rust/amber accents (iron oxide), black knobs and
 * the "dataforte" maker line. Not the original pedal's artwork.
 *
 * Copyright (C) 2026 Dataforte
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include <cairo.h>
#include <cmath>
#include <cstring>

#include "BrandPath.hpp"

namespace fe_art {

constexpr double W = 320.0;
constexpr double H = 560.0;

// ---- palette ---------------------------------------------------------
struct RGB { double r, g, b; };
constexpr RGB kBodyTop     { 0.184, 0.231, 0.290 };   // blue-grey steel, lit
constexpr RGB kBodyBottom  { 0.075, 0.102, 0.137 };
constexpr RGB kPanelTop    { 0.945, 0.918, 0.843 };   // warm cream plate
constexpr RGB kPanelBottom { 0.859, 0.824, 0.733 };
constexpr RGB kInk         { 0.145, 0.125, 0.106 };   // dark brown print
constexpr RGB kSoft        { 0.365, 0.322, 0.271 };
constexpr RGB kRust        { 0.706, 0.318, 0.157 };   // iron-oxide enamel
constexpr RGB kRustLight   { 0.886, 0.529, 0.271 };
constexpr RGB kRustDark    { 0.376, 0.137, 0.059 };
constexpr RGB kEtchLight   { 0.988, 0.965, 0.906 };

// ---- control layout --------------------------------------------------
enum Kind { kKnob, kSelector, kFootswitch, kButton, kTap };

struct Control {
    int    param;      // DPF parameter index
    Kind   kind;
    double x, y;       // centre
    double r;          // hit radius
    double min, max;
    const char* label; // faceplate legend
    const char* symbol; // LV2 port symbol (modgui)
};

// parameter indices (mirrors DistrhoPluginInfo.h)
enum { P_TIME, P_WOW, P_AGE, P_MIX, P_SPRING, P_REPEATS,
       P_BIAS, P_CRINKLE, P_LOWEND, P_BOOST, P_HEAD, P_MODE,
       P_SOS_LEN, P_SOS_CLEAR, P_TRAILS, P_CLOCK_SYNC,
       P_BYPASS, P_COUNT };

// All centres and film boxes are multiples of 1.25 design units, so the
// modgui's CSS pixels (design * 0.8) land on whole pixels.
constexpr double Y_SEL = 122.5, R_SEL = 24.0, BOX_SEL = 55.0;
constexpr double Y_KNOB = 205.0, R_KNOB = 28.0, BOX_KNOB = 75.0;
constexpr double Y_KNOB2 = 305.0;
constexpr double Y_SMALL = 390.0, R_SMALL = 17.0, BOX_SMALL = 45.0;
constexpr double X_SEL[2] = { 85.0, 235.0 };
constexpr double X_KNOB[3] = { 70.0, 160.0, 250.0 };
constexpr double X_SMALL[4] = { 55.0, 125.0, 195.0, 265.0 };
constexpr double LED_X = 160.0, LED_Y = 442.5, BOX_LED = 30.0;
constexpr double FOOT_X = 160.0, FOOT_Y = 490.0, R_FOOT = 26.0, BOX_FOOT = 50.0;

constexpr Control kControls[] = {
    { P_TIME,    kKnob,       X_KNOB[0],  Y_KNOB,  R_KNOB,  0, 10, "TIME", "time" },
    { P_WOW,     kKnob,       X_KNOB[1],  Y_KNOB,  R_KNOB,  0, 10, "WOW & FLUTTER", "wow" },
    { P_AGE,     kKnob,       X_KNOB[2],  Y_KNOB,  R_KNOB,  0, 10, "TAPE AGE", "age" },
    { P_MIX,     kKnob,       X_KNOB[0],  Y_KNOB2, R_KNOB,  0, 10, "MIX", "mix" },
    { P_SPRING,  kKnob,       X_KNOB[2],  Y_KNOB2, R_KNOB,  0, 10, "SPRING", "spring" },
    { P_REPEATS, kKnob,       X_KNOB[1],  Y_KNOB2, R_KNOB,  0, 10, "REPEATS", "repeats" },
    { P_BIAS,    kKnob,       X_SMALL[0], Y_SMALL, R_SMALL, 0, 10, "BIAS", "bias" },
    { P_CRINKLE, kKnob,       X_SMALL[1], Y_SMALL, R_SMALL, 0, 10, "CRINKLE", "crinkle" },
    { P_LOWEND,  kKnob,       X_SMALL[2], Y_SMALL, R_SMALL, 0, 10, "LOW END", "lowend" },
    { P_BOOST,   kKnob,       X_SMALL[3], Y_SMALL, R_SMALL, 0, 10, "BOOST", "boost" },
    { P_HEAD,    kSelector,   X_SEL[0],   Y_SEL,   R_SEL,   0, 2,  "TAPE HEAD", "head" },
    { P_MODE,    kSelector,   X_SEL[1],   Y_SEL,   R_SEL,   0, 2,  "MODE", "mode" },
    { -1,          kTap,      70.0,       490.0,   16.0,    0, 1,  "TAP", "tap" },
    { P_SOS_CLEAR, kButton,   250.0,      490.0,   16.0,    0, 1,  "CLEAR", "sos_clear" },
    { P_BYPASS,  kFootswitch, FOOT_X,     FOOT_Y,  R_FOOT,  0, 1,  "ON", "bypass" },
};
constexpr int kNumControls = sizeof(kControls) / sizeof(kControls[0]);

struct State {
    float value[P_COUNT] = { 5.0f, 0.0f, 0.0f, 5.0f, 0.0f, 3.0f,
                             5.0f, 5.0f, 5.0f, 5.0f, 0.0f, 0.0f, 10.0f, 0.0f,
                             0.0f, 0.0f, 0.0f };
};

// ---- helpers ---------------------------------------------------------
inline void set(cairo_t* cr, const RGB& c, double a = 1.0)
{
    cairo_set_source_rgba(cr, c.r, c.g, c.b, a);
}

inline void rounded_rect(cairo_t* cr, double x, double y, double w, double h,
                         double rtl, double rtr, double rbr, double rbl)
{
    cairo_new_sub_path(cr);
    cairo_arc(cr, x + w - rtr, y + rtr, rtr, -M_PI / 2, 0);
    cairo_arc(cr, x + w - rbr, y + h - rbr, rbr, 0, M_PI / 2);
    cairo_arc(cr, x + rbl, y + h - rbl, rbl, M_PI / 2, M_PI);
    cairo_arc(cr, x + rtl, y + rtl, rtl, M_PI, 3 * M_PI / 2);
    cairo_close_path(cr);
}

enum Align { kLeft, kCenter, kRight };

inline void text(cairo_t* cr, const char* s, double x, double y, double size,
                 const RGB& c, Align align = kCenter, bool bold = true,
                 const char* family = "DejaVu Sans Condensed",
                 double maxw = 0.0, double fitw = 0.0)
{
    cairo_save(cr);
    cairo_select_font_face(cr, family, CAIRO_FONT_SLANT_NORMAL,
                           bold ? CAIRO_FONT_WEIGHT_BOLD : CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr, size);
    cairo_text_extents_t e;
    cairo_text_extents(cr, s, &e);
    double sx = 1.0;
    if (fitw > 0.0 && e.x_advance > 0.0)
        sx = fitw / e.x_advance;
    else if (maxw > 0.0 && e.x_advance > maxw)
        sx = maxw / e.x_advance;
    const double w = e.x_advance * sx;
    double x0 = x;
    if (align == kCenter) x0 = x - w / 2;
    else if (align == kRight) x0 = x - w;
    cairo_translate(cr, x0, y);
    cairo_scale(cr, sx, 1.0);
    cairo_move_to(cr, 0, 0);
    set(cr, c);
    cairo_show_text(cr, s);
    cairo_restore(cr);
    cairo_new_path(cr);
}

inline double knob_angle(double norm)
{
    const double deg = -150.0 + 300.0 * norm;
    return (deg - 90.0) * M_PI / 180.0;
}

inline cairo_pattern_t* body_gradient()
{
    cairo_pattern_t* g = cairo_pattern_create_linear(0, 0, 0, H);
    cairo_pattern_add_color_stop_rgb(g, 0, kBodyTop.r, kBodyTop.g, kBodyTop.b);
    cairo_pattern_add_color_stop_rgb(g, 1, kBodyBottom.r, kBodyBottom.g, kBodyBottom.b);
    return g;
}

inline cairo_pattern_t* panel_gradient()
{
    cairo_pattern_t* g = cairo_pattern_create_linear(0, 16, 0, 432);
    cairo_pattern_add_color_stop_rgb(g, 0, kPanelTop.r, kPanelTop.g, kPanelTop.b);
    cairo_pattern_add_color_stop_rgb(g, 1, kPanelBottom.r, kPanelBottom.g, kPanelBottom.b);
    return g;
}

// ---- parts -----------------------------------------------------------
inline void screw(cairo_t* cr, double x, double y, double r)
{
    cairo_new_path(cr);
    cairo_pattern_t* g = cairo_pattern_create_radial(x - r * 0.4, y - r * 0.4, r * 0.1, x, y, r);
    cairo_pattern_add_color_stop_rgb(g, 0, 0.92, 0.92, 0.90);
    cairo_pattern_add_color_stop_rgb(g, 1, 0.40, 0.40, 0.38);
    cairo_arc(cr, x, y, r, 0, 2 * M_PI);
    cairo_set_source(cr, g);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(g);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.6);
    cairo_set_line_width(cr, 0.6);
    cairo_stroke(cr);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.7);
    cairo_set_line_width(cr, r * 0.28);
    cairo_move_to(cr, x - r * 0.6, y - r * 0.15);
    cairo_line_to(cr, x + r * 0.6, y + r * 0.15);
    cairo_stroke(cr);
}

// Black knob with a conical skirt, a glossy top face and a cream
// pointer. The lighting does not rotate with the knob.
inline void boss_knob(cairo_t* cr, double cx, double cy, double r, double norm)
{
    const double a = knob_angle(norm);
    cairo_new_path(cr);

    cairo_pattern_t* sh = cairo_pattern_create_radial(cx + r * 0.14, cy + r * 0.20, r * 0.75,
                                                      cx + r * 0.14, cy + r * 0.20, r * 1.3);
    cairo_pattern_add_color_stop_rgba(sh, 0, 0, 0, 0, 0.42);
    cairo_pattern_add_color_stop_rgba(sh, 1, 0, 0, 0, 0.0);
    cairo_arc(cr, cx + r * 0.14, cy + r * 0.20, r * 1.3, 0, 2 * M_PI);
    cairo_set_source(cr, sh);
    cairo_fill(cr);
    cairo_pattern_destroy(sh);

    cairo_new_path(cr);
    cairo_arc(cr, cx, cy, r, 0, 2 * M_PI);
    cairo_pattern_t* sk = cairo_pattern_create_linear(cx - r * 0.8, cy - r, cx + r, cy + r);
    cairo_pattern_add_color_stop_rgb(sk, 0, 0.24, 0.24, 0.24);
    cairo_pattern_add_color_stop_rgb(sk, 0.45, 0.10, 0.10, 0.10);
    cairo_pattern_add_color_stop_rgb(sk, 1, 0.03, 0.03, 0.03);
    cairo_set_source(cr, sk);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(sk);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.85);
    cairo_set_line_width(cr, r * 0.05);
    cairo_stroke(cr);

    cairo_new_path(cr);
    cairo_arc(cr, cx, cy, r * 0.84, 0, 2 * M_PI);
    cairo_pattern_t* f = cairo_pattern_create_radial(cx - r * 0.32, cy - r * 0.38, r * 0.05,
                                                     cx, cy, r * 0.85);
    cairo_pattern_add_color_stop_rgb(f, 0, 0.34, 0.34, 0.34);
    cairo_pattern_add_color_stop_rgb(f, 0.55, 0.12, 0.12, 0.12);
    cairo_pattern_add_color_stop_rgb(f, 1, 0.05, 0.05, 0.05);
    cairo_set_source(cr, f);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(f);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.7);
    cairo_set_line_width(cr, r * 0.03);
    cairo_stroke(cr);

    cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
    cairo_set_line_width(cr, r * 0.11);
    cairo_set_source_rgb(cr, 0.94, 0.91, 0.84);
    cairo_move_to(cr, cx + r * 0.18 * cos(a), cy + r * 0.18 * sin(a));
    cairo_line_to(cr, cx + r * 0.97 * cos(a), cy + r * 0.97 * sin(a));
    cairo_stroke(cr);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
}

// Tick marks around a rotary selector; `labels` are drawn outside.
inline void selector_marks(cairo_t* cr, double cx, double cy, double r, int n,
                           const char* const* labels)
{
    set(cr, kInk, 0.55);
    cairo_set_line_width(cr, 1.0);
    for (int i = 0; i < n; ++i) {
        const double a = knob_angle(i / double(n - 1));
        cairo_move_to(cr, cx + (r + 2.0) * cos(a), cy + (r + 2.0) * sin(a));
        cairo_line_to(cr, cx + (r + 5.0) * cos(a), cy + (r + 5.0) * sin(a));
    }
    cairo_stroke(cr);
    for (int i = 0; i < n; ++i) {
        const double a = knob_angle(i / double(n - 1));
        text(cr, labels[i], cx + (r + 13.0) * cos(a),
             cy + (r + 13.0) * sin(a) + 2.5, 7.5, kSoft, kCenter, true,
             "DejaVu Sans");
    }
}


// Three-position lever switch: a dark vertical slot with a chrome bat
// at top (0), centre (1) or bottom (2).
inline void lever3(cairo_t* cr, double cx, double cy, int pos)
{
    const double w = 18.0, h = 50.0;
    cairo_new_path(cr);
    rounded_rect(cr, cx - w / 2, cy - h / 2, w, h, w / 2, w / 2, w / 2, w / 2);
    cairo_set_source_rgb(cr, 0.10, 0.10, 0.10);
    cairo_fill_preserve(cr);
    cairo_set_source_rgba(cr, 1, 1, 1, 0.25);
    cairo_set_line_width(cr, 0.8);
    cairo_stroke(cr);

    // the three detents
    cairo_set_source_rgba(cr, 0, 0, 0, 0.55);
    cairo_set_line_width(cr, 0.8);
    for (int i = 0; i < 3; ++i) {
        const double y = cy + (i - 1) * 15.0;
        cairo_move_to(cr, cx - 2.5, y);
        cairo_line_to(cr, cx + 2.5, y);
    }
    cairo_stroke(cr);

    const double y = cy + (pos - 1) * 15.0;
    cairo_pattern_t* g = cairo_pattern_create_linear(cx - 7, y - 7, cx + 7, y + 7);
    cairo_pattern_add_color_stop_rgb(g, 0, 0.96, 0.96, 0.94);
    cairo_pattern_add_color_stop_rgb(g, 1, 0.48, 0.48, 0.46);
    cairo_new_path(cr);
    cairo_arc(cr, cx, y, 7.0, 0, 2 * M_PI);
    cairo_set_source(cr, g);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(g);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.55);
    cairo_set_line_width(cr, 0.7);
    cairo_stroke(cr);
    cairo_new_path(cr);
    cairo_arc(cr, cx - 2.0, y - 2.4, 2.0, 0, 2 * M_PI);
    cairo_set_source_rgba(cr, 1, 1, 1, 0.75);
    cairo_fill(cr);
}


// Small chrome momentary button for the SOS clear action.
inline void button(cairo_t* cr, double cx, double cy, double r, bool pressed)
{
    const double off = pressed ? 1.2 : 0.0;
    cairo_pattern_t* sh = cairo_pattern_create_radial(cx + 2, cy + 3, r * 0.8,
                                                      cx + 2, cy + 3, r * 1.5);
    cairo_pattern_add_color_stop_rgba(sh, 0, 0, 0, 0, 0.45);
    cairo_pattern_add_color_stop_rgba(sh, 1, 0, 0, 0, 0.0);
    cairo_arc(cr, cx + 2, cy + 3, r * 1.5, 0, 2 * M_PI);
    cairo_set_source(cr, sh);
    cairo_fill(cr);
    cairo_pattern_destroy(sh);

    cairo_arc(cr, cx, cy, r, 0, 2 * M_PI);
    cairo_pattern_t* ring = cairo_pattern_create_linear(cx - r, cy - r, cx + r, cy + r);
    cairo_pattern_add_color_stop_rgb(ring, 0, 0.86, 0.86, 0.84);
    cairo_pattern_add_color_stop_rgb(ring, 1, 0.32, 0.32, 0.31);
    cairo_set_source(cr, ring);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(ring);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.6);
    cairo_set_line_width(cr, 0.8);
    cairo_stroke(cr);

    cairo_arc(cr, cx, cy + off, r * 0.66, 0, 2 * M_PI);
    cairo_pattern_t* top = cairo_pattern_create_radial(cx - r * 0.25, cy - r * 0.3 + off,
                                                       0.5, cx, cy + off, r * 0.75);
    if (pressed) {
        cairo_pattern_add_color_stop_rgb(top, 0, 0.55, 0.55, 0.53);
        cairo_pattern_add_color_stop_rgb(top, 1, 0.22, 0.22, 0.21);
    } else {
        cairo_pattern_add_color_stop_rgb(top, 0, 0.98, 0.98, 0.96);
        cairo_pattern_add_color_stop_rgb(top, 1, 0.48, 0.48, 0.46);
    }
    cairo_set_source(cr, top);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(top);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.5);
    cairo_stroke(cr);
}

inline void footswitch(cairo_t* cr, double cx, double cy)
{
    const double rn = 19;
    cairo_new_path(cr);
    for (int i = 0; i < 6; ++i) {
        const double t = M_PI / 6 + i * M_PI / 3;
        if (i == 0) cairo_move_to(cr, cx + rn * cos(t), cy + rn * sin(t));
        else        cairo_line_to(cr, cx + rn * cos(t), cy + rn * sin(t));
    }
    cairo_close_path(cr);
    cairo_pattern_t* g = cairo_pattern_create_linear(cx - rn, cy - rn, cx + rn, cy + rn);
    cairo_pattern_add_color_stop_rgb(g, 0, 0.92, 0.92, 0.90);
    cairo_pattern_add_color_stop_rgb(g, 1, 0.38, 0.38, 0.37);
    cairo_set_source(cr, g);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(g);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.6);
    cairo_set_line_width(cr, 0.8);
    cairo_stroke(cr);
    cairo_arc(cr, cx, cy, 13.5, 0, 2 * M_PI);
    cairo_set_source_rgb(cr, 0.55, 0.55, 0.54);
    cairo_fill(cr);
    cairo_pattern_t* p = cairo_pattern_create_radial(cx - 3, cy - 4, 1, cx, cy, 10);
    cairo_pattern_add_color_stop_rgb(p, 0, 1.0, 1.0, 1.0);
    cairo_pattern_add_color_stop_rgb(p, 0.5, 0.80, 0.80, 0.79);
    cairo_pattern_add_color_stop_rgb(p, 1, 0.45, 0.45, 0.44);
    cairo_arc(cr, cx, cy, 9.5, 0, 2 * M_PI);
    cairo_set_source(cr, p);
    cairo_fill_preserve(cr);
    cairo_pattern_destroy(p);
    cairo_set_source_rgba(cr, 0, 0, 0, 0.5);
    cairo_stroke(cr);
}

inline void led(cairo_t* cr, double cx, double cy, bool lit)
{
    cairo_new_path(cr);
    cairo_arc(cr, cx, cy, 5.5, 0, 2 * M_PI);
    cairo_set_source_rgb(cr, 0.25, 0.25, 0.25);
    cairo_fill(cr);
    if (lit) {
        cairo_pattern_t* glow = cairo_pattern_create_radial(cx, cy, 2, cx, cy, 14);
        cairo_pattern_add_color_stop_rgba(glow, 0, 1.0, 0.55, 0.18, 0.55);
        cairo_pattern_add_color_stop_rgba(glow, 1, 1.0, 0.55, 0.18, 0.0);
        cairo_arc(cr, cx, cy, 14, 0, 2 * M_PI);
        cairo_set_source(cr, glow);
        cairo_fill(cr);
    }
    cairo_pattern_t* g = cairo_pattern_create_radial(cx - 1.2, cy - 1.4, 0.5, cx, cy, 4.2);
    if (lit) {
        cairo_pattern_add_color_stop_rgb(g, 0, 1.0, 0.94, 0.80);
        cairo_pattern_add_color_stop_rgb(g, 0.4, 1.0, 0.62, 0.18);
        cairo_pattern_add_color_stop_rgb(g, 1, 0.70, 0.24, 0.03);
    } else {
        cairo_pattern_add_color_stop_rgb(g, 0, 0.48, 0.34, 0.22);
        cairo_pattern_add_color_stop_rgb(g, 1, 0.20, 0.10, 0.04);
    }
    cairo_arc(cr, cx, cy, 4.2, 0, 2 * M_PI);
    cairo_set_source(cr, g);
    cairo_fill(cr);
    cairo_pattern_destroy(g);
}

// ---- layers ----------------------------------------------------------
enum Layer {
    kLayerBody      = 1 << 0,
    kLayerKnobs     = 1 << 1,
    kLayerSmall     = 1 << 2,
    kLayerSelectors = 1 << 3,
    kLayerLed       = 1 << 4,
    kLayerButtons   = 1 << 5,
    kLayerAll       = 0xffff
};

inline double norm(const State& s, int p)
{
    for (const Control& c : kControls)
        if (c.param == p && c.max > c.min)
            return (s.value[p] - c.min) / (c.max - c.min);
    return 0.0;
}

inline void draw(cairo_t* cr, const State& s, unsigned layers = kLayerAll)
{
    if (layers & kLayerBody) {
        // enclosure
        cairo_new_path(cr);
        cairo_pattern_t* g = body_gradient();
        rounded_rect(cr, 1, 1, W - 2, H - 2, 10, 10, 10, 10);
        cairo_set_source(cr, g);
        cairo_fill_preserve(cr);
        cairo_pattern_destroy(g);
        cairo_set_source_rgba(cr, 0, 0, 0, 0.55);
        cairo_set_line_width(cr, 1.5);
        cairo_stroke(cr);
        rounded_rect(cr, 3, 3, W - 6, H - 6, 8, 8, 8, 8);
        cairo_set_source_rgba(cr, 1, 1, 1, 0.30);
        cairo_set_line_width(cr, 1.0);
        cairo_stroke(cr);

        // faceplate
        rounded_rect(cr, 14, 14, W - 28, 418, 5, 5, 5, 5);
        cairo_pattern_t* pg = panel_gradient();
        cairo_set_source(cr, pg);
        cairo_fill_preserve(cr);
        cairo_pattern_destroy(pg);
        cairo_set_source_rgba(cr, 0, 0, 0, 0.35);
        cairo_set_line_width(cr, 1.1);
        cairo_stroke(cr);
        rounded_rect(cr, 17, 17, W - 34, 412, 4, 4, 4, 4);
        cairo_set_source_rgba(cr, 1, 1, 1, 0.55);
        cairo_set_line_width(cr, 0.9);
        cairo_stroke(cr);

        // corner screws
        for (int i = 0; i < 4; ++i)
            screw(cr, i & 1 ? W - 26 : 26, i & 2 ? 414 : 26, 4.2);

        // wordmark
        text(cr, "FERRIC", W / 2, 58, 40, kRust, kCenter, true,
             "DejaVu Sans Condensed", 0.0, 210.0);
        text(cr, "d T A P E   E C H O", W / 2, 76, 9.0, kSoft, kCenter, true,
             "DejaVu Sans", 0.0, 170.0);

        // selector legends
        text(cr, "TAPE HEAD", X_SEL[0], 96, 8.5, kInk, kCenter, true,
             "DejaVu Sans", 0.0, 80.0);
        text(cr, "MODE", X_SEL[1], 96, 8.5, kInk, kCenter, true,
             "DejaVu Sans", 0.0, 40.0);
        // lever position labels, to the right of each slot
        static const char* const head_leg[3] = { "F", "M", "S" };
        static const char* const mode_leg[3] = { "A", "B", "C" };
        for (int i = 0; i < 3; ++i) {
            const double y = Y_SEL + (i - 1) * 15.0 + 2.5;
            text(cr, head_leg[i], X_SEL[0] + 17, y, 7.5, kSoft, kLeft, true,
                 "DejaVu Sans");
            text(cr, mode_leg[i], X_SEL[1] + 17, y, 7.5, kSoft, kLeft, true,
                 "DejaVu Sans");
        }

        // knob legends
        for (const Control& c : kControls) {
            if (c.kind != kKnob) continue;
            const double ly = (c.r > 20.0 ? c.y + c.r + 16.0 : c.y + c.r + 12.0);
            text(cr, c.label, c.x, ly, c.r > 20.0 ? 10.5 : 7.5, kInk, kCenter, true,
                 "DejaVu Sans", c.r > 20.0 ? 96.0 : 48.0);
        }

        // thin rule between the main rows and the secondary row
        set(cr, kInk, 0.35);
        cairo_set_line_width(cr, 0.8);
        cairo_move_to(cr, 40, 360);
        cairo_line_to(cr, W - 40, 360);
        cairo_stroke(cr);

        // maker line, baked from Bitcount Grid Double
        set(cr, kEtchLight);
        fe_brand::draw(cr, W / 2, 550, 16.0);

        // footswitch, its LED, and the SOS clear button
        footswitch(cr, FOOT_X, FOOT_Y);
        text(cr, "ON", LED_X, LED_Y + 17, 7.5, kEtchLight, kCenter, true,
             "DejaVu Sans", 0.0, 24.0);
        text(cr, "TAP", 70.0, 514.0, 7.0, kEtchLight, kCenter, true,
             "DejaVu Sans", 0.0, 24.0);
        text(cr, "CLEAR", 250.0, 514.0, 7.0, kEtchLight, kCenter, true,
             "DejaVu Sans", 0.0, 34.0);
    }

    if (layers & kLayerKnobs) {
        for (const Control& c : kControls)
            if (c.kind == kKnob && c.r > 20.0)
                boss_knob(cr, c.x, c.y, c.r, norm(s, c.param));
    }
    if (layers & kLayerSmall) {
        for (const Control& c : kControls)
            if (c.kind == kKnob && c.r <= 20.0)
                boss_knob(cr, c.x, c.y, c.r, norm(s, c.param));
    }
    if (layers & kLayerSelectors) {
        for (const Control& c : kControls)
            if (c.kind == kSelector)
                lever3(cr, c.x, c.y, static_cast<int>(s.value[c.param] + 0.5f));
    }
    if (layers & kLayerLed)
        led(cr, LED_X, LED_Y, s.value[P_BYPASS] < 0.5f);
    if (layers & kLayerButtons) {
        for (const Control& c : kControls)
            if (c.kind == kButton || c.kind == kTap)
                button(cr, c.x, c.y, c.r, c.kind == kButton && s.value[c.param] > 0.5f);
    }
}

} // namespace fe_art
