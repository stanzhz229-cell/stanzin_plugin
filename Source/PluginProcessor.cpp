#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
Test_vst_cleanAudioProcessor::Test_vst_cleanAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true))
#endif
{
}

Test_vst_cleanAudioProcessor::~Test_vst_cleanAudioProcessor() {}

//==============================================================================
const juce::String Test_vst_cleanAudioProcessor::getName() const
{
    return "Test_vst_clean";
}

//==============================================================================
void Test_vst_cleanAudioProcessor::prepareToPlay(double sampleRate, int)
{
    currentSampleRate = sampleRate;
}

void Test_vst_cleanAudioProcessor::releaseResources() {}

#ifndef JucePlugin_PreferredChannelConfigurations
bool Test_vst_cleanAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() != juce::AudioChannelSet::disabled();
}
#endif

//==============================================================================
void Test_vst_cleanAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    buffer.clear();

    // Keyboard → MIDI
    keyboardState.processNextMidiBuffer(midiMessages, 0, buffer.getNumSamples(), true);

    // Handle MIDI
    for (const auto metadata : midiMessages)
    {
        auto msg = metadata.getMessage();

        if (msg.isNoteOn())
        {
            isNoteOn = true;

            auto midiNote = msg.getNoteNumber();
            currentFrequency = 440.0f * std::pow(2.0f, (midiNote - 69) / 12.0f);

            angleDelta = currentFrequency * 2.0f * juce::MathConstants<float>::pi / currentSampleRate;
        }

        if (msg.isNoteOff())
            isNoteOn = false;
    }

    // Generate audio
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
    {
        auto* data = buffer.getWritePointer(channel);

        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            float sample = isNoteOn ? std::sin(currentAngle) * level : 0.0f;

            currentAngle += angleDelta;

            data[i] = sample;
        }
    }
}

//==============================================================================
// 🔥 THIS WAS MISSING (VERY IMPORTANT)
bool Test_vst_cleanAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* Test_vst_cleanAudioProcessor::createEditor()
{
    return new Test_vst_cleanAudioProcessorEditor(*this);
}

//==============================================================================
// 🔥 REQUIRED BY JUCE
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new Test_vst_cleanAudioProcessor();
}