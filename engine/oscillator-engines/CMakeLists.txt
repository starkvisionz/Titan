# titan_oscillator_engines — synthesis engines. Only the virtual-analog
# oscillator is implemented in this foundation; future engines implement the
# same IOscillator interface.
add_library(titan_oscillator_engines STATIC
    src/Oscillators.cpp
)

target_include_directories(titan_oscillator_engines PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(titan_oscillator_engines PUBLIC cxx_std_20)

add_library(titan::oscillator_engines ALIAS titan_oscillator_engines)
