#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
BasicReverbAudioProcessor::BasicReverbAudioProcessor()
    : AudioProcessor (BusesProperties()
                     .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                     .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "Parameters", createParameterLayout())
{
}

BasicReverbAudioProcessor::~BasicReverbAudioProcessor()
{
}

//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout BasicReverbAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "roomSize",
        "Room Size",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        0.5f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "damping",
        "Damping",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        0.5f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "wetLevel",
        "Wet Level",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        0.33f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "dryLevel",
        "Dry Level",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        0.4f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "width",
        "Width",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        1.0f));

    return layout;
}

//==============================================================================
const juce::String BasicReverbAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool BasicReverbAudioProcessor::acceptsMidi() const
{
    return false;
}

bool BasicReverbAudioProcessor::producesMidi() const
{
    return false;
}

int BasicReverbAudioProcessor::getNumPrograms()
{
    return 1;
}

int BasicReverbAudioProcessor::getCurrentProgram()
{
    return 0;
}

void BasicReverbAudioProcessor::setCurrentProgram (int index)
{
    juce::ignoreUnused (index);
}

const juce::String BasicReverbAudioProcessor::getProgramName (int index)
{
    juce::ignoreUnused (index);
    return {};
}

void BasicReverbAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
    juce::ignoreUnused (index, newName);
}

//==============================================================================
void BasicReverbAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused (samplesPerBlock);

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = samplesPerBlock;
    spec.numChannels = getTotalNumOutputChannels();

    reverb.setSampleRate(sampleRate);
}

void BasicReverbAudioProcessor::releaseResources()
{
    reverb.reset();
}

bool BasicReverbAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;

    return true;
}

void BasicReverbAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);

    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // Update reverb parameters from APVTS
    reverbParams.roomSize   = apvts.getRawParameterValue("roomSize")->load();
    reverbParams.damping    = apvts.getRawParameterValue("damping")->load();
    reverbParams.wetLevel   = apvts.getRawParameterValue("wetLevel")->load();
    reverbParams.dryLevel   = apvts.getRawParameterValue("dryLevel")->load();
    reverbParams.width      = apvts.getRawParameterValue("width")->load();
    reverbParams.freezeMode = 0.0f;

    reverb.setParameters(reverbParams);

    // Process the reverb
    if (totalNumInputChannels == 1)
    {
        reverb.processMono(buffer.getWritePointer(0), buffer.getNumSamples());
    }
    else if (totalNumInputChannels == 2)
    {
        reverb.processStereo(buffer.getWritePointer(0), buffer.getWritePointer(1), buffer.getNumSamples());
    }
}

//==============================================================================
bool BasicReverbAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* BasicReverbAudioProcessor::createEditor()
{
    return new BasicReverbAudioProcessorEditor (*this);
}

//==============================================================================
void BasicReverbAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void BasicReverbAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));

    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

//==============================================================================
// This creates new instances of the plugin
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new BasicReverbAudioProcessor();
}
