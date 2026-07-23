# titan_audio_core — shared DSP types, math, and RT-safe parameter smoothing.
# Pure C++20, no framework dependency, so it is unit-testable in isolation.
add_library(titan_audio_core STATIC
    src/AudioCore.cpp
)

target_include_directories(titan_audio_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(titan_audio_core PUBLIC cxx_std_20)

add_library(titan::audio_core ALIAS titan_audio_core)
