#include "Square.h"

void Square::paint(juce::Graphics& g)
{
    g.fillAll (juce::Colours::cyan);

    g.setColour (juce::Colours::white);
    g.setFont (15.0f);
    g.drawFittedText ("This is a square!", getLocalBounds(), juce::Justification::centred, 1);
}
