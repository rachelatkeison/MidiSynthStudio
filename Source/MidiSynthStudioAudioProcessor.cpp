#include "MidiSynthStudioAudioProcessor.h"
#include "MidiSynthStudioAudioProcessorEditor.h"

MidiSynthStudioAudioProcessor::MidiSynthStudioAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr)
{
    for (int i = 0; i < 8; ++i)
        synth.addVoice(new Voice());

    synth.addSound(new SynthSound());

    apvts.createAndAddParameter(std::make_unique<juce::AudioParameterFloat>("GAIN", "Gain", 0.0f, 1.0f, 0.8f));
    apvts.createAndAddParameter(std::make_unique<juce::AudioParameterFloat>("ATTACK", "Attack", 0.01f, 1.0f, 0.1f));
    apvts.createAndAddParameter(std::make_unique<juce::AudioParameterFloat>("RELEASE", "Release", 0.01f, 2.0f, 0.5f));

    apvts.state = juce::ValueTree("Params");
}

MidiSynthStudioAudioProcessor::~MidiSynthStudioAudioProcessor() {}

void MidiSynthStudioAudioProcessor::prepareToPlay(double sampleRate, int)
{
    synth.setCurrentPlaybackSampleRate(sampleRate);
}

void MidiSynthStudioAudioProcessor::releaseResources() {}

void MidiSynthStudioAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    buffer.clear();
    synth.renderNextBlock(buffer, midiMessages, 0, buffer.getNumSamples());

    // Thread-safe oscilloscope sample push
    for (int i = 0; i < buffer.getNumSamples(); ++i)
        pushOscilloscopeSample(buffer.getSample(0, i));
}

juce::AudioProcessorEditor* MidiSynthStudioAudioProcessor::createEditor()
{
    return new MidiSynthStudioAudioProcessorEditor(*this);
}

void MidiSynthStudioAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    juce::MemoryOutputStream stream(destData, true);
    apvts.state.writeToStream(stream);
}

void MidiSynthStudioAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    juce::ValueTree tree = juce::ValueTree::readFromData(data, sizeInBytes);
    if (tree.isValid())
        apvts.state = tree;
}

