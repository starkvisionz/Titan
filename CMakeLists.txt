cmake_minimum_required(VERSION 3.22)

project(Titan
    VERSION 0.1.0
    DESCRIPTION "TITAN — next-generation hybrid VST3 instrument"
    LANGUAGES C CXX
)

# --------------------------------------------------------------------------
# Global settings
# --------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

option(TITAN_BUILD_PLUGIN "Build the VST3/Standalone plugin (requires JUCE)" ON)
option(TITAN_BUILD_TESTS  "Build the engine unit tests" ON)

# --------------------------------------------------------------------------
# Engine libraries (pure C++20, no framework dependency, always built)
# --------------------------------------------------------------------------
add_subdirectory(engine)

# --------------------------------------------------------------------------
# JUCE — fetched on demand. Pinned to a stable tag so builds are reproducible.
# Set TITAN_BUILD_PLUGIN=OFF to build/test the engine without pulling JUCE.
# --------------------------------------------------------------------------
if(TITAN_BUILD_PLUGIN)
    include(FetchContent)

    set(JUCE_TAG "8.0.4" CACHE STRING "JUCE git tag to build against")

    FetchContent_Declare(juce
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG        ${JUCE_TAG}
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(juce)

    add_subdirectory(apps)
endif()

# --------------------------------------------------------------------------
# Tests
# --------------------------------------------------------------------------
if(TITAN_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
