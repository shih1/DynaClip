#pragma once
#include <JuceHeader.h>
#include "dRowAudio_AudioOscilloscope.h"

class OverlappingOscilloscope : public juce::Component
{
public:
    OverlappingOscilloscope();
    ~OverlappingOscilloscope();

    void resized() override;
    void paint(juce::Graphics &g) override;

    std::unique_ptr<AudioOscilloscope> oscilloscope0;
    std::unique_ptr<AudioOscilloscope> oscilloscope1;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(OverlappingOscilloscope)
};
