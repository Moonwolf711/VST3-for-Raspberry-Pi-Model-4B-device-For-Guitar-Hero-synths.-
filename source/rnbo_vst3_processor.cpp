#include "rnbo_vst3_processor.h"
#include "rnbo_vst3_controller.h"
#include "pluginterfaces/vst/ivstparameterchanges.h"
#include "pluginterfaces/base/ibstream.h"
#include "base/source/fstreamer.h"

namespace GuitarHero {
namespace RNBOGuitarPedals {

RNBOProcessor::RNBOProcessor()
    : sampleRate(44100.0)
{
    setControllerClass(kControllerUID);
}

RNBOProcessor::~RNBOProcessor()
{
}

Steinberg::tresult PLUGIN_API RNBOProcessor::initialize(Steinberg::FUnknown* context)
{
    Steinberg::tresult result = AudioEffect::initialize(context);
    if (result != Steinberg::kResultOk)
    {
        return result;
    }

    // Add audio input/output buses
    addAudioInput(STR16("Stereo In"), Steinberg::Vst::SpeakerArr::kStereo);
    addAudioOutput(STR16("Stereo Out"), Steinberg::Vst::SpeakerArr::kStereo);

    initializeRNBO();

    return Steinberg::kResultOk;
}

Steinberg::tresult PLUGIN_API RNBOProcessor::terminate()
{
    rnboObject.reset();
    return AudioEffect::terminate();
}

Steinberg::tresult PLUGIN_API RNBOProcessor::setActive(Steinberg::TBool state)
{
    return AudioEffect::setActive(state);
}

Steinberg::tresult PLUGIN_API RNBOProcessor::setupProcessing(Steinberg::Vst::ProcessSetup& newSetup)
{
    sampleRate = newSetup.sampleRate;

    if (rnboObject)
    {
        rnboObject->prepareToProcess(sampleRate, newSetup.maxSamplesPerBlock);
    }

    return AudioEffect::setupProcessing(newSetup);
}

Steinberg::tresult PLUGIN_API RNBOProcessor::canProcessSampleSize(Steinberg::int32 symbolicSampleSize)
{
    if (symbolicSampleSize == Steinberg::Vst::kSample32)
        return Steinberg::kResultTrue;

    return Steinberg::kResultFalse;
}

Steinberg::tresult PLUGIN_API RNBOProcessor::process(Steinberg::Vst::ProcessData& data)
{
    // Handle parameter changes
    if (data.inputParameterChanges)
    {
        int32 numParamsChanged = data.inputParameterChanges->getParameterCount();
        for (int32 i = 0; i < numParamsChanged; i++)
        {
            Steinberg::Vst::IParamValueQueue* paramQueue =
                data.inputParameterChanges->getParameterData(i);
            if (paramQueue)
            {
                Steinberg::Vst::ParamValue value;
                int32 sampleOffset;
                int32 numPoints = paramQueue->getPointCount();

                if (paramQueue->getPoint(numPoints - 1, sampleOffset, value) == Steinberg::kResultTrue)
                {
                    updateRNBOParameter(paramQueue->getParameterId(), value);
                }
            }
        }
    }

    // Process audio
    if (data.numInputs == 0 || data.numOutputs == 0)
    {
        return Steinberg::kResultOk;
    }

    if (data.numSamples > 0 && rnboObject)
    {
        // Get input/output buffers
        float** inputs = (float**)data.inputs[0].channelBuffers32;
        float** outputs = (float**)data.outputs[0].channelBuffers32;

        int32 numChannels = data.inputs[0].numChannels;
        int32 numSamples = data.numSamples;

        // Process with RNBO
        rnboObject->process(inputs, numChannels, outputs, numChannels, numSamples);
    }

    return Steinberg::kResultOk;
}

Steinberg::tresult PLUGIN_API RNBOProcessor::setState(Steinberg::IBStream* state)
{
    if (!state)
        return Steinberg::kResultFalse;

    Steinberg::IBStreamer streamer(state, kLittleEndian);

    // Read parameter values
    if (rnboObject)
    {
        for (RNBO::ParameterIndex i = 0; i < numParameters; i++)
        {
            double value;
            if (streamer.readDouble(value) == false)
                return Steinberg::kResultFalse;

            rnboObject->setParameterValue(i, value);
        }
    }

    return Steinberg::kResultOk;
}

Steinberg::tresult PLUGIN_API RNBOProcessor::getState(Steinberg::IBStream* state)
{
    if (!state)
        return Steinberg::kResultFalse;

    Steinberg::IBStreamer streamer(state, kLittleEndian);

    // Write parameter values
    if (rnboObject)
    {
        for (RNBO::ParameterIndex i = 0; i < numParameters; i++)
        {
            double value = rnboObject->getParameterValue(i);
            streamer.writeDouble(value);
        }
    }

    return Steinberg::kResultOk;
}

void RNBOProcessor::initializeRNBO()
{
    // Create RNBO object from exported patch
    // Note: The actual factory function name depends on your RNBO export
    // You may need to adjust this after exporting
    rnboObject = RNBO::createPatcherFactoryInstance();

    if (rnboObject)
    {
        rnboObject->prepareToProcess(sampleRate, 512);
        numParameters = rnboObject->getNumParameters();
    }
}

void RNBOProcessor::updateRNBOParameter(Steinberg::Vst::ParamID id, Steinberg::Vst::ParamValue value)
{
    if (rnboObject && id < numParameters)
    {
        // Map normalized VST3 parameter [0..1] to RNBO parameter range
        RNBO::ParameterInfo paramInfo;
        rnboObject->getParameterInfo(id, &paramInfo);

        double scaledValue = paramInfo.min + value * (paramInfo.max - paramInfo.min);
        rnboObject->setParameterValue(id, scaledValue);
    }
}

} // namespace RNBOGuitarPedals
} // namespace GuitarHero
