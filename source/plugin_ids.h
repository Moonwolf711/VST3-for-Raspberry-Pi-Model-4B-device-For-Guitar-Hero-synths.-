#pragma once

#include "pluginterfaces/base/funknown.h"

namespace GuitarHero {
namespace RNBOGuitarPedals {

// Processor UID
// Generate new UIDs using https://www.guidgenerator.com/
static const Steinberg::FUID kProcessorUID(0x12345678, 0x12345678, 0x12345678, 0x12345678);

// Controller UID
static const Steinberg::FUID kControllerUID(0x87654321, 0x87654321, 0x87654321, 0x87654321);

#define RNBOGuitarPedalsVST3Category "Fx"

} // namespace RNBOGuitarPedals
} // namespace GuitarHero
