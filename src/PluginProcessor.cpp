#include "PluginProcessor.h"
#include <cmath>

juce::AudioProcessorValueTreeState::ParameterLayout HiLyftProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "haze", 1 },
        "Haze",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f),
        1.0f
    ));

    return layout;
}

HiLyftProcessor::HiLyftProcessor()
    : AudioProcessor(BusesProperties()
          .withInput("Input", juce::AudioChannelSet::stereo(), true)
          .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "Parameters", createParameterLayout())
{
    hazeParam = apvts.getRawParameterValue("haze");
    lowPassFilter.setType(juce::dsp::StateVariableTPTFilterType::lowpass);
}

void HiLyftProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate > 0.0 ? sampleRate : 44100.0;

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = currentSampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(juce::jmax(1, samplesPerBlock));
    spec.numChannels = static_cast<juce::uint32>(juce::jmax(1, getTotalNumOutputChannels()));

    lowPassFilter.prepare(spec);
    lowPassFilter.reset();
}

void HiLyftProcessor::releaseResources()
{
    lowPassFilter.reset();
}

void HiLyftProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int totalNumInputChannels = getTotalNumInputChannels();
    const int totalNumOutputChannels = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();

    for (int i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, numSamples);

    if (numSamples == 0)
        return;

    // Map haze [0..1] exponentially from ~400 Hz (dark/foggy) to ~18,000 Hz (open)
    const float haze = hazeParam != nullptr ? juce::jlimit(0.0f, 1.0f, hazeParam->load()) : 1.0f;
    const float minCutoff = 400.0f;
    const float maxCutoff = 18000.0f;
    const float cutoffHz = minCutoff * std::pow(maxCutoff / minCutoff, haze);

    lowPassFilter.setCutoffFrequency(cutoffHz);

    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    lowPassFilter.process(context);
}

juce::AudioProcessorEditor* HiLyftProcessor::createEditor()
{
    return new juce::GenericAudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new HiLyftProcessor();
}
