/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PresetPanel.h"

//==============================================================================

namespace yo
{
    struct Point
    {
        float x;
        float y;

        // Default constructor
        Point() : x(0), y(0) {}

        // Constructor with coordinates
        Point(float x, float y) : x(x), y(y) {}
    };

}
struct Vector
{

    Vector(yo::Point origin, yo::Point dest)
    {
        x = dest.x - origin.x;
        y = dest.y - origin.y;
    }

    float x;
    float y;

    void scale(float amount)
    {
        x *= amount;
        y *= amount;
    }
    float magnitude()
    {
        return sqrt(x * x + y * y);
    }
    void normalize()
    {
        float mag = sqrt(x * x + y * y);
        x = x / mag;
        y = y / mag;
    }
    void rotate(float degRadians)
    {
        float x_tmp = x;
        float y_tmp = y;
        x = x_tmp * cos(degRadians) - y_tmp * sin(degRadians);
        y = x_tmp * sin(degRadians) + y_tmp * cos(degRadians);
    }
};

inline std::ostream &operator<<(std::ostream &os, const Vector &vector)
{
    return os << "Vector X: " << vector.x << std::endl
              << "Vector Y: " << vector.y << std::endl;
    ;
}
struct ChainSettings
{
    float depth{0};
    float time{0}; // Ramp time for JUCE smoothed value, used in PrepareToPlay
    float knee{0};
    float inputGain{0};
    float outputGain{0};
    float x{0};
    float y{0};
    float clip{0};
    float transient{0};
    float sensitivity{0};
    bool makeupGain = true;
    bool oversample = true;
    bool sidechain = false;
};

struct TransferFunction
{
    yo::Point a{0, 0};
    yo::Point b{0.5f, 0.5f};
    yo::Point c{1.f, 0.5f};
    float radius;
    void update(const ChainSettings &chainSettings, const float &smoothedSignal);

    float addSmoothing(const ChainSettings &chainSettings, const float &channelData);
    float transferSimple(const ChainSettings &chainSettings, const float &channelData);

    float transfer(const float &channelData);
};

ChainSettings getChainSettings(juce::AudioProcessorValueTreeState &apvts);

class DynaClipAudioProcessor : public juce::AudioProcessor, private Timer
{
public:
    //==============================================================================
    DynaClipAudioProcessor();
    ~DynaClipAudioProcessor() override;

    //==============================================================================
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

#ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported(const BusesLayout &layouts) const override;
#endif

    void processBlock(juce::AudioBuffer<float> &, juce::MidiBuffer &) override;

    //==============================================================================
    juce::AudioProcessorEditor *createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String &newName) override;

    //==============================================================================
    void getStateInformation(juce::MemoryBlock &destData) override;
    void setStateInformation(const void *data, int sizeInBytes) override;

    //==============================================================================

    TransferFunction getTransferFunction() { return transferFunction; }

    float getCurrentAbsValue() { return currentAbsValue; }

    TransferFunction transferFunction;
    Service::PresetManager &getPresetManager() { return *presetManager; }
    AudioProcessorValueTreeState &getValueTreeState()
    {
        return apvts;
    }

    juce::AudioProcessorValueTreeState apvts;
    void timerCallback() override;

    void process(dsp::AudioBlock<float> &blockToProcess, const ChainSettings &chainSettings);
    void processBlockBypassed(AudioBuffer<float> &buffer, MidiBuffer &);

private:
    juce::dsp::IIR::Filter<float> filter; // IIR filter object
    size_t oversamplingFactor = 2;

    dsp::DelayLine<float, dsp::DelayLineInterpolationTypes::Lagrange3rd> delayLine{100};

    juce::dsp::Oversampling<float> oversamplingModule;

    juce::SmoothedValue<float> mySmoothedValue{0.0f};

    std::unique_ptr<Service::PresetManager> presetManager;

    //    float inputGain = 0.f;
    //    float outputGain = 0.f;
    float currentAbsValue;
    float radius = 0.f;
    float time = 0.0f;
    float sampleRateInternal = 0;
    std::atomic<float> rawValue;
    std::atomic<float> smoothValue;
    std::atomic<float> filteredSmoothTransient = 0;
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DynaClipAudioProcessor)
};
