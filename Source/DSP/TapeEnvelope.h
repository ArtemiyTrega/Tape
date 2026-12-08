#pragma once
#include <JuceHeader.h>
#include "VoiceParams.h"

// Tape envelope: attack -> plateau -> hard cut at the end of the tape
// -> release ("tape stop") on Note Off.
class TapeEnvelope
{
public:
    void prepare (double sampleRate) { sr = sampleRate; }

    void start (juce::Random& r, const VoiceParams& vp)
    {
        attackStep = 1.0f / (float) juce::jmax (1.0,
                       vp.attackMs * 0.001 * sr);
        releaseStep = 0.0f;
        fadeStep = 0.0f;
        gain = 0.0f;
        state = State::attack;

        // Tape length with +/-2% spread: every pass is slightly different
        const double lenSec = vp.tapeLenSec
              * (1.0 + (r.nextFloat() * 2.0f - 1.0f) * 0.02);
        samplesLeft = (juce::uint64) (lenSec * sr);
    }

    void release (const VoiceParams& vp)
    {
        if (state == State::attack || state == State::plateau)
        {
            releaseStep = 1.0f / (float) juce::jmax (1.0,
                            vp.releaseMs * 0.001 * sr);
            state = State::release;
        }
    }

    float getNextGain()
    {
        switch (state)
        {
            case State::attack:
                gain += attackStep;
                if (gain >= 1.0f) { gain = 1.0f; state = State::plateau; }
                break;

            case State::plateau:
                if (--samplesLeft == 0)      // tape ran out!
                {
                    fadeStep = gain / (float) (0.06 * sr);
                    state = State::tapeEnd;
                }
                break;

            case State::tapeEnd:             // sharp drop at the end
                gain -= fadeStep;
                if (gain <= 0.0f) { gain = 0.0f; state = State::off; }
                break;

            case State::release:             // tape stop
                gain -= releaseStep;
                if (gain <= 0.0f) { gain = 0.0f; state = State::off; }
                break;

            case State::off:
                break;
        }
        return gain;
    }

    float currentGain() const { return gain; }
    bool  isActive()    const { return state != State::off; }

private:
    enum class State { attack, plateau, tapeEnd, release, off };
    State state = State::off;

    double sr = 44100.0;
    float  gain = 0.0f, attackStep = 0.0f, releaseStep = 0.0f, fadeStep = 0.0f;
    juce::uint64 samplesLeft = 0;
};
