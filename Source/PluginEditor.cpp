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

    // Configuración del footswitch / bypass interactivo
    bypassButton.setButtonText("");
    bypassButton.setClickingTogglesState(true);
    addAndMakeVisible(bypassButton);

    bypassAtt = std::make_unique<ButtonAttachment>(processor.apvts, "bypass", bypassButton);

    // Al cambiar bypass, repintamos para encender o apagar el LED
    bypassButton.onClick = [this]() { repaint(); };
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
    // 1. Chasis blanco del pedal (Estética V2 Blanco y Negro)
    g.fillAll(juce::Colour(0xFFFFFFFF));

    // Bordes y detalles del chasis
    g.setColour(juce::Colour(0xFFE5E5E5));
    g.fillRect(0, 0, getWidth(), getHeight());
    g.setColour(juce::Colour(0xFFCCCCCC));
    g.drawRect(0, 0, getWidth(), getHeight(), 3.0f);

    // Panel superior
    g.setColour(juce::Colour(0xFFF9F9F9));
    g.fillRect(15, 15, getWidth() - 30, 185);
    g.setColour(juce::Colour(0xFFD0D0D0));
    g.drawRect(15, 15, getWidth() - 30, 185, 2.0f);

    // 2. LED CHECK dinámico (Se enciende si bypass está desactivado, es decir, efecto activo)
    const bool bypassOn = processor.apvts.getRawParameterValue("bypass")->load() > 0.5f;
    const bool effectActive = !bypassOn;

    g.setColour(juce::Colours::black);
    g.setFont(juce::FontOptions(13.0f, juce::Font::bold));
    g.drawFittedText("CHECK", 0, 22, getWidth(), 16, juce::Justification::centred, 1);

    float ledX = (float) getWidth() * 0.5f - 8.0f;
    float ledY = 42.0f;

    if (effectActive)
    {
        // LED encendido: Rojo brillante con brillo/halo
        g.setColour(juce::Colour(0xFFFF2222));
        g.fillEllipse(ledX, ledY, 16.0f, 16.0f);
        g.setColour(juce::Colour(0xFFFF8888));
        g.fillEllipse(ledX + 3.0f, ledY + 3.0f, 6.0f, 6.0f); // Brillo central
    }
    else
    {
        // LED apagado: Gris oscuro mate sin luz
        g.setColour(juce::Colour(0xFF444444));
        g.fillEllipse(ledX, ledY, 16.0f, 16.0f);
        g.setColour(juce::Colour(0xFF666666));
        g.drawEllipse(ledX, ledY, 16.0f, 16.0f, 1.5f);
    }

    // Etiquetas de perillas
    g.setColour(juce::Colours::black);
    g.setFont(juce::FontOptions(13.0f, juce::Font::bold));
    g.drawFittedText("TONE", 35, 175, 80, 20, juce::Justification::centred, 1);
    g.drawFittedText("LEVEL", 130, 175, 80, 20, juce::Justification::centred, 1);
    g.drawFittedText("DIST", 225, 175, 80, 20, juce::Justification::centred, 1);

    // Jack arrows
    g.setFont(juce::FontOptions(12.0f, juce::Font::bold));
    g.drawFittedText("<- OUTPUT", 25, 215, 90, 20, juce::Justification::left, 1);
    g.drawFittedText("INPUT <-", getWidth() - 115, 215, 90, 20, juce::Justification::right, 1);

    // 3. Título con la O noruega: LØST DISTORTION
    g.setFont(juce::FontOptions(28.0f, juce::Font::bold));
    g.drawFittedText("LØST", 0, 245, getWidth(), 35, juce::Justification::centred, 1);
    g.setFont(juce::FontOptions(22.0f, juce::Font::bold));
    g.drawFittedText("Distortion", 0, 278, getWidth(), 30, juce::Justification::centred, 1);

    g.setFont(juce::FontOptions(11.0f, juce::Font::bold));
    g.setColour(juce::Colour(0xFF555555));
    g.drawFittedText("V2 • LD-1", 0, 312, getWidth(), 15, juce::Justification::centred, 1);

    // 4. Footswitch / pedal de goma negro interactivo (Bypass)
    g.setColour(juce::Colour(0xFF151515));
    g.fillRoundedRectangle(30.0f, 345.0f, (float) getWidth() - 60.0f, 150.0f, 12.0f);

    // Líneas horizontales de goma
    g.setColour(juce::Colour(0xFF282828));
    for (int i = 0; i < 6; ++i)
    {
        g.fillRect(45, 360 + (i * 8), getWidth() - 90, 4);
    }

    // Placa metálica central / texto LØST AUDIO
    g.setColour(juce::Colour(0xFF1F1F1F));
    g.fillRoundedRectangle(50.0f, 415.0f, (float) getWidth() - 100.0f, 40.0f, 6.0f);
    g.setColour(juce::Colour(0xFF444444));
    g.drawRoundedRectangle(50.0f, 415.0f, (float) getWidth() - 100.0f, 40.0f, 6.0f, 1.5f);

    g.setColour(juce::Colour(0xFFDDDDDD));
    g.setFont(juce::FontOptions(14.0f, juce::Font::bold));
    g.drawFittedText("LØST AUDIO", 0, 420, getWidth(), 30, juce::Justification::centred, 1);

    // Botón / switch de stomp metálico en la parte inferior del pedal
    float btnX = (float) getWidth() * 0.5f;
    float btnY = 472.0f;

    // Base metálica del switch
    g.setColour(juce::Colour(0xFF777777));
    g.fillEllipse(btnX - 11.0f, btnY - 11.0f, 22.0f, 22.0f);
    g.setColour(juce::Colour(0xFF999999));
    g.drawEllipse(btnX - 11.0f, btnY - 11.0f, 22.0f, 22.0f, 2.0f);

    // Centro del switch
    g.setColour(effectActive ? juce::Colour(0xFFCCCCCC) : juce::Colour(0xFF444444));
    g.fillEllipse(btnX - 6.0f, btnY - 6.0f, 12.0f, 12.0f);
}

void LostDistortionEditor::resized()
{
    toneSlider.setBounds(35, 80, 80, 80);
    levelSlider.setBounds(130, 80, 80, 80);
    distSlider.setBounds(225, 80, 80, 80);

    // El botón transparente cubre toda el área del pedal para que al clickear en él funcione como bypass
    bypassButton.setBounds(30, 345, getWidth() - 60, 150);
}
