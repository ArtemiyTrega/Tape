#pragma once
#include <JuceHeader.h>

// 10-band graphic EQ: a cascade of peaking biquads
// with octave spacing. Coefficients are recomputed only when
// a band actually changes - no clicks and no wasted work.
class GraphicEQ
{
public:
    static constexpr int numBands = 10;

    void prepare (const juce::dsp::ProcessSpec& spec)
    {
        sampleRate = spec.sampleRate;
        for (auto& f : filters)
        {
            f.prepare (spec);
            f.reset();
        }
        gainsDb.fill (0.0f);
        for (int b = 0; b < numBands; ++b)
            updateBand (b);
    }

    void setBandGainDb (int band, float dB)
    {
        if (std::abs (gainsDb[(size_t) band] - dB) < 0.01f)
            return;                             // unchanged - return
        gainsDb[(size_t) band] = dB;
        updateBand (band);
    }

    void process (juce::AudioBuffer<float>& buffer)
    {
        juce::dsp::AudioBlock<float> block (buffer);
        juce::dsp::ProcessContextReplacing<float> ctx (block);
        for (auto& f : filters)
            f.process (ctx);
    }

    static constexpr float centreFreqs[numBands] =
        { 31.5f, 63.0f, 125.0f, 250.0f, 500.0f,
          1000.0f, 2000.0f, 4000.0f, 8000.0f, 16000.0f };

private:
    void updateBand (int band)
    {
        auto coeffs = juce::dsp::IIR::Coefficients<float>::makePeakFilter (
            sampleRate, centreFreqs[(size_t) band], 1.1,
            juce::Decibels::decibelsToGain (gainsDb[(size_t) band]));
        *filters[(size_t) band].coefficients = *coeffs;  // coefficient swap
    }

    std::array<juce::dsp::IIR::Filter<float>, numBands> filters;
    std::array<float, numBands> gainsDb {};
    double sampleRate = 44100.0;
};
