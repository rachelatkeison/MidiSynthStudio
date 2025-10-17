#include "MidiSynthStudioAudioProcessorEditor.h"

MidiSynthStudioAudioProcessorEditor::MidiSynthStudioAudioProcessorEditor(MidiSynthStudioAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p),
      keyboard(processor.getKeyboardState(), juce::MidiKeyboardComponent::horizontalKeyboard)
{
    // Make visible
    addAndMakeVisible(keyboard);
    addAndMakeVisible(oscilloscope);

    // Setup sliders
    setupSlider(gainSlider, "Gain", juce::Colours::orange);
    setupSlider(attackSlider, "Attack", juce::Colours::yellow);
    setupSlider(releaseSlider, "Release", juce::Colours::red);

    // Attach sliders to processor's APVTS
    gainAttachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(processor.apvts, "GAIN", gainSlider));
    attackAttachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(processor.apvts, "ATTACK", attackSlider));
    releaseAttachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(processor.apvts, "RELEASE", releaseSlider));

    // Set initial size
    setSize(900, 500);
}

MidiSynthStudioAudioProcessorEditor::~MidiSynthStudioAudioProcessorEditor() {}

void MidiSynthStudioAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::darkgrey);
}

void MidiSynthStudioAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();
    auto keyboardHeight = 80;
    auto sliderHeight = 100;

    keyboard.setBounds(area.removeFromBottom(keyboardHeight));
    oscilloscope.setBounds(area.removeFromTop(area.getHeight() - sliderHeight));

    auto sliderArea = area;
    int sliderWidth = sliderArea.getWidth() / 3;

    gainSlider.setBounds(sliderArea.removeFromLeft(sliderWidth).reduced(10));
    attackSlider.setBounds(sliderArea.removeFromLeft(sliderWidth).reduced(10));
    releaseSlider.setBounds(sliderArea.reduced(10));
}

