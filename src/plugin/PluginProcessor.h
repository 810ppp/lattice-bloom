#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginParameters.h"
#include "engine/IEngine.h"
#include "engine/bloom/BloomEngine.h"
#include "engine/swarm/SwarmEngine.h"
#include "engine/ascend/AscendEngine.h"
#include "dsp/Freeze.h"

class LatticeBloomProcessor : public juce::AudioProcessor {
public:
    LatticeBloomProcessor();
    ~LatticeBloomProcessor() override = default;

    // ---- AudioProcessor interface ----
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi()  const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 10.0; }

    int  getNumPrograms() override { return 1; }
    int  getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    // APVTS — public for editor access
    juce::AudioProcessorValueTreeState apvts;

private:
    BloomEngine   bloomEngine_;
    SwarmEngine   swarmEngine_;
    AscendEngine  ascendEngine_;
    Freeze        freeze_;

    // Cached parameter pointers (no APVTS lookup in processBlock)
    std::atomic<float>* pEngineSelect_    { nullptr };
    std::atomic<float>* pFreeze_          { nullptr };
    std::atomic<float>* pOutputTrim_      { nullptr };

    // Bloom
    std::atomic<float>* pBloomVastness_   { nullptr };
    std::atomic<float>* pBloomBloom_      { nullptr };
    std::atomic<float>* pBloomFade_       { nullptr };
    std::atomic<float>* pBloomTone_       { nullptr };
    std::atomic<float>* pBloomBlend_      { nullptr };

    // Swarm
    std::atomic<float>* pSwarmOrbit_      { nullptr };
    std::atomic<float>* pSwarmWeave_      { nullptr };
    std::atomic<float>* pSwarmCluster_    { nullptr };
    std::atomic<float>* pSwarmReturn_     { nullptr };
    std::atomic<float>* pSwarmDrift_      { nullptr };
    std::atomic<float>* pSwarmMotion_     { nullptr };
    std::atomic<float>* pSwarmBlend_      { nullptr };

    // Ascend
    std::atomic<float>* pAscendLift_      { nullptr };
    std::atomic<float>* pAscendPath_      { nullptr };
    std::atomic<float>* pAscendBloom_     { nullptr };
    std::atomic<float>* pAscendVastness_  { nullptr };
    std::atomic<float>* pAscendReturn_    { nullptr };
    std::atomic<float>* pAscendAir_       { nullptr };
    std::atomic<float>* pAscendShade_     { nullptr };
    std::atomic<float>* pAscendBlend_     { nullptr };

    void cacheParameterPointers();
    void pushParamsToEngines();

    IEngine* activeEngine();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LatticeBloomProcessor)
};
