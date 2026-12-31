#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"

class KnobLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider&) override
    {
        const float radius = (float) juce::jmin(width, height) * 0.5f - 4.0f;
        const float centreX = (float) x + (float) width * 0.5f;
        const float centreY = (float) y + (float) height * 0.5f;
        const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

        // Cuerpo negro sólido
        g.setColour(juce::Colour(0xFF161616));
        g.fillEllipse(centreX - radius, centreY - radius, radius * 2.0f, radius * 2.0f);

        // Borde sutil
        g.setColour(juce::Colour(0xFF3A3A3A));
        g.drawEllipse(centreX - radius, centreY - radius, radius * 2.0f, radius * 2.0f, 1.5f);

        // Tapa plateada central
        const float innerRadius = radius * 0.62f;
        g.setColour(juce::Colour(0xFFDCDCDC));
        g.fillEllipse(centreX - innerRadius, centreY - innerRadius, innerRadius * 2.0f, innerRadius * 2.0f);

        // Indicador blanco giratorio
        juce::Path pointer;
        pointer.addRoundedRectangle(-2.0f, -radius + 3.0f, 4.0f, radius * 0.36f, 1.5f);
        pointer.applyTransform(juce::AffineTransform::rotation(angle).translated(centreX, centreY));
        g.setColour(juce::Colours::white);
        g.fillPath(pointer);
    }
};

class LostDistortionEditor : public juce::AudioProcessorEditor,
                               private juce::Timer
{
public:
    explicit LostDistortionEditor(LostDistortionProcessor&);
    ~LostDistortionEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    LostDistortionProcessor& processor;
    KnobLookAndFeel knobLookAndFeel;

    juce::Slider toneSlider, levelSlider, distSlider;
    juce::TextButton bypassButton;

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<SliderAttachment> toneAtt, levelAtt, distAtt;
    std::unique_ptr<ButtonAttachment> bypassAtt;

    bool lastActiveState = true;

    void setupKnob(juce::Slider& s, const juce::String& name);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LostDistortionEditor)
};
