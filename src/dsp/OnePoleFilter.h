#pragma once
#include <cmath>

// Header-only one-pole lowpass / highpass filter.
// Usage: call setLowpass(cutoffHz, sampleRate) then process() per sample.
class OnePoleFilter {
public:
    void setLowpass(float cutoffHz, float sampleRate)
    {
        float w = 2.0f * 3.14159265f * cutoffHz / sampleRate;
        a1_ = std::exp(-w);
        b0_ = 1.0f - a1_;
        isHighpass_ = false;
    }

    void setHighpass(float cutoffHz, float sampleRate)
    {
        setLowpass(cutoffHz, sampleRate);
        isHighpass_ = true;
    }

    float process(float x)
    {
        z1_ = b0_ * x + a1_ * z1_;
        return isHighpass_ ? x - z1_ : z1_;
    }

    void reset() { z1_ = 0.0f; }

private:
    float a1_        { 0.0f };
    float b0_        { 1.0f };
    float z1_        { 0.0f };
    bool  isHighpass_{ false };
};
