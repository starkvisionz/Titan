# titan_filter_modules — per-voice/per-layer filters (R-SYN-8). Ships a TPT
# state-variable filter; ladder and further multimode filters implement the
# same IFilter interface in later phases.
add_library(titan_filter_modules STATIC
    src/Filters.cpp
)

target_include_directories(titan_filter_modules PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(titan_filter_modules PUBLIC cxx_std_20)

add_library(titan::filter_modules ALIAS titan_filter_modules)
