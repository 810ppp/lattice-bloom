#include "ModulatedDelay.h"
#include <cmath>
#include <algorithm>

void ModulatedDelay::prepare(double sampleRate, int /*maxBlockSize*/)
{
    sampleRate_ = sampleRate;
    for (int i = 0; i < 2; ++i)
    {
        int maxSamples = static_cast<int>((kBaseLengthMs[i] * 3.0f + kModDepthMs * 2.0f)
                                          * sampleRate_ / 1000.0f) + 16;
        tank_[i].line.preparePow2(maxSamples);
        tank_[i].lfo.prepare(kModRateHz + i * 0.03f, static_cast<float>(sampleRate_));
        tank_[i].damper.setLowpass(8000.0f, static_cast<float>(sampleRate_));
    }
    updateDelays();
}

void ModulatedDelay::reset()
{
    for (auto& t : tank_) {
        t.line.reset();
        t.lfo.reset();
        t.damper.reset();
    }
}

void ModulatedDelay::processSample(float inL, float inR, float& outL, float& outR)
{
    float inputGain = frozen_ ? 0.0f : 1.0f;

    // Cross-coupled tank: L reads from R line and vice versa.
    float modL = tank_[0].lfo.tick() * kModDepthMs * static_cast<float>(sampleRate_) / 1000.0f;
    float modR = tank_[1].lfo.tick() * kModDepthMs * static_cast<float>(sampleRate_) / 1000.0f;

    float delL = static_cast<float>(tank_[0].baseDelay) + modL;
    float delR = static_cast<float>(tank_[1].baseDelay) + modR;

    delL = std::max(1.0f, delL);
    delR = std::max(1.0f, delR);

    float readL = tank_[0].line.readLinear(delL);
    float readR = tank_[1].line.readLinear(delR);

    // Damping inside the loop
    readL = tank_[0].damper.process(readL);
    readR = tank_[1].damper.process(readR);

    // Cross-coupled feedback: L feeds into R line, R into L line
    tank_[0].line.write(inputGain * inL + feedback_ * readR);
    tank_[1].line.write(inputGain * inR + feedback_ * readL);

    outL = readL;
    outR = readR;
}

void ModulatedDelay::setVastness(float vastness)
{
    vastness_ = std::clamp(vastness, 0.0f, 1.0f);
    updateDelays();
}

void ModulatedDelay::setFade(float decaySeconds)
{
    // Convert RT60 to per-sample gain: g = 10^(-3*T_loop/RT60)
    // Approximate loop time (average of two tank lines)
    float loopMs = (kBaseLengthMs[0] + kBaseLengthMs[1]) * 0.5f * (0.5f + vastness_ * 2.0f);
    float loopSec = loopMs / 1000.0f;
    decaySeconds  = std::max(0.01f, decaySeconds);
    feedback_     = std::pow(10.0f, -3.0f * loopSec / decaySeconds);
    feedback_     = std::min(feedback_, 0.9999f);
}

void ModulatedDelay::setTone(float tone)
{
    // tone 0 = very dark (500Hz), tone 1 = bright (16kHz)
    float cutoff = 500.0f * std::pow(32.0f, tone);  // 500..16000 Hz
    for (auto& t : tank_)
        t.damper.setLowpass(cutoff, static_cast<float>(sampleRate_));
}

void ModulatedDelay::updateDelays()
{
    float scale = 0.5f + vastness_ * 2.0f;
    for (int i = 0; i < 2; ++i)
        tank_[i].baseDelay = static_cast<int>(kBaseLengthMs[i] * scale * sampleRate_ / 1000.0f);
}
