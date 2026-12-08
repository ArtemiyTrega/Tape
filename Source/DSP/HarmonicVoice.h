#pragma once
#include <JuceHeader.h>
#include "TimbrePresets.h"
#include "VoiceParams.h"
#include "WowFlutter.h"      // full listing - chapter 7
#include "TapeEnvelope.h"    // full listing - chapter 8

class HarmonicVoice
{
public:
    void prepare (double sampleRate)
    {
        sr = sampleRate;
        env.prepare (sampleRate);
    }

    // Note start: the master PRNG provides a seed, noteRng draws all variations
    void startNote (int midiNote, const Timbre& t,
                    juce::Random& master, const VoiceParams& vp)
    {
        timbre = &t;
        noteRng.setSeed ((juce::uint64) master.nextInt64());

        // Random voice detune: "the tape is not perfect"
        const double detune = randRange (noteRng, -vp.detuneCent, vp.detuneCent);
        freq = 440.0 * std::pow (2.0, (midiNote - 69) / 12.0)
                     * std::pow (2.0, detune / 1200.0);

        for (int h = 0; h < numHarmonics; ++h)
        {
            // Harmonic amplitude variation +/-varAmp %
            amp_[h] = t.harmonics[(size_t) h]
                    * (1.0f + randRange (noteRng, -vp.ampVarPct,
                                               vp.ampVarPct) / 100.0f);

            // Random initial phase + variation of +/-varPhase degrees
            phase[h] = noteRng.nextFloat()
                     * juce::MathConstants<float>::twoPi
                     + juce::degreesToRadians (
                           randRange (noteRng, -vp.phaseDeg, vp.phaseDeg));

            oscFreq[h] = freq * (h + 1.0);
        }

        wow.reset (noteRng);          // its own wow phase and rate

        // Timbre "breath": noise with a level variation of +/-5%
        breathGain = t.noiseMix * (1.0f
                     + randRange (noteRng, -5.0f, 5.0f) / 100.0f);
        breathLP = 0.0f;

        env.start (noteRng, vp);      // tape envelope (chapter 8)
        gain = vp.velocity;
        active = true;
    }

    void stopNote (const VoiceParams& vp) { env.release (vp); }

    bool  isActive() const    { return active; }
    float envelopeGain() const { return env.currentGain(); }

    float getNextSample (const VoiceParams& vp)
    {
        if (! active)
            return 0.0f;

        // Wow&flutter: current pitch offset in cents (chapter 7)
        const float cents    = wow.nextCents (sr, vp);
        const double pitchMul = std::pow (2.0, (double) cents / 1200.0);

        float s = 0.0f;
        for (int h = 0; h < numHarmonics; ++h)
        {
            if (amp_[h] == 0.0f) continue;
            if (oscFreq[h] >= sr * 0.45) continue;  // anti-aliasing

            phase[h] += juce::MathConstants<double>::twoPi
                      * oscFreq[h] * pitchMul / sr;
            if (phase[h] >= juce::MathConstants<double>::twoPi)
                phase[h] -= juce::MathConstants<double>::twoPi;
            s += amp_[h] * (float) std::sin (phase[h]);
        }

        // Timbre "breath": white noise through a one-pole LP ~5 kHz
        const float white = noteRng.nextFloat() * 2.0f - 1.0f;
        breathLP += 0.30f * (white - breathLP);
        s += breathGain * breathLP;

        // Tape envelope: attack, plateau, cut, release (chapter 8)
        const float g = env.getNextGain();
        if (! env.isActive())
        {
            active = false;
            return 0.0f;
        }
        return s * g * gain;
    }

private:
    static float randRange (juce::Random& r, float lo, float hi)
    {
        return lo + r.nextFloat() * (hi - lo);
    }

    static constexpr int numHarmonics = 16;

    double sr = 44100.0;
    double freq = 440.0;                // fundamental frequency of the note
    bool   active = false;
    float  gain = 1.0f;
    const Timbre* timbre = nullptr;

    juce::Random noteRng { 1 };
    WowFlutter   wow;
    TapeEnvelope env;

    std::array<float,  numHarmonics> amp_    {};
    std::array<double, numHarmonics> phase   {};
    std::array<double, numHarmonics> oscFreq {};
    float breathGain = 0.0f, breathLP = 0.0f;
};
