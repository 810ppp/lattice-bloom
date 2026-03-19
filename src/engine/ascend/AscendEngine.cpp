#include "AscendEngine.h"
#include <algorithm>

void AscendEngine::prepare(double sampleRate, int maxBlockSize)
{
    maxBlock_ = maxBlockSize;
    verb_.prepare(sampleRate, maxBlockSize);
    router_.prepare(sampleRate, maxBlockSize);

    tankBufL_.resize(static_cast<size_t>(maxBlockSize), 0.0f);
    tankBufR_.resize(static_cast<size_t>(maxBlockSize), 0.0f);
    pitchOutL_.resize(static_cast<size_t>(maxBlockSize), 0.0f);
    pitchOutR_.resize(static_cast<size_t>(maxBlockSize), 0.0f);
}

void AscendEngine::process(juce::AudioBuffer<float>& buffer, int numSamples)
{
    auto* L = buffer.getWritePointer(0);
    auto* R = buffer.getNumChannels() > 1 ? buffer.getWritePointer(1) : nullptr;

    // Collect tank output from previous block (for pitch feedback this block)
    // On first block this is silence — correct.
    router_.process(tankBufL_.data(), tankBufR_.data(),
                    pitchOutL_.data(), pitchOutR_.data(), numSamples);

    for (int i = 0; i < numSamples; ++i)
    {
        float inL = L[i];
        float inR = R ? R[i] : inL;

        float wetL, wetR;
        verb_.processSample(inL, inR, pitchOutL_[i], pitchOutR_[i], wetL, wetR);

        // Save tank output for next block's pitch input
        tankBufL_[i] = wetL;
        tankBufR_[i] = wetR;

        L[i] = inL + blend_ * (wetL - inL);
        if (R) R[i] = inR + blend_ * (wetR - inR);
    }
}

void AscendEngine::reset()
{
    verb_.reset();
    router_.reset();
    std::fill(tankBufL_.begin(), tankBufL_.end(), 0.0f);
    std::fill(tankBufR_.begin(), tankBufR_.end(), 0.0f);
    std::fill(pitchOutL_.begin(), pitchOutL_.end(), 0.0f);
    std::fill(pitchOutR_.begin(), pitchOutR_.end(), 0.0f);
}

void AscendEngine::setFrozen(bool f)
{
    frozen_ = f;
    verb_.setFrozen(f);
}

void AscendEngine::setLift(float semitones) { router_.setLift(semitones); }

void AscendEngine::setPath(int mode)
{
    router_.setMode(static_cast<PathRouter::Mode>(mode));
}

void AscendEngine::setBloom(float b)  { verb_.setBloom(b); }
void AscendEngine::setVastness(float v){ verb_.setVastness(v); }
void AscendEngine::setReturn(float r)  { verb_.setReturn(r); }
void AscendEngine::setAir(float a)     { verb_.setAir(a); }
void AscendEngine::setShade(float s)   { verb_.setShade(s); }
void AscendEngine::setBlend(float wet) { blend_ = wet; }
