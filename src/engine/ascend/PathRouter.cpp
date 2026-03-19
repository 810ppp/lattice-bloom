#include "PathRouter.h"
#include <algorithm>
#include <cmath>

void PathRouter::prepare(double sampleRate, int maxBlockSize)
{
    shifterUp_.prepare(sampleRate, maxBlockSize);
    shifterDown_.prepare(sampleRate, maxBlockSize);
    tmpL_.resize(static_cast<size_t>(maxBlockSize), 0.0f);
    tmpR_.resize(static_cast<size_t>(maxBlockSize), 0.0f);
    tmpDL_.resize(static_cast<size_t>(maxBlockSize), 0.0f);
    tmpDR_.resize(static_cast<size_t>(maxBlockSize), 0.0f);
    updateShifters();
}

void PathRouter::reset()
{
    shifterUp_.reset();
    shifterDown_.reset();
}

void PathRouter::setMode(Mode mode)
{
    mode_ = mode;
    updateShifters();
}

void PathRouter::setLift(float semitones)
{
    lift_ = semitones;
    updateShifters();
}

void PathRouter::process(const float* inL, const float* inR,
                          float* outL, float* outR, int numSamples)
{
    switch (mode_)
    {
        case Mode::Rise:
            shifterUp_.process(inL, outL, numSamples);
            shifterUp_.process(inR, outR, numSamples);
            break;

        case Mode::Fall:
            shifterDown_.process(inL, outL, numSamples);
            shifterDown_.process(inR, outR, numSamples);
            break;

        case Mode::Twin:
            shifterUp_.process(inL, tmpL_.data(), numSamples);
            shifterUp_.process(inR, tmpR_.data(), numSamples);
            shifterDown_.process(inL, tmpDL_.data(), numSamples);
            shifterDown_.process(inR, tmpDR_.data(), numSamples);
            for (int i = 0; i < numSamples; ++i) {
                outL[i] = (tmpL_[i] + tmpDL_[i]) * 0.5f;
                outR[i] = (tmpR_[i] + tmpDR_[i]) * 0.5f;
            }
            break;

        case Mode::Ghost:
            // Phase-inverted mix of up-shifted signal — spectral ghosting feel
            shifterUp_.process(inL, tmpL_.data(), numSamples);
            shifterUp_.process(inR, tmpR_.data(), numSamples);
            for (int i = 0; i < numSamples; ++i) {
                outL[i] = inL[i] * 0.3f - tmpL_[i] * 0.7f;
                outR[i] = inR[i] * 0.3f - tmpR_[i] * 0.7f;
            }
            break;

        case Mode::Clear:
        default:
            std::copy(inL, inL + numSamples, outL);
            std::copy(inR, inR + numSamples, outR);
            break;
    }
}

void PathRouter::updateShifters()
{
    shifterUp_.setSemitones(lift_);
    shifterDown_.setSemitones(-lift_);
}
