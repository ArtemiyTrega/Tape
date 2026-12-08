#pragma once
#include <JuceHeader.h>

// Global tape noise: hiss (LP 8 kHz), clicks, 50 Hz hum.
class TapeNoise
{
public:
    void prepare (double sampleRate)
    {
        sr = sampleRate;
        rng.setSeed (0x51DEE71Au);       // fixed noise seed

        // Exact one-pole LP coefficient at 8 kHz
        lpCoef = (float) (1.0
                 - std::exp (-2.0 * juce::MathConstants<double>::pi
                             * 8000.0 / sr));
    }

    void setParams (float levelDb, float clickDensity)
    {
        level     = juce::Decibels::decibelsToGain (levelDb);
        clickProb = clickDensity * 0.001f;  // click probability per sample
    }

    float getNextSample()
    {
        // 1) Hiss: white noise through a one-pole LP
        const float white = rng.nextFloat() * 2.0f - 1.0f;
        lp += lpCoef * (white - lp);
        float s = lp;

        // 2) Clicks: random impulses decaying over ~2 ms
        if (rng.nextFloat() < clickProb)
            clickEnv = 0.3f + 0.7f * rng.nextFloat();
        clickEnv *= 0.90f;
        s += clickEnv * (rng.nextFloat() * 2.0f - 1.0f);

        // 3) 50 Hz hum + 100 Hz harmonic
        humPhase += juce::MathConstants<double>::twoPi * 50.0 / sr;
        if (humPhase >= juce::MathConstants<double>::twoPi)
            humPhase -= juce::MathConstants<double>::twoPi;
        s += 0.06f  * (float) std::sin (humPhase)
           + 0.025f * (float) std::sin (2.0 * humPhase);

        return s * level;
    }

private:
    double sr = 44100.0;
    juce::Random rng;
    float level = 0.01f, lp = 0.0f, clickEnv = 0.0f;
    float clickProb = 0.0002f, lpCoef = 0.68f;
    double humPhase = 0.0;
};
