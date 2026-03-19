#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>

// Neumorphic rotary knob with label.
// Pass showAsPercent=true for 0-1 range parameters to display as "0%-100%".
class ParameterKnob : public juce::Component {
public:
    ParameterKnob(juce::AudioProcessorValueTreeState& apvts,
                  const juce::String& paramID,
                  const juce::String& labelText,
                  bool showAsPercent = false);

    void resized() override;
    void paint(juce::Graphics&) override {}

    juce::Slider& getSlider() { return slider_; }

    // Call after construction if the parameter range changes and format needs refresh
    void applyPercentFormat();

private:
    juce::Slider slider_;
    juce::Label  label_;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment_;
    bool showAsPercent_{ false };
};
