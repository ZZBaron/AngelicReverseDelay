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
    setSize(700, 650);

    delayTimeSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    delayTimeSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(delayTimeSlider);
    delayTimeLabel.setText("Time", juce::dontSendNotification);
    delayTimeLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(delayTimeLabel);
    delayTimeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "delayTime", delayTimeSlider);

    feedbackSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    feedbackSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(feedbackSlider);
    feedbackLabel.setText("Feedback", juce::dontSendNotification);
    feedbackLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(feedbackLabel);
    feedbackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "feedback", feedbackSlider);

    mixSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    mixSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(mixSlider);
    mixLabel.setText("Mix", juce::dontSendNotification);
    mixLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(mixLabel);
    mixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "mix", mixSlider);

    pitchSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    pitchSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(pitchSlider);
    pitchLabel.setText("Pitch", juce::dontSendNotification);
    pitchLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(pitchLabel);
    pitchAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "pitch", pitchSlider);

    detuneSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    detuneSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(detuneSlider);
    detuneLabel.setText("Detune", juce::dontSendNotification);
    detuneLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(detuneLabel);
    detuneAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "detune", detuneSlider);

    crossFBSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    crossFBSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(crossFBSlider);
    crossFBLabel.setText("Cross FB", juce::dontSendNotification);
    crossFBLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(crossFBLabel);
    crossFBAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "crossFB", crossFBSlider);

    lrOffsetSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    lrOffsetSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(lrOffsetSlider);
    lrOffsetLabel.setText("L/R Offset", juce::dontSendNotification);
    lrOffsetLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(lrOffsetLabel);
    lrOffsetAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "lrOffset", lrOffsetSlider);

    overlapSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    overlapSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    overlapSlider.setTextValueSuffix("%");
    addAndMakeVisible(overlapSlider);
    overlapLabel.setText("Overlap", juce::dontSendNotification);
    overlapLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(overlapLabel);
    overlapAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "overlap", overlapSlider);

    windowTypeCombo.addItem("Hann", 1);
    windowTypeCombo.addItem("Root-Hann", 2);
    windowTypeCombo.addItem("Tukey", 3);
    addAndMakeVisible(windowTypeCombo);
    windowTypeLabel.setText("Window Type", juce::dontSendNotification);
    windowTypeLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(windowTypeLabel);
    windowTypeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        audioProcessor.parameters, "windowType", windowTypeCombo);

    // Configure Overlap Info Label
    overlapInfoLabel.setJustificationType(juce::Justification::centred);
    overlapInfoLabel.setFont(juce::Font(11.0f));
    overlapInfoLabel.setColour(juce::Label::textColourId, juce::Colour(0xffcccccc));
    addAndMakeVisible(overlapInfoLabel);

    // Configure Reverse Button
    reverseButton.setButtonText("Reverse");
    addAndMakeVisible(reverseButton);
    reverseLabel.setText("Reverse Mode", juce::dontSendNotification);
    reverseLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(reverseLabel);
    reverseAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        audioProcessor.parameters, "reverse", reverseButton);

    startTimerHz(30);
}

AngelicReverseDelayAudioProcessorEditor::~AngelicReverseDelayAudioProcessorEditor()
{
    stopTimer();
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
    g.fillRoundedRectangle(20, 110, getWidth() - 40, 510, 10);
}

void AngelicReverseDelayAudioProcessorEditor::resized()
{
    int knobSize = 100;
    int labelHeight = 20;
    int spacing = 20;
    int startX = 40;
    int startY = 130;

    // Row 1: Main controls
    delayTimeLabel.setBounds(startX, startY, knobSize, labelHeight);
    delayTimeSlider.setBounds(startX, startY + labelHeight, knobSize, knobSize);

    feedbackLabel.setBounds(startX + knobSize + spacing, startY, knobSize, labelHeight);
    feedbackSlider.setBounds(startX + knobSize + spacing, startY + labelHeight, knobSize, knobSize);

    mixLabel.setBounds(startX + (knobSize + spacing) * 2, startY, knobSize, labelHeight);
    mixSlider.setBounds(startX + (knobSize + spacing) * 2, startY + labelHeight, knobSize, knobSize);

    pitchLabel.setBounds(startX + (knobSize + spacing) * 3, startY, knobSize, labelHeight);
    pitchSlider.setBounds(startX + (knobSize + spacing) * 3, startY + labelHeight, knobSize, knobSize);

    // Row 2: Modulation and stereo controls
    int row2Y = startY + knobSize + labelHeight + 40;

    detuneLabel.setBounds(startX, row2Y, knobSize, labelHeight);
    detuneSlider.setBounds(startX, row2Y + labelHeight, knobSize, knobSize);

    crossFBLabel.setBounds(startX + knobSize + spacing, row2Y, knobSize, labelHeight);
    crossFBSlider.setBounds(startX + knobSize + spacing, row2Y + labelHeight, knobSize, knobSize);

    lrOffsetLabel.setBounds(startX + (knobSize + spacing) * 2, row2Y, knobSize, labelHeight);
    lrOffsetSlider.setBounds(startX + (knobSize + spacing) * 2, row2Y + labelHeight, knobSize, knobSize);

    // Reverse button
    int buttonX = startX + (knobSize + spacing) * 3;
    reverseLabel.setBounds(buttonX, row2Y, knobSize, labelHeight);
    reverseButton.setBounds(buttonX + 10, row2Y + labelHeight + 30, 80, 40);

    // Row 3: Granular controls (only visible in reverse mode)
    int row3Y = row2Y + knobSize + labelHeight + 50;
    
    overlapLabel.setBounds(startX, row3Y, knobSize, labelHeight);
    overlapSlider.setBounds(startX, row3Y + labelHeight, knobSize, knobSize);
    
    // Window type combo box
    int comboX = startX + knobSize + spacing;
    windowTypeLabel.setBounds(comboX, row3Y, 120, labelHeight);
    windowTypeCombo.setBounds(comboX, row3Y + labelHeight + 35, 120, 30);
    
    // Info label showing grain details
    overlapInfoLabel.setBounds(comboX + 130, row3Y + labelHeight, 250, 70);
}

void AngelicReverseDelayAudioProcessorEditor::timerCallback()
{
    auto reverseParam = audioProcessor.parameters.getRawParameterValue("reverse");
    bool isReverse = reverseParam->load() > 0.5f;

    overlapSlider.setVisible(isReverse);
    overlapLabel.setVisible(isReverse);
    windowTypeCombo.setVisible(isReverse);
    windowTypeLabel.setVisible(isReverse);
    overlapInfoLabel.setVisible(isReverse);

    // Update info label
    if (isReverse)
    {
        auto overlapParam = audioProcessor.parameters.getRawParameterValue("overlap");
        auto windowTypeParam = audioProcessor.parameters.getRawParameterValue("windowType");
        
        float overlapPercent = overlapParam->load();
        int windowType = static_cast<int>(windowTypeParam->load());
        
        overlapInfoLabel.setText(getGrainInfoText(overlapPercent, windowType), 
                                  juce::dontSendNotification);
    }
}

juce::String AngelicReverseDelayAudioProcessorEditor::getGrainInfoText(float overlapPercent, int windowType)
{
    int typicalGrains = 0;
    juce::String quality;
    juce::String windowName;
    juce::String colaStatus;
    
    switch (windowType)
    {
        case 0: windowName = "Hann"; break;
        case 1: windowName = "Root-Hann"; break;
        case 2: windowName = "Tukey"; break;
        default: windowName = "Unknown"; break;
    }
    
    // Determine grain count and quality
    if (overlapPercent <= 50.0f)
    {
        typicalGrains = 2;
        quality = "Efficient";
        colaStatus = (windowType == 1) ? "Perfect COLA" : "Good COLA";
    }
    else if (overlapPercent <= 62.5f)
    {
        typicalGrains = 3;
        quality = "Good";
        colaStatus = (windowType == 0) ? "Good COLA" : "Fair COLA";
    }
    else if (overlapPercent <= 75.0f)
    {
        typicalGrains = 4;
        quality = "Smooth";
        colaStatus = (windowType == 0) ? "Excellent COLA" : "Good COLA";
    }
    else  // 87.5%
    {
        typicalGrains = 8;
        quality = "Ultra-Smooth";
        colaStatus = (windowType == 0) ? "Excellent COLA" : "Good COLA";
    }
    
    juce::String text;
    text << "Active Grains: " << typicalGrains << "\n";
    text << "Quality: " << quality << "\n";
    text << "Window: " << windowName << "\n";
    text << colaStatus;
    
    return text;
}