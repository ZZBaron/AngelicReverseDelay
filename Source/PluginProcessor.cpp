/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"


AngelicReverseDelayAudioProcessor::AngelicReverseDelayAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
    : AudioProcessor(BusesProperties()
#if !JucePlugin_IsMidiEffect
#if !JucePlugin_IsSynth
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
#endif
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)
#endif
    ),
#else
    :
#endif
    parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

AngelicReverseDelayAudioProcessor::~AngelicReverseDelayAudioProcessor()
{
}

juce::AudioProcessorValueTreeState::ParameterLayout AngelicReverseDelayAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "delayTime", "Delay Time",
        juce::NormalisableRange<float>(0.01f, 2.0f, 0.001f), 0.5f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "feedback", "Feedback",
        juce::NormalisableRange<float>(0.0f, 0.95f, 0.01f), 0.5f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "mix", "Mix",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        "reverse", "Reverse", true));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "pitch", "Pitch",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 1.0f), 0.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "detune", "Detune",
        juce::NormalisableRange<float>(-50.0f, 50.0f, 1.0f), 0.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "crossFB", "Cross FB",
        juce::NormalisableRange<float>(0.0f, 0.95f, 0.01f), 0.3f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "lrOffset", "L/R Offset",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 0.0f));

    return { params.begin(), params.end() };
}

const juce::String AngelicReverseDelayAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool AngelicReverseDelayAudioProcessor::acceptsMidi() const
{
#if JucePlugin_WantsMidiInput
    return true;
#else
    return false;
#endif
}

bool AngelicReverseDelayAudioProcessor::producesMidi() const
{
#if JucePlugin_ProducesMidiOutput
    return true;
#else
    return false;
#endif
}

bool AngelicReverseDelayAudioProcessor::isMidiEffect() const
{
#if JucePlugin_IsMidiEffect
    return true;
#else
    return false;
#endif
}

double AngelicReverseDelayAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int AngelicReverseDelayAudioProcessor::getNumPrograms()
{
    return 1;
}

int AngelicReverseDelayAudioProcessor::getCurrentProgram()
{
    return 0;
}

void AngelicReverseDelayAudioProcessor::setCurrentProgram(int index)
{
}

const juce::String AngelicReverseDelayAudioProcessor::getProgramName(int index)
{
    return {};
}

void AngelicReverseDelayAudioProcessor::changeProgramName(int index, const juce::String& newName)
{
}

void AngelicReverseDelayAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;

    // Allocate buffers large enough for max delay time
    int maxBufferSize = static_cast<int>(sampleRate * 2.5);
    
    // Main delay buffers for forward mode
    delayBufferL.setSize(1, maxBufferSize);
    delayBufferR.setSize(1, maxBufferSize);
    delayBufferL.clear();
    delayBufferR.clear();

    // Initialize grain buffers
    for (int i = 0; i < numGrains; ++i)
    {
        grains[i].bufferL.setSize(1, maxBufferSize);
        grains[i].bufferR.setSize(1, maxBufferSize);
        grains[i].bufferL.clear();
        grains[i].bufferR.clear();
        grains[i].reset();
    }

    // Initialize positions
    writePosition = 0;
    currentGrainIndex = 0;
    samplesSinceLastGrainStart = 0;

    // Initialize smoothed parameters
    smoothedDelayTime.reset(sampleRate, 0.05);
    smoothedFeedback.reset(sampleRate, 0.05);
    smoothedMix.reset(sampleRate, 0.05);

    auto delayTime = parameters.getRawParameterValue("delayTime");
    auto feedback = parameters.getRawParameterValue("feedback");
    auto mix = parameters.getRawParameterValue("mix");

    smoothedDelayTime.setCurrentAndTargetValue(delayTime->load());
    smoothedFeedback.setCurrentAndTargetValue(feedback->load());
    smoothedMix.setCurrentAndTargetValue(mix->load());
}


void AngelicReverseDelayAudioProcessor::releaseResources()
{
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool AngelicReverseDelayAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
#if JucePlugin_IsMidiEffect
    juce::ignoreUnused(layouts);
    return true;
#else
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

#if !JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
#endif

    return true;
#endif
}
#endif

void AngelicReverseDelayAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    auto numSamples = buffer.getNumSamples();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, numSamples);

    auto delayTimeParam = parameters.getRawParameterValue("delayTime");
    auto feedbackParam = parameters.getRawParameterValue("feedback");
    auto mixParam = parameters.getRawParameterValue("mix");
    auto reverseParam = parameters.getRawParameterValue("reverse");
    auto pitchParam = parameters.getRawParameterValue("pitch");
    auto detuneParam = parameters.getRawParameterValue("detune");
    auto crossFBParam = parameters.getRawParameterValue("crossFB");
    auto lrOffsetParam = parameters.getRawParameterValue("lrOffset");

    smoothedDelayTime.setTargetValue(delayTimeParam->load());
    smoothedFeedback.setTargetValue(feedbackParam->load());
    smoothedMix.setTargetValue(mixParam->load());

    bool isReverse = reverseParam->load() > 0.5f;

    if (isReverse)
    {
        processReverseDelay(buffer, numSamples, totalNumInputChannels,
            delayTimeParam->load(), feedbackParam->load(), 
            pitchParam->load(), detuneParam->load(),
            crossFBParam->load(), lrOffsetParam->load());
    }
    else
    {
        processForwardDelay(buffer, numSamples, totalNumInputChannels,
            pitchParam->load(), detuneParam->load(),
            crossFBParam->load(), lrOffsetParam->load());
    }
}

void AngelicReverseDelayAudioProcessor::processForwardDelay(
    juce::AudioBuffer<float>& buffer, int numSamples, int totalNumInputChannels,
    float pitchShift, float detune, float crossFB, float lrOffset)
{
    auto* leftChannel = buffer.getWritePointer(0);
    auto* rightChannel = totalNumInputChannels > 1 ? buffer.getWritePointer(1) : leftChannel;
    auto* delayDataL = delayBufferL.getWritePointer(0);
    auto* delayDataR = delayBufferR.getWritePointer(0);

    int delayBufferLength = delayBufferL.getNumSamples();

    for (int sample = 0; sample < numSamples; ++sample)
    {
        float currentDelayTime = smoothedDelayTime.getNextValue();
        float currentFeedback = smoothedFeedback.getNextValue();
        float currentMix = smoothedMix.getNextValue();

        int delaySamples = static_cast<int>(currentDelayTime * currentSampleRate);
        int lrOffsetSamples = static_cast<int>(lrOffset * currentSampleRate / 1000.0f);

        float inputL = leftChannel[sample];
        float inputR = rightChannel[sample];

        // Standard forward delay read
        int readPosL = writePosition - delaySamples;
        int readPosR = writePosition - delaySamples - lrOffsetSamples;
        
        if (readPosL < 0) readPosL += delayBufferLength;
        if (readPosR < 0) readPosR += delayBufferLength;

        float delayedL = delayDataL[readPosL];
        float delayedR = delayDataR[readPosR];

        // Apply pitch shifting
        float pitchRatio = std::pow(2.0f, pitchShift / 12.0f);
        if (std::abs(pitchRatio - 1.0f) > 0.01f)
        {
            int pitchOffsetSamples = static_cast<int>(delaySamples * (1.0f - 1.0f / pitchRatio));
            int pitchReadL = (readPosL + pitchOffsetSamples) % delayBufferLength;
            int pitchReadR = (readPosR + pitchOffsetSamples) % delayBufferLength;
            delayedL = delayedL * 0.5f + delayDataL[pitchReadL] * 0.5f;
            delayedR = delayedR * 0.5f + delayDataR[pitchReadR] * 0.5f;
        }

        // Apply detune
        float detuneRatio = std::pow(2.0f, detune / 1200.0f);
        if (std::abs(detuneRatio - 1.0f) > 0.01f)
        {
            int detuneOffsetSamples = static_cast<int>(delaySamples * (1.0f - 1.0f / detuneRatio));
            int detuneReadL = (readPosL + detuneOffsetSamples) % delayBufferLength;
            delayedL = delayedL * 0.7f + delayDataL[detuneReadL] * 0.3f;
        }

        // Cross-feedback
        float feedbackL = delayedL * currentFeedback + delayedR * crossFB;
        float feedbackR = delayedR * currentFeedback + delayedL * crossFB;

        delayDataL[writePosition] = inputL + feedbackL;
        delayDataR[writePosition] = inputR + feedbackR;

        leftChannel[sample] = inputL * (1.0f - currentMix) + delayedL * currentMix;
        rightChannel[sample] = inputR * (1.0f - currentMix) + delayedR * currentMix;

        writePosition = (writePosition + 1) % delayBufferLength;
    }
}

void AngelicReverseDelayAudioProcessor::processReverseDelay(
    juce::AudioBuffer<float>& buffer, int numSamples, int totalNumInputChannels,
    float delayTime, float feedback, float pitchShift, float detune, 
    float crossFB, float lrOffset)
{
    auto* leftChannel = buffer.getWritePointer(0);
    auto* rightChannel = totalNumInputChannels > 1 ? buffer.getWritePointer(1) : leftChannel;
    
    // Calculate grain length based on delay time
    int grainLength = static_cast<int>(delayTime * currentSampleRate);
    grainLength = juce::jlimit(100, grains[0].bufferL.getNumSamples(), grainLength);
    
    // Calculate overlap interval (50% overlap = grainLength / 2)
    int overlapInterval = grainLength / 2;

    for (int sample = 0; sample < numSamples; ++sample)
    {
        float currentMix = smoothedMix.getNextValue();
        float currentFeedback = smoothedFeedback.getNextValue();

        float inputL = leftChannel[sample];
        float inputR = rightChannel[sample];

        // ====================================================================
        // GRAIN MANAGEMENT: Start new grains at overlap intervals
        // ====================================================================
        if (samplesSinceLastGrainStart >= overlapInterval)
        {
            // Find next inactive grain
            int nextGrainIndex = (currentGrainIndex + 1) % numGrains;
            
            // Reset and start writing to new grain
            grains[nextGrainIndex].reset();
            grains[nextGrainIndex].startWriting(grainLength);
            
            currentGrainIndex = nextGrainIndex;
            samplesSinceLastGrainStart = 0;
        }

        // ====================================================================
        // WRITE PHASE: Write input to all active grains
        // ====================================================================
        for (int g = 0; g < numGrains; ++g)
        {
            auto& grain = grains[g];
            
            if (grain.isWriting)
            {
                auto* grainDataL = grain.bufferL.getWritePointer(0);
                auto* grainDataR = grain.bufferR.getWritePointer(0);
                
                // Write raw input (no windowing during write)
                grainDataL[grain.writePos] = inputL;
                grainDataR[grain.writePos] = inputR;
                
                grain.writePos++;
                
                // Check if grain is full
                if (grain.writePos >= grain.grainLength)
                {
                    grain.isWriting = false;
                    grain.startReading();  // Transition to read mode
                }
            }
        }

        // ====================================================================
        // READ PHASE: Read backwards from grains with windowing
        // ====================================================================
        float outputL = 0.0f;
        float outputR = 0.0f;
        int activeReaders = 0;

        for (int g = 0; g < numGrains; ++g)
        {
            auto& grain = grains[g];
            
            if (grain.isReading && grain.isFull)
            {
                auto* grainDataL = grain.bufferL.getReadPointer(0);
                auto* grainDataR = grain.bufferR.getReadPointer(0);
                
                // Read BACKWARDS: as readPos increases, we read from end to start
                int actualReadPos = grain.grainLength - 1 - grain.readPos;
                
                if (actualReadPos >= 0 && actualReadPos < grain.grainLength)
                {
                    float sampleL = grainDataL[actualReadPos];
                    float sampleR = grainDataR[actualReadPos];
                    
                    // Apply Hann window based on read phase (0.0 to 1.0)
                    float windowValue = calculateHannWindow(grain.readPhase);
                    
                    // Add windowed sample to output
                    outputL += sampleL * windowValue;
                    outputR += sampleR * windowValue;
                    
                    activeReaders++;
                }
                
                // Advance read position and phase
                grain.readPos++;
                grain.readPhase = static_cast<float>(grain.readPos) / grain.grainLength;
                
                // Check if grain finished reading
                if (grain.readPos >= grain.grainLength)
                {
                    grain.isReading = false;
                }
            }
        }

        // Normalize output by number of active readers to prevent volume buildup
        // With 50% overlap and Hann window, typically 2 grains overlap (COLA)
        if (activeReaders > 0)
        {
            float normalization = 1.0f / std::sqrt(static_cast<float>(activeReaders));
            outputL *= normalization;
            outputR *= normalization;
        }

        // ====================================================================
        // FEEDBACK: Apply feedback to writing grains
        // ====================================================================
        if (currentFeedback > 0.01f)
        {
            for (int g = 0; g < numGrains; ++g)
            {
                auto& grain = grains[g];
                
                if (grain.isWriting && grain.writePos > 0)
                {
                    auto* grainDataL = grain.bufferL.getWritePointer(0);
                    auto* grainDataR = grain.bufferR.getWritePointer(0);
                    
                    // Add feedback to current write position
                    // Using cross-feedback for stereo width
                    float feedbackL = outputL * currentFeedback + outputR * crossFB;
                    float feedbackR = outputR * currentFeedback + outputL * crossFB;
                    
                    grainDataL[grain.writePos - 1] += feedbackL * 0.5f;
                    grainDataR[grain.writePos - 1] += feedbackR * 0.5f;
                }
            }
        }

        // ====================================================================
        // MIX: Blend dry and wet signals
        // ====================================================================
        leftChannel[sample] = inputL * (1.0f - currentMix) + outputL * currentMix;
        rightChannel[sample] = inputR * (1.0f - currentMix) + outputR * currentMix;

        // Increment grain timing counter
        samplesSinceLastGrainStart++;
    }
}

bool AngelicReverseDelayAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* AngelicReverseDelayAudioProcessor::createEditor()
{
    return new AngelicReverseDelayAudioProcessorEditor(*this);
}

void AngelicReverseDelayAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void AngelicReverseDelayAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AngelicReverseDelayAudioProcessor();
}