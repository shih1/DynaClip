#pragma once

#include <JuceHeader.h>
#include "XyPad.h"

XyPad::Thumb::Thumb()
{
    constrainer.setMinimumOnscreenAmounts(thumbWidth, thumbWidth, thumbWidth, thumbWidth);
}

void XyPad::Thumb::mouseDown(const MouseEvent &event)
{
    dragger.startDraggingComponent(this, event);
}

void XyPad::Thumb::mouseDrag(const MouseEvent &event)
{
    dragger.dragComponent(this, event, &constrainer);
    if (moveCallback)
        moveCallback(getPosition().toDouble());
}
void XyPad::Thumb::paint(Graphics &g)
{

    g.setColour(Colours::white);
    g.fillEllipse(getLocalBounds().toFloat());
}
// DisplayComponent::DisplayComponent(DynaClipAudioProcessor *p) : audioProcessor(p)

// XyPad(DynaClipAudioProcessor *audioProcessor);

XyPad::XyPad(DynaClipAudioProcessor *audioProcessor) : audioProcessor(audioProcessor)
{
    addAndMakeVisible(thumb);
    thumb.moveCallback = [&](Point<double> position)
    {
        const std::lock_guard<std::mutex> lock(mutex);
        const auto bounds = getLocalBounds().toDouble();
        const auto w = static_cast<double>(thumbWidth);

        xSlider->setValue(jmap(position.getX(), 0.0, bounds.getWidth() - w, xSlider->getMinimum(), xSlider->getMaximum()));
        ySlider->setValue(jmap(position.getY(), 0.0, bounds.getHeight() - w, ySlider->getMaximum(), ySlider->getMinimum()));

        repaint();
    };
    startTimerHz(120);
}

void XyPad::registerSlider(Slider *slider, Axis axis)
{
    slider->addListener(this);
    // not sure if mutex is needed during registartion??
    const std::lock_guard<std::mutex> lock(mutex);
    if (axis == X)
        xSlider = slider;
    if (axis == Y)
        ySlider = slider;
}

void XyPad::deregisterSlider(Slider *slider)
{
    slider->removeListener(this);
    const std::lock_guard<std::mutex> lock(mutex);
}

void XyPad::resized()
{
    thumb.setBounds(getLocalBounds().withSizeKeepingCentre(thumbWidth, thumbWidth));

    if (!(xSlider == nullptr))
    {
        sliderValueChanged(xSlider);
    }
    if (!(ySlider == nullptr))
    {
        sliderValueChanged(ySlider);
    }

    Image oldImage(displayImage);
    displayImage = Image(Image::ARGB,
                         jmax(1, getWidth() - thumbWidth), jmax(1, getHeight() - thumbWidth),
                         true);

    std::cout << "Height" << std::endl;
    std::cout << displayImage.getWidth() << std::endl;
    std::cout << getWidth() << std::endl;
    std::cout << "Width" << std::endl;
    std::cout << displayImage.getHeight() << std::endl;
    std::cout << getHeight() << std::endl;
    displayImage.clear(displayImage.getBounds(), Colours::black);

    if (oldImage.isValid())
        displayImage = oldImage.rescaled(displayImage.getWidth(), displayImage.getHeight());
}

void XyPad::paint(Graphics &g)
{
    const auto bounds = getLocalBounds().toFloat();

    // g.setGradientFill(ColourGradient{Colours::black.brighter(0.2f), bounds.getTopLeft(), Colours::black.brighter(0.1f), bounds.getBottomLeft(), false});
    // g.fillRoundedRectangle(bounds, 10);
    g.setColour(Colours::black);
    g.fillRoundedRectangle(bounds, 1);
    g.drawImageAt(displayImage, thumbWidth / 2, thumbWidth / 2);
    // g.drawImageAt(displayImage, thumbWidth, thumbWidth);

    const auto r = thumbWidth / 2.f;
    const auto thumbX = thumb.getX() + r;
    const auto thumbY = thumb.getY() + r;

    g.setColour(Colours::cyan);
    g.drawLine(Line<float>{{0.f, thumbY}, {bounds.getWidth(), thumbY}});

    g.setColour(Colours::cyan);
    g.drawLine(Line<float>{{thumbX, 0.f}, {thumbX, bounds.getHeight()}});

    Path circle;
    circle.addEllipse(thumb.getBoundsInParent().toFloat());

    const DropShadow dropShadow;
    dropShadow.drawForPath(g, circle);
}

void XyPad::sliderValueChanged(Slider *slider)
{
    if (thumb.isMouseOverOrDragging(false))
        return;
    const auto bounds = getLocalBounds().toDouble();
    const auto w = static_cast<double>(thumbWidth);
    if (slider == xSlider)
    {
        thumb.setTopLeftPosition(
            jmap(slider->getValue(), slider->getMinimum(), slider->getMaximum(), 0.0, bounds.getWidth() - w), thumb.getY());
    }
    if (slider == ySlider)
    {
        thumb.setTopLeftPosition(
            thumb.getX(), jmap(slider->getValue(), slider->getMaximum(), slider->getMinimum(), 0.0, bounds.getWidth() - w));
    }
    repaint();
}

void XyPad::timerCallback()
{
    using namespace juce;

    auto chainSettings = getChainSettings(audioProcessor->apvts);

    // (Our component is opaque, so we must completely fill the background with a solid colour)
    Graphics g(displayImage);

    g.fillAll(Colours::black);

    auto responseArea = getLocalBounds();
    auto w = responseArea.getWidth();

    std::vector<double> mags;

    for (float i = 0; i < w; i++)
    {
        mags.push_back(audioProcessor->transferFunction.transfer(i / w));
    }

    Path responseCurve;

    const double outputMin = responseArea.getBottom();
    const double outputMax = responseArea.getY();

    auto map = [outputMin, outputMax](double input)
    {
        return jmap(input, 0.0, 1.0, outputMin, outputMax);
    };

    responseCurve.startNewSubPath(responseArea.getX(), map(mags.front()));

    for (size_t i = 1; i < mags.size(); ++i)
    {
        responseCurve.lineTo(responseArea.getX() + i, map(mags[i]));
    }

    g.setColour(Colours::white);
    g.strokePath(responseCurve, PathStrokeType(2.0f));
    repaint();
}