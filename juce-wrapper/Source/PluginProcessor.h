#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "RNBOEngine.h"
#include "ParameterManager.h"
#include "GuitarHeroBridge.h"

//==============================================================================
class RNBOAudioProcessor  : public juce::AudioProcessor
{
public:
    //==============================================================================
    RNBOAudioProcessor();
    ~RNBOAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    //==============================================================================
    // Dual-mode processing
    enum ProcessMode {
        SUPERSAW_SYNTH,
        GUITAR_PEDAL
    };

    void setProcessMode(ProcessMode mode);
    ProcessMode getProcessMode() const { return currentMode; }

    // Guitar Hero Integration
    void handleGuitarHeroInput(int button, float value);
    void handleGuitarHeroStrum(bool isUpStrum, float velocity);
    void handleGuitarHeroTilt(float tiltAngle);

private:
    //==============================================================================
    RNBOEngine rnboEngine;
    ParameterManager parameterManager;
    GuitarHeroBridge guitarHeroBridge;

    ProcessMode currentMode = SUPERSAW_SYNTH;

    // Audio processing
    juce::AudioBuffer<float> tempBuffer;
    juce::MidiBuffer midiBuffer;

    // Parameters (matching RNBO patches)
    juce::AudioParameterFloat* harmonicityParam;
    juce::AudioParameterFloat* filterParam;
    juce::AudioParameterFloat* modIndexParam;
    juce::AudioParameterFloat* sawShapeParam;
    juce::AudioParameterFloat* overdriveParam;
    juce::AudioParameterFloat* delayTimeParam;
    juce::AudioParameterFloat* reverbMixParam;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RNBOAudioProcessor)
};