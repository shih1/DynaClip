/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================

DynaClipAudioProcessorEditor::DynaClipAudioProcessorEditor(DynaClipAudioProcessor &p) : AudioProcessorEditor(&p), audioProcessor(p)
{

    for (auto *comp : getComps())
    {
        addAndMakeVisible(comp);
    }
    setSize(600, 600);
}

DynaClipAudioProcessorEditor::~DynaClipAudioProcessorEditor()
{
}

//==============================================================================
void DynaClipAudioProcessorEditor::paint(juce::Graphics &g)
{
    using namespace juce;

    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll(Colours::grey);
}

void DynaClipAudioProcessorEditor::resized()
{

    auto bounds = getLocalBounds();

    auto topArea = bounds.removeFromTop(bounds.getHeight() * 0.10);
    auto timeSliderArea = bounds.removeFromTop(bounds.getHeight() * 0.10);
    auto transientSliderArea = bounds.removeFromTop(bounds.getHeight() * 0.10);
    auto kneeSliderArea = bounds.removeFromTop(bounds.getHeight() * 0.10);
    timeSlider.setBounds(timeSliderArea);
    transientSlider.setBounds(timeSliderArea);
    kneeSlider.setBounds(kneeSliderArea);

    // presetPanel.setBounds(presetPanelArea);
}

std::vector<juce::Component *> DynaClipAudioProcessorEditor::getComps()
{

    return {
        &timeSlider,
        &transientSlider,
        &sensSlider,
        &kneeSlider};
}
