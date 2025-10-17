#pragma once
#include <JuceHeader.h>

class OscilloscopeComponent : public juce::Component,
                              private juce::Timer
{
public:
    OscilloscopeComponent()
    {
        setOpaque(true);
        buffer.setSize(1, 512);
        startTimerHz(60); // 60 FPS
    }

    void pushSample(float sample)
    {
        buffer.setSample(0, writeIndex, sample);
        writeIndex = (writeIndex + 1) % buffer.getNumSamples();
    }

    void setSampleRate(double rate) { sampleRate = rate; }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colours::black);
        g.setColour(juce::Colours::darkgrey);

        // Draw grid
        auto w = getWidth();
        auto h = getHeight();
        for (int i = 1; i < 10; ++i)
        {
            g.drawLine(0.f, i * h / 10.f, (float)w, i * h / 10.f);
            g.drawLine(i * w / 10.f, 0.f, i * w / 10.f, (float)h);
        }

        // Draw waveform
        g.setColour(juce::Colours::limegreen);
        juce::Path path;
        int numSamples = buffer.getNumSamples();
        for (int i = 0; i < numSamples; ++i)
        {
            auto sample = buffer.getSample(0, (writeIndex + i) % numSamples);
            auto x = juce::jmap<float>(i, 0, numSamples - 1, 0, w);
            auto y = juce::jmap<float>(sample, -1.f, 1.f, (float)h, 0.f);
            if (i == 0) path.startNewSubPath(x, y);
            else path.lineTo(x, y);
        }
        g.strokePath(path, juce::PathStrokeType(2.f));
    }

private:
    void timerCallback() override { repaint(); }

    juce::AudioBuffer<float> buffer;
    int writeIndex = 0;
    double sampleRate = 44100.0;
};

