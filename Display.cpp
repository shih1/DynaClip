#include "Display.h"
#include "ChainSettings.h"
DisplayComponent::DisplayComponent(DynaClipAudioProcessor *p) : audioProcessor(p)
{

    //    setInterceptsMouseClicks(true, true);
    std::cout << "creating" << std::endl;
    startTimerHz(120);
}

DisplayComponent::~DisplayComponent()
{
    stopTimer();
}
void DisplayComponent::paint(juce::Graphics &g)
{
    using namespace juce;

    auto chainSettings = getChainSettings(audioProcessor->apvts);

    // (Our component is opaque, so we must completely fill the background with a solid colour)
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

    //
    //    std::cout << "output min " << responseArea.getBottom() << std::endl;
    //    std::cout << "output max " << responseArea.getY() << std::endl;

    auto map = [outputMin, outputMax](double input)
    {
        //                          (min input, max input)
        //        return jmap(input , 0.0, 400.0, outputMin, outputMax);
        return jmap(input, 0.0, 1.0, outputMin, outputMax);
    };

    responseCurve.startNewSubPath(responseArea.getX(), map(mags.front()));

    for (size_t i = 1; i < mags.size(); ++i)
    {
        //                std::cout << "X coord  " << responseArea.getX() + i << std::endl;
        //                std::cout << " Ycoord  " << map(mags[i]) << std::endl;
        responseCurve.lineTo(responseArea.getX() + i, map(mags[i]));
    }

    g.setColour(Colours::white);
    g.strokePath(responseCurve, PathStrokeType(2.0f));
}

void DisplayComponent::timerCallback()
{
    // this is where the visual is updated on a 60hz refresh rate

    // get the settings from the processor
    // a = audioProcessor->getTransferFunction().a; // transfer the line
    // b = audioProcessor->getTransferFunction().b; // transfer the line
    // c = audioProcessor->getTransferFunction().c; // transfer the line
    // // update the transfer Funtion
    // transferFunction = audioProcessor->getTransferFunction();
    repaint();
}