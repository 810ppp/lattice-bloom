#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>

// Tab-style engine selector: Bloom | Swarm | Ascend
// Attaches to the engineSelect parameter and notifies the editor on change.
class EngineSelector : public juce::Component,
                       public juce::Button::Listener {
public:
    using ChangeCallback = std::function<void(int engineIndex)>;

    EngineSelector(juce::AudioProcessorValueTreeState& apvts,
                   ChangeCallback onChange);
    ~EngineSelector() override;

    void resized() override;
    void paint(juce::Graphics&) override;
    void buttonClicked(juce::Button*) override;

    void setSelectedEngine(int index);

private:
    juce::TextButton bloomBtn_  { "BLOOM" };
    juce::TextButton swarmBtn_  { "SWARM" };
    juce::TextButton ascendBtn_ { "ASCEND" };

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bloomAttach_, swarmAttach_, ascendAttach_;
    juce::AudioProcessorValueTreeState& apvts_;
    ChangeCallback onChange_;
    int selectedIndex_{ 0 };

    void styleButton(juce::TextButton& btn, bool selected);
    void updateButtonStyles();
};
