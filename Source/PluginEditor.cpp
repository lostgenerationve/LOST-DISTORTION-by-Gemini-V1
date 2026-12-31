// Source/PluginEditor.cpp
#include "PluginEditor.h"

LostDistortionEditor::LostDistortionEditor(LostDistortionProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(340, 520);

    setupKnob(toneSlider, "TONE");
    setupKnob(levelSlider, "LEVEL");
    setupKnob(distSlider, "DIST");

    toneAtt  = std::make_unique<Attachment>(processor.apvts, "tone", toneSlider);
    levelAtt = std::make_unique<Attachment>(processor.apvts, "level", levelSlider);
    distAtt  = std::make_unique<Attachment>(processor.apvts, "dist", distSlider);
}

void LostDistortionEditor::setupKnob(juce::Slider& s, const juce::String& name)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    s.setName(name);
    addAndMakeVisible(s);
}

void LostDistortionEditor::paint(juce::Graphics& g)
{
    // Cuerpo naranja del pedal
    g.fillAll(juce::Colour(0xFFFF6A00));

    // Placa inferior negra (footswitch visual)
    g.setColour(juce::Colour(0xFF181818));
    g.fillRoundedRectangle(32.0f, 360.0f, (float) getWidth() - 64.0f, 125.0f, 10.0f);

    // LED rojo superior
    g.setColour(juce::Colours::red);
    g.fillEllipse((float) getWidth() * 0.5f - 7.0f, 38.0f, 14.0f, 14.0f);

    // Títulos
    g.setColour(juce::Colours::black);
    g.setFont(juce::FontOptions(14.0f, juce::Font::bold));
    g.drawFittedText("CHECK", 0, 18, getWidth(), 18, juce::Justification::centred, 1);

    g.setFont(juce::FontOptions(28.0f, juce::Font::bold));
    g.drawFittedText("LOST DISTORTION", 0, 275, getWidth(), 36, juce::Justification::centred, 1);

    g.setFont(juce::FontOptions(13.0f, juce::Font::bold));
    g.drawFittedText("TONE", 25, 195, 110, 20, juce::Justification::centred, 1);
    g.drawFittedText("LEVEL", 115, 235, 110, 20, juce::Justification::centred, 1);
    g.drawFittedText("DIST", 205, 195, 110, 20, juce::Justification::centred, 1);

    // Perillas negras con centro plateado
    auto drawCap = [&](juce::Slider& s) {
        auto b = s.getBounds().toFloat();
        g.setColour(juce::Colour(0xFF1B1B1B));
        g.fillEllipse(b);
        g.setColour(juce::Colour(0xFFD6D6D6));
        g.fillEllipse(b.reduced(b.getWidth() * 0.24f));
    };
    drawCap(toneSlider);
    drawCap(levelSlider);
    drawCap(distSlider);
}

void LostDistortionEditor::resized()
{
    toneSlider.setBounds(35, 105, 90, 90);
    levelSlider.setBounds(125, 145, 90, 90);
    distSlider.setBounds(215, 105, 90, 90);
}
