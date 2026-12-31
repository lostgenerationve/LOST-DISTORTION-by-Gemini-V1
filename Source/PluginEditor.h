// Source/PluginEditor.h
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"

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
    using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<Attachment> toneAtt, levelAtt, distAtt;

    void setupKnob(juce::Slider& s, const juce::String& name);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LostDistortionEditor)
};
