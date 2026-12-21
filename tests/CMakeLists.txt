# Engine unit tests. Pure C++ — no JUCE, no network — so they build and run in
# any environment with a C++20 compiler.
add_executable(titan_tests
    TestMain.cpp
    AudioCoreTests.cpp
    OscillatorTests.cpp
    EnvelopeTests.cpp
    LfoTests.cpp
    FilterTests.cpp
    VoiceManagerTests.cpp
)

target_compile_features(titan_tests PRIVATE cxx_std_20)

target_link_libraries(titan_tests PRIVATE
    titan::audio_core
    titan::oscillator_engines
    titan::modulation_system
    titan::filter_modules
    titan::voice_manager
)

add_test(NAME titan_engine_tests COMMAND titan_tests)
