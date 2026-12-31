#include "PluginEditor.h"

LostDistortionEditor::LostDistortionEditor(LostDistortionProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(340, 520);

    setupKnob(toneSlider, "TONE");
    setupKnob(levelSlider, "LEVEL");
    setupKnob(distSlider, "DIST");

    toneAtt  = std::make_unique<SliderAttachment>(processor.apvts, "tone", toneSlider);
    levelAtt = std::make_unique<SliderAttachment>(processor.apvts, "level", levelSlider);
    distAtt  = std::make_unique<SliderAttachment>(processor.apvts, "dist", distSlider);

    // Botón invisible sobre el pedal para activar/desactivar bypass
    bypassButton.setAlpha(0.0f);
    bypassButton.setClickingTogglesState(true);
    addAndMakeVisible(bypassButton);

    bypassAtt = std::make_unique<ButtonAttachment>(processor.apvts, "bypass", bypassButton);

    startTimerHz(30);
}

LostDistortionEditor::~LostDistortionEditor()
{
    stopTimer();
    toneSlider.setLookAndFeel(nullptr);
    levelSlider.setLookAndFeel(nullptr);
    distSlider.setLookAndFeel(nullptr);
}

void LostDistortionEditor::timerCallback()
{
    const bool bypassOn = processor.apvts.getRawParameterValue("bypass")->load() > 0.5f;
    const bool effectActive = !bypassOn;
    if (effectActive != lastActiveState)
    {
        lastActiveState = effectActive;
        repaint();
    }
}

void LostDistortionEditor::setupKnob(juce::Slider& s, const juce::String& name)
{
    s.setLookAndFeel(&knobLookAndFeel);
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    s.setName(name);
    addAndMakeVisible(s);
}

void LostDistortionEditor::paint(juce::Graphics& g)
{
    // Fondo blanco/gris claro limpio
    g.fillAll(juce::Colour(0xFFF3F3F3));
    g.setColour(juce::Colour(0xFFC8C8C8));
    g.drawRect(0, 0, getWidth(), getHeight(), 3.0f);

    // Panel superior
    g.setColour(juce::Colour(0xFFFAFAFA));
    g.fillRect(15, 15, getWidth() - 30, 185);
    g.setColour(juce::Colour(0xFFD2D2D2));
    g.drawRect(15, 15, getWidth() - 30, 185, 2.0f);

    // LED CHECK ligado al estado real de bypass
    const bool bypassOn = processor.apvts.getRawParameterValue("bypass")->load() > 0.5f;
    const bool effectActive = !bypassOn;

    g.setColour(juce::Colours::black);
    g.setFont(juce::FontOptions(13.0f, juce::Font::bold));
    g.drawFittedText("CHECK", 0, 22, getWidth(), 16, juce::Justification::centred, 1);

    const float ledX = (float) getWidth() * 0.5f - 8.0f;
    const float ledY = 42.0f;

    if (effectActive)
    {
        g.setColour(juce::Colour(0xFFFF2222));
        g.fillEllipse(ledX, ledY, 16.0f, 16.0f);
        g.setColour(juce::Colour(0xFFFF9A9A));
        g.fillEllipse(ledX + 3.5f, ledY + 3.5f, 5.5f, 5.5f);
    }
    else
    {
        g.setColour(juce::Colour(0xFF444444));
        g.fillEllipse(ledX, ledY, 16.0f, 16.0f);
        g.setColour(juce::Colour(0xFF6A6A6A));
        g.drawEllipse(ledX, ledY, 16.0f, 16.0f, 1.5f);
    }

    // Etiquetas de perillas
    g.setColour(juce::Colours::black);
    g.setFont(juce::FontOptions(13.0f, juce::Font::bold));
    g.drawFittedText("TONE", 35, 175, 80, 20, juce::Justification::centred, 1);
    g.drawFittedText("LEVEL", 130, 175, 80, 20, juce::Justification::centred, 1);
    g.drawFittedText("DIST", 225, 175, 80, 20, juce::Justification::centred, 1);

    // Flechas I/O
    g.setFont(juce::FontOptions(12.0f, juce::Font::bold));
    g.drawFittedText("<- OUTPUT", 25, 215, 100, 20, juce::Justification::left, 1);
    g.drawFittedText("INPUT <-", getWidth() - 125, 215, 100, 20, juce::Justification::right, 1);

    // Títulos limpios sin O noruega ni V2
    g.setFont(juce::FontOptions(26.0f, juce::Font::bold));
    g.drawFittedText("LOST DISTORTION", 0, 248, getWidth(), 36, juce::Justification::centred, 1);

    g.setFont(juce::FontOptions(13.0f, juce::Font::bold));
    g.setColour(juce::Colour(0xFF444444));
    g.drawFittedText("LD-1", 0, 290, getWidth(), 20, juce::Justification::centred, 1);

    // Footswitch negro inferior
    g.setColour(juce::Colour(0xFF151515));
    g.fillRoundedRectangle(30.0f, 345.0f, (float) getWidth() - 60.0f, 150.0f, 12.0f);

    g.setColour(juce::Colour(0xFF282828));
    for (int i = 0; i < 6; ++i)
        g.fillRect(45, 360 + (i * 8), getWidth() - 90, 4);

    // Placa LOST AUDIO abajo
    g.setColour(juce::Colour(0xFF1F1F1F));
    g.fillRoundedRectangle(50.0f, 415.0f, (float) getWidth() - 100.0f, 40.0f, 6.0f);
    g.setColour(juce::Colour(0xFF444444));
    g.drawRoundedRectangle(50.0f, 415.0f, (float) getWidth() - 100.0f, 40.0f, 6.0f, 1.5f);

    g.setColour(juce::Colour(0xFFE0E0E0));
    g.setFont(juce::FontOptions(14.0f, juce::Font::bold));
    g.drawFittedText("LOST AUDIO", 0, 420, getWidth(), 30, juce::Justification::centred, 1);

    // Botón metálico inferior
    const float btnX = (float) getWidth() * 0.5f;
    const float btnY = 472.0f;
    g.setColour(juce::Colour(0xFF777777));
    g.fillEllipse(btnX - 11.0f, btnY - 11.0f, 22.0f, 22.0f);
    g.setColour(effectActive ? juce::Colour(0xFFD8D8D8) : juce::Colour(0xFF444444));
    g.fillEllipse(btnX - 6.0f, btnY - 6.0f, 12.0f, 12.0f);
}

void LostDistortionEditor::resized()
{
    toneSlider.setBounds(35, 80, 80, 80);
    levelSlider.setBounds(130, 80, 80, 80);
    distSlider.setBounds(225, 80, 80, 80);

    bypassButton.setBounds(30, 345, getWidth() - 60, 150);
}
