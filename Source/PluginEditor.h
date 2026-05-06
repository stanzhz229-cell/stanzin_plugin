#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class Test_vst_cleanAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    Test_vst_cleanAudioProcessorEditor(Test_vst_cleanAudioProcessor&);
    ~Test_vst_cleanAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    Test_vst_cleanAudioProcessor& audioProcessor;

    juce::MidiKeyboardComponent keyboardComponent;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Test_vst_cleanAudioProcessorEditor)
};