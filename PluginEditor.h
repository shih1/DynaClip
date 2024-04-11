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

//==============================================================================

class OtherLookAndFeel : public LookAndFeel_V4
{

public:
    OtherLookAndFeel()
    {
        setColour(Slider::rotarySliderOutlineColourId, Colours::white);
        setColour(Slider::rotarySliderFillColourId, Colours::blue);
        setColour(Slider::thumbColourId, Colours::transparentBlack);
        customFont = Font(Typeface::createSystemTypefaceFor(BinaryData::rainyhearts_ttf,
                                                            BinaryData::rainyhearts_ttfSize));
    }
    Font customFont;
    Font getBaseFont()
    {
        {
            return customFont;
        }
    }
    Font getLabelFont(juce::Label &label)
    {
        return customFont;

        // if (dynamic_cast<juce::Slider *>(label.getParentComponent()))
        // return LookAndFeel_V4::getLabelFont(label);
    }
    Label *createSliderTextBox(Slider &slider) override
    {
        std::cout << "creating label" << std::endl;
        auto *label = new Label();
        return label;
    }
    void drawRotarySlider(Graphics &g, int x, int y, int width, int height, float sliderPos,
                          const float rotaryStartAngle, const float rotaryEndAngle, Slider &slider) override
    {
        auto outline = slider.findColour(Slider::rotarySliderOutlineColourId);
        auto fill = slider.findColour(Slider::rotarySliderFillColourId);

        auto bounds = Rectangle<int>(x, y, width, height).toFloat().reduced(10);

        auto radius = jmin(bounds.getWidth(), bounds.getHeight()) / 2.0f;
        auto toAngle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
        auto lineW = jmin(2.0f, radius * 0.5f);
        auto arcRadius = radius - lineW * 0.5f;

        Path backgroundArc;
        backgroundArc.addCentredArc(bounds.getCentreX(),
                                    bounds.getCentreY(),
                                    arcRadius,
                                    arcRadius,
                                    0.0f,
                                    rotaryStartAngle,
                                    rotaryEndAngle,
                                    true);

        g.setColour(outline);
        g.strokePath(backgroundArc, PathStrokeType(lineW, PathStrokeType::curved, PathStrokeType::rounded));

        if (slider.isEnabled())
        {
            Path valueArc;
            valueArc.addCentredArc(bounds.getCentreX(),
                                   bounds.getCentreY(),
                                   arcRadius,
                                   arcRadius,
                                   0.0f,
                                   rotaryStartAngle,
                                   toAngle,
                                   true);

            g.setColour(fill);
            g.strokePath(valueArc, PathStrokeType(lineW, PathStrokeType::curved, PathStrokeType::rounded));
        }

        auto thumbWidth = lineW * 2.0f;
        Point<float> thumbPoint(bounds.getCentreX() + arcRadius * std::cos(toAngle - MathConstants<float>::halfPi),
                                bounds.getCentreY() + arcRadius * std::sin(toAngle - MathConstants<float>::halfPi));

        g.setColour(slider.findColour(Slider::thumbColourId));
        g.fillEllipse(Rectangle<float>(thumbWidth, thumbWidth).withCentre(thumbPoint));
    }
};

struct CustomRotarySlider : juce::Slider
{
    CustomRotarySlider() : juce::Slider(
                               juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag,
                               juce::Slider::TextEntryBoxPosition::TextBoxBelow)
    {
    }
};

struct CustomVerticalSlider : juce::Slider
{
    CustomVerticalSlider() : juce::Slider(
                                 juce::Slider::SliderStyle::LinearVertical,
                                 juce::Slider::TextEntryBoxPosition::TextBoxBelow)
    {
    }
};

struct CustomHorizontalSlider : juce::Slider
{
    CustomHorizontalSlider() : juce::Slider(
                                   juce::Slider::SliderStyle::LinearHorizontal,
                                   juce::Slider::TextEntryBoxPosition::TextBoxBelow)
    {
    }
};

struct EnvelopeFollowerComponent : juce::Component,
                                   juce::Timer
{
    EnvelopeFollowerComponent(DynaClipAudioProcessor &);
    ~EnvelopeFollowerComponent();

    void timerCallback() override;
    void paint(juce::Graphics &g) override;

private:
    std::vector<float> envelope;
    DynaClipAudioProcessor &audioProcessor;
};

struct ResponseCurveComponent : juce::Component,
                                juce::Timer
{
    ResponseCurveComponent(DynaClipAudioProcessor &);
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

    DynaClipAudioProcessor &audioProcessor;
    //    juce::Atomic<bool> parametersChanged{false};
};

// class OtherLookAndFeel : public juce::LookAndFeel_V4
//{
// public:
//     OtherLookAndFeel()
//     {
//         setColour (juce::Slider::thumbColourId, juce::Colours::black);
//     }
//
//     void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height, float sliderPos,
//                            const float rotaryStartAngle, const float rotaryEndAngle, juce::Slider&) override;
// };
//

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

    using APVTS = juce::AudioProcessorValueTreeState;
    using Attachment = APVTS::SliderAttachment;
    using ButtonAttachment = APVTS::ButtonAttachment;

    juce::Label nameLabel;

    // Gui::PresetPanel presetPanel;
    OtherLookAndFeel otherLookAndFeel;
    CustomRotarySlider
        timeSlider,
        transientSlider,
        sensSlider,
        kneeSlider,
        driveSlider,
        depthSlider,
        ceilingSlider;

    Attachment
        timeSliderAttachment,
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

    std::vector<juce::Component *> getComps();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DynaClipAudioProcessorEditor)
};
