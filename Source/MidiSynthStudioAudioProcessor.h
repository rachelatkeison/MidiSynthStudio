#pragma once
#include <JuceHeader.h>
#include "Voice.h"
#include "SynthSound.h"
#include <array>
#include <atomic>

class MidiSynthStudioAudioProcessor : public juce::AudioProcessor
{
public:
    MidiSynthStudioAudioProcessor();
    ~MidiSynthStudioAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "MidiSynthStudio"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::MidiKeyboardState& getKeyboardState() { return keyboardState; }
    juce::AudioProcessorValueTreeState apvts;

    // ===== Thread-safe oscilloscope buffer =====
    void pushOscilloscopeSample(float sample)
    {
        oscBuffer[writeIndex % oscBuffer.size()] = sample;
        writeIndex++;
    }

    std::array<float, 2048> getOscilloscopeBuffer() const
    {
        return oscBuffer;
    }

private:
    juce::Synthesiser synth;
    juce::MidiKeyboardState keyboardState;

    std::array<float, 2048> oscBuffer{};
    std::atomic<int> writeIndex{0};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MidiSynthStudioAudioProcessor)
};

