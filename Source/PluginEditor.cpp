#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
BasicReverbAudioProcessorEditor::BasicReverbAudioProcessorEditor (BasicReverbAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // Room Size
    roomSizeSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    roomSizeSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(roomSizeSlider);
    roomSizeLabel.setText("Room Size", juce::dontSendNotification);
    roomSizeLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(roomSizeLabel);
    roomSizeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "roomSize", roomSizeSlider);

    // Damping
    dampingSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    dampingSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(dampingSlider);
    dampingLabel.setText("Damping", juce::dontSendNotification);
    dampingLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(dampingLabel);
    dampingAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "damping", dampingSlider);

    // Wet Level
    wetLevelSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    wetLevelSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(wetLevelSlider);
    wetLevelLabel.setText("Wet", juce::dontSendNotification);
    wetLevelLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(wetLevelLabel);
    wetLevelAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "wetLevel", wetLevelSlider);

    // Dry Level
    dryLevelSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    dryLevelSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(dryLevelSlider);
    dryLevelLabel.setText("Dry", juce::dontSendNotification);
    dryLevelLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(dryLevelLabel);
    dryLevelAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "dryLevel", dryLevelSlider);

    // Width
    widthSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    widthSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(widthSlider);
    widthLabel.setText("Width", juce::dontSendNotification);
    widthLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(widthLabel);
    widthAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "width", widthSlider);

    setSize (500, 300);
}

BasicReverbAudioProcessorEditor::~BasicReverbAudioProcessorEditor()
{
}

//==============================================================================
void BasicReverbAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (24.0f);
    g.drawFittedText ("Basic Reverb", getLocalBounds().removeFromTop(40), juce::Justification::centred, 1);
}

void BasicReverbAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds();
    bounds.removeFromTop(50); // Space for title

    auto sliderWidth = 90;
    auto sliderHeight = 120;
    auto labelHeight = 20;

    auto y = bounds.getY() + 20;
    auto spacing = (bounds.getWidth() - (sliderWidth * 5)) / 6;

    // First row
    auto x = spacing;

    roomSizeLabel.setBounds(x, y, sliderWidth, labelHeight);
    roomSizeSlider.setBounds(x, y + labelHeight, sliderWidth, sliderHeight);

    x += sliderWidth + spacing;
    dampingLabel.setBounds(x, y, sliderWidth, labelHeight);
    dampingSlider.setBounds(x, y + labelHeight, sliderWidth, sliderHeight);

    x += sliderWidth + spacing;
    wetLevelLabel.setBounds(x, y, sliderWidth, labelHeight);
    wetLevelSlider.setBounds(x, y + labelHeight, sliderWidth, sliderHeight);

    x += sliderWidth + spacing;
    dryLevelLabel.setBounds(x, y, sliderWidth, labelHeight);
    dryLevelSlider.setBounds(x, y + labelHeight, sliderWidth, sliderHeight);

    x += sliderWidth + spacing;
    widthLabel.setBounds(x, y, sliderWidth, labelHeight);
    widthSlider.setBounds(x, y + labelHeight, sliderWidth, sliderHeight);
}
