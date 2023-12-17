/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
*/

struct CustomRotarySlider : juce::Slider
{
    CustomRotarySlider()   : juce::Slider(
                                          juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag,
                                          juce::Slider::TextEntryBoxPosition::TextBoxBelow){
        
    }
};


struct EnvelopeFollowerComponent: juce::Component, juce::AudioProcessorParameter:: Listener,
juce::Timer{
    EnvelopeFollowerComponent(DynaClipAudioProcessor&);
    ~EnvelopeFollowerComponent();
    
    void parameterValueChanged (int parameterIndex, float newValue)override;
    void parameterGestureChanged (int parameterIndex, bool gestureIsStarting) override{}
   
   
   void timerCallback() override;
    void paint(juce::Graphics &g) override;
private:
    std::vector<float> envelope;
    DynaClipAudioProcessor& audioProcessor;
    juce::Atomic<bool> parametersChanged{false};
};


struct ResponseCurveComponent: juce::Component, juce::AudioProcessorParameter:: Listener,
juce::Timer{
    ResponseCurveComponent(DynaClipAudioProcessor&);
    ~ResponseCurveComponent();
    
    void parameterValueChanged (int parameterIndex, float newValue)override;
   void parameterGestureChanged (int parameterIndex, bool gestureIsStarting) override;
   
   
   void timerCallback() override;
    void paint(juce::Graphics &g) override;
private:
    
    
    Point a;
    Point b;
    Point c;
    float radius;
    
    TransferFunction transferFunction;
    
    DynaClipAudioProcessor& audioProcessor;
    juce::Atomic<bool> parametersChanged{false};
};

class DynaClipAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    DynaClipAudioProcessorEditor (DynaClipAudioProcessor&);
    ~DynaClipAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    DynaClipAudioProcessor& audioProcessor;

    TransferFunction transferFunction;

       
       CustomRotarySlider thresholdSlider;
       CustomRotarySlider ratioSlider;
       CustomRotarySlider attackSlider;
       CustomRotarySlider releaseSlider;
       
       CustomRotarySlider boomSlider;
       CustomRotarySlider crunchSlider;
       CustomRotarySlider smoothSlider;

       
       juce::Label thresholdLabel;
       juce::Label ratioLabel;
       juce::Label attackLabel;
       juce::Label releaseLabel;
       
       juce::Label boomLabel;
       juce::Label crunchLabel;
       juce::Label smoothLabel;


       ResponseCurveComponent responseCurveComponent;
       EnvelopeFollowerComponent envelopeFollowerComponent;
       
       using APVTS = juce::AudioProcessorValueTreeState;
       using Attachment = APVTS::SliderAttachment;
       
       Attachment thresholdSliderAttachment;
       Attachment ratioSliderAttachment;
       Attachment attackSliderAttachment;
       Attachment releaseSliderAttachment;

       Attachment boomSliderAttachment;
       Attachment crunchSliderAttachment;
       Attachment smoothSliderAttachment;

       std::vector<juce::Component*> getComps();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DynaClipAudioProcessorEditor)
};
