#pragma once
#include <vector>
#include <cmath>
#include <cassert>

// Lock-free interpolating delay line (linear interpolation).
// Designed for real-time audio — no allocation after prepare().
class DelayLine {
public:
    void prepare(int maxDelaySamples)
    {
        assert(maxDelaySamples > 0);
        buffer_.assign(static_cast<size_t>(maxDelaySamples + 1), 0.0f);
        mask_  = buffer_.size() - 1;
        writeHead_ = 0;
        // Pad buffer size to power of 2 for efficient masking.
        // Caller must ensure maxDelaySamples+1 is already a power of 2,
        // or use the safe modulo path (mask_ = size-1 only if power of 2).
    }

    // Power-of-two version: fast modulo via bitmask.
    static int nextPow2(int n)
    {
        int p = 1;
        while (p < n) p <<= 1;
        return p;
    }

    void preparePow2(int maxDelaySamples)
    {
        int sz = nextPow2(maxDelaySamples + 1);
        buffer_.assign(static_cast<size_t>(sz), 0.0f);
        mask_      = static_cast<size_t>(sz - 1);
        writeHead_ = 0;
    }

    void reset() { std::fill(buffer_.begin(), buffer_.end(), 0.0f); }

    void write(float sample)
    {
        buffer_[writeHead_] = sample;
        writeHead_ = (writeHead_ + 1) & mask_;
    }

    // Integer delay read (no interpolation).
    float read(int delaySamples) const
    {
        size_t idx = (writeHead_ - 1 - static_cast<size_t>(delaySamples)) & mask_;
        return buffer_[idx];
    }

    // Linear interpolation read (fractional delay).
    float readLinear(float delaySamples) const
    {
        int    d0 = static_cast<int>(delaySamples);
        float  frac = delaySamples - static_cast<float>(d0);
        float  s0 = read(d0);
        float  s1 = read(d0 + 1);
        return s0 + frac * (s1 - s0);
    }

    int capacity() const { return static_cast<int>(buffer_.size()); }

private:
    std::vector<float> buffer_;
    size_t             mask_      { 0 };
    size_t             writeHead_ { 0 };
};
