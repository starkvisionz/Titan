#include "titan/audio_core/DspMath.h"
#include "titan/audio_core/SmoothedValue.h"

namespace titan::audio_core
{
// Translation unit that forces the audio-core headers to compile standalone and
// gives the static library a symbol to link against.
const char* versionString() noexcept
{
    return "0.1.0";
}
} // namespace titan::audio_core
