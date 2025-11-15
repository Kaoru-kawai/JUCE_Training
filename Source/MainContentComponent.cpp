#include "MainContentComponent.h"

MainContentComponent::MainContentComponent()
{
    addAndMakeVisible(comboBox);
    comboBox.addItem("Option 1", 1);
    comboBox.addItem("Option 2", 2);
    comboBox.addItem("Option 3", 3);
    comboBox.setTextWhenNothingSelected("Select an option");
    comboBox.addListener(this);

    addAndMakeVisible(displayLabel);
    displayLabel.setText("Display selected option here", juce::dontSendNotification);
    displayLabel.setJustificationType(juce::Justification::centred);
    displayLabel.setColour(juce::Label::backgroundColourId, juce::Colours::white);
    displayLabel.setColour(juce::Label::textColourId, juce::Colours::black);
    displayLabel.setColour(juce::Label::outlineColourId, juce::Colours::grey);

    // Add and configure the reset button
    addAndMakeVisible(resetButton);
    resetButton.setButtonText("Reset");
    resetButton.onClick = [this]
    {
        comboBox.setSelectedId(0); // Clear selection
        displayLabel.setText("Display selected option here", juce::dontSendNotification);
    };

    addAndMakeVisible(playButton);
    playButton.setButtonText("Play");
    playButton.onClick = [this]
    {
        audioIO.playPinkNoise();
        if (auto *dev = audioIO.getCurrentDevice())
        {
            displayLabel.setText("Playing pink noise on: " + dev->getName() +
                                     " (" + juce::String(dev->getOutputChannelNames().size()) + " ch)",
                                 juce::dontSendNotification);
        }
        else
        {
            displayLabel.setText("No audio device", juce::dontSendNotification);
        }
    };

    addAndMakeVisible(stopButton);
    stopButton.setButtonText("Stop");
    stopButton.onClick = [this]
    {
        audioIO.stop();
    };

    setSize(400, 300);
}

MainContentComponent::~MainContentComponent()
{
}

void MainContentComponent::paint(juce::Graphics &g)
{
    g.fillAll(juce::Colours::lightblue);
}

void MainContentComponent::resized()
{
    auto area = getLocalBounds().reduced(20);
    comboBox.setBounds(area.removeFromTop(30));
    area.removeFromTop(20);
    displayLabel.setBounds(area.removeFromTop(50));
    area.removeFromTop(20);
    // Horizontal layout for Play and Stop buttons
    {
        auto buttonRow = area.removeFromTop(30);
        auto playArea = buttonRow.removeFromLeft(buttonRow.getWidth() / 2).reduced(0, 0);
        playButton.setBounds(playArea);
        stopButton.setBounds(buttonRow);
    }
    area.removeFromTop(20);
    resetButton.setBounds(area.removeFromTop(30));
}

void MainContentComponent::comboBoxChanged(juce::ComboBox *box)
{
    if (box == &comboBox)
    {
        auto selectedText = comboBox.getText();
        displayLabel.setText(selectedText, juce::dontSendNotification);
    }
}