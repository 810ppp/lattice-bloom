#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

namespace ParamID {
    // Global
    constexpr const char* ENGINE_SELECT = "engineSelect";   // 0=Bloom, 1=Swarm, 2=Ascend
    constexpr const char* FREEZE        = "freeze";
    constexpr const char* OUTPUT_TRIM   = "outputTrim";

    // Engine A — Bloom
    constexpr const char* BLOOM_VASTNESS = "bloomVastness";
    constexpr const char* BLOOM_BLOOM    = "bloomBloom";
    constexpr const char* BLOOM_FADE     = "bloomFade";
    constexpr const char* BLOOM_TONE     = "bloomTone";
    constexpr const char* BLOOM_BLEND    = "bloomBlend";

    // Engine B — Swarm
    constexpr const char* SWARM_ORBIT   = "swarmOrbit";
    constexpr const char* SWARM_WEAVE   = "swarmWeave";
    constexpr const char* SWARM_CLUSTER = "swarmCluster";
    constexpr const char* SWARM_RETURN  = "swarmReturn";
    constexpr const char* SWARM_DRIFT   = "swarmDrift";
    constexpr const char* SWARM_MOTION  = "swarmMotion";
    constexpr const char* SWARM_BLEND   = "swarmBlend";

    // Engine C — Ascend
    constexpr const char* ASCEND_LIFT     = "ascendLift";      // -12..+12 semitones
    constexpr const char* ASCEND_PATH     = "ascendPath";      // 0=Rise,1=Fall,2=Twin,3=Ghost,4=Clear
    constexpr const char* ASCEND_BLOOM    = "ascendBloom";
    constexpr const char* ASCEND_VASTNESS = "ascendVastness";
    constexpr const char* ASCEND_RETURN   = "ascendReturn";
    constexpr const char* ASCEND_AIR      = "ascendAir";
    constexpr const char* ASCEND_SHADE    = "ascendShade";
    constexpr const char* ASCEND_BLEND    = "ascendBlend";
}

namespace ParamDefault {
    constexpr float ENGINE_SELECT   = 0.0f;
    constexpr float FREEZE          = 0.0f;
    constexpr float OUTPUT_TRIM     = 0.0f;   // dB

    constexpr float BLOOM_VASTNESS  = 0.5f;
    constexpr float BLOOM_BLOOM     = 0.5f;
    constexpr float BLOOM_FADE      = 3.0f;   // seconds
    constexpr float BLOOM_TONE      = 0.5f;
    constexpr float BLOOM_BLEND     = 0.5f;

    constexpr float SWARM_ORBIT     = 0.3f;
    constexpr float SWARM_WEAVE     = 0.5f;
    constexpr float SWARM_CLUSTER   = 0.5f;
    constexpr float SWARM_RETURN    = 0.5f;
    constexpr float SWARM_DRIFT     = 0.3f;
    constexpr float SWARM_MOTION    = 0.3f;
    constexpr float SWARM_BLEND     = 0.5f;

    constexpr float ASCEND_LIFT     = 12.0f;
    constexpr float ASCEND_PATH     = 0.0f;   // Rise
    constexpr float ASCEND_BLOOM    = 0.5f;
    constexpr float ASCEND_VASTNESS = 0.5f;
    constexpr float ASCEND_RETURN   = 0.6f;
    constexpr float ASCEND_AIR      = 0.5f;
    constexpr float ASCEND_SHADE    = 0.5f;
    constexpr float ASCEND_BLEND    = 0.5f;
}

juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
