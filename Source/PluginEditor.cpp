#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
Test_vst_cleanAudioProcessorEditor::Test_vst_cleanAudioProcessorEditor(Test_vst_cleanAudioProcessor& p)
    : AudioProcessorEditor(&p),
    audioProcessor(p),
    keyboardComponent(audioProcessor.keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard)
{
    addAndMakeVisible(keyboardComponent);
    setSize(600, 200);
}

Test_vst_cleanAudioProcessorEditor::~Test_vst_cleanAudioProcessorEditor() {}

//==============================================================================
void Test_vst_cleanAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::black);
}

void Test_vst_cleanAudioProcessorEditor::resized()
{
    keyboardComponent.setBounds(10, 40, getWidth() - 20, 120);
}