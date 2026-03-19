# cmake/JuceFetch.cmake
# Resolves JUCE via git submodule (preferred) or FetchContent fallback.

set(JUCE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/third_party/JUCE"
    CACHE PATH "Path to JUCE root (submodule or local install)")

if(EXISTS "${JUCE_ROOT}/CMakeLists.txt")
    message(STATUS "[LatticeBloom] Using local JUCE at ${JUCE_ROOT}")
    add_subdirectory("${JUCE_ROOT}" third_party/JUCE EXCLUDE_FROM_ALL)
else()
    message(STATUS "[LatticeBloom] JUCE submodule not found — fetching via FetchContent")
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG        8.0.4
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(JUCE)
endif()
