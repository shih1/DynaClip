/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================

DynaClipAudioProcessorEditor::DynaClipAudioProcessorEditor(DynaClipAudioProcessor &p)
    : AudioProcessorEditor(&p),
      display(&p),
      audioProcessor(p),
      attackTimeSliderAttachment(p.apvts, "attackTime", attackTimeSlider),
      releaseTimeSliderAttachment(p.apvts, "releaseTime", releaseTimeSlider),
      transientSliderAttachment(p.apvts, "transient", transientSlider),
      sensSliderAttachment(p.apvts, "sensitivity", sensSlider),
      kneeSliderAttachment(p.apvts, "knee", kneeSlider),
      driveSliderAttachment(p.apvts, "inputGain", driveSlider),
      depthSliderAttachment(p.apvts, "depth", depthSlider),
      ceilingSliderAttachment(p.apvts, "outputGain", ceilingSlider),
      clipSliderAttachment(p.apvts, "clip", clipSlider),
      xSliderAttachment(p.apvts, "x", xSlider),
      ySliderAttachment(p.apvts, "y", ySlider)

{

    setLookAndFeel(&otherLookAndFeel);

    nameLabel.setText("pixel clip", juce::dontSendNotification);
    nameLabel.setJustificationType(juce::Justification::centred);

    for (auto *comp : getComps())
    {
        addAndMakeVisible(comp);
    }
    int width = 300;
    int height = 500;
    int resizeLimitFactor = 3;
    setResizable(true, true);
    setResizeLimits(width, height, width * resizeLimitFactor, height * resizeLimitFactor);
    getConstrainer()->setFixedAspectRatio(float(width) / float(height));
    setSize(width, height);
}

DynaClipAudioProcessorEditor::~DynaClipAudioProcessorEditor()
{
}

//==============================================================================
void DynaClipAudioProcessorEditor::paint(juce::Graphics &g)
{
    using namespace juce;

    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll(Colours::black);
}

void DynaClipAudioProcessorEditor::resized()
{

    auto bounds = getLocalBounds();

    auto topArea = bounds.removeFromTop(bounds.getHeight() * 0.50);
    // remove 50 % off the top
    // configure top area****==============****==============

    auto logoArea = topArea.removeFromTop(topArea.getHeight() * 0.15);
    nameLabel.setBounds(logoArea);

    auto displayArea = topArea.removeFromTop(topArea.getHeight() * 0.8);
    auto displayBottomArea = displayArea.removeFromBottom(displayArea.getHeight() * 0.10);
    //  configure display area
    auto ySliderArea = displayArea.removeFromLeft(topArea.getWidth() * 0.10);
    auto clipSliderArea = displayArea.removeFromRight(topArea.getWidth() * 0.10);

    auto waveshaperDisplayArea = displayArea;
    display.setBounds(waveshaperDisplayArea);
    // confiure bottom area

    auto throwawayArea = displayBottomArea.removeFromLeft(topArea.getWidth() * 0.10);
    throwawayArea = displayBottomArea.removeFromRight(topArea.getWidth() * 0.10);

    auto xSliderArea = displayBottomArea;

    // set the areas
    ySlider.setBounds(ySliderArea);
    clipSlider.setBounds(clipSliderArea);
    xSlider.setBounds(xSliderArea);

    // configure bottom area****==============****==============
    auto row1 = bounds.removeFromTop(bounds.getHeight() * 0.33);
    auto row2 = bounds.removeFromTop(bounds.getHeight() * 0.5);
    auto row3 = bounds;

    // set row 1
    auto attackTimeSliderArea = row1.removeFromLeft(row1.getWidth() * 0.20);
    auto releaseTimeSliderArea = row1.removeFromLeft(row1.getWidth() * 0.25);
    auto transientSliderArea = row1.removeFromLeft(row1.getWidth() * 0.33);
    auto sensSliderArea = row1.removeFromLeft(row1.getWidth() * 0.50);
    auto kneeSliderArea = row1;

    attackTimeSlider.setBounds(attackTimeSliderArea);
    releaseTimeSlider.setBounds(releaseTimeSliderArea);
    transientSlider.setBounds(transientSliderArea);
    sensSlider.setBounds(sensSliderArea);
    kneeSlider.setBounds(kneeSliderArea);

    // set row 2
    auto driveSliderArea = row2.removeFromLeft(row2.getWidth() * 0.33);
    auto depthSliderArea = row2.removeFromLeft(row2.getWidth() * 0.53);
    auto ceilingSliderArea = row2;

    driveSlider.setBounds(driveSliderArea);
    depthSlider.setBounds(depthSliderArea);
    ceilingSlider.setBounds(ceilingSliderArea);
    // presetPanel.setBounds(presetPanelArea);
}

std::vector<juce::Component *> DynaClipAudioProcessorEditor::getComps()
{

    return {
        &display,
        &attackTimeSlider,
        &releaseTimeSlider,
        &transientSlider,
        &sensSlider,
        &kneeSlider,
        &driveSlider,
        &depthSlider,
        &ceilingSlider,
        &xSlider,
        &ySlider,
        &clipSlider,
        &nameLabel};
}
