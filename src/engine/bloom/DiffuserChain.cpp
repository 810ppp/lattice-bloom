#include "DiffuserChain.h"
#include <algorithm>

void DiffuserChain::prepare(double sampleRate, int /*maxBlockSize*/)
{
    sampleRate_ = sampleRate;
    for (int i = 0; i < kNumStages; ++i)
    {
        int maxSamples = static_cast<int>(kBaseDelaysMs[i] * 3.0f * sampleRate_ / 1000.0f) + 1;
        stages_[i].line.preparePow2(maxSamples);
        stages_[i].g = 0.5f;
    }
    updateDelays();
}

void DiffuserChain::reset()
{
    for (auto& s : stages_)
        s.line.reset();
}

float DiffuserChain::processSample(float x)
{
    // Schroeder allpass: y = -g*x + x[n-D] + g*y[n-D]
    for (auto& s : stages_)
    {
        float delayed = s.line.read(s.delaySamples);
        float out     = -s.g * x + delayed + s.g * 0.0f;  // standard schroeder
        // Correct Schroeder allpass formulation:
        // v = x + g * delayed_out  (we store v in the delay line)
        float v = x + s.g * delayed;
        s.line.write(v);
        out = delayed - s.g * v;
        x   = out;
    }
    return x;
}

void DiffuserChain::setVastness(float vastness)
{
    vastness_ = std::clamp(vastness, 0.0f, 1.0f);
    updateDelays();
}

void DiffuserChain::setBloom(float bloom)
{
    bloom_ = std::clamp(bloom, 0.0f, 0.9f);
    for (auto& s : stages_)
        s.g = 0.3f + bloom_ * 0.55f;  // map 0..1 to 0.3..0.85
}

void DiffuserChain::updateDelays()
{
    float scale = 0.5f + vastness_ * 2.0f;  // 0.5x..2.5x
    for (int i = 0; i < kNumStages; ++i)
    {
        stages_[i].delaySamples = static_cast<int>(
            kBaseDelaysMs[i] * scale * sampleRate_ / 1000.0f);
        stages_[i].delaySamples = std::max(1, stages_[i].delaySamples);
    }
}
