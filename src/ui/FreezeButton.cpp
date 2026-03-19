#include "FreezeButton.h"
#include "NeumorphLookAndFeel.h"
#include "plugin/PluginParameters.h"

FreezeButton::FreezeButton(juce::AudioProcessorValueTreeState& apvts)
{
    setButtonText("FREEZE");
    setClickingTogglesState(true);

    attachment_ = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        apvts, ParamID::FREEZE, *this);
}

void FreezeButton::paint(juce::Graphics& g)
{
    bool on = getToggleState();
    auto bounds = getLocalBounds().toFloat().reduced(2.0f);

    NeumorphLookAndFeel::drawRaisedRect(g, bounds, 10.0f, on);

    // Orange accent ring when active
    if (on)
    {
        g.setColour(NeumorphLookAndFeel::ACCENT.withAlpha(0.9f));
        g.drawRoundedRectangle(bounds.reduced(1.0f), 10.0f, 1.5f);
    }

    // Label
    g.setColour(on ? NeumorphLookAndFeel::ACCENT : NeumorphLookAndFeel::TEXT_MUT);
    g.setFont(juce::Font(juce::FontOptions{}.withHeight(10.0f)));
    g.drawText("FREEZE", getLocalBounds(), juce::Justification::centred);
}

void FreezeButton::resized() {}
