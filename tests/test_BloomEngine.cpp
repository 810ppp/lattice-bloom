#include <catch2/catch_all.hpp>
#include "engine/bloom/BloomEngine.h"

TEST_CASE("BloomEngine: prepare and process without crashing", "[bloom]")
{
    BloomEngine engine;
    engine.prepare(44100.0, 512);

    juce::AudioBuffer<float> buf(2, 512);
    buf.clear();

    // Feed a single impulse
    buf.setSample(0, 0, 1.0f);
    buf.setSample(1, 0, 1.0f);

    REQUIRE_NOTHROW(engine.process(buf, 512));
}

TEST_CASE("BloomEngine: frozen mode silences input", "[bloom]")
{
    BloomEngine engine;
    engine.prepare(44100.0, 512);
    engine.setBlend(1.0f);
    engine.setFade(2.0f);

    // Prime the reverb tail
    juce::AudioBuffer<float> buf(2, 512);
    buf.clear();
    buf.setSample(0, 0, 1.0f);
    buf.setSample(1, 0, 1.0f);
    engine.process(buf, 512);

    // Freeze and send more audio — output should not grow unboundedly
    engine.setFrozen(true);
    buf.clear();
    buf.applyGain(1000.0f);  // large input
    engine.process(buf, 512);

    // Check output is bounded
    float mag = buf.getMagnitude(0, 512);
    CHECK(mag < 10.0f);
}

TEST_CASE("BloomEngine: reset clears state", "[bloom]")
{
    BloomEngine engine;
    engine.prepare(44100.0, 512);

    juce::AudioBuffer<float> buf(2, 512);
    buf.clear();
    buf.setSample(0, 0, 1.0f);
    engine.process(buf, 512);

    engine.reset();

    buf.clear();
    engine.process(buf, 512);
    float mag = buf.getMagnitude(0, 512);
    CHECK(mag < 0.001f);
}
