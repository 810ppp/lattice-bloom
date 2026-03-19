#pragma once
#include "engine/IEngine.h"
#include "engine/bloom/DiffuserChain.h"
#include "engine/bloom/ModulatedDelay.h"
#include "dsp/OnePoleFilter.h"

// Engine A — Bloom
// Algorithmic reverb: early diffusion → late tank with modulation.
// Signal flow: Input → DiffuserChain → ModulatedDelay → Output
class BloomEngine : public IEngine {
public:
    BloomEngine() = default;

    void prepare(double sampleRate, int maxBlockSize) override;
    void process(juce::AudioBuffer<float>& buffer, int numSamples) override;
    void reset()            override;
    void setFrozen(bool f)  override;

    // Parameter setters (called from PluginProcessor on audio thread)
    void setVastness(float v);
    void setBloom(float b);
    void setFade(float decaySec);
    void setTone(float t);
    void setBlend(float wet);

private:
    DiffuserChain  diffuser_;
    ModulatedDelay tank_;

    float blend_     { 0.5f };
    bool  frozen_    { false };
    double sampleRate_{ 44100.0 };
};
