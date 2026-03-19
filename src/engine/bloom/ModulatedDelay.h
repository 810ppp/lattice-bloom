#pragma once
#include "dsp/DelayLine.h"
#include "dsp/LFO.h"
#include "dsp/OnePoleFilter.h"
#include <array>

// Late-reflection tank with slow LFO modulation.
// Two cross-coupled delay lines (stereo) with damping filter per line.
// "Fade" controls the decay (feedback coefficient), "Tone" controls damping frequency.
class ModulatedDelay {
public:
    void prepare(double sampleRate, int maxBlockSize);
    void reset();

    // Process one stereo sample pair. Returns wet output (in-place via out).
    void processSample(float inL, float inR, float& outL, float& outR);

    void setVastness(float vastness);   // 0..1 → base delay length
    void setFade(float decaySeconds);   // 0.1..30 → feedback coefficient
    void setTone(float tone);           // 0..1 → LP cutoff (dark..bright)
    void setFrozen(bool frozen) { frozen_ = frozen; }

private:
    static constexpr float kBaseLengthMs[2] = { 87.17f, 62.43f };  // prime-ish
    static constexpr float kModDepthMs      = 1.2f;
    static constexpr float kModRateHz       = 0.21f;

    struct TankLine {
        DelayLine    line;
        OnePoleFilter damper;
        LFO           lfo;
        int           baseDelay { 0 };
    };

    std::array<TankLine, 2> tank_;
    double sampleRate_ { 44100.0 };
    float  feedback_   { 0.5f };
    float  vastness_   { 0.5f };
    bool   frozen_     { false };

    void updateDelays();
};
