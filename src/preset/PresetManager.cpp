#include "PresetManager.h"

PresetManager::PresetManager(juce::AudioProcessorValueTreeState& apvts)
    : apvts_(apvts)
{
    presetDir_ = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
                     .getChildFile("LatticeBloom/Presets");
    presetDir_.createDirectory();
}

void PresetManager::savePreset(const juce::String& name)
{
    auto state = apvts_.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    xml->setAttribute("presetName", name);
    auto file = presetDir_.getChildFile(name + ".xml");
    xml->writeTo(file);
}

void PresetManager::loadPreset(const juce::String& name)
{
    auto file = presetDir_.getChildFile(name + ".xml");
    if (!file.existsAsFile()) return;
    if (auto xml = juce::XmlDocument::parse(file))
    {
        if (xml->hasTagName(apvts_.state.getType()))
            apvts_.replaceState(juce::ValueTree::fromXml(*xml));
    }
}

juce::StringArray PresetManager::getPresetNames() const
{
    juce::StringArray names;
    for (const auto& f : presetDir_.findChildFiles(juce::File::findFiles, false, "*.xml"))
        names.add(f.getFileNameWithoutExtension());
    names.sort(true);
    return names;
}

void PresetManager::getStateXml(juce::MemoryBlock& destData)
{
    auto state = apvts_.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    juce::AudioProcessor::copyXmlToBinary(*xml, destData);
}

void PresetManager::setStateXml(const void* data, int sizeInBytes)
{
    if (auto xml = juce::AudioProcessor::getXmlFromBinary(data, sizeInBytes))
    {
        if (xml->hasTagName(apvts_.state.getType()))
            apvts_.replaceState(juce::ValueTree::fromXml(*xml));
    }
}
