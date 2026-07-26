# titan_voice_manager — polyphonic voice allocation over a preallocated pool.
# Depends on the oscillator, modulation, and audio-core libraries.
add_library(titan_voice_manager STATIC
    src/VoiceManager.cpp
)

target_include_directories(titan_voice_manager PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(titan_voice_manager PUBLIC
    titan::audio_core
    titan::oscillator_engines
    titan::modulation_system
    titan::filter_modules
)

target_compile_features(titan_voice_manager PUBLIC cxx_std_20)

add_library(titan::voice_manager ALIAS titan_voice_manager)
