#pragma once
#include <JuceHeader.h>
#include "VoiceParams.h"

// Wow = slow pitch drift (0.3-3 Hz), flutter = capstan flutter (~6.5 Hz).
// Phase modulation: the LFO produces a pitch offset in cents and the voice
// recomputes the phase increments of all harmonics at once.
struct WowFlutter
{
    void reset (juce::Random& r)
    {
        // Each note: random LFO phase and its own rate +/-10%
        wowPhase     = (double) (r.nextFloat()
                     * juce::MathConstants<float>::twoPi);
        flutterPhase = (double) (r.nextFloat()
                     * juce::MathConstants<float>::twoPi);
        rateScale    = 1.0f + (r.nextFloat() * 2.0f - 1.0f) * 0.10f;
    }

    float nextCents (double sampleRate, const VoiceParams& vp)
    {
        const float twoPi = juce::MathConstants<float>::twoPi;
        const float invSr = (float) (1.0 / sampleRate);

        wowPhase     += twoPi * vp.wowRateHz * rateScale * invSr;
        flutterPhase += twoPi * 6.5f       * rateScale * invSr;

        if (wowPhase     >= twoPi) wowPhase     -= twoPi;
        if (flutterPhase >= twoPi) flutterPhase -= twoPi;

        return std::sin ((float) wowPhase) * vp.wowDepthC
             + std::sin ((float) flutterPhase) * vp.flutDepthC;
    }

private:
    double wowPhase = 0.0, flutterPhase = 0.0;
    float  rateScale = 1.0f;
};
