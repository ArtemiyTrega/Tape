#pragma once
#include <JuceHeader.h>

struct Timbre
{
    juce::String name;
    std::array<float, 16> harmonics;   // harmonic amplitudes 1..16
    float noiseMix;                    // "breath" amount: bow / air
};

namespace TimbreBank
{
    // Spectra simplified from M400 tape measurements: strings have a rich
    // series with a bump around harmonics 3-5, the flute is dominated by
    // the fundamental, and the choir has a formant hump around harmonics 4-6.
    inline const Timbre strings
    {
        "Strings",
        { 1.00f, 0.42f, 0.55f, 0.30f, 0.26f, 0.22f, 0.18f, 0.14f,
          0.10f, 0.08f, 0.07f, 0.05f, 0.04f, 0.03f, 0.02f, 0.02f },
        0.06f
    };

    inline const Timbre flute
    {
        "Flute",
        { 1.00f, 0.12f, 0.06f, 0.02f, 0.02f, 0.01f, 0.01f, 0.00f,
          0.00f, 0.00f, 0.00f, 0.00f, 0.00f, 0.00f, 0.00f, 0.00f },
        0.11f
    };

    inline const Timbre cello
    {
        "Cello",
        { 1.00f, 0.65f, 0.35f, 0.28f, 0.18f, 0.12f, 0.09f, 0.06f,
          0.04f, 0.03f, 0.02f, 0.02f, 0.01f, 0.01f, 0.00f, 0.00f },
        0.05f
    };

    inline const Timbre choir
    {
        "Choir",
        { 0.90f, 0.55f, 0.75f, 0.60f, 0.45f, 0.30f, 0.22f, 0.15f,
          0.10f, 0.08f, 0.06f, 0.04f, 0.03f, 0.02f, 0.02f, 0.01f },
        0.13f
    };

    inline const Timbre* all[] = { &strings, &flute, &cello, &choir };
    inline constexpr int count = 4;
}
