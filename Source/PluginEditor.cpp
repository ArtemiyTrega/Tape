#include "PluginEditor.h"

//==============================================================================
TapeGhostAudioProcessorEditor::TapeGhostAudioProcessorEditor (
        TapeGhostAudioProcessor& p)
    : AudioProcessorEditor (p), proc (p)
{
    setLookAndFeel (&look);

    // Header: brand, timbre selector, output knob
    brandLabel.setText ("TAPEGHOST", juce::dontSendNotification);
    brandLabel.setFont (juce::FontOptions (26.0f).withStyle ("Bold"));
    brandLabel.setColour (juce::Label::textColourId,
                          juce::Colour (0xfff0e8d8));
    addAndMakeVisible (brandLabel);

    timbreLabel.setText ("TIMBRE", juce::dontSendNotification);
    timbreLabel.setFont (juce::FontOptions (11.0f).withStyle ("Bold"));
    timbreLabel.setColour (juce::Label::textColourId,
                           juce::Colour (0xffc9a35a));
    addAndMakeVisible (timbreLabel);

    timbreBox.addItemList ({ "Strings", "Flute",
                             "Cello", "Choir" }, 1);
    timbreBox.setJustificationType (juce::Justification::centredLeft);
    timbreBox.setColour (juce::ComboBox::textColourId,
                         juce::Colour (0xff4a3527));
    addAndMakeVisible (timbreBox);
    timbreA = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (
                  proc.apvts, "timbre", timbreBox);

    outputK.setSliderStyle (juce::Slider::RotaryVerticalDrag);
    outputK.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 56, 14);
    addAndMakeVisible (outputK);
    outputA = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
                  proc.apvts, "output", outputK);

    // 12 knobs with captions
    const juce::StringArray ids =
        { "varAmp", "varPhase", "varDetune",
          "wowRate", "wowDepth", "flutDepth",
          "noiseLvl", "clicks", "drive",
          "tapeLen", "attack", "release" };
    const juce::StringArray names =
        { "Amp var", "Phase var", "Tune var",
          "Wow rate", "Wow depth", "Flutter",
          "Noise", "Clicks", "Drive",
          "Length", "Attack", "Release" };

    for (int i = 0; i < 12; ++i)
    {
        knobs[(size_t) i].setSliderStyle (juce::Slider::RotaryVerticalDrag);
        knobs[(size_t) i].setTextBoxStyle (juce::Slider::TextBoxBelow,
                                           false, 60, 14);
        knobs[(size_t) i].setColour (juce::Slider::textBoxTextColourId,
                                     juce::Colour (0xff6f6862));
        addAndMakeVisible (knobs[(size_t) i]);

        auto* lab = new juce::Label ({}, names[(size_t) i]);
        lab->setJustificationType (juce::Justification::centred);
        lab->setFont (juce::FontOptions (11.0f).withStyle ("Bold"));
        lab->setColour (juce::Label::textColourId,
                        juce::Colour (0xff4a3527));
        addAndMakeVisible (lab);
        knobLabels.add (lab);

        knobA[(size_t) i] = std::make_unique<
            juce::AudioProcessorValueTreeState::SliderAttachment> (
                proc.apvts, ids[(size_t) i], knobs[(size_t) i]);
    }

    // 10 EQ bands
    const juce::StringArray freqs =
        { "31", "63", "125", "250", "500",
          "1k", "2k", "4k", "8k", "16k" };
    for (int b = 0; b < 10; ++b)
    {
        eqSliders[(size_t) b].setSliderStyle (juce::Slider::LinearVertical);
        eqSliders[(size_t) b].setTextBoxStyle (juce::Slider::TextBoxBelow,
                                               false, 44, 13);
        eqSliders[(size_t) b].setColour (juce::Slider::textBoxTextColourId,
                                         juce::Colour (0xff6f6862));
        addAndMakeVisible (eqSliders[(size_t) b]);

        auto* lab = new juce::Label ({}, freqs[(size_t) b]);
        lab->setJustificationType (juce::Justification::centred);
        lab->setFont (juce::FontOptions (10.5f).withStyle ("Bold"));
        lab->setColour (juce::Label::textColourId,
                        juce::Colour (0xffa56849));
        addAndMakeVisible (lab);
        eqLabels.add (lab);

        eqA[(size_t) b] = std::make_unique<
            juce::AudioProcessorValueTreeState::SliderAttachment> (
                proc.apvts, "eq" + juce::String (b + 1),
                eqSliders[(size_t) b]);
    }

    // Section captions - letterspaced with spaces
    auto section = [this] (juce::Label& l, const juce::String& t)
    {
        l.setText (t, juce::dontSendNotification);
        l.setFont (juce::FontOptions (12.0f).withStyle ("Bold"));
        l.setJustificationType (juce::Justification::centred);
        l.setColour (juce::Label::textColourId,
                     juce::Colour (0xffa56849));
        addAndMakeVisible (l);
    };
    section (sectionVar,  "V A R I A T I O N S");
    section (sectionTape, "T A P E");
    section (sectionEnv,  "E N V E L O P E");
    section (sectionEq,   "E Q U A L I Z E R");

    // IMPORTANT: setSize strictly at the end of the constructor. It
    // synchronously calls resized(), which lays out every component - they
    // must already exist, otherwise resized() would hit empty lists and crash.
    setSize (940, 620);
}

//==============================================================================
TapeGhostAudioProcessorEditor::~TapeGhostAudioProcessorEditor()
{
    setLookAndFeel (nullptr);
}

void TapeGhostAudioProcessorEditor::paint (juce::Graphics& g)
{
    const auto ivory  = juce::Colour (0xfff0e8d8);
    const auto walnut = juce::Colour (0xff4a3527);

    g.fillAll (ivory);                       // ivory body

    g.setColour (juce::Colour (0xff3a2a1f)); // dark walnut header
    g.fillRect (0, 0, getWidth(), 64);
    g.setColour (juce::Colour (0xffc9a35a)); // brass line under the header
    g.fillRect (0, 64, getWidth(), 2);

    g.setColour (walnut.withAlpha (0.35f));  // body frame
    g.drawRect (getLocalBounds().reduced (3), 3);

    g.setColour (walnut.withAlpha (0.25f));  // section dividers
    g.drawVerticalLine (246, 70.0f, (float) getHeight() - 270.0f);
    g.drawVerticalLine (626, 70.0f, (float) getHeight() - 270.0f);
    g.drawHorizontalLine (getHeight() - 268, 6.0f,
                          (float) getWidth() - 6.0f);
}

//==============================================================================
void TapeGhostAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();

    // Header
    auto header = area.removeFromTop (64);
    brandLabel.setBounds (header.removeFromLeft (230).reduced (18, 12));
    outputK.setBounds    (header.removeFromRight (90).reduced (10, 2));
    timbreLabel.setBounds (header.removeFromLeft (80).reduced (0, 24));
    timbreBox.setBounds  (header.removeFromLeft (180).reduced (0, 15));

    // EQ - bottom zone
    auto eqZone = area.removeFromBottom (266);
    sectionEq.setBounds (eqZone.removeFromTop (26));
    auto eqGrid = eqZone.reduced (16, 4);
    const int eqCell = eqGrid.getWidth() / 10;
    for (int b = 0; b < 10; ++b)
    {
        auto cell = eqGrid.removeFromLeft (eqCell);
        eqLabels[(size_t) b]->setBounds (cell.removeFromBottom (16));
        eqSliders[(size_t) b].setBounds (
            cell.withSizeKeepingCentre (52, cell.getHeight() - 6));
    }

    // Three knob sections
    auto varSec  = area.removeFromLeft (246);
    auto tapeSec = area.removeFromLeft (380);
    auto envSec  = area;

    sectionVar.setBounds  (varSec.removeFromTop (26));
    sectionTape.setBounds (tapeSec.removeFromTop (26));
    sectionEnv.setBounds  (envSec.removeFromTop (26));

    auto placeRow = [this] (juce::Rectangle<int> zone,
                             int from, int count)
    {
        const int cell = zone.getWidth() / count;
        for (int i = 0; i < count; ++i)
        {
            auto c = zone.removeFromLeft (cell).reduced (8, 2);
            knobLabels[(size_t) (from + i)]->setBounds (c.removeFromTop (18));
            knobs[(size_t) (from + i)].setBounds (c);
        }
    };

    placeRow (varSec.reduced (6, 2), 0, 3);
    placeRow (envSec.reduced (6, 2), 9, 3);

    // Tape: two rows of three knobs
    auto tapeTop    = tapeSec.reduced (6, 2);
    auto tapeTopRow = tapeTop.removeFromTop (tapeTop.getHeight() / 2);
    placeRow (tapeTopRow, 3, 3);
    placeRow (tapeTop,    6, 3);
}
