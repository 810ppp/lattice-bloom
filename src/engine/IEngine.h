#pragma once
#include <juce_audio_basics/juce_audio_basics.h>

// Pure interface that every DSP engine implements.
// PluginProcessor holds one instance of each engine and calls only the active one.
class IEngine {
public:
    virtual ~IEngine() = default;

    // Called once from prepareToPlay — allocate buffers here.
    virtual void prepare(double sampleRate, int maxBlockSize) = 0;

    // In-place stereo processing. Applies the wet signal; dry/wet mix is done outside.
    virtual void process(juce::AudioBuffer<float>& buffer, int numSamples) = 0;

    // Hard reset: clear all delay lines and internal state.
    virtual void reset() = 0;

    // Freeze: stop feeding new audio into delay lines; hold current tail.
    virtual void setFrozen(bool frozen) = 0;
};
