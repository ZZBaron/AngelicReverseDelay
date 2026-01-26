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
    // Grain structure for granular reverse delay
    struct ReverseGrain
    {
        juce::AudioBuffer<float> bufferL;
        juce::AudioBuffer<float> bufferR;
        
        int writePos = 0;          // Current write position in grain
        int readPos = 0;           // Current read position (counts up, reads backwards)
        int grainLength = 0;       // Total length of this grain in samples
        
        bool isWriting = false;    // Grain is being filled
        bool isReading = false;    // Grain is being read out
        bool isFull = false;       // Grain is full and ready to read
        
        float readPhase = 0.0f;    // 0.0 to 1.0 for window calculation
        
        void reset()
        {
            writePos = 0;
            readPos = 0;
            isWriting = false;
            isReading = false;
            isFull = false;
            readPhase = 0.0f;
        }
        
        void startWriting(int length)
        {
            grainLength = length;
            writePos = 0;
            isWriting = true;
            isFull = false;
            
            // Clear buffers
            bufferL.clear();
            bufferR.clear();
        }
        
        void startReading()
        {
            readPos = 0;
            readPhase = 0.0f;
            isReading = true;
            isFull = true;
        }
    };

    // Forward delay buffers
    juce::AudioBuffer<float> delayBufferL;
    juce::AudioBuffer<float> delayBufferR;
    int writePosition = 0;
    
    // Granular reverse delay - using 4 grains for smooth overlap
    static constexpr int numGrains = 4;
    ReverseGrain grains[numGrains];
    int currentGrainIndex = 0;
    int samplesSinceLastGrainStart = 0;
    
    double currentSampleRate = 44100.0;
    
    juce::SmoothedValue<float> smoothedDelayTime;
    juce::SmoothedValue<float> smoothedFeedback;
    juce::SmoothedValue<float> smoothedMix;
    
    // Hann window calculation (inline for performance)
    inline float calculateHannWindow(float phase)
    {
        // phase: 0.0 to 1.0
        // Hann: 0.5 * (1 - cos(2π * phase))
        return 0.5f * (1.0f - std::cos(juce::MathConstants<float>::twoPi * phase));
    }
    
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