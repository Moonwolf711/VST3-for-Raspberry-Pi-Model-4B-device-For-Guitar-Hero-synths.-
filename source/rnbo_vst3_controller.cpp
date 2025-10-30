#include "rnbo_vst3_controller.h"
#include "pluginterfaces/base/ibstream.h"
#include "base/source/fstreamer.h"

namespace GuitarHero {
namespace RNBOGuitarPedals {

Steinberg::tresult PLUGIN_API RNBOController::initialize(Steinberg::FUnknown* context)
{
    Steinberg::tresult result = EditController::initialize(context);
    if (result != Steinberg::kResultOk)
    {
        return result;
    }

    setupParameters();

    return Steinberg::kResultOk;
}

Steinberg::tresult PLUGIN_API RNBOController::terminate()
{
    return EditController::terminate();
}

Steinberg::tresult PLUGIN_API RNBOController::setComponentState(Steinberg::IBStream* state)
{
    if (!state)
        return Steinberg::kResultFalse;

    Steinberg::IBStreamer streamer(state, kLittleEndian);

    // Create temporary RNBO object to get parameter count
    auto rnboObject = RNBO::createPatcherFactoryInstance();
    if (rnboObject)
    {
        RNBO::ParameterIndex numParameters = rnboObject->getNumParameters();

        // Read and set parameter values
        for (RNBO::ParameterIndex i = 0; i < numParameters; i++)
        {
            double value;
            if (streamer.readDouble(value) == false)
                return Steinberg::kResultFalse;

            RNBO::ParameterInfo paramInfo;
            rnboObject->getParameterInfo(i, &paramInfo);

            // Normalize to [0..1] for VST3
            double normalizedValue = (value - paramInfo.min) / (paramInfo.max - paramInfo.min);
            setParamNormalized(i, normalizedValue);
        }
    }

    return Steinberg::kResultOk;
}

void RNBOController::setupParameters()
{
    // Create temporary RNBO object to enumerate parameters
    auto rnboObject = RNBO::createPatcherFactoryInstance();
    if (!rnboObject)
        return;

    RNBO::ParameterIndex numParameters = rnboObject->getNumParameters();

    for (RNBO::ParameterIndex i = 0; i < numParameters; i++)
    {
        RNBO::ParameterInfo paramInfo;
        rnboObject->getParameterInfo(i, &paramInfo);

        // Create VST3 parameter
        Steinberg::Vst::Parameter* param = new Steinberg::Vst::Parameter(
            Steinberg::String(paramInfo.name.c_str()),  // title
            i,                                           // tag (ID)
            Steinberg::String(paramInfo.unit.c_str()),  // units
            0.0,                                         // defaultValueNormalized
            0,                                           // stepCount (0 = continuous)
            Steinberg::Vst::ParameterInfo::kCanAutomate // flags
        );

        parameters.addParameter(param);
    }
}

} // namespace RNBOGuitarPedals
} // namespace GuitarHero
