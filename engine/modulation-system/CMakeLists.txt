# titan_modulation_system — modulation sources. Only the ADSR envelope is
# implemented in this foundation; the 64-slot matrix, LFOs, etc. are later
# phases implementing the same IModulationSource interface.
add_library(titan_modulation_system STATIC
    src/Modulation.cpp
)

target_include_directories(titan_modulation_system PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(titan_modulation_system PUBLIC cxx_std_20)

add_library(titan::modulation_system ALIAS titan_modulation_system)
