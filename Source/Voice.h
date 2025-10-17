#pragma once
#include <JuceHeader.h>
#include "SynthSound.h"

class Voice : public juce::SynthesiserVoice
{
public:
    bool canPlaySound(juce::SynthesiserSound* sound) override
    {
        return dynamic_cast<SynthSound*>(sound) != nullptr;
    }

    void startNote(int midiNoteNumber, float velocity, juce::SynthesiserSound*,
                   int /*currentPitchWheelPosition*/) override
    {
        level = velocity;
        currentAngle = 0.0;
        angleDelta = juce::MathConstants<double>::twoPi * juce::MidiMessage::getMidiNoteInHertz(midiNoteNumber) / getSampleRate();
    }

    void stopNote(float /*velocity*/, bool allowTailOff) override
    {
        clearCurrentNote();
    }

    void pitchWheelMoved(int) override {}
    void controllerMoved(int, int) override {}

    void renderNextBlock(juce::AudioBuffer<float>& outputBuffer, int startSample, int numSamples) override
    {
        for (int sample = 0; sample < numSamples; ++sample)
        {
            auto currentSample = (float)(std::sin(currentAngle) * level);
            currentAngle += angleDelta;

            for (int channel = 0; channel < outputBuffer.getNumChannels(); ++channel)
                outputBuffer.addSample(channel, startSample + sample, currentSample);
        }
    }

private:
    double currentAngle = 0.0;
    double angleDelta = 0.0;
    float level = 0.0f;
};

