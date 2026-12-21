#include "titan/modulation/AdsrEnvelope.h"
#include "titan/modulation/IModulationSource.h"
#include "titan/modulation/Lfo.h"

namespace titan::modulation
{
// Forces the modulation headers to compile standalone into the static library.
const char* versionString() noexcept
{
    return "0.1.0";
}
} // namespace titan::modulation
