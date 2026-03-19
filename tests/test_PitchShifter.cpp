#include <catch2/catch_all.hpp>
#include "engine/ascend/PitchShifter.h"
#include <vector>

TEST_CASE("PitchShifter: prepare and process silence gives silence", "[pitch]")
{
    PitchShifter ps;
    ps.prepare(44100.0, 512);
    ps.setSemitones(12.0f);

    std::vector<float> in(512, 0.0f);
    std::vector<float> out(512, 0.0f);
    ps.process(in.data(), out.data(), 512);

    for (auto s : out)
        CHECK(s == Catch::Approx(0.0f).margin(1e-6));
}

TEST_CASE("PitchShifter: output is bounded after impulse", "[pitch]")
{
    PitchShifter ps;
    ps.prepare(44100.0, 512);
    ps.setSemitones(12.0f);

    std::vector<float> in(512, 0.0f);
    std::vector<float> out(512, 0.0f);
    in[0] = 1.0f;

    ps.process(in.data(), out.data(), 512);

    for (auto s : out)
        CHECK(std::abs(s) <= 2.0f);  // OLA output bounded
}

TEST_CASE("PitchShifter: reset clears state", "[pitch]")
{
    PitchShifter ps;
    ps.prepare(44100.0, 512);

    std::vector<float> in(512, 0.5f);
    std::vector<float> out(512, 0.0f);
    ps.process(in.data(), out.data(), 512);

    ps.reset();

    std::fill(in.begin(), in.end(), 0.0f);
    std::fill(out.begin(), out.end(), 0.0f);
    ps.process(in.data(), out.data(), 512);

    float sum = 0.0f;
    for (auto s : out) sum += std::abs(s);
    CHECK(sum < 0.01f);
}
