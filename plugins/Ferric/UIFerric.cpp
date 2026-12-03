/*
 * Ferric - scalable cairo UI (DPF).
 *
 * The pedal is drawn by Artwork.hpp in a fixed design space and scaled
 * to the window, keeping the aspect ratio. Interaction is mapped through
 * the artwork's control table:
 *   knobs        drag up/down (Shift: fine), mouse wheel, double-click
 *                resets to the default
 *   selectors    click cycles through the three positions
 *   footswitch   click toggles bypass
 *
 * Copyright (C) 2026 Dataforte
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "DistrhoUI.hpp"
#include "Artwork.hpp"
#include "Presets.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>

START_NAMESPACE_DISTRHO

using DGL_NAMESPACE::CairoGraphicsContext;

static_assert(static_cast<int>(fe_art::P_COUNT) == static_cast<int>(kParamCount),
              "artwork and plugin parameter lists differ");

class UIFerric : public UI
{
public:
    UIFerric()
        : UI(DISTRHO_UI_DEFAULT_WIDTH, DISTRHO_UI_DEFAULT_HEIGHT)
    {
        const double s = getScaleFactor();
        if (s != 1.0)
            setSize(static_cast<uint>(fe_art::W * s), static_cast<uint>(fe_art::H * s));
        setGeometryConstraints(static_cast<uint>(fe_art::W * 0.5 * s),
                               static_cast<uint>(fe_art::H * 0.5 * s), true, false);

        for (int i = 0; i < fe_art::P_COUNT; ++i)
            fDefaults[i] = fState.value[i];
    }

protected:
    void parameterChanged(const uint32_t index, const float value) override
    {
        if (index < static_cast<uint32_t>(fe_art::P_COUNT)) {
            fState.value[index] = value;
            repaint();
        }
    }

    void programLoaded(const uint32_t index) override
    {
        if (index >= preset_data::kCount)
            return;
        for (uint32_t i = 0; i < static_cast<uint32_t>(fe_art::P_COUNT); ++i)
            fState.value[i] = preset_data::kEntries[index].value[i];
        repaint();
    }

    void onCairoDisplay(const CairoGraphicsContext& context) override
    {
        cairo_t* const cr = context.handle;
        updateTransform();

        cairo_set_source_rgb(cr, 0.055, 0.065, 0.082);
        cairo_paint(cr);

        cairo_save(cr);
        cairo_translate(cr, fOffX, fOffY);
        cairo_scale(cr, fScale, fScale);
        fe_art::draw(cr, fState);
        cairo_restore(cr);
    }

    bool onMouse(const MouseEvent& ev) override
    {
        if (ev.button != 1)
            return false;

        if (!ev.press) {
            if (fButton >= 0) {
                setValue(fButton, 0.0f, true);
                fButton = -1;
                return true;
            }
            if (fDragging >= 0) {
                editParameter(fDragging, false);
                fDragging = -1;
                return true;
            }
            return false;
        }

        const fe_art::Control* c = hit(ev.pos.getX(), ev.pos.getY());
        if (c == nullptr)
            return false;

        if (c->kind == fe_art::kKnob) {
            const bool dbl = c->param == fLastClickParam && ev.time - fLastClickTime < 350;
            fLastClickParam = c->param;
            fLastClickTime = ev.time;
            if (dbl) {
                setValue(c->param, fDefaults[c->param], true);
                return true;
            }
            fDragging = c->param;
            fDragY = ev.pos.getY();
            fDragValue = fState.value[c->param];
            editParameter(c->param, true);
            return true;
        }

        if (c->kind == fe_art::kSelector) {
            const int n = static_cast<int>(c->max - c->min) + 1;
            const int cur = static_cast<int>(fState.value[c->param] + 0.5f);
            const int next = (cur + 1) % n;
            setValue(c->param, static_cast<float>(c->min + next), true);
            return true;
        }

        if (c->kind == fe_art::kTap) {
            const auto now = std::chrono::steady_clock::now();
            if (!fTapArmed) {
                fTapTime = now;
                fTapArmed = true;
            } else {
                const double dt = std::chrono::duration<double>(now - fTapTime).count();
                if (dt >= 0.2) {
                    const int head = static_cast<int>(fState.value[fe_art::P_HEAD] + 0.5f);
                    const int mode = static_cast<int>(fState.value[fe_art::P_MODE] + 0.5f);
                    if (head == 2 && mode == 2) {
                        /* Single C: the tap sets the sound-on-sound splice */
                        setValue(kParamSosLen,
                                 static_cast<float>(std::max(0.5, std::min(20.0, dt))), true);
                    } else {
                        /* otherwise it sets the delay time, like TAP on the pedal */
                        double lo = 0.05, hi = 0.25;
                        if (head == 1) { lo = 0.24; hi = 1.2; }
                        else if (head == 2) {
                            if (mode == 0) { lo = 0.025; hi = 0.77; }
                            else           { lo = 0.05;  hi = 1.5;  }
                        }
                        const double d = std::max(lo, std::min(hi, dt));
                        const float t = static_cast<float>(
                            10.0 * std::log(d / lo) / std::log(hi / lo));
                        setValue(kParamTime, t, true);
                    }
                    fTapArmed = false;
                } else {
                    fTapTime = now;
                }
            }
            return true;
        }

        if (c->kind == fe_art::kButton) {
            fButton = c->param;
            setValue(c->param, 1.0f, true);
            return true;
        }

        setValue(c->param, fState.value[c->param] > 0.5f ? 0.0f : 1.0f, true);
        return true;
    }

    bool onMotion(const MotionEvent& ev) override
    {
        if (fDragging < 0)
            return false;
        const fe_art::Control* c = control(fDragging);
        const double span = c->max - c->min;
        double pixelsPerTravel = 200.0 * fScale;
        if (ev.mod & kModifierShift)
            pixelsPerTravel *= 10.0;
        const double dv = (fDragY - ev.pos.getY()) / pixelsPerTravel * span;
        setValue(fDragging, static_cast<float>(fDragValue + dv), false);
        return true;
    }

    bool onScroll(const ScrollEvent& ev) override
    {
        const fe_art::Control* c = hit(ev.pos.getX(), ev.pos.getY());
        if (c == nullptr || (c->kind != fe_art::kKnob && c->kind != fe_art::kSelector))
            return false;
        const double step = (c->kind == fe_art::kSelector)
                                ? 1.0
                                : (c->max - c->min) / ((ev.mod & kModifierShift) ? 500.0 : 50.0);
        setValue(c->param, static_cast<float>(fState.value[c->param] + ev.delta.getY() * step), true);
        return true;
    }

private:
    fe_art::State fState;
    float fDefaults[fe_art::P_COUNT];
    double fScale = 1.0, fOffX = 0.0, fOffY = 0.0;
    int fDragging = -1;
    int fButton = -1;
    bool fTapArmed = false;
    std::chrono::steady_clock::time_point fTapTime;
    double fDragY = 0.0;
    double fDragValue = 0.0;
    int fLastClickParam = -1;
    uint fLastClickTime = 0;

    void updateTransform()
    {
        const double w = getWidth(), h = getHeight();
        fScale = std::min(w / fe_art::W, h / fe_art::H);
        fOffX = (w - fe_art::W * fScale) / 2.0;
        fOffY = (h - fe_art::H * fScale) / 2.0;
    }

    static const fe_art::Control* control(const int param)
    {
        for (const fe_art::Control& c : fe_art::kControls)
            if (c.param == param)
                return &c;
        return nullptr;
    }

    const fe_art::Control* hit(const double px, const double py)
    {
        updateTransform();
        const double x = (px - fOffX) / fScale;
        const double y = (py - fOffY) / fScale;
        for (const fe_art::Control& c : fe_art::kControls) {
            if (c.kind == fe_art::kFootswitch) {
                const double dx = x - c.x, dy = y - c.y;
                if (dx * dx + dy * dy <= c.r * c.r)
                    return &c;
            } else {
                const double dx = x - c.x, dy = y - c.y;
                if (dx * dx + dy * dy <= c.r * c.r)
                    return &c;
            }
        }
        return nullptr;
    }

    void setValue(const int param, float value, const bool gesture)
    {
        const fe_art::Control* c = control(param);
        if (c == nullptr) {
            // SOS LENGTH has no faceplate control (it is set by TAP or the host)
            if (param != kParamSosLen)
                return;
            value = std::max(0.5f, std::min(20.0f, value));
        } else {
            value = std::max(static_cast<float>(c->min), std::min(static_cast<float>(c->max), value));
        }
        if (c != nullptr && c->kind == fe_art::kSelector)
            value = c->min + std::round(value - c->min);
        else if (c != nullptr && (c->kind == fe_art::kFootswitch || c->kind == fe_art::kButton))
            value = value > 0.5f ? 1.0f : 0.0f;
        if (gesture)
            editParameter(param, true);
        fState.value[param] = value;
        setParameterValue(param, value);
        if (gesture)
            editParameter(param, false);
        repaint();
    }

    DISTRHO_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(UIFerric)
};

UI* createUI()
{
    return new UIFerric();
}

END_NAMESPACE_DISTRHO
