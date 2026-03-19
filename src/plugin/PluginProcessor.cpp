#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

LatticeBloomProcessor::LatticeBloomProcessor()
    : AudioProcessor(BusesProperties()
          .withInput ("Input",  juce::AudioChannelSet::stereo(), true)
          .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "LatticeBloom", createParameterLayout())
{
    cacheParameterPointers();
}

void LatticeBloomProcessor::cacheParameterPointers()
{
    auto get = [&](const char* id) {
        return apvts.getRawParameterValue(id);
    };
    pEngineSelect_   = get(ParamID::ENGINE_SELECT);
    pFreeze_         = get(ParamID::FREEZE);
    pOutputTrim_     = get(ParamID::OUTPUT_TRIM);

    pBloomVastness_  = get(ParamID::BLOOM_VASTNESS);
    pBloomBloom_     = get(ParamID::BLOOM_BLOOM);
    pBloomFade_      = get(ParamID::BLOOM_FADE);
    pBloomTone_      = get(ParamID::BLOOM_TONE);
    pBloomBlend_     = get(ParamID::BLOOM_BLEND);

    pSwarmOrbit_     = get(ParamID::SWARM_ORBIT);
    pSwarmWeave_     = get(ParamID::SWARM_WEAVE);
    pSwarmCluster_   = get(ParamID::SWARM_CLUSTER);
    pSwarmReturn_    = get(ParamID::SWARM_RETURN);
    pSwarmDrift_     = get(ParamID::SWARM_DRIFT);
    pSwarmMotion_    = get(ParamID::SWARM_MOTION);
    pSwarmBlend_     = get(ParamID::SWARM_BLEND);

    pAscendLift_     = get(ParamID::ASCEND_LIFT);
    pAscendPath_     = get(ParamID::ASCEND_PATH);
    pAscendBloom_    = get(ParamID::ASCEND_BLOOM);
    pAscendVastness_ = get(ParamID::ASCEND_VASTNESS);
    pAscendReturn_   = get(ParamID::ASCEND_RETURN);
    pAscendAir_      = get(ParamID::ASCEND_AIR);
    pAscendShade_    = get(ParamID::ASCEND_SHADE);
    pAscendBlend_    = get(ParamID::ASCEND_BLEND);
}

void LatticeBloomProcessor::pushParamsToEngines()
{
    // Bloom
    bloomEngine_.setVastness(pBloomVastness_->load());
    bloomEngine_.setBloom   (pBloomBloom_->load());
    bloomEngine_.setFade    (pBloomFade_->load());
    bloomEngine_.setTone    (pBloomTone_->load());
    bloomEngine_.setBlend   (pBloomBlend_->load());

    // Swarm
    swarmEngine_.setOrbit  (pSwarmOrbit_->load());
    swarmEngine_.setWeave  (pSwarmWeave_->load());
    swarmEngine_.setCluster(pSwarmCluster_->load());
    swarmEngine_.setReturn (pSwarmReturn_->load());
    swarmEngine_.setDrift  (pSwarmDrift_->load());
    swarmEngine_.setMotion (pSwarmMotion_->load());
    swarmEngine_.setBlend  (pSwarmBlend_->load());

    // Ascend
    ascendEngine_.setLift    (pAscendLift_->load());
    ascendEngine_.setPath    (static_cast<int>(pAscendPath_->load()));
    ascendEngine_.setBloom   (pAscendBloom_->load());
    ascendEngine_.setVastness(pAscendVastness_->load());
    ascendEngine_.setReturn  (pAscendReturn_->load());
    ascendEngine_.setAir     (pAscendAir_->load());
    ascendEngine_.setShade   (pAscendShade_->load());
    ascendEngine_.setBlend   (pAscendBlend_->load());

    // Freeze (global)
    bool frz = pFreeze_->load() > 0.5f;
    freeze_.setActive(frz);
    bloomEngine_.setFrozen(frz);
    swarmEngine_.setFrozen(frz);
    ascendEngine_.setFrozen(frz);
}

IEngine* LatticeBloomProcessor::activeEngine()
{
    int sel = static_cast<int>(pEngineSelect_->load());
    switch (sel) {
        case 0: return &bloomEngine_;
        case 1: return &swarmEngine_;
        case 2: return &ascendEngine_;
        default: return &bloomEngine_;
    }
}

bool LatticeBloomProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    auto in = layouts.getMainInputChannelSet();
    return in == juce::AudioChannelSet::stereo() || in == juce::AudioChannelSet::mono();
}

void LatticeBloomProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    bloomEngine_.prepare(sampleRate, samplesPerBlock);
    swarmEngine_.prepare(sampleRate, samplesPerBlock);
    ascendEngine_.prepare(sampleRate, samplesPerBlock);
    pushParamsToEngines();
}

void LatticeBloomProcessor::releaseResources() {}

void LatticeBloomProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                          juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    pushParamsToEngines();

    int numSamples  = buffer.getNumSamples();
    int numChannels = buffer.getNumChannels();

    // Mono input: promote to stereo in a temporary stereo buffer so engines always see 2 ch
    if (numChannels == 1)
    {
        juce::AudioBuffer<float> stereo(2, numSamples);
        stereo.copyFrom(0, 0, buffer, 0, 0, numSamples);
        stereo.copyFrom(1, 0, buffer, 0, 0, numSamples);
        activeEngine()->process(stereo, numSamples);
        buffer.copyFrom(0, 0, stereo, 0, 0, numSamples);
    }
    else
    {
        activeEngine()->process(buffer, numSamples);
    }

    // Output trim (dB)
    float trimGain = std::pow(10.0f, pOutputTrim_->load() / 20.0f);
    if (std::abs(trimGain - 1.0f) > 0.001f)
        buffer.applyGain(trimGain);
}

juce::AudioProcessorEditor* LatticeBloomProcessor::createEditor()
{
    return new LatticeBloomEditor(*this);
}

void LatticeBloomProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void LatticeBloomProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState && xmlState->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
}

// Plugin entry point (required by JUCE)
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new LatticeBloomProcessor();
}
