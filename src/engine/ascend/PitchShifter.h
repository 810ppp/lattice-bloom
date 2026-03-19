#pragma once
#include <vector>

// Overlap-Add (OLA) granular pitch shifter (mono).
// Phase 1: 4-grain OLA with Hanning window.
// Phase 2 upgrade path: replace internals with phase vocoder, keeping this interface.
class PitchShifter {
public:
    static constexpr int kNumGrains = 4;

    void prepare(double sampleRate, int maxBlockSize);
    void setSemitones(float semitones);   // -12..+12
    void process(const float* in, float* out, int numSamples);
    void reset();

private:
    struct Grain {
        std::vector<float> buffer;
        int   readPos   { 0 };
        int   writePos  { 0 };
        int   grainSize { 0 };
        float phase     { 0.0f };  // fractional read position
        float active    { false };
    };

    double sampleRate_{ 44100.0 };
    float  ratio_     { 1.0f };   // pitch ratio: semitones -> pow(2, st/12)
    int    grainSize_ { 2048 };

    std::vector<float> inputBuffer_;
    std::vector<float> outputBuffer_;
    std::vector<float> window_;
    int                inWritePos_{ 0 };
    float              phase_     { 0.0f };
    float              phaseOut_  { 0.0f };

    void buildWindow(int size);
};
