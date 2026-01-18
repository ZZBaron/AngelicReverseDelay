/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

AngelicReverseDelayAudioProcessorEditor::AngelicReverseDelayAudioProcessorEditor(AngelicReverseDelayAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(700, 500);

    // Configure Delay Time Slider
    delayTimeSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    delayTimeSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(delayTimeSlider);
    delayTimeLabel.setText("Time", juce::dontSendNotification);
    delayTimeLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(delayTimeLabel);
    delayTimeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "delayTime", delayTimeSlider);

    // Configure Feedback Slider
    feedbackSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    feedbackSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(feedbackSlider);
    feedbackLabel.setText("Feedback", juce::dontSendNotification);
    feedbackLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(feedbackLabel);
    feedbackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "feedback", feedbackSlider);

    // Configure Mix Slider
    mixSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    mixSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(mixSlider);
    mixLabel.setText("Mix", juce::dontSendNotification);
    mixLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(mixLabel);
    mixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "mix", mixSlider);

    // Configure Pitch Slider
    pitchSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    pitchSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(pitchSlider);
    pitchLabel.setText("Pitch", juce::dontSendNotification);
    pitchLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(pitchLabel);
    pitchAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "pitch", pitchSlider);

    // Configure Detune Slider
    detuneSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    detuneSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(detuneSlider);
    detuneLabel.setText("Detune", juce::dontSendNotification);
    detuneLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(detuneLabel);
    detuneAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "detune", detuneSlider);

    // Configure Cross Feedback Slider
    crossFBSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    crossFBSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(crossFBSlider);
    crossFBLabel.setText("Cross FB", juce::dontSendNotification);
    crossFBLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(crossFBLabel);
    crossFBAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "crossFB", crossFBSlider);

    // Configure L/R Offset Slider
    lrOffsetSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    lrOffsetSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(lrOffsetSlider);
    lrOffsetLabel.setText("L/R Offset", juce::dontSendNotification);
    lrOffsetLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(lrOffsetLabel);
    lrOffsetAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "lrOffset", lrOffsetSlider);

    // Configure Reverse Button
    reverseButton.setButtonText("Reverse");
    addAndMakeVisible(reverseButton);
    reverseLabel.setText("Reverse Mode", juce::dontSendNotification);
    reverseLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(reverseLabel);
    reverseAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        audioProcessor.parameters, "reverse", reverseButton);
}

AngelicReverseDelayAudioProcessorEditor::~AngelicReverseDelayAudioProcessorEditor()
{
}

void AngelicReverseDelayAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff1a1a2e));

    g.setColour(juce::Colour(0xff6a4c93));
    g.fillRoundedRectangle(10, 10, getWidth() - 20, 80, 10);

    g.setColour(juce::Colours::white);
    g.setFont(juce::Font("Arial", 36.0f, juce::Font::bold));
    g.drawText("Angelic Reverse Delay", 0, 20, getWidth(), 60,
        juce::Justification::centred);

    g.setColour(juce::Colour(0xff16213e));
    g.fillRoundedRectangle(20, 110, getWidth() - 40, 360, 10);
}

void AngelicReverseDelayAudioProcessorEditor::resized()
{
    int knobSize = 100;
    int labelHeight = 20;
    int spacing = 20;
    int startX = 40;
    int startY = 130;

    // Top row
    delayTimeLabel.setBounds(startX, startY, knobSize, labelHeight);
    delayTimeSlider.setBounds(startX, startY + labelHeight, knobSize, knobSize);

    feedbackLabel.setBounds(startX + knobSize + spacing, startY, knobSize, labelHeight);
    feedbackSlider.setBounds(startX + knobSize + spacing, startY + labelHeight, knobSize, knobSize);

    mixLabel.setBounds(startX + (knobSize + spacing) * 2, startY, knobSize, labelHeight);
    mixSlider.setBounds(startX + (knobSize + spacing) * 2, startY + labelHeight, knobSize, knobSize);

    pitchLabel.setBounds(startX + (knobSize + spacing) * 3, startY, knobSize, labelHeight);
    pitchSlider.setBounds(startX + (knobSize + spacing) * 3, startY + labelHeight, knobSize, knobSize);

    // Bottom row
    int bottomY = startY + knobSize + labelHeight + 40;

    detuneLabel.setBounds(startX, bottomY, knobSize, labelHeight);
    detuneSlider.setBounds(startX, bottomY + labelHeight, knobSize, knobSize);

    crossFBLabel.setBounds(startX + knobSize + spacing, bottomY, knobSize, labelHeight);
    crossFBSlider.setBounds(startX + knobSize + spacing, bottomY + labelHeight, knobSize, knobSize);

    lrOffsetLabel.setBounds(startX + (knobSize + spacing) * 2, bottomY, knobSize, labelHeight);
    lrOffsetSlider.setBounds(startX + (knobSize + spacing) * 2, bottomY + labelHeight, knobSize, knobSize);

    // Reverse button
    int buttonX = startX + (knobSize + spacing) * 3;
    reverseLabel.setBounds(buttonX, bottomY, knobSize, labelHeight);
    reverseButton.setBounds(buttonX + 10, bottomY + labelHeight + 30, 80, 40);
}