#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

class PresetManager {
public:
    explicit PresetManager(juce::AudioProcessorValueTreeState& apvts);

    void savePreset(const juce::String& name);
    void loadPreset(const juce::String& name);
    juce::StringArray getPresetNames() const;

    // For getStateInformation / setStateInformation in PluginProcessor
    void getStateXml(juce::MemoryBlock& destData);
    void setStateXml(const void* data, int sizeInBytes);

private:
    juce::AudioProcessorValueTreeState& apvts_;
    juce::File presetDir_;
};
