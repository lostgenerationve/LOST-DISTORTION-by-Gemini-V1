#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

LostDistortionProcessor::LostDistortionProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "PARAMS", createParams())
{
    distParam = apvts.getRawParameterValue("dist");
    toneParam = apvts.getRawParameterValue("tone");
    levelParam = apvts.getRawParameterValue("level");
    bypassParam = apvts.getRawParameterValue("bypass");
}

juce::AudioProcessorValueTreeState::ParameterLayout LostDistortionProcessor::createParams()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    params.push_back(std::make_unique<juce::AudioParameterFloat>("dist", "DIST", 0.0f, 1.0f, 0.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("tone", "TONE", 0.0f, 1.0f, 0.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("level", "LEVEL", 0.0f, 1.0f, 0.7f));
    params.push_back(std::make_unique<juce::AudioParameterBool>("bypass", "BYPASS", false));
    return { params.begin(), params.end() };
}

bool LostDistortionProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    auto mainIn = layouts.getMainInputChannelSet();
    auto mainOut = layouts.getMainOutputChannelSet();
    if (mainIn != mainOut) return false;
    return mainIn == juce::AudioChannelSet::mono() || mainIn == juce::AudioChannelSet::stereo();
}

void LostDistortionProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    oversampling = std::make_unique<juce::dsp::Oversampling<float>>(
        (size_t) juce::jmax(1, getTotalNumInputChannels()), 2,
        juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true);
    oversampling->initProcessing((size_t) samplesPerBlock);

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = (juce::uint32) samplesPerBlock;
    spec.numChannels = (juce::uint32) juce::jmax(1, getTotalNumInputChannels());

    toneFilter.reset();
    toneFilter.setType(juce::dsp::StateVariableTPTFilterType::lowpass);
    toneFilter.prepare(spec);
}

void LostDistortionProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const bool isBypassed = bypassParam ? (bypassParam->load() > 0.5f) : false;
    if (isBypassed)
        return; // Pasa la señal completamente limpia si está en BYPASS

    const float dist = distParam ? distParam->load() : 0.5f;
    const float tone = toneParam ? toneParam->load() : 0.5f;
    const float level = levelParam ? levelParam->load() : 0.7f;

    const float drive = 1.0f + dist * 24.0f;
    const float cutoff = 450.0f * std::pow(18.0f, tone);
    toneFilter.setCutoffFrequency(cutoff);

    juce::dsp::AudioBlock<float> block(buffer);
    auto osBlock = oversampling->processSamplesUp(block);

    for (size_t ch = 0; ch < osBlock.getNumChannels(); ++ch)
    {
        auto* data = osBlock.getChannelPointer(ch);
        for (size_t i = 0; i < osBlock.getNumSamples(); ++i)
        {
            float x = data[i] * drive;
            // Clipping asimétrico estilo DS-1
            float y = (x >= 0.0f) ? std::tanh(x * 1.15f) : std::tanh(x * 0.85f) * 0.92f;
            data[i] = y;
        }
    }

    oversampling->processSamplesDown(block);

    juce::dsp::ProcessContextReplacing<float> ctx(block);
    toneFilter.process(ctx);

    const float gain = juce::Decibels::decibelsToGain(juce::jmap(level, 0.0f, 1.0f, -24.0f, 6.0f));
    buffer.applyGain(gain);
}

void LostDistortionProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void LostDistortionProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    auto xml = getXmlFromBinary(data, sizeInBytes);
    if (xml && xml->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessorEditor* LostDistortionProcessor::createEditor()
{
    return new LostDistortionEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new LostDistortionProcessor();
}
