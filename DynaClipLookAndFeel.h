
#pragma once
#include <JuceHeader.h>

struct CustomRotarySlider : juce::Slider
{
    CustomRotarySlider() : juce::Slider(
                               juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag,
                               juce::Slider::TextEntryBoxPosition::TextBoxBelow)
    {
    }
};

class LabeledSlider : public Component

{
public:
    LabeledSlider(const String &name, float pos)
    {
        label.setText(name, NotificationType::dontSendNotification);
        label.setJustificationType(Justification::centredTop);
        addAndMakeVisible(slider);
        addAndMakeVisible(label);
        labelPosition = pos;
    }

    void resized() override
    {
        auto bounds = getLocalBounds();
        slider.setBounds(bounds);
        bounds = getLocalBounds();
        auto labelArea = bounds.removeFromBottom(bounds.getHeight() * labelPosition);
        label.setBounds(labelArea);
    }
    void paint(juce::Graphics &g)
    {
    }
    float labelPosition; // this is so hacky but this positions the label wrt the local bounds vertically
    CustomRotarySlider slider;
    Label label;
};

struct CustomVerticalSlider : juce::Slider
{
    CustomVerticalSlider() : juce::Slider(
                                 juce::Slider::SliderStyle::LinearVertical,
                                 juce::Slider::TextEntryBoxPosition::TextBoxBelow)
    {
        setColour(Slider::backgroundColourId, Colours::white);
        setColour(Slider::trackColourId, Colours::blue);
        setColour(Slider::thumbColourId, Colours::grey);
    }
};

struct CustomHorizontalSlider : juce::Slider
{
    CustomHorizontalSlider() : juce::Slider(
                                   juce::Slider::SliderStyle::LinearHorizontal,
                                   juce::Slider::TextEntryBoxPosition::TextBoxBelow)
    {
        setColour(Slider::backgroundColourId, Colours::white);
        setColour(Slider::trackColourId, Colours::blue);
        setColour(Slider::thumbColourId, Colours::grey);
    }
};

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

    Slider::SliderLayout getSliderLayout(Slider &slider)
    {
        // 1. compute the actually visible textBox size from the slider textBox size and some additional constraints

        int minXSpace = 0;
        int minYSpace = 0;

        auto textBoxPos = slider.getTextBoxPosition();

        if (textBoxPos == Slider::TextBoxLeft || textBoxPos == Slider::TextBoxRight)
            minXSpace = 30;
        else
            minYSpace = 15;

        auto localBounds = slider.getLocalBounds();

        auto textBoxWidth = jmax(0, jmin(slider.getTextBoxWidth(), localBounds.getWidth() - minXSpace));
        auto textBoxHeight = jmax(0, jmin(slider.getTextBoxHeight(), localBounds.getHeight() - minYSpace));

        Slider::SliderLayout layout;

        // 2. set the textBox bounds

        if (textBoxPos != Slider::NoTextBox)
        {
            if (slider.isBar())
            {
                layout.textBoxBounds = localBounds;
            }
            else // if rotary knob
            {

                layout.textBoxBounds.setWidth(textBoxWidth);
                layout.textBoxBounds.setHeight(textBoxHeight);

                //     if (textBoxPos == Slider::TextBoxLeft)
                //         layout.textBoxBounds.setX(0);
                //     else if (textBoxPos == Slider::TextBoxRight)
                //         layout.textBoxBounds.setX(localBounds.getWidth() - textBoxWidth);
                //     else /* above or below -> centre horizontally */

                // set into the middle
                layout.textBoxBounds.setX((localBounds.getWidth() - textBoxWidth) / 2);

                //     if (textBoxPos == Slider::TextBoxAbove)
                //         layout.textBoxBounds.setY(0);
                //     else if (textBoxPos == Slider::TextBoxBelow)
                //         layout.textBoxBounds.setY(localBounds.getHeight() - textBoxHeight);
                //     else /* left or right -> centre vertically */
                layout.textBoxBounds.setY((localBounds.getHeight() - textBoxHeight) / 2);
                // }
            }

            // 3. set the slider bounds

            layout.sliderBounds = localBounds;

            if (slider.isBar())
            {
                layout.sliderBounds.reduce(1, 1); // bar border
            }
            else // rotary knob
            {
                // if (textBoxPos == Slider::TextBoxLeft)
                //     layout.sliderBounds.removeFromLeft(textBoxWidth);
                // else if (textBoxPos == Slider::TextBoxRight)
                //     layout.sliderBounds.removeFromRight(textBoxWidth);
                // else if (textBoxPos == Slider::TextBoxAbove)
                //     layout.sliderBounds.removeFromTop(textBoxHeight);
                // else if (textBoxPos == Slider::TextBoxBelow)
                //     layout.sliderBounds.removeFromBottom(textBoxHeight);

                // const int thumbIndent = getSliderThumbRadius(slider);

                // if (slider.isHorizontal())
                //     layout.sliderBounds.reduce(thumbIndent, 0);
                // else if (slider.isVertical())
                //     layout.sliderBounds.reduce(0, thumbIndent);
            }

            return layout;
        }
    }
};
