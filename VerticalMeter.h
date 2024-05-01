
#pragma once

#include <JuceHeader.h>

class VerticalMeter : public Component, public Timer
{
public:
    VerticalMeter(std::function<float()> &&valueFunction) : valueSupplier(std::move(valueFunction))
    {

        startTimerHz(24);
    }
    void paint(Graphics &g) override
    {

        const auto level = valueSupplier();
        auto bounds = getLocalBounds().toFloat();

        g.setColour(Colours::black);
        g.fillRect(bounds);
        g.setGradientFill(gradient);

        const auto scaledY = jmap(level, -60.f, 6.f, 0.f, static_cast<float>(getHeight()));
        g.fillRect(bounds.removeFromBottom(scaledY));
    }

    void resized()
    {
        auto bounds = getLocalBounds().toFloat();
        gradient = ColourGradient(Colours::green, bounds.getBottomLeft(), Colours::red, bounds.getTopLeft(), false);
        gradient.addColour(0.5, Colours::yellow);
    }

    void timerCallback()
    {
        repaint();
    }

private:
    std::function<float()> valueSupplier;

    ColourGradient gradient;
};