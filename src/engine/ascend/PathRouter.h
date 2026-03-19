#pragma once
#include "PitchShifter.h"
#include <array>
#include <vector>

// Routes ShimmerVerb tank output through pitch shifter(s) based on Path mode.
// Path modes:
//   0 = Rise  — shift up by +Lift
//   1 = Fall  — shift down by -Lift
//   2 = Twin  — up AND down simultaneously
//   3 = Ghost — reverse-phase grain (spectral inversion feel)
//   4 = Clear — no pitch shift (pure feedback reverb)
class PathRouter {
public:
    enum class Mode { Rise = 0, Fall = 1, Twin = 2, Ghost = 3, Clear = 4 };

    void prepare(double sampleRate, int maxBlockSize);
    void reset();

    void setMode(Mode mode);
    void setLift(float semitones);  // -12..+12

    // Process tank output through pitch shifter(s).
    // Returns the pitch-shifted signal to feed back into ShimmerVerb.
    void process(const float* inL, const float* inR,
                 float* outL, float* outR, int numSamples);

private:
    Mode  mode_     { Mode::Rise };
    float lift_     { 12.0f };

    PitchShifter shifterUp_;    // +Lift
    PitchShifter shifterDown_;  // -Lift

    std::vector<float> tmpL_, tmpR_;
    std::vector<float> tmpDL_, tmpDR_;

    void updateShifters();
};
