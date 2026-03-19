#include "PluginParameters.h"

juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> params;

    // Global
    params.push_back(std::make_unique<AudioParameterChoice>(
        ParamID::ENGINE_SELECT, "Engine",
        StringArray{"Bloom", "Swarm", "Ascend"}, 0));

    params.push_back(std::make_unique<AudioParameterBool>(
        ParamID::FREEZE, "Freeze", false));

    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::OUTPUT_TRIM, "Output",
        NormalisableRange<float>(-24.0f, 12.0f, 0.1f),
        ParamDefault::OUTPUT_TRIM, "dB"));

    // ---- Engine A: Bloom ----
    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::BLOOM_VASTNESS, "Vastness",
        NormalisableRange<float>(0.0f, 1.0f), ParamDefault::BLOOM_VASTNESS));

    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::BLOOM_BLOOM, "Bloom",
        NormalisableRange<float>(0.0f, 1.0f), ParamDefault::BLOOM_BLOOM));

    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::BLOOM_FADE, "Fade",
        NormalisableRange<float>(0.1f, 30.0f, 0.01f, 0.4f),  // skewed toward shorter
        ParamDefault::BLOOM_FADE, "s"));

    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::BLOOM_TONE, "Tone",
        NormalisableRange<float>(0.0f, 1.0f), ParamDefault::BLOOM_TONE));

    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::BLOOM_BLEND, "Blend",
        NormalisableRange<float>(0.0f, 1.0f), ParamDefault::BLOOM_BLEND));

    // ---- Engine B: Swarm ----
    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::SWARM_ORBIT, "Orbit",
        NormalisableRange<float>(0.0f, 1.0f), ParamDefault::SWARM_ORBIT));

    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::SWARM_WEAVE, "Weave",
        NormalisableRange<float>(0.0f, 1.0f), ParamDefault::SWARM_WEAVE));

    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::SWARM_CLUSTER, "Cluster",
        NormalisableRange<float>(0.0f, 1.0f), ParamDefault::SWARM_CLUSTER));

    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::SWARM_RETURN, "Return",
        NormalisableRange<float>(0.0f, 0.98f), ParamDefault::SWARM_RETURN));

    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::SWARM_DRIFT, "Drift",
        NormalisableRange<float>(0.0f, 1.0f), ParamDefault::SWARM_DRIFT));

    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::SWARM_MOTION, "Motion",
        NormalisableRange<float>(0.01f, 5.0f, 0.01f, 0.5f),
        ParamDefault::SWARM_MOTION, "Hz"));

    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::SWARM_BLEND, "Blend",
        NormalisableRange<float>(0.0f, 1.0f), ParamDefault::SWARM_BLEND));

    // ---- Engine C: Ascend ----
    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::ASCEND_LIFT, "Lift",
        NormalisableRange<float>(-12.0f, 12.0f, 1.0f),
        ParamDefault::ASCEND_LIFT, "st"));

    params.push_back(std::make_unique<AudioParameterChoice>(
        ParamID::ASCEND_PATH, "Path",
        StringArray{"Rise", "Fall", "Twin", "Ghost", "Clear"}, 0));

    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::ASCEND_BLOOM, "Bloom",
        NormalisableRange<float>(0.0f, 1.0f), ParamDefault::ASCEND_BLOOM));

    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::ASCEND_VASTNESS, "Vastness",
        NormalisableRange<float>(0.0f, 1.0f), ParamDefault::ASCEND_VASTNESS));

    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::ASCEND_RETURN, "Return",
        NormalisableRange<float>(0.0f, 0.98f), ParamDefault::ASCEND_RETURN));

    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::ASCEND_AIR, "Air",
        NormalisableRange<float>(0.0f, 1.0f), ParamDefault::ASCEND_AIR));

    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::ASCEND_SHADE, "Shade",
        NormalisableRange<float>(0.0f, 1.0f), ParamDefault::ASCEND_SHADE));

    params.push_back(std::make_unique<AudioParameterFloat>(
        ParamID::ASCEND_BLEND, "Blend",
        NormalisableRange<float>(0.0f, 1.0f), ParamDefault::ASCEND_BLEND));

    return { params.begin(), params.end() };
}
