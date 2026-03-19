cmake_minimum_required(VERSION 3.24)

include(FetchContent)
FetchContent_Declare(Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.5.3
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(Catch2)

add_executable(LatticeBloomTests
    test_BloomEngine.cpp
    test_AscendEngine.cpp
    test_PitchShifter.cpp
    # Engine sources (not available via shared lib in tests)
    ${CMAKE_SOURCE_DIR}/src/dsp/Freeze.cpp
    ${CMAKE_SOURCE_DIR}/src/engine/bloom/BloomEngine.cpp
    ${CMAKE_SOURCE_DIR}/src/engine/bloom/DiffuserChain.cpp
    ${CMAKE_SOURCE_DIR}/src/engine/bloom/ModulatedDelay.cpp
    ${CMAKE_SOURCE_DIR}/src/engine/ascend/AscendEngine.cpp
    ${CMAKE_SOURCE_DIR}/src/engine/ascend/PitchShifter.cpp
    ${CMAKE_SOURCE_DIR}/src/engine/ascend/PathRouter.cpp
    ${CMAKE_SOURCE_DIR}/src/engine/ascend/ShimmerVerb.cpp
)

target_include_directories(LatticeBloomTests PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(LatticeBloomTests
    PRIVATE
        Catch2::Catch2WithMain
        juce::juce_audio_basics
        juce::juce_dsp
)

include(CTest)
include(Catch)
catch_discover_tests(LatticeBloomTests)
