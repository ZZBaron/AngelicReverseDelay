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
        
        int writePos = 0;
        int readPos = 0;
        int grainLength = 0;
        
        bool isWriting = false;
        bool isReading = false;
        bool isFull = false;
        
        float readPhase = 0.0f;
        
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
    
    // Granular reverse delay - 8 grains to support up to 87.5% overlap
    static constexpr int numGrains = 8;
    ReverseGrain grains[numGrains];
    int currentGrainIndex = 0;
    int samplesSinceLastGrainStart = 0;
    
    double currentSampleRate = 44100.0;
    
    juce::SmoothedValue<float> smoothedDelayTime;
    juce::SmoothedValue<float> smoothedFeedback;
    juce::SmoothedValue<float> smoothedMix;
    
    // Window type enum - matches parameter choices
    enum WindowType
    {
        Hann = 0,      // Standard Hann window
        RootHann = 1,  // Square root of Hann (perfect COLA at 50%)
        Tukey = 2      // Tukey window (tapered cosine)
    };
    
    /*
     * HANN WINDOW FORMULA:
     * w(n) = 0.5 * (1 - cos(2π * n / (N-1)))
     * where:
     *   n = sample index (0 to N-1)
     *   N = window length
     *   phase = n / (N-1) = normalized position (0.0 to 1.0)
     * 
     * In our code: phase is readPhase (0.0 to 1.0)
     * So: w(phase) = 0.5 * (1 - cos(2π * phase))
     * 
     * COLA property: Hann is COLA at 50%, 66%, 75%, 87.5% overlap
     * When overlapped at these ratios, sum of windows = constant
     */
    inline float calculateHannWindow(float phase)
    {
        // phase: 0.0 to 1.0 across the grain
        // 0.5: amplitude scaling factor
        // 1.0 - cos(...): creates the raised cosine shape
        // 2π * phase: maps phase to full cosine period
        return 0.5f * (1.0f - std::cos(juce::MathConstants<float>::twoPi * phase));
    }
    
    /*
     * ROOT-HANN WINDOW FORMULA:
     * w(n) = sqrt(0.5 * (1 - cos(2π * n / (N-1))))
     * 
     * This is simply the square root of the Hann window.
     * 
     * WHY IT EXISTS:
     * In overlap-add synthesis, if you apply window during analysis
     * AND synthesis, the window is effectively squared:
     *   total_window = analysis_window * synthesis_window
     * 
     * If both are Root-Hann, then:
     *   total = sqrt(Hann) * sqrt(Hann) = Hann
     * 
     * COLA property: Root-Hann is PERFECT COLA at 50% overlap
     * The squared windows (Hann) sum to exactly 1.0 at all points
     */
    inline float calculateRootHannWindow(float phase)
    {
        // sqrt of the Hann window formula
        // Perfect COLA at 50% overlap because when squared,
        // it becomes Hann which is COLA at 50%
        return std::sqrt(0.5f * (1.0f - std::cos(juce::MathConstants<float>::twoPi * phase)));
    }
    
    /*
     * TUKEY WINDOW FORMULA:
     * Piecewise function with three regions:
     * 
     * 1) Rising taper (0 to alpha/2):
     *    w(n) = 0.5 * (1 - cos(π * n / (alpha * N/2)))
     * 
     * 2) Flat top (alpha/2 to 1-alpha/2):
     *    w(n) = 1.0
     * 
     * 3) Falling taper (1-alpha/2 to 1):
     *    w(n) = 0.5 * (1 - cos(π * (N-n) / (alpha * N/2)))
     * 
     * where:
     *   alpha = taper ratio (0 to 1)
     *   alpha = 0: rectangular window (no taper)
     *   alpha = 1: Hann window (all taper, no flat top)
     *   alpha = 0.5: 25% taper on each side, 50% flat top
     * 
     * The flat top region reduces amplitude modulation compared to
     * pure Hann/cosine windows, useful for higher overlaps.
     */
    inline float calculateTukeyWindow(float phase, float alpha = 0.5f)
    {
        if (phase < alpha / 2.0f)
        {
            // Rising edge: cosine taper from 0 to 1
            // Normalized phase within taper region: 2 * phase / alpha
            return 0.5f * (1.0f - std::cos(juce::MathConstants<float>::twoPi * phase / alpha));
        }
        else if (phase > 1.0f - alpha / 2.0f)
        {
            // Falling edge: cosine taper from 1 to 0
            // Mirror of the rising edge
            return 0.5f * (1.0f - std::cos(juce::MathConstants<float>::twoPi * (1.0f - phase) / alpha));
        }
        else
        {
            // Flat top: constant amplitude of 1.0
            // This is the key difference from pure Hann
            return 1.0f;
        }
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