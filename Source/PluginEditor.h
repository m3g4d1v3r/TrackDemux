/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
 */
class TrackDemuxAudioProcessorEditor : public juce::AudioProcessorEditor,
                                       private juce::Timer
{
public:
  TrackDemuxAudioProcessorEditor(TrackDemuxAudioProcessor &);
  ~TrackDemuxAudioProcessorEditor() override;

  //==============================================================================
  void paint(juce::Graphics &) override;
  void resized() override;

private:
  void timerCallback() override;
  void updateButtonState();

  TrackDemuxAudioProcessor &audioProcessor;

  juce::ComboBox channelSelector;
  juce::Label channelLabel;
  juce::TextButton muteButton;

  std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> channelAttachment;

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TrackDemuxAudioProcessorEditor)
};
