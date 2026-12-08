#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
TapeGhostAudioProcessor::TapeGhostAudioProcessor()
    : AudioProcessor (BusesProperties()
          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", createLayout())
{
    timbre    = apvts.getRawParameterValue ("timbre");
    varAmp    = apvts.getRawParameterValue ("varAmp");
    varPhase  = apvts.getRawParameterValue ("varPhase");
    varDetune = apvts.getRawParameterValue ("varDetune");
    wowRate   = apvts.getRawParameterValue ("wowRate");
    wowDepth  = apvts.getRawParameterValue ("wowDepth");
    flutDepth = apvts.getRawParameterValue ("flutDepth");
    noiseLvl  = apvts.getRawParameterValue ("noiseLvl");
    clicks    = apvts.getRawParameterValue ("clicks");
    drive     = apvts.getRawParameterValue ("drive");
    tapeLen   = apvts.getRawParameterValue ("tapeLen");
    attack    = apvts.getRawParameterValue ("attack");
    release   = apvts.getRawParameterValue ("release");
    poly      = apvts.getRawParameterValue ("poly");
    output    = apvts.getRawParameterValue ("output");
    for (int b = 0; b < 10; ++b)
        eqPtrs[(size_t) b] = apvts.getRawParameterValue ("eq" + juce::String (b + 1));
}

//==============================================================================
void TapeGhostAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    for (auto& v : voices)
        v.prepare (sampleRate);
    tapeNoise.prepare (sampleRate);

    juce::dsp::ProcessSpec spec;
    spec.sampleRate       = sampleRate;
    spec.maximumBlockSize = (juce::uint32) samplesPerBlock;
    spec.numChannels      = 2;
    eq.prepare (spec);
}

void TapeGhostAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                            juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;   // denormal protection
    buffer.clear();

    if (buffer.getNumChannels() == 0)      // no output bus - nothing to write
        return;

    // Knob snapshot - once per block
    VoiceParams vp;
    vp.ampVarPct  = varAmp->load();
    vp.phaseDeg   = varPhase->load();
    vp.detuneCent = varDetune->load();
    vp.attackMs   = attack->load();
    vp.releaseMs  = release->load();
    vp.tapeLenSec = tapeLen->load();
    vp.wowRateHz  = wowRate->load();
    vp.wowDepthC  = wowDepth->load();
    vp.flutDepthC = flutDepth->load();

    // MIDI events of the block
    for (const auto metadata : midi)
    {
        const auto& msg = metadata.getMessage();
        if      (msg.isNoteOn())
            startVoice (msg.getNoteNumber(), msg.getFloatVelocity(), vp);
        else if (msg.isNoteOff())
            stopVoice (msg.getNoteNumber(), vp);
        else if (msg.isAllNotesOff() || msg.isAllSoundOff())
            for (int i = 0; i < 8; ++i)
            {
                voices[(size_t) i].stopNote (vp);
                voiceNote[(size_t) i] = -1;
            }
    }

    // Synthesis: sum of active voices + tape noise + saturation (chapter 7)
    const float outGain = juce::Decibels::decibelsToGain (output->load());
    tapeNoise.setParams (noiseLvl->load(), clicks->load());
    saturation.setDrive (drive->load());

    auto* outL = buffer.getWritePointer (0);
    auto* outR = buffer.getNumChannels() > 1 ? buffer.getWritePointer (1) : outL;

    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        float s = 0.0f;
        int   playing = 0;
        for (auto& v : voices)
            if (v.isActive()) { s += v.getNextSample (vp); ++playing; }

        // Noise is louder while the tapes are rolling
        const float noise = tapeNoise.getNextSample()
                          * (1.0f + 0.6f * (float) playing / 8.0f);

        outL[i] = outR[i] = saturation.processSample (s + noise) * outGain;
    }

    // Graphic EQ - last in the chain (chapter 9)
    for (int b = 0; b < GraphicEQ::numBands; ++b)
        eq.setBandGainDb (b, eqPtrs[(size_t) b]->load());
    eq.process (buffer);
}

//==============================================================================
juce::AudioProcessorEditor* TapeGhostAudioProcessor::createEditor()
{
    return new TapeGhostAudioProcessorEditor (*this);
}

//==============================================================================
void TapeGhostAudioProcessor::startVoice (int note, float velocity,
                                          const VoiceParams& vp)
{
    int slot = -1;
    for (int i = 0; i < 8; ++i)                      // free voice
        if (! voices[(size_t) i].isActive()) { slot = i; break; }

    if (slot < 0)                                     // steal the quietest one
    {
        slot = 0;
        for (int i = 1; i < 8; ++i)
            if (voices[(size_t) i].envelopeGain()
              < voices[(size_t) slot].envelopeGain())
                slot = i;
    }

    VoiceParams v2 = vp;
    v2.velocity = velocity;
    const Timbre& t = *TimbreBank::all[(size_t)
        juce::jlimit (0, TimbreBank::count - 1, (int) timbre->load())];

    voices[(size_t) slot].startNote (note, t, seedRng, v2);
    voiceNote[(size_t) slot] = note;
}

void TapeGhostAudioProcessor::stopVoice (int note, const VoiceParams& vp)
{
    for (int i = 0; i < 8; ++i)
        if (voiceNote[(size_t) i] == note)
        {
            voices[(size_t) i].stopNote (vp);
            voiceNote[(size_t) i] = -1;
        }
}

//==============================================================================
void TapeGhostAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void TapeGhostAudioProcessor::setStateInformation (const void* data,
                                                   int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

// ============ Parameter factory ============
juce::AudioProcessorValueTreeState::ParameterLayout
TapeGhostAudioProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { "timbre", 1 }, "Timbre",
        juce::StringArray { "Strings", "Flute", "Cello", "Choir" }, 0));

    auto floatParam = [&] (juce::ParameterID id, juce::String name,
                            float lo, float hi, float def, juce::String unit)
    {
        juce::NormalisableRange<float> range (lo, hi);
        layout.add (std::make_unique<juce::AudioParameterFloat> (
            id, name, range, def,
            juce::AudioParameterFloatAttributes().withLabel (unit)));
    };

    floatParam ({ "varAmp",    1 }, "Amp variation",   0.f,  10.f,  2.f,  "%");
    floatParam ({ "varPhase",  1 }, "Phase variation",        0.f,  15.f,  5.f,  "\u00B0");
    floatParam ({ "varDetune", 1 }, "Detune variation",       0.f,  15.f,  3.f,  "ct");
    floatParam ({ "wowRate",   1 }, "Wow rate",       0.3f,   3.f, 0.8f,  "Hz");
    floatParam ({ "wowDepth",  1 }, "Wow depth",          0.f,  20.f,  6.f,  "ct");
    floatParam ({ "flutDepth", 1 }, "Flutter depth",      0.f,  10.f,  2.f,  "ct");
    floatParam ({ "noiseLvl",  1 }, "Noise level",       -60.f, -20.f, -40.f, "dB");
    floatParam ({ "clicks",    1 }, "Click density",    0.f,   1.f, 0.15f, "");
    floatParam ({ "drive",     1 }, "Saturation",            1.f,   8.f, 2.5f,  "");
    floatParam ({ "tapeLen",   1 }, "Tape length",          1.f,  12.f,  8.f,  "s");
    floatParam ({ "attack",    1 }, "Attack",                2.f,  50.f,  8.f,  "ms");
    floatParam ({ "release",   1 }, "Release",               10.f, 500.f, 120.f, "ms");
    floatParam ({ "output",    1 }, "Output level",   -24.f,  12.f,  0.f,  "dB");

    layout.add (std::make_unique<juce::AudioParameterInt> (
        juce::ParameterID { "poly", 1 }, "Polyphony", 1, 8, 6));

    for (int b = 0; b < 10; ++b)
        floatParam ({ "eq" + juce::String (b + 1), 1 },
                    "EQ " + juce::String (b + 1), -15.f, 15.f, 0.f, "dB");

    return layout;
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TapeGhostAudioProcessor();
}
