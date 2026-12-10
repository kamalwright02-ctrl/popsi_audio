#pragma once
#include "PluginProcessor.h"

class PopsiAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit PopsiAudioProcessorEditor (PopsiAudioProcessor&);
    ~PopsiAudioProcessorEditor() override = default;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    PopsiAudioProcessor& audioProcessor;
    juce::OwnedArray<juce::Slider> sliders;
    juce::OwnedArray<juce::Label> labels;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> attachments;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PopsiAudioProcessorEditor)
};
