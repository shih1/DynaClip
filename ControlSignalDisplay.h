#pragma once

#include <JuceHeader.h>

class ControlSignalDisplay : public Component, public juce::Timer
{
public:
    ControlSignalDisplay();

    // process a number of samples
    void processBlock(const float *inputChannelData, int numSamples);

    // useful to prevent clicks during stop/start
    void clear();

    void setVerticalZoom(float newZoom) { verticalZoomFactor = newZoom; }
    void setHorizontalZoom(float newZoom) { horizontalZoomFactor = newZoom; }

    void setBackgroundColour(juce::Colour newBackground) { backgroundColour = newBackground; }

    void setTraceColour(juce::Colour newTraceColour) { traceColour = newTraceColour; }

    void addSample(const float sample);

    /** @internal */
    void resized() override;
    /** @internal */
    void paint(juce::Graphics &g) override;
    /** @internal */
    void timerCallback() override;

private:
    juce::HeapBlock<float> circularBufferMax, circularBufferMin;

    int bufferSizeMask;
    float currentMax, currentMin;
    std::atomic<int> bufferPos, lastBufferPos, bufferSize, numSamplesIn;

    float bufferLastMax, bufferLastMin;

    juce::Image waveformImage;

    float verticalZoomFactor, horizontalZoomFactor;
    juce::Colour backgroundColour, traceColour;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ControlSignalDisplay)
};