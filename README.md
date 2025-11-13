# Basic Reverb Plugin

A simple reverb VST/AU plugin built with JUCE.

## Features

- Room Size control
- Damping control
- Wet/Dry mix controls
- Stereo width control
- VST3, AU, and Standalone formats

## Building

### Prerequisites

- CMake 3.15 or higher
- A C++17 compatible compiler
- JUCE will be automatically downloaded during the build process

### Build Instructions

```bash
# Create a build directory
mkdir build
cd build

# Configure the project
cmake ..

# Build the plugin
cmake --build .

# For a release build
cmake --build . --config Release
```

### Installation

After building, the plugin files will be in:
- **VST3**: `build/BasicReverb_artefacts/Release/VST3/`
- **AU**: `build/BasicReverb_artefacts/Release/AU/`
- **Standalone**: `build/BasicReverb_artefacts/Release/Standalone/`

Copy the plugin to your system's plugin folder:
- **macOS VST3**: `~/Library/Audio/Plug-Ins/VST3/`
- **macOS AU**: `~/Library/Audio/Plug-Ins/Components/`
- **Linux VST3**: `~/.vst3/`
- **Windows VST3**: `C:\Program Files\Common Files\VST3\`

## Parameters

- **Room Size**: Controls the size of the reverb space (0.0 - 1.0)
- **Damping**: Controls high-frequency damping (0.0 - 1.0)
- **Wet Level**: Controls the amount of reverb signal (0.0 - 1.0)
- **Dry Level**: Controls the amount of original signal (0.0 - 1.0)
- **Width**: Controls the stereo width of the reverb (0.0 - 1.0)

## License

This is a basic example project. Feel free to use and modify as needed.
