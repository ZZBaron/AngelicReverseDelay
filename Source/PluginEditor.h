/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class AngelicReverseDelayAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    AngelicReverseDelayAudioProcessorEditor(AngelicReverseDelayAudioProcessor&);
    ~AngelicReverseDelayAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    AngelicReverseDelayAudioProcessor& audioProcessor;

    juce::Slider delayTimeSlider;
    juce::Slider feedbackSlider;
    juce::Slider mixSlider;
    juce::Slider pitchSlider;
    juce::Slider detuneSlider;
    juce::Slider crossFBSlider;
    juce::Slider lrOffsetSlider;
    
    juce::ToggleButton reverseButton;

    juce::Label delayTimeLabel;
    juce::Label feedbackLabel;
    juce::Label mixLabel;
    juce::Label pitchLabel;
    juce::Label detuneLabel;
    juce::Label crossFBLabel;
    juce::Label lrOffsetLabel;
    juce::Label reverseLabel;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> delayTimeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> feedbackAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> pitchAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> detuneAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> crossFBAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> lrOffsetAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> reverseAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AngelicReverseDelayAudioProcessorEditor)
};