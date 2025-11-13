cmake_minimum_required(VERSION 3.15)

project(BasicReverb VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)

# Add JUCE as a subdirectory (assuming JUCE is installed or will be fetched)
# You can either:
# 1. Clone JUCE into this directory, or
# 2. Use FetchContent to download it automatically

include(FetchContent)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 7.0.12
)

FetchContent_MakeAvailable(JUCE)

# Define the plugin
juce_add_plugin(BasicReverb
    COMPANY_NAME "MyCompany"
    PLUGIN_MANUFACTURER_CODE Mcmp
    PLUGIN_CODE Brvb
    FORMATS AU VST3 Standalone
    PRODUCT_NAME "Basic Reverb")

# Add source files
target_sources(BasicReverb
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp)

# Link JUCE modules
target_compile_definitions(BasicReverb
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(BasicReverb
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)
