#include "titan/filters/IFilter.h"
#include "titan/filters/StateVariableFilter.h"

namespace titan::filters
{
// Forces the filter headers to compile standalone into the static library.
const char* versionString() noexcept
{
    return "0.1.0";
}
} // namespace titan::filters
