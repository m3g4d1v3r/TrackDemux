/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
TrackDemuxAudioProcessor::TrackDemuxAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output A", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output B", juce::AudioChannelSet::stereo(), true))
#endif
      ,
      parameters(*this, nullptr, "Parameters",
                 {std::make_unique<juce::AudioParameterInt>("midiChannel", "MIDI Channel", 1, 16, 15)})
{
    midiChannelParam = parameters.getRawParameterValue("midiChannel");
}

TrackDemuxAudioProcessor::~TrackDemuxAudioProcessor()
{
}

//==============================================================================
const juce::String TrackDemuxAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool TrackDemuxAudioProcessor::acceptsMidi() const
{
#if JucePlugin_WantsMidiInput
    return true;
#else
    return false;
#endif
}

bool TrackDemuxAudioProcessor::producesMidi() const
{
#if JucePlugin_ProducesMidiOutput
    return true;
#else
    return false;
#endif
}

bool TrackDemuxAudioProcessor::isMidiEffect() const
{
#if JucePlugin_IsMidiEffect
    return true;
#else
    return false;
#endif
}

double TrackDemuxAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int TrackDemuxAudioProcessor::getNumPrograms()
{
    return 1; // NB: some hosts don't cope very well if you tell them there are 0 programs,
              // so this should be at least 1, even if you're not really implementing programs.
}

int TrackDemuxAudioProcessor::getCurrentProgram()
{
    return 0;
}

void TrackDemuxAudioProcessor::setCurrentProgram(int index)
{
}

const juce::String TrackDemuxAudioProcessor::getProgramName(int index)
{
    return {};
}

void TrackDemuxAudioProcessor::changeProgramName(int index, const juce::String &newName)
{
}

//==============================================================================
void TrackDemuxAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
}

void TrackDemuxAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool TrackDemuxAudioProcessor::isBusesLayoutSupported(const BusesLayout &layouts) const
{
#if JucePlugin_IsMidiEffect
    juce::ignoreUnused(layouts);
    return true;
#else
    // Support stereo input with dual stereo outputs (4 channels total)
    if (layouts.getMainInputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // Check we have at least 2 output buses (or 4 channels on main output)
    if (layouts.getNumChannels(false, 0) == 2 &&
        layouts.getNumChannels(false, 1) == 2)
        return true;

    return false;
#endif
}
#endif

void TrackDemuxAudioProcessor::processBlock(juce::AudioBuffer<float> &buffer, juce::MidiBuffer &midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // Clear unused output channels
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    // Process MIDI to toggle mute
    for (const auto metadata : midiMessages)
    {
        auto message = metadata.getMessage();

        if (message.isController())
        {
            int ccNumber = message.getControllerNumber();
            int channel = message.getChannel();
            int ccValue = message.getControllerValue();

            // CC 0 from configured MIDI channel
            if (ccNumber == 0 && channel == static_cast<int>(midiChannelParam->load()))
            {
                bool buttonPressed = (ccValue == 127);

                if (buttonPressed && !lastButtonState)
                {
                    useChannels34 = !useChannels34;
                }

                lastButtonState = buttonPressed;
            }
        }
    }

    if (buffer.getNumChannels() >= 4)
    {
        if (useChannels34)
        {
            buffer.copyFrom(2, 0, buffer.getReadPointer(0), buffer.getNumSamples());
            buffer.copyFrom(3, 0, buffer.getReadPointer(1), buffer.getNumSamples());
            buffer.clear(0, 0, buffer.getNumSamples());
            buffer.clear(1, 0, buffer.getNumSamples());
        }
        else
        {
            buffer.clear(2, 0, buffer.getNumSamples());
            buffer.clear(3, 0, buffer.getNumSamples());
        }
    }
}

//==============================================================================
bool TrackDemuxAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor *TrackDemuxAudioProcessor::createEditor()
{
    return new TrackDemuxAudioProcessorEditor(*this);
}

void TrackDemuxAudioProcessor::getStateInformation(juce::MemoryBlock &destData)
{
    // GET = SAVE (serialize TO memory)
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());

    // Save the output channel state too
    xml->setAttribute("useChannels34", useChannels34);

    copyXmlToBinary(*xml, destData);
}

void TrackDemuxAudioProcessor::setStateInformation(const void *data, int sizeInBytes)
{
    // SET = LOAD (deserialize FROM memory)
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));

    if (xmlState != nullptr)
    {
        if (xmlState->hasTagName(parameters.state.getType()))
        {
            parameters.replaceState(juce::ValueTree::fromXml(*xmlState));

            // Restore the output channel state
            useChannels34 = xmlState->getBoolAttribute("useChannels34", false);
        }
    }
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor *JUCE_CALLTYPE createPluginFilter()
{
    return new TrackDemuxAudioProcessor();
}
