#pragma once

#include "public.sdk/source/vst/vsteditcontroller.h"
#include "plugin_ids.h"
#include "RNBO.h"
#include <memory>

namespace GuitarHero {
namespace RNBOGuitarPedals {

class RNBOController : public Steinberg::Vst::EditController
{
public:
    RNBOController() = default;
    ~RNBOController() override = default;

    static Steinberg::FUnknown* createInstance(void* /*context*/)
    {
        return (Steinberg::Vst::IEditController*)new RNBOController;
    }

    // EditController overrides
    Steinberg::tresult PLUGIN_API initialize(Steinberg::FUnknown* context) override;
    Steinberg::tresult PLUGIN_API terminate() override;
    Steinberg::tresult PLUGIN_API setComponentState(Steinberg::IBStream* state) override;

private:
    void setupParameters();
};

} // namespace RNBOGuitarPedals
} // namespace GuitarHero
