#include "titan/voice_manager/VoiceManager.h"

#include "titan/voice_manager/Voice.h"

namespace titan::voice_manager
{
// Explicitly instantiate the default pool size so the template is compiled into
// the static library and header errors are caught at build time.
template class VoiceManagerT<128>;

const char* versionString() noexcept
{
    return "0.1.0";
}
} // namespace titan::voice_manager
