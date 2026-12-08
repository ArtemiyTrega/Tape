#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "UI/TapeGhostLookAndFeel.h"

class TapeGhostAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit TapeGhostAudioProcessorEditor (TapeGhostAudioProcessor&);
    ~TapeGhostAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    TapeGhostAudioProcessor& proc;
    TapeGhostLookAndFeel look;

    juce::ComboBox timbreBox;
    juce::Label    timbreLabel, brandLabel;
    juce::Slider   outputK;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>
        outputA;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>
        timbreA;

    // 12 knobs: [0..2] variations, [3..8] tape, [9..11] envelope
    std::array<juce::Slider, 12> knobs;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 12> knobA;
    juce::OwnedArray<juce::Label> knobLabels;

    std::array<juce::Slider, 10> eqSliders;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 10> eqA;
    juce::OwnedArray<juce::Label> eqLabels;

    juce::Label sectionVar, sectionTape, sectionEnv, sectionEq;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TapeGhostAudioProcessorEditor)
};
