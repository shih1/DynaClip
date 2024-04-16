/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "PresetPanel.h"
#include <BinaryData.h>
#include "DynaClipLookAndFeel.h"
#include "Display.h"
//==============================================================================

class DynaClipAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    DynaClipAudioProcessorEditor(DynaClipAudioProcessor &);
    ~DynaClipAudioProcessorEditor() override;

    //==============================================================================
    void paint(juce::Graphics &) override;
    void resized() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    DynaClipAudioProcessor &audioProcessor;
    DisplayComponent display;

    using APVTS = juce::AudioProcessorValueTreeState;
    using Attachment = APVTS::SliderAttachment;
    using ButtonAttachment = APVTS::ButtonAttachment;

    juce::Label nameLabel;

    // Gui::PresetPanel presetPanel;
    OtherLookAndFeel otherLookAndFeel;
    CustomRotarySlider
        attackTimeSlider,
        releaseTimeSlider,
        transientSlider,
        sensSlider,
        kneeSlider,
        driveSlider,
        depthSlider,
        ceilingSlider;

    Attachment
        attackTimeSliderAttachment,
        releaseTimeSliderAttachment,
        transientSliderAttachment,
        sensSliderAttachment,
        kneeSliderAttachment,
        driveSliderAttachment,
        depthSliderAttachment,
        ceilingSliderAttachment;

    CustomVerticalSlider
        clipSlider,
        ySlider;

    CustomHorizontalSlider
        xSlider;

    // slider attachments
    Attachment
        clipSliderAttachment,
        ySliderAttachment,
        xSliderAttachment;

    Rectangle<float> rowBoundary0;
    Rectangle<float> rowBoundary1;

    Label rowLabel0;
    Label rowLabel1;

    std::vector<juce::Component *>
    getComps();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DynaClipAudioProcessorEditor)
};
