#pragma once
#include <atomic>

// Cross-cutting freeze state: when active, engines stop feeding new input into
// delay lines, holding the current reverb tail indefinitely.
class Freeze {
public:
    void setActive(bool active) { active_.store(active); }
    bool isActive()  const noexcept { return active_.load(); }

    // Multiply input by this before writing to any delay line.
    float inputGain() const noexcept { return active_.load() ? 0.0f : 1.0f; }

    // Multiply feedback by this to prevent infinite growth when frozen.
    float feedbackLimit() const noexcept { return active_.load() ? 1.0f : 1.0f; }

private:
    std::atomic<bool> active_{ false };
};
