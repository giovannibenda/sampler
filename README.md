# Morphology

#### Video Demo:  <https://youtu.be/ND_lb2Ony-8?si=cnf67SZFOgvee1OI>
**A 3-voice polyphonic audio sampler plugin built with C++ and the JUCE framework.**

## Overview

**Morphology** is an audio sampler plugin VST3 / AU / Standalone designed for loading custom audio files and playing them polyphonically via MIDI across the full 128 note range. It features real-time **ADSR envelope shaping**, custom embedded artwork, and full **DAW state recall** automatically remembering both envelope settings and the last loaded audio sample when reopening a project.

## Features

* **3 Voice Polyphony:** Powered by JUCE's `Synthesiser` and `SamplerVoice` classes `mNumVoices = 3`, allowing overlapping notes and chord playback.
* **Native Audio File Loader:** Supports standard uncompressed and compressed audio formats WAV, AIFF, FLAC, OGG, MP3 via `AudioFormatManager`, mapped across MIDI notes `0–127` with root pitch at Middle C `MIDI Note 60` and up to 10 seconds maximum sample length.
* **Real time ADSR Envelope:** Rotary controls for **Attack**, **Decay**, **Sustain**, and **Release** managed thread safely through `AudioProcessorValueTreeState` APVTS and atomic flags.
* **DAW Session & Sample Persistence:** Implements `getStateInformation()` and `setStateInformation()` to serialize APVTS parameters alongside the `lastOpenedFile` path in XML, automatically reloading the sample when restoring a DAW session.
* **Custom UI:** Fixed `600×300` interface featuring embedded binary artwork `LOGO_MORPHOLOGY_png` and clean rotary controls.

## Parameters

| Parameter | ID | Range | Default | Unit |
| :--- | :--- | :---: | :---: | :---: |
| **Attack** | `ATTACK` | `0.0 – 5.0` | `0.0` | Seconds (`s`) |
| **Decay** | `DECAY` | `0.0 – 3.0` | `2.0` | Seconds (`s`) |
| **Sustain** | `SUSTAIN` | `0.0 – 1.0` | `1.0` | Level (`0.0 – 1.0`) |
| **Release** | `RELEASE` | `0.0 – 5.0` | `2.0` | Seconds (`s`) |

## Project Structure

* `Morphology.jucer`: Projucer project file containing build configurations, module dependencies, and binary resources.
* `PluginProcessor.h` & `PluginProcessor.cpp`: Core DSP engine, MIDI voice allocation `juce::Synthesiser`, file loading `loadFile()`, ADSR updates, and XML state serialization.
* `PluginEditor.h` & `PluginEditor.cpp`: GUI layout, binary logo rendering, file browser trigger `File` button, and APVTS slider attachments.
* `Resources/`: Embedded visual assets `LOGO_MORPHOLOGY.png`.
* `Builds/MacOSX/`: Xcode project files for building on macOS.

## Building from Source

### Prerequisites
* **JUCE Framework** with **Projucer**
* **Xcode** on macOS or **Visual Studio** on Windows with C++17 support

### Build Steps
1. Clone this repository:
   ```bash
   git clone https://github.com/giovannibenda/sampler
   cd sampler
   ```
2. Open `Morphology.jucer` in **Projucer**.
3. Verify your local JUCE module paths if needed, then click **Save and Open in IDE** (like Xcode on macOS).
4. Select your desired target **VST3**, **AU**, or **Standalone** and build the project in Xcode.

## Usage

1. Load **Morphology** onto a MIDI Instrument track in your DAW or launch the Standalone app).
2. Click the **File** button in the top left corner to select an audio sample from your drive.
3. Play incoming MIDI notes root pitch is mapped to `C3` `MIDI 60`) and sculpt the amplitude contour using the **Attack**, **Decay**, **Sustain**, and **Release** knobs.