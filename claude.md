---
purpose: Context document for Claude agents working on the Basic Reverb plugin project
type: project-context
audience: claude-agent
last_updated: 2025-11-13
---

# Basic Reverb Plugin - Claude Context

## Project Overview

This is a minimal reverb audio plugin built with JUCE framework. The plugin is designed to be as simple as possible while providing professional VST3/AU plugin functionality.

**Plugin Formats**: VST3, AU (Audio Unit), Standalone
**Framework**: JUCE 7.0.12
**Language**: C++17
**Build System**: CMake 3.15+

## Project Structure

```
basic-reverb-plugin/
├── CMakeLists.txt              # Build configuration with JUCE fetch
├── Source/
│   ├── PluginProcessor.h       # Audio processor header
│   ├── PluginProcessor.cpp     # Audio processing logic
│   ├── PluginEditor.h          # GUI editor header
│   └── PluginEditor.cpp        # GUI implementation
├── .claude/                    # Claude-specific documentation
│   ├── architecture.md         # Architecture details
│   └── plan.md                 # Roadmap and action items
├── README.md                   # User-facing documentation
└── .gitignore                  # Git ignore rules
```

## Key Components

### PluginProcessor
- Manages audio processing and DSP
- Uses JUCE's built-in `juce::Reverb` class
- Implements `AudioProcessor` interface
- Manages parameter state via `AudioProcessorValueTreeState`

### PluginEditor
- Provides GUI with 5 rotary sliders
- Automatically syncs with parameters via `SliderAttachment`
- Simple, functional layout (500x300px)

## Build Instructions

```bash
# First-time setup
mkdir build && cd build
cmake ..

# Build
cmake --build . --config Release

# Artifacts will be in:
# build/BasicReverb_artefacts/Release/VST3/
# build/BasicReverb_artefacts/Release/AU/
# build/BasicReverb_artefacts/Release/Standalone/
```

## Parameters

All parameters are normalized 0.0 - 1.0:

| Parameter | ID | Default | Description |
|-----------|---------|---------|-------------|
| Room Size | roomSize | 0.5 | Size of reverb space |
| Damping | damping | 0.5 | High frequency absorption |
| Wet Level | wetLevel | 0.33 | Reverb signal amount |
| Dry Level | dryLevel | 0.4 | Original signal amount |
| Width | width | 1.0 | Stereo width |

## Important Technical Details

1. **JUCE Auto-Download**: CMake automatically fetches JUCE from GitHub (tag 7.0.12)
2. **Mono/Stereo Support**: Plugin handles both mono and stereo processing
3. **Parameter Management**: Uses APVTS (AudioProcessorValueTreeState) for thread-safe parameter access
4. **State Saving**: Parameters are serialized to XML for DAW session recall

## Code Conventions

- All JUCE classes use `juce::` namespace prefix
- Smart pointers (`std::unique_ptr`) for attachments
- JUCE naming conventions (camelCase for members, PascalCase for classes)
- Use `juce::ignoreUnused()` to suppress warnings

## Testing Approach

Currently no automated tests. Manual testing workflow:
1. Build the plugin
2. Load in a DAW (Logic Pro, Ableton, Reaper, etc.)
3. Test with various audio sources
4. Verify parameter automation works
5. Check state save/recall

## Common Tasks

### Adding a New Parameter
1. Add to `createParameterLayout()` in PluginProcessor.cpp
2. Add slider + label to PluginEditor.h
3. Add attachment member to PluginEditor.h
4. Initialize in PluginEditor constructor
5. Update parameter read in `processBlock()`

### Debugging
- Use JUCE's `DBG()` macro for console output
- Check CMake build errors carefully (JUCE template errors can be verbose)
- For VST3: Most DAWs cache plugin info, may need to rescan

## Known Limitations

- No preset management system
- No advanced reverb algorithms (uses JUCE's basic reverb)
- No visualization or metering
- Fixed window size (not resizable)

## Dependencies

- CMake 3.15+
- C++17 compiler (GCC 7+, Clang 5+, MSVC 2017+, AppleClang 10+)
- JUCE 7.0.12 (auto-downloaded)

## Platform Notes

- **macOS**: Requires Xcode command line tools
- **Linux**: May need to install ALSA/JACK dev packages
- **Windows**: Requires Visual Studio 2017 or newer

## References

- [JUCE Documentation](https://docs.juce.com/)
- [JUCE Reverb Class](https://docs.juce.com/master/classReverb.html)
- [JUCE CMake API](https://github.com/juce-framework/JUCE/blob/master/docs/CMake%20API.md)
