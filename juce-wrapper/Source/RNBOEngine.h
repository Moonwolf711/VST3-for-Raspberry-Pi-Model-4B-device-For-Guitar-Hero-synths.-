#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "RNBO.h" // This will be generated from RNBO export

//==============================================================================
class RNBOEngine
{
public:
    RNBOEngine();
    ~RNBOEngine();

    //==============================================================================
    void initialize();
    void prepareToPlay(double sampleRate, int samplesPerBlock);
    void releaseResources();

    //==============================================================================
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages);
    void setParameter(const juce::String& paramId, float value);
    void triggerEvent(const juce::String& eventId);

    //==============================================================================
    enum ProcessMode {
        SUPERSAW_SYNTH,
        GUITAR_PEDAL
    };

    void setProcessMode(ProcessMode mode);
    ProcessMode getProcessMode() const { return currentMode; }

    //==============================================================================
    // RNBO Core Object (will be generated from patch exports)
    RNBO::CoreObject rnboObject;

private:
    //==============================================================================
    ProcessMode currentMode = SUPERSAW_SYNTH;
    double currentSampleRate = 44100.0;
    int currentSamplesPerBlock = 512;

    // Parameter state
    std::map<juce::String, float> parameterValues;

    // RNBO parameter IDs (will be generated from patch exports)
    enum RNBOParameterID {
        HARMONICITY,
        FILTER,
        MOD_INDEX,
        SAW_SHAPE,
        OVERDRIVE,
        DELAY_TIME,
        REVERB_MIX,
        VELOCITY
    };

    std::map<RNBOParameterID, juce::String> parameterNames;

    //==============================================================================
    void initializeParameterNames();
    void updateRNBOParameters();
    void handleMIDIInput(juce::MidiBuffer& midiMessages);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RNBOEngine)
};