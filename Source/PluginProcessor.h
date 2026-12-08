#pragma once
#include <JuceHeader.h>

#include "DSP/HarmonicVoice.h"    // chapter 5: oscillator voices
#include "DSP/TapeNoise.h"        // chapter 7: tape noise
#include "DSP/Saturation.h"       // chapter 7: head saturation
#include "DSP/GraphicEQ.h"        // chapter 9: 10-band EQ

class TapeGhostAudioProcessor : public juce::AudioProcessor
{
public:
    TapeGhostAudioProcessor();
    ~TapeGhostAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override          { return true; }
    const juce::String getName() const override { return "TapeGhost"; }
    bool acceptsMidi() const override        { return true; }
    bool producesMidi() const override       { return false; }
    bool isMidiEffect() const override       { return false; }
    double getTailLengthSeconds() const override { return 14.0; }

    int getNumPrograms() override            { return 1; }
    int getCurrentProgram() override         { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // Atomic parameter pointers - read from the audio thread
    std::atomic<float>* timbre    = nullptr;
    std::atomic<float>* varAmp    = nullptr;
    std::atomic<float>* varPhase  = nullptr;
    std::atomic<float>* varDetune = nullptr;
    std::atomic<float>* wowRate   = nullptr;
    std::atomic<float>* wowDepth  = nullptr;
    std::atomic<float>* flutDepth = nullptr;
    std::atomic<float>* noiseLvl  = nullptr;
    std::atomic<float>* clicks    = nullptr;
    std::atomic<float>* drive     = nullptr;
    std::atomic<float>* tapeLen   = nullptr;
    std::atomic<float>* attack    = nullptr;
    std::atomic<float>* release   = nullptr;
    std::atomic<float>* poly      = nullptr;
    std::atomic<float>* output    = nullptr;
    std::array<std::atomic<float>*, 10> eqPtrs {};   // EQ bands

    juce::AudioProcessorValueTreeState apvts;

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    // Voice polyphony (chapter 5)
    std::array<HarmonicVoice, 8> voices;
    std::array<int, 8>           voiceNote { -1, -1, -1, -1, -1, -1, -1, -1 };
    juce::Random seedRng { 20261022 };   // master PRNG: fixed seed!

    // Tape chain (chapter 7) and EQ (chapter 9)
    TapeNoise  tapeNoise;
    Saturation saturation;
    GraphicEQ  eq;

    void startVoice (int note, float velocity, const VoiceParams& vp);
    void stopVoice  (int note, const VoiceParams& vp);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TapeGhostAudioProcessor)
};
