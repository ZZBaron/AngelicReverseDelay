/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>

struct ReverseGrain {
    float phase = 0.0f;          // 0.0 to 1.0
    float currentDelayMag = 0.0f; // Captured delay length for this grain
    bool isActive = false;
};

class AngelicReverseDelayAudioProcessor : public juce::AudioProcessor
{
public:
    AngelicReverseDelayAudioProcessor();
    ~AngelicReverseDelayAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

#ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
#endif

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;
    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState parameters;
    
private:
    // Forward delay buffers
    juce::AudioBuffer<float> delayBufferL;
    juce::AudioBuffer<float> delayBufferR;
    int writePosition = 0;
    
    // Reverse delay buffers (ping-pong dual buffer system)
    juce::AudioBuffer<float> reverseBufferL[2];
    juce::AudioBuffer<float> reverseBufferR[2];
    int reverseWritePos = 0;
    int reverseReadPos = 0;
    int currentReverseBuffer = 0;
    
    // Hanning window for smooth transitions
    std::vector<float> hanningWindow;
    int currentWindowSize = 0;
    
    double currentSampleRate = 44100.0;
    
    juce::SmoothedValue<float> smoothedDelayTime;
    juce::SmoothedValue<float> smoothedFeedback;
    juce::SmoothedValue<float> smoothedMix;
    
    // Helper to generate Hanning window
    void generateHanningWindow(int size);
    
    // Processing methods
    void processForwardDelay(juce::AudioBuffer<float>& buffer, int numSamples, 
                            int totalNumInputChannels, float pitchShift, 
                            float detune, float crossFB, float lrOffset);
    
    void processReverseDelay(juce::AudioBuffer<float>& buffer, int numSamples,
                            int totalNumInputChannels, float delayTime, 
                            float feedback, float pitchShift, float detune,
                            float crossFB, float lrOffset);
    
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AngelicReverseDelayAudioProcessor)
};