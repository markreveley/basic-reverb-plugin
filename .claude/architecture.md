---
purpose: Technical architecture documentation for the Basic Reverb plugin
type: architecture-documentation
audience: developers, claude-agent
last_updated: 2025-11-13
---

# Basic Reverb Plugin - Architecture

## Overview

This plugin implements a simple digital reverb effect using JUCE's built-in `juce::Reverb` class. The architecture follows JUCE's standard plugin template with clear separation between audio processing (Model) and user interface (View).

## Architecture Pattern

```
┌─────────────────────────────────────────────┐
│              DAW Host                       │
└────────────┬────────────────────────────────┘
             │
             ▼
┌─────────────────────────────────────────────┐
│      BasicReverbAudioProcessor              │
│  ┌────────────────────────────────────┐     │
│  │  AudioProcessorValueTreeState      │     │
│  │  (Parameter Management)            │     │
│  └────────┬───────────────────────────┘     │
│           │                                  │
│  ┌────────▼───────────────────────────┐     │
│  │  juce::Reverb                      │     │
│  │  (DSP Engine)                      │     │
│  └────────────────────────────────────┘     │
└────────┬────────────────────────────────────┘
         │
         ▼
┌─────────────────────────────────────────────┐
│   BasicReverbAudioProcessorEditor           │
│  ┌────────────────────────────────────┐     │
│  │  5x Sliders + Labels               │     │
│  │  (Room, Damping, Wet, Dry, Width)  │     │
│  └────────────────────────────────────┘     │
│  ┌────────────────────────────────────┐     │
│  │  SliderAttachments                 │     │
│  │  (Bidirectional Binding)           │     │
│  └────────────────────────────────────┘     │
└─────────────────────────────────────────────┘
```

## Component Breakdown

### 1. AudioProcessor (PluginProcessor.cpp/h)

**Responsibilities:**
- Audio buffer processing
- Parameter state management
- Plugin lifecycle (prepare, release)
- State serialization (save/load)

**Key Methods:**

```cpp
prepareToPlay()         // Initialize DSP at correct sample rate
processBlock()          // Real-time audio processing (called by host)
createParameterLayout() // Define all plugin parameters
getStateInformation()   // Serialize state to binary
setStateInformation()   // Deserialize state from binary
```

**Threading Model:**
- `processBlock()` runs on audio thread (MUST be real-time safe)
- Parameter changes are atomic (thread-safe via APVTS)
- GUI runs on message thread (separate from audio)

### 2. AudioProcessorValueTreeState (APVTS)

**Purpose:** Thread-safe parameter management with automatic host synchronization

**Features:**
- Atomic parameter reads/writes
- Automatic host automation support
- Undo/redo support (if host provides)
- XML serialization
- Type-safe parameter access

**Parameters Definition:**
```cpp
roomSize:  NormalisableRange<float>(0.0f, 1.0f, 0.01f), default=0.5
damping:   NormalisableRange<float>(0.0f, 1.0f, 0.01f), default=0.5
wetLevel:  NormalisableRange<float>(0.0f, 1.0f, 0.01f), default=0.33
dryLevel:  NormalisableRange<float>(0.0f, 1.0f, 0.01f), default=0.4
width:     NormalisableRange<float>(0.0f, 1.0f, 0.01f), default=1.0
```

### 3. Reverb DSP Engine

**Algorithm:** Uses JUCE's `juce::Reverb` class (Freeverb-based algorithm)

**Processing Flow:**
```
Input Buffer
    ↓
Update Reverb Parameters (from APVTS)
    ↓
Check Channel Configuration
    ↓
┌───────────────┐
│ processMono() │  or  processStereo()
└───────────────┘
    ↓
Output Buffer (wet + dry mix)
```

**Channel Handling:**
- Mono input → `processMono()`
- Stereo input → `processStereo()`
- Supports 1-2 channels only

**Reverb Parameters Mapping:**
```cpp
reverbParams.roomSize   = apvts.getRawParameterValue("roomSize")->load();
reverbParams.damping    = apvts.getRawParameterValue("damping")->load();
reverbParams.wetLevel   = apvts.getRawParameterValue("wetLevel")->load();
reverbParams.dryLevel   = apvts.getRawParameterValue("dryLevel")->load();
reverbParams.width      = apvts.getRawParameterValue("width")->load();
reverbParams.freezeMode = 0.0f;  // Not exposed to user
```

### 4. PluginEditor (PluginEditor.cpp/h)

**UI Components:**
- 5 rotary sliders (RotaryHorizontalVerticalDrag style)
- 5 labels (one per slider)
- Title text ("Basic Reverb")

**Layout:**
```
┌─────────────────────────────────────────┐
│          Basic Reverb (Title)           │
├─────────────────────────────────────────┤
│  Room    Damping   Wet     Dry   Width  │
│   ⊙        ⊙        ⊙       ⊙      ⊙    │
│  [50]     [50]     [33]    [40]   [100] │
└─────────────────────────────────────────┘
       500px x 300px window
```

**Data Binding:**
Uses `SliderAttachment` for automatic parameter synchronization:
- User moves slider → APVTS updated → Audio thread reads new value
- Host automation → APVTS updated → Slider moves automatically
- No manual synchronization code needed

### 5. Build System (CMakeLists.txt)

**Key Features:**
- Uses `FetchContent` to download JUCE 7.0.12
- Defines plugin with `juce_add_plugin()`
- Links required JUCE modules:
  - `juce::juce_audio_utils` - Base plugin infrastructure
  - `juce::juce_dsp` - DSP utilities (though Reverb is in audio_basics)

**Plugin Metadata:**
```cmake
COMPANY_NAME: "MyCompany"
PLUGIN_MANUFACTURER_CODE: Mcmp  # 4-char code for manufacturer
PLUGIN_CODE: Brvb               # 4-char unique plugin ID
FORMATS: AU VST3 Standalone
PRODUCT_NAME: "Basic Reverb"
```

## Signal Flow Diagram

```
DAW Audio Input (Stereo/Mono)
        ↓
┌───────────────────────┐
│ processBlock() called │
└───────────────────────┘
        ↓
┌───────────────────────┐
│ Clear unused channels │
└───────────────────────┘
        ↓
┌───────────────────────┐
│ Read parameters       │
│ from APVTS (atomic)   │
└───────────────────────┘
        ↓
┌───────────────────────┐
│ Update Reverb params  │
└───────────────────────┘
        ↓
    ┌───────┐
    │ Mono? │
    └───┬───┘
    Yes │ No
        │  ↓
        │  processStereo(L, R)
        ↓  ↓
    processMono(M)
        ↓
        └─→ Output to DAW
```

## Memory Management

- **Sliders & Labels:** Stack-allocated members of editor
- **Attachments:** `std::unique_ptr` (RAII pattern)
- **Reverb:** Stack-allocated, no dynamic allocation in audio path
- **APVTS:** Manages parameter storage internally

## Thread Safety

**Audio Thread (Real-Time):**
- `processBlock()` must NEVER allocate memory
- Only atomic reads from APVTS
- No locks in audio path

**Message Thread (GUI):**
- All UI operations
- Parameter changes via APVTS (thread-safe)
- Editor creation/destruction

**Synchronization:**
- APVTS handles all cross-thread communication
- No manual mutexes needed for parameters

## State Management

**Session Save:**
1. DAW calls `getStateInformation()`
2. APVTS state converted to XML
3. XML serialized to binary
4. Binary stored in DAW session

**Session Recall:**
1. DAW calls `setStateInformation(binary)`
2. Binary deserialized to XML
3. XML parsed back to APVTS
4. Parameters restored
5. GUI automatically updates via attachments

## Performance Characteristics

- **CPU Usage:** Very low (JUCE Reverb is optimized)
- **Latency:** Zero additional latency
- **Memory:** ~few KB for reverb buffers (sample-rate dependent)
- **Buffer Size:** Handles any buffer size (tested 64-2048 samples)

## Extension Points

To extend this architecture:

1. **Add Parameters:** Modify `createParameterLayout()` + add UI controls
2. **Different Reverb:** Replace `juce::Reverb` with custom DSP
3. **Presets:** Add preset management to APVTS
4. **Metering:** Add `AudioVisualiserComponent` to editor
5. **Advanced UI:** Use `LookAndFeel` for custom styling

## Design Principles

1. **Simplicity:** Minimal code, maximum clarity
2. **JUCE Conventions:** Follow framework patterns
3. **Thread Safety:** APVTS handles all synchronization
4. **Separation of Concerns:** DSP separate from UI
5. **No Over-Engineering:** Use JUCE's built-in components where possible
