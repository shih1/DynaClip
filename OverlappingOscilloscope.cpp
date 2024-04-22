#include "OverlappingOscilloscope.h"

OverlappingOscilloscope::OverlappingOscilloscope()
{
    // Create and initialize oscilloscope0
    oscilloscope0 = std::make_unique<AudioOscilloscope>();
    oscilloscope1 = std::make_unique<AudioOscilloscope>();

    addAndMakeVisible(*oscilloscope1);
    addAndMakeVisible(*oscilloscope0);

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
    // oscilloscope1->paint(g);
    // oscilloscope0->paint(g);
}
