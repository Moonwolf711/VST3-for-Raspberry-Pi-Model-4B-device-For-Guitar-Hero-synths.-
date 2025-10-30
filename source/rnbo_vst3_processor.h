#pragma once

#include "public.sdk/source/vst/vstaudioeffect.h"
#include "plugin_ids.h"
#include "RNBO.h"
#include <memory>

namespace GuitarHero {
namespace RNBOGuitarPedals {

class RNBOProcessor : public Steinberg::Vst::AudioEffect
{
public:
    RNBOProcessor();
    ~RNBOProcessor() override;

    static Steinberg::FUnknown* createInstance(void* /*context*/)
    {
        return (Steinberg::Vst::IAudioProcessor*)new RNBOProcessor;
    }

    // AudioEffect overrides
    Steinberg::tresult PLUGIN_API initialize(Steinberg::FUnknown* context) override;
    Steinberg::tresult PLUGIN_API terminate() override;
    Steinberg::tresult PLUGIN_API setActive(Steinberg::TBool state) override;
    Steinberg::tresult PLUGIN_API process(Steinberg::Vst::ProcessData& data) override;
    Steinberg::tresult PLUGIN_API setupProcessing(Steinberg::Vst::ProcessSetup& newSetup) override;
    Steinberg::tresult PLUGIN_API canProcessSampleSize(Steinberg::int32 symbolicSampleSize) override;
    Steinberg::tresult PLUGIN_API setState(Steinberg::IBStream* state) override;
    Steinberg::tresult PLUGIN_API getState(Steinberg::IBStream* state) override;

protected:
    std::unique_ptr<RNBO::CoreObject> rnboObject;
    RNBO::ParameterIndex numParameters;
    double sampleRate;

    // Helper methods
    void initializeRNBO();
    void updateRNBOParameter(Steinberg::Vst::ParamID id, Steinberg::Vst::ParamValue value);
};

} // namespace RNBOGuitarPedals
} // namespace GuitarHero
