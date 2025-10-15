#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
RNBOAudioProcessor::RNBOAudioProcessor()
     : AudioProcessor (BusesProperties()
                     .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                     .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
    // Initialize RNBO Engine
    rnboEngine.initialize();

    // Create parameters matching RNBO patches
    addParameter(harmonicityParam = new juce::AudioParameterFloat(
        "harmonicity", "Harmonicity", 1.0f, 10.0f, 1.0f));
    addParameter(filterParam = new juce::AudioParameterFloat(
        "filter", "Filter", 20.0f, 20000.0f, 12000.0f));
    addParameter(modIndexParam = new juce::AudioParameterFloat(
        "mod_index", "Mod Index", 0.0f, 100.0f, 0.0f));
    addParameter(sawShapeParam = new juce::AudioParameterFloat(
        "saw_shape", "Saw Shape", 0.0f, 1.0f, 1.0f));
    addParameter(overdriveParam = new juce::AudioParameterFloat(
        "overdrive", "Overdrive", 0.0f, 1.0f, 0.0f));
    addParameter(delayTimeParam = new juce::AudioParameterFloat(
        "delay_time", "Delay Time", 0.0f, 1000.0f, 250.0f));
    addParameter(reverbMixParam = new juce::AudioParameterFloat(
        "reverb_mix", "Reverb Mix", 0.0f, 1.0f, 0.3f));

    // Initialize Guitar Hero Bridge
    guitarHeroBridge.initialize();

    // Set up parameter callbacks
    parameterManager.setParameterCallback([&](const juce::String& paramId, float value) {
        rnboEngine.setParameter(paramId, value);
    });
}

RNBOAudioProcessor::~RNBOAudioProcessor()
{
}

//==============================================================================
void RNBOAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Initialize RNBO engine with sample rate
    rnboEngine.prepareToPlay(sampleRate, samplesPerBlock);

    // Prepare temp buffer for processing
    tempBuffer.setSize(getTotalNumOutputChannels(), samplesPerBlock);

    // Initialize Guitar Hero bridge with sample rate
    guitarHeroBridge.prepareToPlay(sampleRate, samplesPerBlock);
}

void RNBOAudioProcessor::releaseResources()
{
    rnboEngine.releaseResources();
}

bool RNBOAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return (layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo());
}

//==============================================================================
void RNBOAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                      juce::AudioBuffer<float>& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // Clear output buffer
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // Process based on current mode
    switch (currentMode) {
        case SUPERSAW_SYNTH:
            processSupersawMode(buffer);
            break;
        case GUITAR_PEDAL:
            processGuitarPedalMode(buffer);
            break;
    }

    // Apply Guitar Hero modulation
    guitarHeroBridge.applyModulation(buffer);
}

void RNBOAudioProcessor::processSupersawMode(juce::AudioBuffer<float>& buffer)
{
    // Update RNBO parameters from GUI
    rnboEngine.setParameter("harmonicity", *harmonicityParam);
    rnboEngine.setParameter("filter", *filterParam);
    rnboEngine.setParameter("mod_index", *modIndexParam);
    rnboEngine.setParameter("saw_shape", *sawShapeParam);

    // Process through RNBO supersaw engine
    rnboEngine.processBlock(buffer, midiBuffer);

    // Apply any additional processing if needed
}

void RNBOAudioProcessor::processGuitarPedalMode(juce::AudioBuffer<float>& buffer)
{
    // Update RNBO parameters from GUI
    rnboEngine.setParameter("overdrive", *overdriveParam);
    rnboEngine.setParameter("delay_time", *delayTimeParam);
    rnboEngine.setParameter("reverb_mix", *reverbMixParam);

    // Process through RNBO pedalboard engine
    rnboEngine.processBlock(buffer, midiBuffer);

    // Apply any additional processing if needed
}

//==============================================================================
void RNBOAudioProcessor::setProcessMode(ProcessMode mode)
{
    currentMode = mode;
    rnboEngine.setProcessMode(mode);
}

void RNBOAudioProcessor::handleGuitarHeroInput(int button, float value)
{
    // Map Guitar Hero buttons to parameters based on current mode
    switch (currentMode) {
        case SUPERSAW_SYNTH:
            switch (button) {
                case 304: // Green fret
                    *harmonicityParam = juce::jmap(value, 0.0f, 1.0f, 1.0f, 10.0f);
                    break;
                case 305: // Red fret
                    *filterParam = juce::jmap(value, 0.0f, 1.0f, 20.0f, 20000.0f);
                    break;
                case 307: // Yellow fret
                    *modIndexParam = juce::jmap(value, 0.0f, 1.0f, 0.0f, 100.0f);
                    break;
                case 308: // Blue fret
                    *sawShapeParam = value;
                    break;
                case 309: // Orange fret
                    // Handle detune parameter if available
                    break;
            }
            break;

        case GUITAR_PEDAL:
            switch (button) {
                case 304: // Green fret
                    *overdriveParam = value;
                    break;
                case 305: // Red fret
                    *delayTimeParam = juce::jmap(value, 0.0f, 1.0f, 0.0f, 1000.0f);
                    break;
                case 307: // Yellow fret
                    *reverbMixParam = value;
                    break;
                // Add more pedal mappings as needed
            }
            break;
    }
}

void RNBOAudioProcessor::handleGuitarHeroStrum(bool isUpStrum, float velocity)
{
    // Trigger events based on strum direction and velocity
    if (isUpStrum) {
        // Send velocity to RNBO
        rnboEngine.setParameter("velocity", velocity * 127.0f);
        rnboEngine.triggerEvent("strum_up");
    } else {
        rnboEngine.triggerEvent("strum_down");
    }
}

void RNBOAudioProcessor::handleGuitarHeroTilt(float tiltAngle)
{
    // Map tilt to filter cutoff or other modulation
    float mappedValue = juce::jmap(tiltAngle, -45.0f, 45.0f, 20.0f, 20000.0f);
    *filterParam = mappedValue;
}

//==============================================================================
bool RNBOAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* RNBOAudioProcessor::createEditor()
{
    return new RNBOAudioProcessorEditor (*this);
}

//==============================================================================
const juce::String RNBOAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool RNBOAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool RNBOAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool RNBOAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double RNBOAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

//==============================================================================
int RNBOAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int RNBOAudioProcessor::getCurrentProgram()
{
    return 0;
}

void RNBOAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String RNBOAudioProcessor::getProgramName (int index)
{
    return {};
}

void RNBOAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void RNBOAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void RNBOAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new RNBOAudioProcessor();
}