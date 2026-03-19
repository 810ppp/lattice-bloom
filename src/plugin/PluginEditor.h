#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "ui/EngineSelector.h"
#include "ui/ParameterKnob.h"
#include "ui/FreezeButton.h"
#include "ui/NeumorphLookAndFeel.h"

class LatticeBloomEditor : public juce::AudioProcessorEditor {
public:
    explicit LatticeBloomEditor(LatticeBloomProcessor&);
    ~LatticeBloomEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    LatticeBloomProcessor& processor_;

    NeumorphLookAndFeel lf_;

    EngineSelector engineSelector_;
    FreezeButton   freezeBtn_;
    ParameterKnob  outputKnob_;

    // ---- Bloom knobs ----
    ParameterKnob bloomVastnessKnob_;
    ParameterKnob bloomBloomKnob_;
    ParameterKnob bloomFadeKnob_;
    ParameterKnob bloomToneKnob_;
    ParameterKnob bloomBlendKnob_;

    // ---- Swarm knobs ----
    ParameterKnob swarmOrbitKnob_;
    ParameterKnob swarmWeaveKnob_;
    ParameterKnob swarmClusterKnob_;
    ParameterKnob swarmReturnKnob_;
    ParameterKnob swarmDriftKnob_;
    ParameterKnob swarmMotionKnob_;
    ParameterKnob swarmBlendKnob_;

    // ---- Ascend knobs ----
    ParameterKnob ascendLiftKnob_;
    ParameterKnob ascendBloomKnob_;
    ParameterKnob ascendVastnessKnob_;
    ParameterKnob ascendReturnKnob_;
    ParameterKnob ascendAirKnob_;
    ParameterKnob ascendShadeKnob_;
    ParameterKnob ascendBlendKnob_;

    juce::ComboBox pathCombo_;
    juce::Label    pathLabel_;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> pathAttach_;

    int  currentEngine_{ 0 };
    bool updatingPanel_{ false };

    void showEnginePanel(int index);

    static constexpr int kWidth  = 620;
    static constexpr int kHeight = 360;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LatticeBloomEditor)
};
