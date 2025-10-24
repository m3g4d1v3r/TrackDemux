# MIDI Channel Router

VST3 plugin that routes stereo input to Output A (channels 1/2) or Output B (channels 3/4) via MIDI control.

## Features
- Toggle between two stereo output pairs using MIDI CC
- Configurable MIDI channel (1-16)
- GUI control and MIDI control
- Optimized for performance

## Build Instructions
1. Open TrackDemux.jucer in Projucer
2. Select your IDE (Visual Studio, Xcode, etc.)
3. Build Release configuration

## Usage
- Connect MIDI controller sending CC 0
- Select MIDI channel in plugin GUI
- Press button to toggle between Output A/B
- Or click GUI button

## Requirements
- JUCE 7.x or higher
- C++17 compiler