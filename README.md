
#MidiSynthStudio

## Overview

MidiSynthStudio is a small, fully functional software synthesizer built using JUCE. It can play MIDI notes, has a live keyboard visualization, an oscilloscope to see the audio waveform, and sliders to control gain and envelope parameters.

This project demonstrates my developing skills in audio programming, GUI design, MIDI handling, and DSP, all in a real -time, interactive application.

## Features

* MIDI playback: Play notes using a virtual keyboard or a connected MIDI device.
* Keyboard visualization: Shows keys being pressed in real time.
* Oscilloscope: Displays waveform of audio output in real time.
* Sliders for gain and envelope: Control sound properties live.
* Thread-safe architecture: Processor and GUI communicate safely using buffers.

---

## Skills Demonstrated

* C++ programming and JUCE framework.
* Digital audio processing using DSP, waveform visualization, MIDI.
* UI/UX and GUI development showed with utilities such as keyboard, sliders, oscilloscope.
* Version friendly structure.

---

## How to Run

1. Open MidiSynthStudioDEMO2.jucer in Projucer.
2. Export to Xcode.
3. Select Standalone Application as the target.
4. Press Cmd + R to build and run.
5. Play notes on the virtual keyboard or connect a MIDI device.
6. Observe waveform in the oscilloscope.
---

## Notes

* The oscilloscope and keyboard visualization are thread safe and optimized for real-time audio.
* Sliders demonstrate real time paramet er changes and GUI interaction.
---

## Potential Improvements

* More synth voices and waveform types.
* Preset management
* MIDI file playback.
* Enhance the oscilloscope with color and scaling options.
