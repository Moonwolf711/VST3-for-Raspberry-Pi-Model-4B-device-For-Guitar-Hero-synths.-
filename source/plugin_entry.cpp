#include "rnbo_vst3_processor.h"
#include "rnbo_vst3_controller.h"
#include "plugin_ids.h"
#include "public.sdk/source/main/pluginfactory.h"

#define stringPluginName "RNBO Guitar Pedals"

using namespace Steinberg::Vst;
using namespace GuitarHero::RNBOGuitarPedals;

// Plugin Factory
BEGIN_FACTORY_DEF(
    "GuitarHero",                           // vendor
    "https://www.your-domain.com",          // url
    "info@your-domain.com"                  // email
)

    // Processor Entry
    DEF_CLASS2(
        INLINE_UID_FROM_FUID(kProcessorUID),
        PClassInfo::kManyInstances,          // cardinality
        kVstAudioEffectClass,                // category
        stringPluginName,                    // name
        Vst::kDistributable,                 // flags
        Vst::PlugType::kFx,                  // subcategory
        FULL_VERSION_STR,                    // version
        kVstVersionString,                   // sdk version
        RNBOProcessor::createInstance        // create method
    )

    // Controller Entry
    DEF_CLASS2(
        INLINE_UID_FROM_FUID(kControllerUID),
        PClassInfo::kManyInstances,          // cardinality
        kVstComponentControllerClass,        // category
        stringPluginName " Controller",      // name
        0,                                   // flags
        "",                                  // subcategory
        FULL_VERSION_STR,                    // version
        kVstVersionString,                   // sdk version
        RNBOController::createInstance       // create method
    )

END_FACTORY
