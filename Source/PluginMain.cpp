#include <JuceHeader.h>
#include "MidiSynthStudioAudioProcessor.h"

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MidiSynthStudioAudioProcessor();
}

