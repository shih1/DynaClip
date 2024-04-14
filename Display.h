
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

    //    void mouseDown(const juce::MouseEvent& event) override;

private:
    //
    // TransferCoordinate a;
    // TransferCoordinate b;
    // TransferCoordinate c;
    // float radius;

    // TransferFunction transferFunction;

    DynaClipAudioProcessor *audioProcessor;
    //    juce::Atomic<bool> parametersChanged{false};
};