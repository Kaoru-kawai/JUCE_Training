#pragma once

#include <JuceHeader.h>

// Simple signal generator supporting only pink noise for now.
class SignalGenerator
{
public:
    enum class Type
    {
        Pink
    };

    explicit SignalGenerator(Type t) : type(t) {}

    // Fill the buffer with pink noise (stereo supported).
    void fillBuffer(juce::AudioBuffer<float> &buffer)
    {
        if (type != Type::Pink)
            return; // Only pink implemented.

        auto numSamples = buffer.getNumSamples();
        auto numChannels = buffer.getNumChannels();

        for (int chan = 0; chan < numChannels; ++chan)
        {
            float *data = buffer.getWritePointer(chan);
            for (int i = 0; i < numSamples; ++i)
            {
                float white = randGen.nextFloat() * 2.0f - 1.0f;
                b0 = 0.99886f * b0 + white * 0.0555179f;
                b1 = 0.99332f * b1 + white * 0.0750759f;
                b2 = 0.96900f * b2 + white * 0.1538520f;
                b3 = 0.86650f * b3 + white * 0.3104856f;
                b4 = 0.55000f * b4 + white * 0.5329522f;
                b5 = -0.7616f * b5 - white * 0.0168980f;
                float pink = b0 + b1 + b2 + b3 + b4 + b5 + b6 + white * 0.5362f;
                b6 = white * 0.115926f;
                data[i] = pink * 0.25f; // slightly higher gain for audibility
            }
        }
    }

private:
    Type type;
    juce::Random randGen;

    // State variables for pink noise filter (Paul Kellet method)
    float b0 = 0.0f, b1 = 0.0f, b2 = 0.0f, b3 = 0.0f, b4 = 0.0f, b5 = 0.0f, b6 = 0.0f;
};
