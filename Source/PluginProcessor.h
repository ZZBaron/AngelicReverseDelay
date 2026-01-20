/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>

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
    static constexpr size_t maxWindowSize = 96000;

    // Forward delay buffers
    juce::AudioBuffer<float> delayBufferL;
    juce::AudioBuffer<float> delayBufferR;
    int writePosition = 0;
    
    // Reverse delay: dual buffers with crossfade
    juce::AudioBuffer<float> reverseBufferL[2];
    juce::AudioBuffer<float> reverseBufferR[2];
    
    int currentWriteBuffer = 0;
    int writePos = 0;
    int readPos = 0;
    int crossfadePos = 0;
    int currentGrainSize = 0;
    bool isInCrossfade = false;
    
    double currentSampleRate = 44100.0;
    
    juce::SmoothedValue<float> smoothedDelayTime;
    juce::SmoothedValue<float> smoothedFeedback;
    juce::SmoothedValue<float> smoothedMix;
    
    juce::dsp::WindowingFunction<float> window;
    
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