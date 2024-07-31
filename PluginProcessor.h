/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PresetPanel.h"
#include "TransferFunction.h"
#include "dRowAudio_AudioOscilloscope.h"
#include "OverlappingOscilloscope.h"

#include "ControlSignalDisplay.h"
//==============================================================================

ChainSettings getChainSettings(juce::AudioProcessorValueTreeState &apvts);

class DynaClipAudioProcessor : public juce::AudioProcessor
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

    void process(dsp::AudioBlock<float> &blockToProcess, const ChainSettings &chainSettings);
    void processBlockBypassed(AudioBuffer<float> &buffer, MidiBuffer &);
    void prepareDsp(const dsp::ProcessSpec &spec);

    // AudioOscilloscope oscilloscopeL, oscilloscopeR;
    OverlappingOscilloscope overlappingOscilloscope;

    ControlSignalDisplay controlSignalDisplay;

    LinearSmoothedValue<float> rmsLevelDry, rmsLevelWet, controlSignal, smoothedControlSignal;

    // LinearSmoothedValue;

private:
    juce::dsp::IIR::Filter<float> filter; // IIR filter object
    size_t oversamplingFactor = 2;

    dsp::DelayLine<float, dsp::DelayLineInterpolationTypes::Lagrange3rd> delayLine{100};

    juce::dsp::Oversampling<float> oversamplingModule;
    juce::dsp::Gain<float> inputGainModule;
    juce::dsp::Gain<float> outputGainModule;
    juce::dsp::DryWetMixer<float> mixer;

    juce::dsp::BallisticsFilter<float> ballisticsFilter;
    std::unique_ptr<Service::PresetManager> presetManager;

    //    float inputGain = 0.f;
    //    float outputGain = 0.f;
    float transientMax = 0;
    float currentAbsValue;
    float radius = 0.f;
    float time = 0.0f;
    float sampleRateInternal = 0;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DynaClipAudioProcessor)
};
