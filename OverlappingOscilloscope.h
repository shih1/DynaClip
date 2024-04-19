#pragma once
#include <JuceHeader.h>

class OverlappingOscilloscope : public juce::Component
{
public:
    OverlappingOscilloscope()
    {
        // Create and initialize oscilloscope0
        addAndMakeVisible(*oscilloscope0);
        addAndMakeVisible(*oscilloscope1);

        // Create and initialize oscilloscope1
        oscilloscope0.reset();
        oscilloscope1.reset();

        oscilloscope0->clear();
        oscilloscope1->clear();
        oscilloscope0->setTraceColour(Colours::red);
        oscilloscope1->setTraceColour(Colours::blue);
        // Set bounds for components
        resized();
    }

    void resized() override
    {
        auto bounds = getLocalBounds();

        oscilloscope1->resized();
        oscilloscope0->resized();
        oscilloscope0->setBounds(bounds.removeFromTop(bounds.getHeight() / 2));
        oscilloscope1->setBounds(bounds);
    }

    std::unique_ptr<AudioOscilloscope> oscilloscope0;
    std::unique_ptr<AudioOscilloscope> oscilloscope1;

    void paint(juce::Graphics &g) override
    {
        oscilloscope1->paint(g);
        oscilloscope0->paint(g);
    }

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(OverlappingOscilloscope)
};

// class MainComponent : public juce::Component
// {
// public:
//     MainComponent()
//     {
//         addAndMakeVisible(OverlappingOscilloscope);
//     }

//     void resized() override
//     {
//         OverlappingOscilloscope.setBounds(getLocalBounds());
//     }

// private:
//     OverlappingOscilloscope OverlappingOscilloscope;
// };
