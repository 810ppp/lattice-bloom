cmake_minimum_required(VERSION 3.24)
project(LatticeBloom VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ============================================================
# Options
# ============================================================
option(LATTICE_BLOOM_DEV_COPY_VST3 "Copy .vst3 to system VST3 folder after build" OFF)
option(LATTICE_BLOOM_BUILD_TESTS   "Build CTest unit tests"                        ON)

# ============================================================
# JUCE
# ============================================================
include(cmake/JuceFetch.cmake)

# ============================================================
# Plugin target
# ============================================================
juce_add_plugin(LatticeBloom
    COMPANY_NAME             "Coo"
    PLUGIN_MANUFACTURER_CODE Coo1
    PLUGIN_CODE              LtBl
    FORMATS                  VST3
    PRODUCT_NAME             "Lattice Bloom"
    IS_SYNTH                 FALSE
    NEEDS_MIDI_INPUT         FALSE
    NEEDS_MIDI_OUTPUT        FALSE
    IS_MIDI_EFFECT           FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORIES          "Fx" "Reverb" "Delay"
)

# ============================================================
# Sources
# ============================================================
target_sources(LatticeBloom PRIVATE
    src/plugin/PluginProcessor.cpp
    src/plugin/PluginEditor.cpp
    src/plugin/PluginParameters.cpp
    src/dsp/Freeze.cpp
    src/preset/PresetManager.cpp
    src/engine/bloom/BloomEngine.cpp
    src/engine/bloom/DiffuserChain.cpp
    src/engine/bloom/ModulatedDelay.cpp
    src/engine/swarm/SwarmEngine.cpp
    src/engine/ascend/AscendEngine.cpp
    src/engine/ascend/PitchShifter.cpp
    src/engine/ascend/PathRouter.cpp
    src/engine/ascend/ShimmerVerb.cpp
    src/ui/EngineSelector.cpp
    src/ui/ParameterKnob.cpp
    src/ui/FreezeButton.cpp
    src/ui/NeumorphLookAndFeel.cpp
)

# ============================================================
# Include paths
# ============================================================
target_include_directories(LatticeBloom PRIVATE src)

# ============================================================
# JUCE modules
# ============================================================
target_link_libraries(LatticeBloom
    PRIVATE
        juce::juce_audio_processors
        juce::juce_audio_utils
        juce::juce_dsp
        juce::juce_gui_basics
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# ============================================================
# Compile definitions
# ============================================================
target_compile_definitions(LatticeBloom PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

if(WIN32 AND MSVC)
    target_compile_definitions(LatticeBloom PRIVATE _CRT_SECURE_NO_WARNINGS)
    target_compile_options(LatticeBloom PRIVATE /W4 /EHsc)
endif()

# ============================================================
# Post-build deploy
# ============================================================
if(LATTICE_BLOOM_DEV_COPY_VST3)
    include(cmake/LatticeBloomDeploy.cmake)
endif()

# ============================================================
# Tests
# ============================================================
if(LATTICE_BLOOM_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
