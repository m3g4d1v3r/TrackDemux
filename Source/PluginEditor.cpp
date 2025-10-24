/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
TrackDemuxAudioProcessorEditor::TrackDemuxAudioProcessorEditor(TrackDemuxAudioProcessor &p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(300, 100);

    // Channel label
    channelLabel.setText("MIDI Channel:", juce::dontSendNotification);
    addAndMakeVisible(channelLabel);

    // Channel dropdown
    for (int i = 1; i <= 16; ++i)
        channelSelector.addItem(juce::String(i), i);

    addAndMakeVisible(channelSelector);

    channelAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        audioProcessor.parameters, "midiChannel", channelSelector);

    // Mute button
    muteButton.setButtonText("Output A");
    muteButton.setClickingTogglesState(true);
    muteButton.onClick = [this]()
    {
        audioProcessor.toggleOutputChannels();
        updateButtonState();
    };
    addAndMakeVisible(muteButton);

    // Start timer to update button state
    startTimerHz(10);
}

TrackDemuxAudioProcessorEditor::~TrackDemuxAudioProcessorEditor()
{
}

//==============================================================================
void TrackDemuxAudioProcessorEditor::paint(juce::Graphics &g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));

    g.setColour(juce::Colours::white);
    g.setFont(juce::FontOptions(15.0f));
}

void TrackDemuxAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(20);

    auto topRow = area.removeFromTop(30);
    channelLabel.setBounds(topRow.removeFromLeft(100));
    channelSelector.setBounds(topRow.removeFromLeft(60));

    area.removeFromTop(10); // spacing
    muteButton.setBounds(area.removeFromTop(40));
}

void TrackDemuxAudioProcessorEditor::timerCallback()
{
    updateButtonState();
}

void TrackDemuxAudioProcessorEditor::updateButtonState()
{
    bool using34 = audioProcessor.getOutputChannelState();

    // Only update if state changed (reduces unnecessary repaints)
    if (muteButton.getToggleState() != using34)
    {
        muteButton.setToggleState(using34, juce::dontSendNotification);
        muteButton.setButtonText(using34 ? "Output B" : "Output A");
    }
}