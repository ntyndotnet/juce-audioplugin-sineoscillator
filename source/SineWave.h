#pragma once

#include <juce_audio_basics/juce_audio_basics.h> // include juce::AudioBuffer<T>

class SineWave
{
public:
    void prepare (double, int);
    void process (juce::AudioBuffer<float>&);

    // defines some functions to get and set amplitude and frequency
    [[nodiscard]] float getAmplitude() const { return amplitude; } // const promises not to modify member variable
    [[nodiscard]] float getFrequency() const { return smoothedFrequency.getCurrentValue(); } // nodiscard indicates return value should be used
    void setAmplitude(const float newAmplitude) { amplitude = newAmplitude; }
    void setFrequency(const float newFrequency) { smoothedFrequency.setTargetValue(newFrequency); }

private:
    float amplitude {0.0f};
    float defaultFrequency {440.0f};
    float currentSampleRate {0.0f};
    std::vector<float> currentPhase;
    static constexpr float twoPi = juce::MathConstants<float>::twoPi;

    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Multiplicative> smoothedFrequency;
};