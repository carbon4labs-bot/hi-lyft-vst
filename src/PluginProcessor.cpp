#include "PluginProcessor.h"

HiLyftProcessor::HiLyftProcessor()
    : AudioProcessor(BusesProperties()
          .withInput("Input", juce::AudioChannelSet::stereo(), true)
          .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
}

void HiLyftProcessor::prepareToPlay(double, int) {}
void HiLyftProcessor::releaseResources() {}

void HiLyftProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    for (int i = getTotalNumInputChannels(); i < getTotalNumOutputChannels(); ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    // Clean pass-through for v0.1 build check.
    // Next: we add the vocal pitch warble, low-pass filter, and reverb here.
}

juce::AudioProcessorEditor* HiLyftProcessor::createEditor()
{
    return new juce::GenericAudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new HiLyftProcessor();
}
