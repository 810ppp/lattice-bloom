#pragma once
#include "engine/IEngine.h"
#include "engine/ascend/ShimmerVerb.h"
#include "engine/ascend/PathRouter.h"
#include <vector>

// Engine C — Ascend
// Shimmer reverb: ShimmerVerb tank with pitch-shifted feedback via PathRouter.
// Signal flow: Input → ShimmerVerb ←→ PathRouter (pitch feedback loop) → Output
class AscendEngine : public IEngine {
public:
    AscendEngine() = default;

    void prepare(double sampleRate, int maxBlockSize) override;
    void process(juce::AudioBuffer<float>& buffer, int numSamples) override;
    void reset()           override;
    void setFrozen(bool f) override;

    void setLift(float semitones);
    void setPath(int mode);           // PathRouter::Mode int
    void setBloom(float b);
    void setVastness(float v);
    void setReturn(float r);
    void setAir(float air);
    void setShade(float shade);
    void setBlend(float wet);

private:
    ShimmerVerb  verb_;
    PathRouter   router_;

    float        blend_    { 0.5f };
    bool         frozen_   { false };
    int          maxBlock_ { 512 };

    std::vector<float> tankBufL_, tankBufR_;  // per-block pitch input
    std::vector<float> pitchOutL_, pitchOutR_;
};
