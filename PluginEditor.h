/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "PresetPanel.h"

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

struct CustomVerticalSlider : juce::Slider
{
    CustomVerticalSlider()   : juce::Slider(
                                          juce::Slider::SliderStyle::LinearVertical,
                                          juce::Slider::TextEntryBoxPosition::NoTextBox){

    }
};

struct CustomHorizontalSlider : juce::Slider
{
    CustomHorizontalSlider()   : juce::Slider(
                                          juce::Slider::SliderStyle::LinearHorizontal,
                                          juce::Slider::TextEntryBoxPosition::NoTextBox){
        
    }
};



struct EnvelopeFollowerComponent: juce::Component,
juce::Timer{
    EnvelopeFollowerComponent(DynaClipAudioProcessor&);
    ~EnvelopeFollowerComponent();
    
   void timerCallback() override;
    void paint(juce::Graphics &g) override;
private:
    std::vector<float> envelope;
    DynaClipAudioProcessor& audioProcessor;
};


struct ResponseCurveComponent: juce::Component, 
juce::Timer{
    ResponseCurveComponent(DynaClipAudioProcessor&);
    ~ResponseCurveComponent();
   
   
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
    
    DynaClipAudioProcessor& audioProcessor;
//    juce::Atomic<bool> parametersChanged{false};
};


//class OtherLookAndFeel : public juce::LookAndFeel_V4
//{
//public:
//    OtherLookAndFeel()
//    {
//        setColour (juce::Slider::thumbColourId, juce::Colours::black);
//    }
//
//    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height, float sliderPos,
//                           const float rotaryStartAngle, const float rotaryEndAngle, juce::Slider&) override;
//};
//
    
    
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
    
//    OtherLookAndFeel otherLookAndFeel;
       

       juce::Label dryWetLabel;
       juce::Label timeLabel;
       juce::Label kneeLabel;
       juce::Label inputGainLabel;
       juce::Label outputGainLabel;
       
       juce::Label xLabel;
       juce::Label yLabel;
//       juce::Label kneeLabel;

       juce::Label titleLabel;
       juce::Label makeupGainLabel;
       juce::Label oversampleLabel;


       using APVTS = juce::AudioProcessorValueTreeState;
       using Attachment = APVTS::SliderAttachment;
        using ButtonAttachment = APVTS::ButtonAttachment;

    Gui::PresetPanel presetPanel;

       std::vector<juce::Component*> getComps();
       
    reactjuce::ReactApplicationRoot appRoot;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DynaClipAudioProcessorEditor)
};
