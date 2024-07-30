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
      //   display(&p),
      xyPad(&p),
      audioProcessor(p),
      attackTimeSlider("attack", labelPositionRow0),
      releaseTimeSlider("release", labelPositionRow0),
      transientSlider("transients", labelPositionRow0),
      sensSlider("sens", labelPositionRow0),
      kneeSlider("knee", labelPositionRow0),
      driveSlider("drive", labelPositionRow1),
      depthSlider("wet", labelPositionRow1),
      ceilingSlider("ceiling", labelPositionRow1),
      attackTimeSliderAttachment(p.apvts, "attackTime", attackTimeSlider.slider),
      releaseTimeSliderAttachment(p.apvts, "releaseTime", releaseTimeSlider.slider),
      transientSliderAttachment(p.apvts, "transient", transientSlider.slider),
      sensSliderAttachment(p.apvts, "sensitivity", sensSlider.slider),
      kneeSliderAttachment(p.apvts, "knee", kneeSlider.slider),
      driveSliderAttachment(p.apvts, "inputGain", driveSlider.slider),
      depthSliderAttachment(p.apvts, "depth", depthSlider.slider),
      ceilingSliderAttachment(p.apvts, "outputGain", ceilingSlider.slider),
      clipSliderAttachment(p.apvts, "clip", clipSlider),
      xSliderAttachment(p.apvts, "x", xSlider),
      ySliderAttachment(p.apvts, "y", ySlider),
      verticalMeterDry([&]() -> float
                       { return audioProcessor.rmsLevelDry.getCurrentValue(); }),
      verticalMeterWet([&]() -> float
                       { return audioProcessor.rmsLevelWet.getCurrentValue(); })

{

    setLookAndFeel(&otherLookAndFeel);

    nameLabel.setText("pixel clip", juce::dontSendNotification);
    nameLabel.setJustificationType(juce::Justification::centred);

    rowLabel0.setText("transient controls", NotificationType::dontSendNotification);
    rowLabel0.setColour(Label::ColourIds::backgroundColourId, Colours::black);

    rowLabel1.setText("io controls", NotificationType::dontSendNotification);
    rowLabel1.setColour(Label::ColourIds::backgroundColourId, Colours::black);

    attackTimeSlider.slider.setColour(Slider::ColourIds::textBoxOutlineColourId, Colours::transparentBlack);
    releaseTimeSlider.slider.setColour(Slider::ColourIds::textBoxOutlineColourId, Colours::transparentBlack);
    transientSlider.slider.setColour(Slider::ColourIds::textBoxOutlineColourId, Colours::transparentBlack);
    sensSlider.slider.setColour(Slider::ColourIds::textBoxOutlineColourId, Colours::transparentBlack);
    kneeSlider.slider.setColour(Slider::ColourIds::textBoxOutlineColourId, Colours::transparentBlack);
    driveSlider.slider.setColour(Slider::ColourIds::textBoxOutlineColourId, Colours::transparentBlack);
    depthSlider.slider.setColour(Slider::ColourIds::textBoxOutlineColourId, Colours::transparentBlack);
    ceilingSlider.slider.setColour(Slider::ColourIds::textBoxOutlineColourId, Colours::transparentBlack);

    xSlider.setColour(Slider::ColourIds::textBoxOutlineColourId, Colours::transparentBlack);
    ySlider.setColour(Slider::ColourIds::textBoxOutlineColourId, Colours::transparentBlack);
    clipSlider.setColour(Slider::ColourIds::textBoxOutlineColourId, Colours::transparentBlack);

    xyPad.registerSlider(&clipSlider, XyPad::Axis::Y);
    xyPad.registerSlider(&xSlider, XyPad::Axis::X);

    for (auto *comp : getComps())
    {
        addAndMakeVisible(comp);
    }

    int width = 375;
    int height = 667;
    float initialScaleFactor = 1;
    int resizeLimitFactor = 2;
    setResizable(true, true);
    setResizeLimits(width * initialScaleFactor, height * initialScaleFactor, width * resizeLimitFactor, height * resizeLimitFactor);
    getConstrainer()->setFixedAspectRatio(float(width) / float(height));
    setSize(width * initialScaleFactor, height * initialScaleFactor);

    startTimerHz(24);
}

DynaClipAudioProcessorEditor::~DynaClipAudioProcessorEditor()
{
    xyPad.deregisterSlider(&xSlider);
    xyPad.deregisterSlider(&ySlider);
}

//==============================================================================
void DynaClipAudioProcessorEditor::paint(juce::Graphics &g)
{
    using namespace juce;

    // nameLabel.setText("power " + String(audioProcessor.rmsLevelDry) + " " + String(audioProcessor.rmsLevelWet), juce::dontSendNotification);

    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll(Colours::black);

    g.setColour(juce::Colours::white);

    int cornerSize = 5;
    int lineThinckness = 1;
    g.drawRoundedRectangle(displayBoundary.reduced(0), cornerSize, 2);

    g.drawRoundedRectangle(rowBoundary0.reduced(2), cornerSize, lineThinckness);
    g.drawRoundedRectangle(rowBoundary1.reduced(2), cornerSize, lineThinckness);

    if (false)
    {
        g.drawRoundedRectangle(topBoundary.reduced(0), cornerSize, 0.5);

        g.drawRoundedRectangle(oscilloscopeBoundary.reduced(5), cornerSize, 0.5);
    }
    // std::cout << displayBoundary.getWidth() << std::endl;

    if (audioProcessor.rmsLevelDry.getCurrentValue() > audioProcessor.rmsLevelWet.getCurrentValue())
    {
        // removeAllChildren()
        removeChildComponent(&*audioProcessor.overlappingOscilloscope.oscilloscope1);
        addAndMakeVisible(*audioProcessor.overlappingOscilloscope.oscilloscope1);
    }
    else
    {
        removeChildComponent(&*audioProcessor.overlappingOscilloscope.oscilloscope0);
        addAndMakeVisible(*audioProcessor.overlappingOscilloscope.oscilloscope0);
    }
    audioProcessor.overlappingOscilloscope.paint(g);
}

void DynaClipAudioProcessorEditor::timerCallback()
{
    horizontalMeterDry.setLevel(audioProcessor.rmsLevelDry.getCurrentValue());
    horizontalMeterWet.setLevel(audioProcessor.rmsLevelWet.getCurrentValue());
    horizontalMeterDry.repaint();
    horizontalMeterWet.repaint();
}

void DynaClipAudioProcessorEditor::resized()
{

    auto bounds = getLocalBounds();
    // auto parentBounds = getBoundsInParent();

    // bounds.getWidth() / bounds.getHeight()
    auto topSquareArea = bounds.removeFromTop(bounds.getWidth());

    topBoundary.setBounds(topSquareArea.getX(), topSquareArea.getY(), topSquareArea.getWidth(), topSquareArea.getHeight());

    // configure top area****==============****==============

    auto sliderWidth = topSquareArea.getHeight() / 7;
    auto logoArea = topSquareArea.removeFromTop(sliderWidth);

    auto ySliderArea = topSquareArea.removeFromLeft(sliderWidth);
    auto clipSliderArea = topSquareArea.removeFromRight(sliderWidth);

    float vertSliderLabelClip = sliderWidth * 3 / 5;
    ySliderArea.removeFromBottom(vertSliderLabelClip);
    clipSliderArea.removeFromBottom(vertSliderLabelClip);

    auto xSliderArea = topSquareArea.removeFromBottom(sliderWidth);

    auto displayArea = topSquareArea;

    // display.setBounds(logoArea);
    displayBoundary.setBounds(displayArea.getX(), displayArea.getY(), displayArea.getWidth(), displayArea.getHeight());

    xyPad.setBounds(displayArea);
    ySlider.setBounds(ySliderArea);
    clipSlider.setBounds(clipSliderArea);
    xSlider.setBounds(xSliderArea);

    nameLabel.setBounds(logoArea);

    auto oscilloscopeArea = bounds.removeFromTop(bounds.getHeight() * 0.30);

    auto leftVerticalMeter = oscilloscopeArea.removeFromLeft(oscilloscopeArea.getWidth() / 10);
    auto rightVerticalMeter = oscilloscopeArea.removeFromRight(oscilloscopeArea.getWidth() * 10 / 90);

    verticalMeterDry.setBounds(leftVerticalMeter);
    verticalMeterWet.setBounds(rightVerticalMeter);
    // oscilloscopeArea += scopeExtension;
    // configure bottom area****==============****==============
    oscilloscopeBoundary.setBounds(oscilloscopeArea.getX(), oscilloscopeArea.getY(), oscilloscopeArea.getWidth(), oscilloscopeArea.getHeight());
    // audioProcessor.overlappingOscilloscope.setBounds(oscilloscopeArea);

    audioProcessor.controlSignalDisplay.setBounds(oscilloscopeArea);
    // todo(tmp comments)
    // audioProcessor.overlappingOscilloscope.oscilloscope0->setBounds(oscilloscopeArea);
    // audioProcessor.overlappingOscilloscope.oscilloscope1->setBounds(oscilloscopeArea);

    auto row1 = bounds.removeFromTop(bounds.getHeight() * 0.33);
    rowLabel0.setBounds(row1.getX() + row1.getWidth() / 20, row1.getY(), rowLabel0.getFont().getStringWidth(rowLabel0.getText()), rowLabel0.getFont().getHeight());
    row1.removeFromTop(row1.getHeight() / 20);
    rowBoundary0.setBounds(row1.getX(), row1.getY(), row1.getWidth(), row1.getHeight());

    // take some off the top for the label

    auto row2 = bounds.removeFromTop(bounds.getHeight() * 0.5);
    rowLabel1.setBounds(row2.getX() + row2.getWidth() / 20, row2.getY(), rowLabel1.getFont().getStringWidth(rowLabel1.getText()), rowLabel1.getFont().getHeight());
    row2.removeFromTop(row2.getHeight() / 20);
    rowBoundary1.setBounds(row2.getX(), row2.getY(), row2.getWidth(), row2.getHeight());

    auto row3 = bounds; // should be the buttons but we will add some meters down here

    horizontalMeterDry.setBounds(row3.removeFromTop(row3.getHeight() / 2));
    horizontalMeterWet.setBounds(row3);

    // set row 1
    auto attackTimeSliderArea = row1.removeFromLeft(row1.getWidth() * 0.25);
    auto releaseTimeSliderArea = row1.removeFromLeft(row1.getWidth() * 0.33);
    auto transientSliderArea = row1.removeFromLeft(row1.getWidth() * 0.5);
    auto sensSliderArea = row1;

    attackTimeSlider.setBounds(attackTimeSliderArea);
    releaseTimeSlider.setBounds(releaseTimeSliderArea);
    transientSlider.setBounds(transientSliderArea);
    sensSlider.setBounds(sensSliderArea);

    // set row 2
    auto kneeSliderArea = row2.removeFromLeft(row2.getWidth() * 0.25);
    auto depthSliderArea = row2.removeFromLeft(row2.getWidth() * 0.33);
    auto driveSliderArea = row2.removeFromLeft(row2.getWidth() * 0.50);
    auto ceilingSliderArea = row2;

    driveSlider.setBounds(driveSliderArea);
    depthSlider.setBounds(depthSliderArea);
    ceilingSlider.setBounds(ceilingSliderArea);
    kneeSlider.setBounds(kneeSliderArea);
}

std::vector<juce::Component *> DynaClipAudioProcessorEditor::getComps()
{

    return {
        // &display,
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
        &nameLabel,
        &rowLabel0,
        &rowLabel1,
        &*audioProcessor.overlappingOscilloscope.oscilloscope0,
        &*audioProcessor.overlappingOscilloscope.oscilloscope1,
        &horizontalMeterDry,
        &horizontalMeterWet,
        &verticalMeterDry,
        &verticalMeterWet,
        &xyPad,
        &audioProcessor.controlSignalDisplay

    };
}
