#pragma once
#include "dsp/DelayLine.h"
#include <array>

// 4-stage Schroeder allpass diffuser network.
// Delay lengths are mutually prime to avoid flutter echoes.
// "Vastness" scales all delay lengths; "Bloom" controls the allpass gain coefficient.
class DiffuserChain {
public:
    static constexpr int kNumStages = 4;

    void prepare(double sampleRate, int maxBlockSize);
    void reset();

    // Process a single mono sample through all 4 allpass stages.
    float processSample(float x);

    void setVastness(float vastness);   // 0..1 → scale delay lengths
    void setBloom(float bloom);          // 0..1 → allpass gain g

private:
    // Base delay lengths in ms at 44.1kHz, scaled at prepare() time.
    static constexpr float kBaseDelaysMs[kNumStages] = {3.22f, 2.43f, 8.59f, 6.28f};

    struct AllpassStage {
        DelayLine line;
        int       delaySamples{ 0 };
        float     g{ 0.5f };
        float     z1{ 0.0f };  // state (not used in delay-based allpass; kept for clarity)
    };

    std::array<AllpassStage, kNumStages> stages_;
    double sampleRate_ { 44100.0 };
    float  vastness_   { 0.5f };
    float  bloom_      { 0.5f };

    void updateDelays();
};
