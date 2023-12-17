/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//==============================================================================
/**
*/


struct Point {
  float x;
  float y;

  // Default constructor
  Point() : x(0), y(0) {}

  // Constructor with coordinates
  Point(float x, float y) : x(x), y(y) {}
};

struct Vector {
    
    Vector (Point origin, Point dest){
        x = dest.x - origin.x;
        y = dest.y - origin.y;
    }
    
    float x;
    float y;
    
    void scale(float amount){
        x *= amount;
        y *= amount;
    }
    float magnitude(){
        return sqrt(x*x + y*y);
    }
    void normalize(){
        float mag = sqrt(x*x + y*y);
        x = x/mag;
        y = y/mag;
    }
    void rotate(float degRadians){
        float x_tmp = x;
        float y_tmp = y;
        x = x_tmp * cos(degRadians) - y_tmp * sin(degRadians);
        y = x_tmp * sin(degRadians) + y_tmp * cos(degRadians);
    }
};


inline std::ostream& operator<<(std::ostream& os, const Vector& vector) {
    return os << "Vector X: " << vector.x << std::endl
    << "Vector Y: " << vector.y << std::endl;
    ;

}
struct ChainSettings{
    float threshold {0};
    float ratio{0};
    float attack {1.f};
    float release {0};
    float boom {0};
    float crunch {0};
    float smooth {0};

};

struct TransferFunction{
    Point a{ 0, 0};
    Point b{ 0.5f,0.5f };
    Point c{ 1.f,0.5f };
    float radius;
    void update(const ChainSettings& chainSettings, const float & smoothedSignal);
    
    void adjustPointB(const ChainSettings & chainSettings);
    float addSmoothing(const ChainSettings & chainSettings, const float & channelData);
    float transferSimple(const ChainSettings & chainSettings, const float & channelData);
    
    float transfer(const ChainSettings& chainSettings, const float & channelData);

    // TODO:   float transferSmoothLinear();
};



ChainSettings getChainSettings(juce::AudioProcessorValueTreeState& apvts);

class DynaClipAudioProcessor  : public juce::AudioProcessor
{
public:
    //==============================================================================
    DynaClipAudioProcessor();
    ~DynaClipAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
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
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    //==============================================================================

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    juce::AudioProcessorValueTreeState apvts {*this, nullptr, "Parameters", createParameterLayout()};
    TransferFunction getTransferFunction(){return transferFunction;}

    float getCurrentAbsValue(){return currentAbsValue;}
    
private:
    
    TransferFunction transferFunction;
    
    juce::SmoothedValue<float> mySmoothedValue{0.0f};
    float attack = 0.f;
    float release = 0.f;
    float currentAbsValue;
    float radius = 0.f;
    
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DynaClipAudioProcessor)
};
