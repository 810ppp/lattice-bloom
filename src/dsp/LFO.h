#pragma once
#include <cmath>

// Header-only sine LFO.
// Call prepare() once, then tick() per sample to get -1..+1.
class LFO {
public:
    void prepare(float rateHz, float sampleRate)
    {
        phase_     = 0.0f;
        increment_ = rateHz / sampleRate;
    }

    void setRate(float rateHz, float sampleRate)
    {
        increment_ = rateHz / sampleRate;
    }

    float tick()
    {
        float out = std::sin(2.0f * 3.14159265f * phase_);
        phase_ += increment_;
        if (phase_ >= 1.0f) phase_ -= 1.0f;
        return out;
    }

    void reset() { phase_ = 0.0f; }

private:
    float phase_     { 0.0f };
    float increment_ { 0.0f };
};
