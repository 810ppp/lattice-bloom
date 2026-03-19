#include "SwarmEngine.h"
#include <algorithm>
#include <cmath>

void SwarmEngine::prepare(double sampleRate, int maxBlockSize)
{
    sampleRate_ = sampleRate;
    float maxOrbitMs = 500.0f;  // max orbit delay
    float maxWeaveMs = 100.0f;  // max voice offset

    for (int i = 0; i < kNumVoices; ++i)
    {
        int maxSamples = static_cast<int>((maxOrbitMs + maxWeaveMs + kVoiceOffsetMs[i])
                                           * sampleRate_ / 1000.0f) + 16;
        voices_[i].line.preparePow2(maxSamples);
        voices_[i].lfo.prepare(0.1f + static_cast<float>(i) * 0.07f,
                                static_cast<float>(sampleRate_));
        voices_[i].damper.setLowpass(5000.0f, static_cast<float>(sampleRate_));
    }
    mixBufL_.resize(static_cast<size_t>(maxBlockSize), 0.0f);
    mixBufR_.resize(static_cast<size_t>(maxBlockSize), 0.0f);
    updateVoices();
}

void SwarmEngine::process(juce::AudioBuffer<float>& buffer, int numSamples)
{
    auto* L = buffer.getWritePointer(0);
    auto* R = buffer.getNumChannels() > 1 ? buffer.getWritePointer(1) : nullptr;

    float inputGain = frozen_ ? 0.0f : 1.0f;
    float driftDepth = drift_ * 20.0f * static_cast<float>(sampleRate_) / 1000.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        float inL = L[i];
        float inR = R ? R[i] : inL;
        float inMono = (inL + inR) * 0.5f;

        float wetL = 0.0f, wetR = 0.0f;

        for (int v = 0; v < kNumVoices; ++v)
        {
            float mod  = voices_[v].lfo.tick() * driftDepth;
            float del  = static_cast<float>(voices_[v].baseDelay) + mod;
            del        = std::max(1.0f, del);

            float read = voices_[v].line.readLinear(del);
            read       = voices_[v].damper.process(read);

            // Cluster: bleed between voices (approximate cross-mixing)
            float write = inputGain * inMono + returnAmt_ * read * (1.0f - cluster_);
            voices_[v].line.write(write + cluster_ * accum_ * returnAmt_);

            // Pan alternate voices L/R for stereo width
            if (v % 2 == 0) wetL += read;
            else             wetR += read;
        }

        wetL /= static_cast<float>(kNumVoices / 2);
        wetR /= static_cast<float>(kNumVoices / 2);
        accum_ = (wetL + wetR) * 0.5f;

        L[i] = inL + blend_ * (wetL - inL);
        if (R) R[i] = inR + blend_ * (wetR - inR);
    }
}

void SwarmEngine::reset()
{
    for (auto& v : voices_) {
        v.line.reset();
        v.lfo.reset();
        v.damper.reset();
    }
    accum_ = 0.0f;
}

void SwarmEngine::setFrozen(bool f) { frozen_ = f; }

void SwarmEngine::setOrbit(float orbit)
{
    orbit_ = std::clamp(orbit, 0.0f, 1.0f);
    updateVoices();
}

void SwarmEngine::setWeave(float weave)
{
    weave_ = std::clamp(weave, 0.0f, 1.0f);
    updateVoices();
}

void SwarmEngine::setCluster(float c)  { cluster_   = std::clamp(c, 0.0f, 1.0f); }
void SwarmEngine::setReturn(float r)   { returnAmt_ = std::clamp(r, 0.0f, 0.98f); }
void SwarmEngine::setDrift(float d)    { drift_     = std::clamp(d, 0.0f, 1.0f); }
void SwarmEngine::setBlend(float wet)  { blend_     = wet; }

void SwarmEngine::setMotion(float hz)
{
    motionHz_ = hz;
    for (int i = 0; i < kNumVoices; ++i)
        voices_[i].lfo.setRate(hz + static_cast<float>(i) * 0.07f,
                               static_cast<float>(sampleRate_));
}

void SwarmEngine::updateVoices()
{
    float orbitMs = 10.0f + orbit_ * 490.0f;  // 10ms..500ms
    float spreadMs = weave_ * 80.0f;

    for (int i = 0; i < kNumVoices; ++i)
    {
        float delMs = orbitMs + kVoiceOffsetMs[i] * spreadMs / 100.0f;
        voices_[i].baseDelay = static_cast<int>(delMs * sampleRate_ / 1000.0f);
    }
}
