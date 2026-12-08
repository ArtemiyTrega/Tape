#pragma once
#include <JuceHeader.h>

// Vintage skin: ivory, dark walnut, brass.
class TapeGhostLookAndFeel : public juce::LookAndFeel_V4
{
public:
    TapeGhostLookAndFeel()
    {
        ivory   = juce::Colour (0xfff0e8d8);
        walnut  = juce::Colour (0xff4a3527);
        walnutD = juce::Colour (0xff2e2118);
        brass   = juce::Colour (0xffc9a35a);
    }

    void drawRotarySlider (juce::Graphics& g, int x, int y,
                           int w, int h, float sliderPos,
                           float rotaryStartAngle, float rotaryEndAngle,
                           juce::Slider&) override
    {
        auto bounds = juce::Rectangle<float> ((float) x, (float) y,
                                              (float) w, (float) h)
                          .reduced (6.0f);
        const float radius = juce::jmin (bounds.getWidth(),
                                         bounds.getHeight()) * 0.5f;
        const auto  centre = bounds.getCentre();
        const float angle  = rotaryStartAngle
                           + sliderPos * (rotaryEndAngle - rotaryStartAngle);

        // Brass value arc
        juce::Path arc;
        arc.addCentredArc (centre.x, centre.y, radius + 3.0f, radius + 3.0f,
                           0.0f, rotaryStartAngle, angle, true);
        g.setColour (brass);
        g.strokePath (arc, juce::PathStrokeType (2.5f));

        // Knob body - an ivory "cabochon"
        auto knob = juce::Rectangle<float> (radius * 2.0f, radius * 2.0f)
                        .withCentre (centre);
        g.setColour (ivory);
        g.fillEllipse (knob);
        g.setColour (walnut);
        g.drawEllipse (knob, 2.0f);

        // Pointer
        juce::Path p;
        p.addRectangle (-1.5f, -radius * 0.8f, 3.0f, radius * 0.4f);
        p.applyTransform (juce::AffineTransform::rotation (angle)
                             .translated (centre.x, centre.y));
        g.setColour (walnutD);
        g.fillPath (p);
    }

    void drawLinearSlider (juce::Graphics& g, int x, int y,
                           int w, int h, float sliderPos,
                           float, float,
                           juce::Slider::SliderStyle, juce::Slider&) override
    {
        // EQ band track
        const float cx = (float) x + (float) w * 0.5f;
        g.setColour (walnut.withAlpha (0.25f));
        g.fillRoundedRectangle (cx - 2.0f, (float) y, 4.0f, (float) h, 2.0f);

        // Brass thumb
        g.setColour (brass);
        g.fillRoundedRectangle ((float) x + 3.0f, sliderPos - 8.0f,
                                (float) w - 6.0f, 16.0f, 3.0f);
        g.setColour (walnut);
        g.drawRoundedRectangle ((float) x + 3.0f, sliderPos - 8.0f,
                                (float) w - 6.0f, 16.0f, 16.0f, 1.5f);
    }

    void drawComboBox (juce::Graphics& g, int w, int h, bool,
                       int, int, int, int, juce::ComboBox&) override
    {
        g.setColour (ivory);
        g.fillRoundedRectangle (0.0f, 0.0f, (float) w, (float) h, 4.0f);
        g.setColour (walnut);
        g.drawRoundedRectangle (0.5f, 0.5f, (float) w - 1.0f,
                                (float) h - 1.0f, 4.0f, 1.5f);
        juce::Path tri;
        tri.addTriangle ((float) w - 22.0f, (float) h * 0.42f,
                         (float) w - 10.0f, (float) h * 0.42f,
                         (float) w - 16.0f, (float) h * 0.60f);
        g.setColour (walnut);
        g.fillPath (tri);
    }

private:
    juce::Colour ivory, walnut, walnutD, brass;
};
