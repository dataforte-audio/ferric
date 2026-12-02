/*
 * Ferric - tape echo with three virtual tape machines
 * DPF plugin wrapper around the faust-generated DSP class.
 *
 * Copyright (C) 2026 Dataforte
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "DistrhoPlugin.hpp"

#include <algorithm>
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

        for (uint32_t i = 0; i < kParamBypass; ++i)
            fDsp->connect_ports(i, &fParams[i], fDsp);

        fDsp->set_samplerate(static_cast<uint32_t>(getSampleRate()), fDsp);
        fDryL.resize(getBufferSize());
        fDryR.resize(getBufferSize());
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
    uint32_t getVersion() const override { return d_version(0, 10, 0); }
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
    }

    void sampleRateChanged(const double newSampleRate) override
    {
        fDsp->set_samplerate(static_cast<uint32_t>(newSampleRate), fDsp);
        fFadeStep = 1.0f / (0.010f * static_cast<float>(newSampleRate));
    }

    void run(const float** inputs, float** outputs, const uint32_t frames) override
    {
        AVOIDDENORMALS();

        const float* const inL = inputs[0];
        const float* const inR = inputs[1];
        float* const outL = outputs[0];
        float* const outR = outputs[1];
        if (frames == 0)
            return;

        const float target = fParams[kParamBypass] > 0.5f ? 0.0f : 1.0f;
        const bool fading = fWet != target;

        if (fading || target == 0.0f)
        {
            std::memcpy(fDryL.data(), inL, sizeof(float) * frames);
            std::memcpy(fDryR.data(), inR, sizeof(float) * frames);
        }

        fDsp->stereo_audio(static_cast<int>(frames),
                           const_cast<float*>(inL), const_cast<float*>(inR),
                           outL, outR, fDsp);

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
    PluginLV2* const fDsp;
    float fParams[kParamCount];
    std::vector<float> fDryL, fDryR;
    float fWet = 1.0f;
    float fFadeStep = 0.002f;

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
