#include "ParameterKnob.h"
#include "NeumorphLookAndFeel.h"

ParameterKnob::ParameterKnob(juce::AudioProcessorValueTreeState& apvts,
                               const juce::String& paramID,
                               const juce::String& labelText,
                               bool showAsPercent)
    : showAsPercent_(showAsPercent)
{
    slider_.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    slider_.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 64, 16);
    addAndMakeVisible(slider_);

    label_.setText(labelText, juce::dontSendNotification);
    label_.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(label_);

    // Create attachment FIRST — then override text functions.
    // SliderAttachment may set its own textFromValueFunction in the constructor;
    // setting ours after ensures we win.
    attachment_ = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, paramID, slider_);

    if (showAsPercent_)
        applyPercentFormat();
}

void ParameterKnob::applyPercentFormat()
{
    slider_.textFromValueFunction = [](double v) -> juce::String {
        return juce::String(juce::roundToInt(v * 100.0)) + "%";
    };
    slider_.valueFromTextFunction = [](const juce::String& t) -> double {
        return t.getDoubleValue() / 100.0;
    };
    slider_.updateText();
}

void ParameterKnob::resized()
{
    auto area = getLocalBounds();
    label_.setBounds(area.removeFromBottom(16));
    slider_.setBounds(area);
}
