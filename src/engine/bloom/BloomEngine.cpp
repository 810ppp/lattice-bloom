#include "BloomEngine.h"

void BloomEngine::prepare(double sampleRate, int maxBlockSize)
{
    sampleRate_ = sampleRate;
    diffuser_.prepare(sampleRate, maxBlockSize);
    tank_.prepare(sampleRate, maxBlockSize);
}

void BloomEngine::process(juce::AudioBuffer<float>& buffer, int numSamples)
{
    auto* L = buffer.getWritePointer(0);
    auto* R = buffer.getNumChannels() > 1 ? buffer.getWritePointer(1) : nullptr;

    for (int i = 0; i < numSamples; ++i)
    {
        float inL = L[i];
        float inR = R ? R[i] : inL;

        // Sum to mono for diffuser, then split back out
        float mono = (inL + inR) * 0.5f;
        float diff = diffuser_.processSample(mono);

        float wetL, wetR;
        tank_.processSample(diff, diff, wetL, wetR);

        L[i] = inL + blend_ * (wetL - inL);
        if (R) R[i] = inR + blend_ * (wetR - inR);
    }
}

void BloomEngine::reset()
{
    diffuser_.reset();
    tank_.reset();
}

void BloomEngine::setFrozen(bool f)
{
    frozen_ = f;
    tank_.setFrozen(f);
}

void BloomEngine::setVastness(float v)
{
    diffuser_.setVastness(v);
    tank_.setVastness(v);
}

void BloomEngine::setBloom(float b)
{
    diffuser_.setBloom(b);
}

void BloomEngine::setFade(float decaySec)
{
    tank_.setFade(decaySec);
}

void BloomEngine::setTone(float t)
{
    tank_.setTone(t);
}

void BloomEngine::setBlend(float wet)
{
    blend_ = wet;
}
