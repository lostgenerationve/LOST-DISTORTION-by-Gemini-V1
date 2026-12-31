#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"

// LookAndFeel personalizado para que las perillas giren visiblemente
class KnobLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider& slider) override
    {
        auto radius = (float) juce::jmin(width / 2, height / 2) - 4.0f;
        auto centreX = (float) x + (float) width * 0.5f;
        auto centreY = (float) y + (float) height * 0.5f;
        auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

        // Cuerpo negro de la perilla
        g.setColour(juce::Colour(0xFF161616));
        g.fillEllipse(centreX - radius, centreY - radius, radius * 2.0f, radius * 2.0f);
        g.setColour(juce::Colour(0xFF2A2A2A));
        g.drawEllipse(centreX - radius, centreY - radius, radius * 2.0f, radius * 2.0f, 2.0f);

        // Tapa central de metal plateado/aluminio
        float innerRadius = radius * 0.65f;
        g.setColour(juce::Colour(0xFFDCDCDC));
        g.fillEllipse(centreX - innerRadius, centreY - innerRadius, innerRadius * 2.0f, innerRadius * 2.0f);

        // Indicador de posición (línea blanca que gira)
        g.setColour(juce::Colours::white);
        juce::Path p;
        p.addRectangle(-1.5f, -radius, 3.0f, radius * 0.45f);
        p.applyTransform(juce::AffineTransform::rotation(angle).translated(centreX, centreY));
        g.fillPath(p);
    }
};

class LostDistortionEditor : public juce::AudioProcessorEditor
{
public:
    explicit LostDistortionEditor(LostDistortionProcessor&);
    ~LostDistortionEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    LostDistortionProcessor& processor;

    juce::Slider toneSlider, levelSlider, distSlider;
    juce::TextButton bypassButton; // El pedal footswitch de encendido/apagado

    KnobLookAndFeel knobLookAndFeel;

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<SliderAttachment> toneAtt, levelAtt, distAtt;
    std::unique_ptr<ButtonAttachment> bypassAtt;

    void setupKnob(juce::Slider& s, const juce::String& name);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LostDistortionEditor)
};
