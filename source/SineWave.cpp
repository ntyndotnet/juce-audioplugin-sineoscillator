#include "Sinewave.h"

void SineWave::prepare(const double sampleRate, const int numChannels)
{
    currentSampleRate = static_cast<float>(sampleRate);

    currentPhase.resize(static_cast<size_t>(numChannels), 0.0f); // resize vector to 2

    smoothedFrequency.reset(sampleRate, 0.02);
    smoothedFrequency.setCurrentAndTargetValue(defaultFrequency); // set to a default value first
}

void SineWave::process(juce::AudioBuffer<float>& buffer)
{
    jassert(currentPhase.size() == static_cast<size_t>(buffer.getNumChannels())); // make sure vector size is equal to channel amount

    for (int channel = 0; channel < buffer.getNumChannels(); ++channel) // go through each channel first
    {
        auto* output = buffer.getWritePointer(channel);

        for (int sample = 0; sample < buffer.getNumSamples(); ++sample) // then through each sample
        {
            const float frequency = smoothedFrequency.getNextValue();

            output[sample] = amplitude * std::sinf(currentPhase[channel]);
            currentPhase[channel] += (twoPi * frequency / currentSampleRate);

            if (currentPhase[channel] >= twoPi)
            {
                currentPhase[channel] -= twoPi; // wrap the phase back
            }
        }
    }
}
