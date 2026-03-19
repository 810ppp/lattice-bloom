#include "ShimmerVerb.h"
#include <cmath>
#include <algorithm>

void ShimmerVerb::prepare(double sampleRate, int /*maxBlockSize*/)
{
    sampleRate_ = sampleRate;
    int maxMs = static_cast<int>((71.17f * 3.0f + kModDepthMs * 2.0f) * sampleRate_ / 1000.0f) + 16;
    tankL_.preparePow2(maxMs);
    tankR_.preparePow2(maxMs);

    dampL_.setLowpass(6000.0f, static_cast<float>(sampleRate_));
    dampR_.setLowpass(6000.0f, static_cast<float>(sampleRate_));
    airFilterL_.setHighpass(4000.0f, static_cast<float>(sampleRate_));
    airFilterR_.setHighpass(4000.0f, static_cast<float>(sampleRate_));

    modL_.prepare(0.17f, static_cast<float>(sampleRate_));
    modR_.prepare(0.23f, static_cast<float>(sampleRate_));

    updateDelays();
}

void ShimmerVerb::reset()
{
    tankL_.reset(); tankR_.reset();
    dampL_.reset(); dampR_.reset();
    airFilterL_.reset(); airFilterR_.reset();
    modL_.reset(); modR_.reset();
    lastOutL_ = lastOutR_ = 0.0f;
}

void ShimmerVerb::processSample(float inL, float inR,
                                 float pitchFbL, float pitchFbR,
                                 float& outL, float& outR)
{
    float inputGain = frozen_ ? 0.0f : 1.0f;

    float modDepth = kModDepthMs * static_cast<float>(sampleRate_) / 1000.0f;
    float dL = static_cast<float>(delayL_) + modL_.tick() * modDepth;
    float dR = static_cast<float>(delayR_) + modR_.tick() * modDepth;
    dL = std::max(1.0f, dL);
    dR = std::max(1.0f, dR);

    float readL = tankL_.readLinear(dL);
    float readR = tankR_.readLinear(dR);

    readL = dampL_.process(readL);
    readR = dampR_.process(readR);

    // Write: input + pitch-shifted feedback + normal feedback
    tankL_.write(inputGain * inL + returnAmt_ * (readR + pitchFbL));
    tankR_.write(inputGain * inR + returnAmt_ * (readL + pitchFbR));

    lastOutL_ = readL;
    lastOutR_ = readR;
    outL      = readL;
    outR      = readR;
}

void ShimmerVerb::setVastness(float v)
{
    vastness_ = std::clamp(v, 0.0f, 1.0f);
    updateDelays();
}

void ShimmerVerb::setBloom(float b)
{
    float cutoff = 3000.0f + b * 10000.0f;
    dampL_.setLowpass(cutoff, static_cast<float>(sampleRate_));
    dampR_.setLowpass(cutoff, static_cast<float>(sampleRate_));
}

void ShimmerVerb::setReturn(float r)
{
    returnAmt_ = std::clamp(r, 0.0f, 0.98f);
}

void ShimmerVerb::setAir(float air)
{
    float cutoff = 2000.0f + air * 10000.0f;
    airFilterL_.setHighpass(cutoff, static_cast<float>(sampleRate_));
    airFilterR_.setHighpass(cutoff, static_cast<float>(sampleRate_));
}

void ShimmerVerb::setShade(float shade)
{
    float cutoff = 12000.0f - shade * 9000.0f;  // 12kHz..3kHz
    dampL_.setLowpass(cutoff, static_cast<float>(sampleRate_));
    dampR_.setLowpass(cutoff, static_cast<float>(sampleRate_));
}

void ShimmerVerb::updateDelays()
{
    float scale = 0.5f + vastness_ * 2.0f;
    delayL_ = static_cast<int>(kTankMs[0] * scale * sampleRate_ / 1000.0f);
    delayR_ = static_cast<int>(kTankMs[1] * scale * sampleRate_ / 1000.0f);
}
