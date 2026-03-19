#include <catch2/catch_all.hpp>
#include "engine/ascend/AscendEngine.h"

TEST_CASE("AscendEngine: prepare and process", "[ascend]")
{
    AscendEngine engine;
    engine.prepare(44100.0, 512);

    juce::AudioBuffer<float> buf(2, 512);
    buf.clear();
    buf.setSample(0, 0, 0.5f);
    buf.setSample(1, 0, 0.5f);

    REQUIRE_NOTHROW(engine.process(buf, 512));
}

TEST_CASE("AscendEngine: Rise/Fall/Twin/Ghost/Clear modes don't crash", "[ascend]")
{
    AscendEngine engine;
    engine.prepare(44100.0, 512);

    for (int mode = 0; mode <= 4; ++mode)
    {
        engine.setPath(mode);
        juce::AudioBuffer<float> buf(2, 512);
        buf.clear();
        buf.setSample(0, 0, 0.5f);
        REQUIRE_NOTHROW(engine.process(buf, 512));
    }
}

TEST_CASE("AscendEngine: shimmer builds with Return > 0", "[ascend]")
{
    AscendEngine engine;
    engine.prepare(44100.0, 512);
    engine.setLift(12.0f);
    engine.setPath(0);   // Rise
    engine.setReturn(0.7f);
    engine.setBlend(1.0f);

    juce::AudioBuffer<float> buf(2, 512);
    float prevMag = 0.0f;
    bool anyNonZero = false;

    for (int block = 0; block < 20; ++block)
    {
        buf.clear();
        if (block < 3) buf.setSample(0, 0, 0.8f);  // brief impulse
        engine.process(buf, 512);
        float mag = buf.getMagnitude(0, 512);
        if (mag > 0.0001f) anyNonZero = true;
    }

    CHECK(anyNonZero);
}
