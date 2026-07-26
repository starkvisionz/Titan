#include "titan/oscillators/IOscillator.h"
#include "titan/oscillators/VirtualAnalogOscillator.h"

namespace titan::oscillators
{
// Forces the oscillator headers to compile standalone into the static library.
const char* versionString() noexcept
{
    return "0.1.0";
}
} // namespace titan::oscillators
