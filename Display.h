
#pragma once

#include <JuceHeader.h>
#include "TransferFunction.h"
#include "PluginProcessor.h"
struct DisplayComponent : juce::Component,
                          juce::Timer
{
    DisplayComponent(DynaClipAudioProcessor *p);
    ~DisplayComponent();

    void timerCallback() override;
    void paint(juce::Graphics &g) override;
    void resized();

private:
    juce::Image displayImage;

    DynaClipAudioProcessor *audioProcessor;
};