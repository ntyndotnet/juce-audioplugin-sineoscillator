#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor& p):
    AudioProcessorEditor (&p),
    processorRef (p),
    frequencySliderAttachment(processorRef.getState(), "freqHz", frequencySlider),
    playButtonAttachment(processorRef.getState(), "play", playButton)
{
    juce::ignoreUnused (processorRef);
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (480, 480);

    frequencySlider.setSliderStyle(juce::Slider::SliderStyle::LinearVertical);
    frequencySlider.setTextBoxStyle(juce::Slider::TextEntryBoxPosition::TextBoxBelow, false, 96, 24);
    // frequencySlider.setNumDecimalPlacesToDisplay(0);
    // frequencySlider.setTextValueSuffix("Hz");
    // frequencySlider.setRange(0.0, 1.0, 0.01);
    addAndMakeVisible(frequencySlider); // makes the slider component a child of the editor

    playButton.setButtonText("playing");
    playButton.setToggleState(true, juce::NotificationType::dontSendNotification);
    playButton.setClickingTogglesState(true);
    playButton.setColour(juce::TextButton::ColourIds::buttonOnColourId, juce::Colours::darkcyan);
    playButton.setColour(juce::TextButton::ColourIds::buttonColourId, juce::Colours::lightgrey);
    playButton.onClick = [this]()
    {
        const bool isPlaying = playButton.getToggleState();
        playButton.setButtonText(isPlaying? "playing" : "bypassed");
    }; // assign lambda to onClick
    addAndMakeVisible(playButton);

    frequencyLabel.setColour(juce::Label::ColourIds::outlineColourId, juce::Colours::lightgrey);
    frequencyLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(frequencyLabel);
}

AudioPluginAudioProcessorEditor::~AudioPluginAudioProcessorEditor()
{
}

//==============================================================================
void AudioPluginAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll(juce::Colours::darkgrey);
}

void AudioPluginAudioProcessorEditor::resized()
{ 
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    
    frequencySlider.setBounds((this->getWidth() / 2 - 48), (this->getHeight() / 2 ) - 96, 96, 192);
    frequencyLabel.setBounds((this->getWidth() / 2) - 48, (this->getHeight() / 2) - 120, 96, 24);
    playButton.setBounds((this->getWidth() / 2) - 48, (this->getHeight() / 2) + 120 , 96, 24);
}
