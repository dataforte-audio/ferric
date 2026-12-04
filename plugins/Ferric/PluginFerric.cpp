/*
 * Ferric - tape echo with three virtual tape machines
 * DPF plugin wrapper around the faust-generated DSP class.
 *
 * Copyright (C) 2026 Dataforte
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "DistrhoPlugin.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <initializer_list>
#include <vector>

// Faust/dsp2cc generated DSP (binds controls by PortIndex)
#include "../../src/fe_glue.h"
#include "../../src/ferric.h"
#include "../../src/ferric.cc"

// Preset table and parameter defaults, generated from presets/ferric.json
#include "Presets.hpp"

START_NAMESPACE_DISTRHO

static_assert(preset_data::kParamCount == static_cast<unsigned>(kParamBypass),
              "presets/ferric.json parameter list does not match DistrhoPluginInfo.h");

class PluginFerric : public Plugin
{
public:
    PluginFerric()
        : Plugin(kParamCount, preset_data::kCount, 0),
          fDsp(ferric::plugin())
    {
        for (uint32_t i = 0; i < kParamBypass; ++i)
            fParams[i] = preset_data::kDefaults.value[i];
        fParams[kParamBypass] = 0.0f;

        for (uint32_t i = 0; i < kParamDspCount; ++i)
            fDsp->connect_ports(i, &fParams[i], fDsp);

        fDsp->set_samplerate(static_cast<uint32_t>(getSampleRate()), fDsp);
        fDryL.resize(getBufferSize());
        fDryR.resize(getBufferSize());
        fZero.resize(getBufferSize());
        fFadeStep = 1.0f / (0.010f * static_cast<float>(getSampleRate()));
    }

    ~PluginFerric() override
    {
        if (fDsp->activate_plugin != nullptr)
            fDsp->activate_plugin(false, fDsp);
        fDsp->delete_instance(fDsp);
    }

protected:
    const char* getLabel() const override { return "ferric"; }
    const char* getDescription() const override
    {
        return "Tape echo with three virtual tape machines (fixed, multi and single "
               "head), each with three modes. The transport is a variable-speed tape "
               "with fractional-delay playback heads, record and playback equalisation, "
               "tape saturation and bias, tape-age bandwidth loss, wow and flutter, "
               "tape crinkle, low-end contour, a spring reverb and an analogue-style "
               "dry/wet mix. Delay ranges and head/mode meanings follow the published "
               "El Capistan v2 manual; the tape channel is an original physical model.";
    }
    const char* getMaker() const override { return "Dataforte"; }
    const char* getHomePage() const override { return "https://github.com/dataforte-audio/ferric"; }
    const char* getLicense() const override { return "GPL-2.0-or-later"; }
    uint32_t getVersion() const override { return d_version(0, 10, 1); }
    int64_t getUniqueId() const override { return d_cconst('F', 'r', 'r', 'c'); }

    void initAudioPort(const bool input, const uint32_t index, AudioPort& port) override
    {
        port.groupId = input ? kPortGroupStereo : kPortGroupStereo;
        Plugin::initAudioPort(input, index, port);
        if (input)
        {
            port.symbol = index == 0 ? "in_l" : "in_r";
            port.name   = index == 0 ? "In L" : "In R";
        }
        else
        {
            port.symbol = index == 0 ? "out_l" : "out_r";
            port.name   = index == 0 ? "Out L" : "Out R";
        }
    }

    void initParameter(const uint32_t index, Parameter& p) override
    {
        p.hints = kParameterIsAutomatable;
        p.ranges.min = 0.0f;
        p.ranges.max = 10.0f;

        switch (index)
        {
        case kParamTime:    p.name = "TIME"; p.symbol = "time"; break;
        case kParamWow:     p.name = "WOW & FLUTTER"; p.symbol = "wow"; break;
        case kParamAge:     p.name = "TAPE AGE"; p.symbol = "age"; break;
        case kParamMix:     p.name = "MIX"; p.symbol = "mix"; break;
        case kParamSpring:  p.name = "SPRING"; p.symbol = "spring"; break;
        case kParamRepeats: p.name = "REPEATS"; p.symbol = "repeats"; break;
        case kParamBias:    p.name = "TAPE BIAS"; p.symbol = "bias"; break;
        case kParamCrinkle: p.name = "TAPE CRINKLE"; p.symbol = "crinkle"; break;
        case kParamLowend:  p.name = "LOW END"; p.symbol = "lowend"; break;
        case kParamBoost:   p.name = "BOOST"; p.symbol = "boost"; break;
        case kParamHead:
            p.hints |= kParameterIsInteger;
            p.name = "TAPE HEAD"; p.symbol = "head";
            p.ranges.max = 2.0f;
            setEnum(p, { "Fixed", "Multi", "Single" });
            break;
        case kParamMode:
            p.hints |= kParameterIsInteger;
            p.name = "MODE"; p.symbol = "mode";
            p.ranges.max = 2.0f;
            setEnum(p, { "A", "B", "C" });
            break;
        case kParamSosLen:
            p.name = "SOS LENGTH"; p.symbol = "sos_len";
            p.ranges.min = 0.5f;
            p.ranges.max = 20.0f;
            break;
        case kParamSosClear:
            p.hints |= kParameterIsInteger;
            p.name = "SOS CLEAR"; p.symbol = "sos_clear";
            p.ranges.max = 1.0f;
            break;
        case kParamTrails:
            p.hints |= kParameterIsInteger;
            p.name = "TRAILS"; p.symbol = "trails";
            p.ranges.max = 1.0f;
            break;
        case kParamClockSync:
            p.hints |= kParameterIsInteger;
            p.name = "CLOCK SYNC"; p.symbol = "clock_sync";
            p.ranges.max = 1.0f;
            break;
        case kParamBypass:
            p.initDesignation(kParameterDesignationBypass);
            break;
        }

        if (index < kParamBypass)
            p.ranges.def = preset_data::kDefaults.value[index];
    }

    void initProgramName(const uint32_t index, String& name) override
    {
        if (index < preset_data::kCount)
            name = preset_data::kEntries[index].name;
    }

    void loadProgram(const uint32_t index) override
    {
        if (index >= preset_data::kCount)
            return;
        for (uint32_t i = 0; i < kParamBypass; ++i)
            fParams[i] = preset_data::kEntries[index].value[i];
    }

    float getParameterValue(const uint32_t index) const override
    {
        return index < kParamCount ? fParams[index] : 0.0f;
    }

    void setParameterValue(const uint32_t index, const float value) override
    {
        if (index < kParamCount)
            fParams[index] = value;
    }

    void activate() override
    {
        if (fDsp->activate_plugin != nullptr)
            fDsp->activate_plugin(true, fDsp);
        fWet = fParams[kParamBypass] > 0.5f ? 0.0f : 1.0f;
        fSeconds = 0.0;
        fLastTap = -1.0;
        fClockTicks = 0;
    }

    void deactivate() override
    {
        if (fDsp->activate_plugin != nullptr)
            fDsp->activate_plugin(false, fDsp);
    }

    void bufferSizeChanged(const uint32_t newBufferSize) override
    {
        fDryL.resize(newBufferSize);
        fDryR.resize(newBufferSize);
        fZero.resize(newBufferSize);
    }

    void sampleRateChanged(const double newSampleRate) override
    {
        fDsp->set_samplerate(static_cast<uint32_t>(newSampleRate), fDsp);
        fFadeStep = 1.0f / (0.010f * static_cast<float>(newSampleRate));
    }

    void run(const float** inputs, float** outputs, const uint32_t frames,
             const MidiEvent* midiEvents, const uint32_t midiEventCount) override
    {
        AVOIDDENORMALS();

        for (uint32_t e = 0; e < midiEventCount; ++e)
            handleMidiEvent(midiEvents[e]);

        const float* const inL = inputs[0];
        const float* const inR = inputs[1];
        float* const outL = outputs[0];
        float* const outR = outputs[1];
        if (frames == 0)
            return;

        const double sr = getSampleRate() > 0.0 ? getSampleRate() : 48000.0;
        const bool bypassed = fParams[kParamBypass] > 0.5f;
        const bool trails   = fParams[kParamTrails] > 0.5f;

        // Trails: feed silence so the transport keeps running and the
        // repeats decay naturally, then add the untouched dry signal.
        if (bypassed && trails)
        {
            if (fZero.size() < frames)
                fZero.resize(frames);
            std::memset(fZero.data(), 0, sizeof(float) * frames);
            fDsp->stereo_audio(static_cast<int>(frames), fZero.data(), fZero.data(),
                               outL, outR, fDsp);
            for (uint32_t i = 0; i < frames; ++i)
            {
                outL[i] += inL[i];
                outR[i] += inR[i];
            }
            fWet = 0.0f;
            fSeconds += static_cast<double>(frames) / sr;
            return;
        }

        const float target = bypassed ? 0.0f : 1.0f;
        const bool fading = fWet != target;

        if (fading || target == 0.0f)
        {
            std::memcpy(fDryL.data(), inL, sizeof(float) * frames);
            std::memcpy(fDryR.data(), inR, sizeof(float) * frames);
        }

        fDsp->stereo_audio(static_cast<int>(frames),
                           const_cast<float*>(inL), const_cast<float*>(inR),
                           outL, outR, fDsp);

        fSeconds += static_cast<double>(frames) / sr;

        if (!fading && target == 1.0f)
            return;
        if (!fading)
        {
            std::memcpy(outL, fDryL.data(), sizeof(float) * frames);
            std::memcpy(outR, fDryR.data(), sizeof(float) * frames);
            return;
        }
        for (uint32_t i = 0; i < frames; ++i)
        {
            if (fWet < target)
                fWet = std::min(target, fWet + fFadeStep);
            else if (fWet > target)
                fWet = std::max(target, fWet - fFadeStep);
            outL[i] = fDryL[i] + fWet * (outL[i] - fDryL[i]);
            outR[i] = fDryR[i] + fWet * (outR[i] - fDryR[i]);
        }
    }

private:
    // ---- MIDI ----------------------------------------------------------
    void handleMidiEvent(const MidiEvent& ev)
    {
        const uint8_t* const data = ev.size > MidiEvent::kDataSize ? ev.dataExt : ev.data;
        if (data == nullptr || ev.size == 0 || data == nullptr)
            return;

        if (data[0] == 0xF8u)               // clock tick: 24 per beat
        {
            if (++fClockTicks >= 24)
            {
                fClockTicks = 0;
                if (fParams[kParamClockSync] > 0.5f)
                    tapTempo();
            }
            return;
        }
        if (data[0] >= 0xFAu && data[0] <= 0xFCu)   // start / continue / stop
        {
            fClockTicks = 0;
            return;
        }

        const uint8_t status = data[0] & 0xF0u;
        if (status == 0xB0u && ev.size >= 3)        // control change
        {
            handleCC(data[1], data[2]);
            return;
        }
        if (status == 0xC0u && ev.size >= 2)        // program change
        {
            const uint32_t program = std::min<uint32_t>(data[1], preset_data::kCount - 1);
            loadProgram(program);
        }
    }

    void handleCC(const uint8_t number, const uint8_t value)
    {
        if (number == 93)                           // tap tempo
        {
            if (value >= 64)
                tapTempo();
            return;
        }

        struct Map { uint8_t cc; uint32_t param; float lo, hi; };
        static const Map kMap[] = {
            { 20, kParamTime,    0.0f, 10.0f },
            { 21, kParamWow,     0.0f, 10.0f },
            { 22, kParamAge,     0.0f, 10.0f },
            { 23, kParamMix,     0.0f, 10.0f },
            { 24, kParamSpring,  0.0f, 10.0f },
            { 25, kParamRepeats, 0.0f, 10.0f },
            { 26, kParamBias,    0.0f, 10.0f },
            { 27, kParamCrinkle, 0.0f, 10.0f },
            { 28, kParamLowend,  0.0f, 10.0f },
            { 29, kParamBoost,   0.0f, 10.0f },
            { 30, kParamHead,    0.0f,  2.0f },
            { 31, kParamMode,    0.0f,  2.0f },
            { 32, kParamSosLen,  0.5f, 20.0f },
        };
        const float x = static_cast<float>(value) / 127.0f;
        for (const Map& m : kMap)
        {
            if (m.cc == number)
            {
                fParams[m.param] = m.lo + (m.hi - m.lo) * x;
                return;
            }
        }
    }

    // Tap (button, CC 93 or clock beat): set TIME so the echo repeats at
    // the tapped interval, within the current machine's range.
    void tapTempo()
    {
        if (fLastTap >= 0.0)
        {
            const double dt = fSeconds - fLastTap;
            if (dt >= 0.2 && dt <= 2.0)
                applyTempo(dt);
        }
        fLastTap = fSeconds;
    }

    void applyTempo(const double seconds)
    {
        const int head = static_cast<int>(fParams[kParamHead] + 0.5f);
        const int mode = static_cast<int>(fParams[kParamMode] + 0.5f);
        if (head == 2 && mode == 2)                 // Single C: SOS splice
            return;

        float lo = 0.05f, hi = 0.25f;               // Fixed A
        if (head == 1)
        {
            lo = 0.24f; hi = 1.2f;
        }
        else if (head == 2)
        {
            if (mode == 0) { lo = 0.025f; hi = 0.77f; }
            else           { lo = 0.05f;  hi = 1.5f;  }
        }
        if (seconds < lo || seconds > hi)
            return;
        const float t = 10.0f * std::log(static_cast<float>(seconds) / lo)
                              / std::log(hi / lo);
        fParams[kParamTime] = std::max(0.0f, std::min(10.0f, t));
    }

    PluginLV2* const fDsp;
    float fParams[kParamCount];
    std::vector<float> fDryL, fDryR, fZero;
    float fWet = 1.0f;
    float fFadeStep = 0.002f;
    double fSeconds = 0.0;
    double fLastTap = -1.0;
    uint32_t fClockTicks = 0;

    static void setEnum(Parameter& p, std::initializer_list<const char*> labels)
    {
        const uint32_t n = static_cast<uint32_t>(labels.size());
        ParameterEnumerationValue* const values = new ParameterEnumerationValue[n];
        uint32_t i = 0;
        for (const char* label : labels)
        {
            values[i].label = label;
            values[i].value = static_cast<float>(i);
            ++i;
        }
        p.enumValues.count = n;
        p.enumValues.restrictedMode = true;
        p.enumValues.values = values;
    }

    DISTRHO_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginFerric)
};

Plugin* createPlugin()
{
    return new PluginFerric();
}

END_NAMESPACE_DISTRHO
