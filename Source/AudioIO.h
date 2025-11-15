#pragma once

#include <JuceHeader.h>
#include "SignalGenerator.h"

class PinkNoiseSource : public juce::AudioSource
{
public:
    void setPlaying(bool shouldPlay) { playing = shouldPlay; }
    void prepareToPlay(int /*samplesPerBlockExpected*/, double /*sampleRate*/) override {}
    void releaseResources() override {}
    void getNextAudioBlock(const juce::AudioSourceChannelInfo &bufferToFill) override
    {
        if (!playing)
        {
            bufferToFill.clearActiveBufferRegion();
            return;
        }
        generator.fillBuffer(*bufferToFill.buffer); // fill whole buffer (simplified)
    }

private:
    bool playing = false;
    SignalGenerator generator{SignalGenerator::Type::Pink};
};

// Audio wrapper using AudioSourcePlayer.
class AudioIO
{
public:
    AudioIO() = default;
    ~AudioIO()
    {
        stop();
        if (initialised)
            deviceManager.removeAudioCallback(&player);
        player.setSource(nullptr);
    }

    void playPinkNoise()
    {
        if (!initialised)
        {
            deviceManager.initialiseWithDefaultDevices(0, 2);
            player.setSource(&pinkSource); // set before adding callback
            deviceManager.addAudioCallback(&player);
            initialised = true;
        }
        pinkSource.setPlaying(true);
    }

    void stop()
    {
        pinkSource.setPlaying(false);
    }

    juce::AudioIODevice *getCurrentDevice() { return deviceManager.getCurrentAudioDevice(); }

private:
    juce::AudioDeviceManager deviceManager;
    juce::AudioSourcePlayer player;
    PinkNoiseSource pinkSource;
    bool initialised = false;
};
