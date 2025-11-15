#pragma once

#include <JuceHeader.h>
#include "AudioIO.h"

class MainContentComponent : public juce::Component,
                             private juce::ComboBox::Listener
{
public:
    MainContentComponent();
    ~MainContentComponent() override;
    void paint(juce::Graphics &g) override;
    void resized() override;

private:
    void comboBoxChanged(juce::ComboBox *box) override;

    juce::ComboBox comboBox;
    juce::Label displayLabel;
    juce::TextButton playButton;
    juce::TextButton stopButton;
    juce::TextButton resetButton; // existing UI left untouched

    AudioIO audioIO; // handles pink noise playback

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainContentComponent)
};
