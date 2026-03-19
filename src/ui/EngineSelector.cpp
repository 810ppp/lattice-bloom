#include "EngineSelector.h"
#include "NeumorphLookAndFeel.h"
#include "plugin/PluginParameters.h"

EngineSelector::EngineSelector(juce::AudioProcessorValueTreeState& apvts,
                                ChangeCallback onChange)
    : apvts_(apvts), onChange_(std::move(onChange))
{
    for (auto* btn : { &bloomBtn_, &swarmBtn_, &ascendBtn_ })
    {
        btn->setClickingTogglesState(false);
        addAndMakeVisible(btn);
        btn->addListener(this);
    }
    updateButtonStyles();
}

EngineSelector::~EngineSelector()
{
    bloomBtn_.removeListener(this);
    swarmBtn_.removeListener(this);
    ascendBtn_.removeListener(this);
}

void EngineSelector::resized()
{
    auto area = getLocalBounds().reduced(4, 2);
    int  gap  = 6;
    int  btnW = (area.getWidth() - gap * 2) / 3;

    bloomBtn_ .setBounds(area.removeFromLeft(btnW));
    area.removeFromLeft(gap);
    swarmBtn_ .setBounds(area.removeFromLeft(btnW));
    area.removeFromLeft(gap);
    ascendBtn_.setBounds(area);
}

void EngineSelector::paint(juce::Graphics& g)
{
    // Neumorphic inset container
    auto bounds = getLocalBounds().toFloat().reduced(1.0f);
    // Inset background
    g.setColour(NeumorphLookAndFeel::BG.darker(0.04f));
    g.fillRoundedRectangle(bounds, 14.0f);
    // Inner shadow top
    g.setColour(NeumorphLookAndFeel::SHADOW_D.withAlpha(0.18f));
    g.fillRoundedRectangle(bounds.withHeight(bounds.getHeight() * 0.5f), 14.0f);
    // Inner border
    g.setColour(NeumorphLookAndFeel::SHADOW_D.withAlpha(0.12f));
    g.drawRoundedRectangle(bounds, 14.0f, 1.0f);
}

void EngineSelector::buttonClicked(juce::Button* btn)
{
    if (btn == &bloomBtn_)  setSelectedEngine(0);
    if (btn == &swarmBtn_)  setSelectedEngine(1);
    if (btn == &ascendBtn_) setSelectedEngine(2);
}

void EngineSelector::setSelectedEngine(int index)
{
    selectedIndex_ = index;
    if (auto* param = apvts_.getParameter(ParamID::ENGINE_SELECT))
        param->setValueNotifyingHost(static_cast<float>(index) / 2.0f);

    updateButtonStyles();
    if (onChange_) onChange_(index);
}

void EngineSelector::updateButtonStyles()
{
    bloomBtn_ .setToggleState(selectedIndex_ == 0, juce::dontSendNotification);
    swarmBtn_ .setToggleState(selectedIndex_ == 1, juce::dontSendNotification);
    ascendBtn_.setToggleState(selectedIndex_ == 2, juce::dontSendNotification);
    repaint();
}
