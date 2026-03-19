#include "PitchShifter.h"
#include <cmath>
#include <algorithm>
#include <cassert>

void PitchShifter::prepare(double sampleRate, int /*maxBlockSize*/)
{
    sampleRate_ = sampleRate;
    // Grain size ~46ms at target sample rate (good for shimmer)
    grainSize_ = static_cast<int>(sampleRate_ * 0.046);
    // Round to nearest power of 2 for efficient wrapping
    int sz = 1;
    while (sz < grainSize_) sz <<= 1;
    grainSize_ = sz;

    int bufSize = grainSize_ * 4;
    inputBuffer_.assign(static_cast<size_t>(bufSize), 0.0f);
    outputBuffer_.assign(static_cast<size_t>(bufSize), 0.0f);
    buildWindow(grainSize_);
    phase_    = 0.0f;
    phaseOut_ = 0.0f;
    inWritePos_ = 0;
}

void PitchShifter::setSemitones(float semitones)
{
    ratio_ = std::pow(2.0f, semitones / 12.0f);
}

void PitchShifter::reset()
{
    std::fill(inputBuffer_.begin(), inputBuffer_.end(), 0.0f);
    std::fill(outputBuffer_.begin(), outputBuffer_.end(), 0.0f);
    phase_      = 0.0f;
    phaseOut_   = 0.0f;
    inWritePos_ = 0;
}

void PitchShifter::process(const float* in, float* out, int numSamples)
{
    int bufMask = static_cast<int>(inputBuffer_.size()) - 1;
    int outMask = static_cast<int>(outputBuffer_.size()) - 1;

    for (int i = 0; i < numSamples; ++i)
    {
        // Write input into circular buffer
        inputBuffer_[inWritePos_ & bufMask] = in[i];
        inWritePos_++;

        // Overlap-add: read two overlapping grains 180 degrees apart
        // grain A at phase_, grain B at phase_ + 0.5
        auto readGrain = [&](float ph) -> float {
            float grainPhase = ph - std::floor(ph);  // 0..1 within grain
            int   sample     = static_cast<int>(grainPhase * static_cast<float>(grainSize_));
            sample           = std::min(sample, grainSize_ - 1);

            // Read position in input buffer: current position minus grainSize offset, scaled by ratio
            float readOffset = static_cast<float>(grainSize_) - static_cast<float>(sample) * ratio_;
            float readPos    = static_cast<float>(inWritePos_) - readOffset;

            int   r0   = static_cast<int>(readPos) & bufMask;
            int   r1   = (r0 + 1) & bufMask;
            float frac = readPos - std::floor(readPos);
            float s    = inputBuffer_[r0] + frac * (inputBuffer_[r1] - inputBuffer_[r0]);

            return s * window_[sample];
        };

        float grainA = readGrain(phase_);
        float grainB = readGrain(phase_ + 0.5f);

        out[i] = grainA + grainB;

        // Advance phase based on ratio (how fast we consume grains)
        phase_ += 1.0f / static_cast<float>(grainSize_);
        if (phase_ >= 1.0f) phase_ -= 1.0f;
    }
}

void PitchShifter::buildWindow(int size)
{
    window_.resize(static_cast<size_t>(size));
    for (int i = 0; i < size; ++i)
    {
        // Hanning window
        window_[static_cast<size_t>(i)] = 0.5f * (1.0f - std::cos(2.0f * 3.14159265f
                                                   * static_cast<float>(i) / static_cast<float>(size - 1)));
    }
}
