#include "ControlSignalDisplay.h"

ControlSignalDisplay::ControlSignalDisplay() : bufferSizeMask(2047),
                                               currentMax(-1.0f),
                                               currentMin(1.0f),
                                               bufferPos(0),
                                               lastBufferPos(0),
                                               bufferSize(2048), // Needs to be a power of 2 and larger than the width of your scope!
                                               numSamplesIn(0),
                                               bufferLastMax(-1.0f),
                                               bufferLastMin(1.0f),
                                               verticalZoomFactor(1.0f),
                                               horizontalZoomFactor(1.0f),
                                               backgroundColour(Colours::white),
                                               traceColour(Colours::green)
{
    circularBufferMax.calloc(bufferSize.load());
    circularBufferMin.calloc(bufferSize.load());
    clear();

    setOpaque(false);
    resized();
    startTimerHz(50);
}

void ControlSignalDisplay::processBlock(const float *inputChannelData, int numSamples)
{
    if (inputChannelData != nullptr)
        for (int i = 0; i < numSamples; ++i)
            addSample(inputChannelData[i]);
}

void ControlSignalDisplay::clear()
{
    zeromem(circularBufferMax, sizeof(float) * size_t(bufferSize));
    zeromem(circularBufferMin, sizeof(float) * size_t(bufferSize));
}

void ControlSignalDisplay::resized()
{
    Image oldImage(waveformImage);
    waveformImage = Image(Image::ARGB, jmax(1, getWidth()), jmax(1, getHeight()), true);

    waveformImage.clear(waveformImage.getBounds(), Colours::black);

    // std::cout << waveformImage.getHeight() << std::endl;

    if (oldImage.isValid())
        waveformImage = oldImage.rescaled(waveformImage.getWidth(), waveformImage.getHeight());
}

void ControlSignalDisplay::paint(Graphics &g)
{
    g.drawImageAt(waveformImage, 0, 0);
}

void ControlSignalDisplay::timerCallback()
{

    const int width = getWidth();
    const float halfHeight = getHeight() * 0.5f;
    const int numPixelsToDraw = abs(bufferPos - lastBufferPos);
    const int newSectionStart = width - numPixelsToDraw;

    waveformImage.moveImageSection(0, 0, numPixelsToDraw, 0, newSectionStart, waveformImage.getHeight());

    Graphics g(waveformImage);

    g.setColour(backgroundColour);
    g.fillRect(newSectionStart, 0, numPixelsToDraw, waveformImage.getHeight());
    g.setColour(traceColour);

    const int bp = bufferPos + bufferSize;

    for (int x = width; --x >= newSectionStart;)
    {

        const int samplesAgo = width - x;
        float max = circularBufferMax[(bp - samplesAgo) & bufferSizeMask];
        float min = circularBufferMin[(bp - samplesAgo) & bufferSizeMask];

        if (min > bufferLastMax)
            min = bufferLastMax;
        if (max < bufferLastMin)
            max = bufferLastMin;

        bufferLastMax = max;
        bufferLastMin = min;

        g.drawLine((float)x, halfHeight + (halfHeight * verticalZoomFactor * max),
                   (float)x, halfHeight + (halfHeight * verticalZoomFactor * (max - 0.02)));
    }

    lastBufferPos = bufferPos.load();

    // waveformImage = replaceColor(waveformImage, Colours::black, Colours)
    repaint();
}

void ControlSignalDisplay::addSample(const float sample)
{
    if (sample > currentMax)
        currentMax = sample;
    if (sample < currentMin)
        currentMin = sample;

    const int samplesToAverage = 1 + (int)(127.0 * horizontalZoomFactor);
    // const int samplesToAverage = 5;
    if (++numSamplesIn > samplesToAverage)
    {
        bufferPos = bufferPos & bufferSizeMask;
        circularBufferMax[bufferPos.load()] = currentMax;
        circularBufferMin[bufferPos.load()] = currentMin;
        bufferPos++;

        numSamplesIn = 0;
        currentMin = 1.0e6f;
        currentMax = -currentMin;
    }
}
