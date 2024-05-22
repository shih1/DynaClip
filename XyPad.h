#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class XyPad : public Component, Slider::Listener, juce::Timer
{
public:
    enum Axis
    {
        X,
        Y
    };

    class Thumb : public Component
    {
    public:
        Thumb();
        void mouseDown(const MouseEvent &event) override;
        void mouseDrag(const MouseEvent &event) override;
        void paint(Graphics &g) override;
        std::function<void(Point<double>)> moveCallback;

    private:
        ComponentBoundsConstrainer constrainer;
        ComponentDragger dragger;
    };

    XyPad(DynaClipAudioProcessor *audioProcessor);

    void registerSlider(Slider *slider, Axis axis);
    void deregisterSlider(Slider *slider);

    void resized() override;
    void paint(Graphics &g) override;

    void timerCallback() override;

private:
    void sliderValueChanged(Slider *slider) override;
    juce::Image displayImage;
    int imageSize;

    Thumb thumb;
    Slider *xSlider, *ySlider;
    DynaClipAudioProcessor *audioProcessor;

    static constexpr int thumbWidth = 10;

    std::mutex mutex;
};
