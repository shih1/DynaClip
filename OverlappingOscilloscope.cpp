#include "OverlappingOscilloscope.h"

OverlappingOscilloscope::OverlappingOscilloscope()
{
    // Create and initialize oscilloscope0
    oscilloscope0 = std::make_unique<AudioOscilloscope>();
    oscilloscope1 = std::make_unique<AudioOscilloscope>();

    oscilloscope0->clear();
    oscilloscope1->clear();
    oscilloscope0->setTraceColour(Colours::red);
    oscilloscope1->setTraceColour(Colours::blue);

    // Set bounds for components
    resized();
}

OverlappingOscilloscope::~OverlappingOscilloscope()
{
}

void OverlappingOscilloscope::resized()
{
    auto bounds = getLocalBounds();

    oscilloscope1->resized();
    oscilloscope0->resized();

    // oscilloscope0->setBounds(bounds.removeFromTop(bounds.getHeight() / 2));
    oscilloscope0->setBounds(bounds);
    bounds = getLocalBounds();
    oscilloscope1->setBounds(bounds);
}

void OverlappingOscilloscope::paint(juce::Graphics &g)
{
    float power0 = oscilloscope0->getPowerAverage(300); // red
    float power1 = oscilloscope1->getPowerAverage(300); // blue

    // TODO: This could be more fficient by only removing children when needed rather than on every paint
    if (power0 < power1) // if red has less power than blue
    {
        removeAllChildren();
        addAndMakeVisible(*oscilloscope1); // red over blue
        addAndMakeVisible(*oscilloscope0);
    }
    else
    {
        removeAllChildren();
        addAndMakeVisible(*oscilloscope0); // red
        addAndMakeVisible(*oscilloscope1); // blue
    }
    // oscilloscope1->paint(g);
    // oscilloscope0->paint(g);
}
