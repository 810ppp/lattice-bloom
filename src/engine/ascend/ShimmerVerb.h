#pragma once
#include "dsp/DelayLine.h"
#include "dsp/OnePoleFilter.h"
#include "dsp/LFO.h"

// Feedback reverb tank designed for Ascend engine.
// The pitch shifter sits inside this feedback loop.
class ShimmerVerb {
public:
    void prepare(double sampleRate, int maxBlockSize);
    void reset();

    // Process one stereo sample.
    // pitchWetL/R: output of PitchShifter for this sample (fed back into tank).
    void processSample(float inL, float inR,
                       float pitchFbL, float pitchFbR,
                       float& outL, float& outR);

    void setVastness(float v);
    void setBloom(float b);
    void setReturn(float returnAmt);    // feedback amount 0..0.98
    void setAir(float air);             // high shelf
    void setShade(float shade);         // low shelf / LP
    void setFrozen(bool f) { frozen_ = f; }

    // Read the current tank output (used to feed into PitchShifter).
    float getTankOutL() const { return lastOutL_; }
    float getTankOutR() const { return lastOutR_; }

private:
    static constexpr float kTankMs[2] = { 54.31f, 71.17f };

    DelayLine     tankL_, tankR_;
    OnePoleFilter dampL_, dampR_;
    OnePoleFilter airFilterL_, airFilterR_;
    LFO           modL_, modR_;

    double sampleRate_{ 44100.0 };
    float  returnAmt_ { 0.6f };
    float  vastness_  { 0.5f };
    int    delayL_    { 0 };
    int    delayR_    { 0 };
    float  lastOutL_  { 0.0f };
    float  lastOutR_  { 0.0f };
    bool   frozen_    { false };

    static constexpr float kModDepthMs = 0.8f;
    void updateDelays();
};
