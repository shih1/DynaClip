#include "Display.h"
#include "ChainSettings.h"
DisplayComponent::DisplayComponent(DynaClipAudioProcessor *p) : audioProcessor(p)
{

    //    setInterceptsMouseClicks(true, true);
    startTimerHz(120);
}

DisplayComponent::~DisplayComponent()
{
    stopTimer();
}

void DisplayComponent::resized()
{
    Image oldImage(displayImage);
    displayImage = Image(Image::ARGB,
                         jmax(1, getWidth()), jmax(1, getHeight()),
                         true);
    displayImage.clear(displayImage.getBounds(), Colours::black);

    if (oldImage.isValid())
        displayImage = oldImage.rescaled(displayImage.getWidth(), displayImage.getHeight());
}

void DisplayComponent::paint(Graphics &g)
{
    g.drawImageAt(displayImage, 0, 0);
}

// void DisplayComponent::paint(juce::Graphics &g)
// {
// }

void DisplayComponent::timerCallback()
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