#pragma once
#include <JuceHeader.h>

// Snapshot of the knob values for one audio block.
struct VoiceParams
{
    float ampVarPct  = 2.0f;    // amplitude variation, %
    float phaseDeg   = 5.0f;    // phase variation, degrees
    float detuneCent = 3.0f;    // detune variation, cents
    float attackMs   = 8.0f;
    float releaseMs  = 120.0f;
    float tapeLenSec = 8.0f;
    float velocity   = 1.0f;
    float wowRateHz  = 0.8f;    // wow & flutter - chapter 7
    float wowDepthC  = 6.0f;
    float flutDepthC = 2.0f;
};
