
#pragma once

#include <JuceHeader.h>

struct DisplayComponent : juce::Component,
                          juce::Timer
{
    DisplayComponent(DynaClipAudioProcessor &);
    ~DisplayComponent();

    void timerCallback() override;
    void paint(juce::Graphics &g) override;

    //    void mouseDown(const juce::MouseEvent& event) override;

private:
    //
    //    Point a;
    //    Point b;
    //    Point c;
    //    float radius;
    //
    //    TransferFunction transferFunction;

    DynaClipAudioProcessor &audioProcessor;
    //    juce::Atomic<bool> parametersChanged{false};
};