#pragma once
#include "engine/IEngine.h"
#include "dsp/DelayLine.h"
#include "dsp/LFO.h"
#include "dsp/OnePoleFilter.h"
#include <array>
#include <vector>

// Engine B — Swarm
// Group delay / nebula effect: multiple modulated delay lines that build up
// into a dense, particle-fog-like space.
// Phase 1: functional implementation with 8 delay voices.
// Phase 2: AllpassChain and ClusterVoice extensions.
class SwarmEngine : public IEngine {
public:
    SwarmEngine() = default;

    void prepare(double sampleRate, int maxBlockSize) override;
    void process(juce::AudioBuffer<float>& buffer, int numSamples) override;
    void reset()           override;
    void setFrozen(bool f) override;

    void setOrbit(float orbit);     // base delay time 0..1
    void setWeave(float weave);     // spread of delay times 0..1
    void setCluster(float cluster); // mix amount between voices 0..1
    void setReturn(float ret);      // feedback 0..0.98
    void setDrift(float drift);     // modulation depth 0..1
    void setMotion(float motionHz); // modulation rate Hz
    void setBlend(float wet);

private:
    static constexpr int kNumVoices = 8;

    // Prime-ish offsets for voice spacing (in ms, relative to orbit)
    static constexpr float kVoiceOffsetMs[kNumVoices] = {
        0.0f, 7.13f, 13.47f, 21.09f, 34.71f, 51.23f, 73.51f, 97.17f
    };

    struct Voice {
        DelayLine   line;
        LFO         lfo;
        OnePoleFilter damper;
        int         baseDelay{ 0 };
    };

    std::array<Voice, kNumVoices> voices_;
    double  sampleRate_{ 44100.0 };
    float   orbit_    { 0.3f };
    float   weave_    { 0.5f };
    float   cluster_  { 0.5f };
    float   returnAmt_{ 0.5f };
    float   drift_    { 0.3f };
    float   motionHz_ { 0.3f };
    float   blend_    { 0.5f };
    bool    frozen_   { false };

    std::vector<float> mixBufL_, mixBufR_;
    float   accum_{ 0.0f };  // running feedback accumulator (mono)

    void updateVoices();
};
