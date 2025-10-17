#pragma once
#include <JuceHeader.h>
#include "MidiSynthStudioAudioProcessor.h"
#include "OscilloscopeComponent.h"

class MidiSynthStudioAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    MidiSynthStudioAudioProcessorEditor(MidiSynthStudioAudioProcessor&);
    ~MidiSynthStudioAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    MidiSynthStudioAudioProcessor& processor;

    juce::MidiKeyboardComponent keyboard;
    OscilloscopeComponent oscilloscope;

    // Custom rotary sliders
    juce::Slider gainSlider;
    juce::Slider attackSlider;
    juce::Slider releaseSlider;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> gainAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attackAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> releaseAttachment;

    void setupSlider(juce::Slider& slider, const juce::String& name, juce::Colour colour)
    {
        slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, true, 50, 20);
        slider.setColour(juce::Slider::thumbColourId, colour);
        slider.setTooltip(name);
        addAndMakeVisible(slider);
    }
};

