#pragma once

#include <JuceHeader.h>

juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
{

    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "depth", "depth", juce::NormalisableRange<float>(0.0, 1.0), 1.0,
        String(),
        AudioProcessorParameter::genericParameter,
        [](float value, int /* maxLength */)
        {
            return String(value * 100) + "%";
        },
        nullptr));

    // this is really the Y of point C

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "attackTime", "attackTime", juce::NormalisableRange<float>(0.0f, 10000.0f, 1.0f, 1.f), 200.0f,
        String(),
        AudioProcessorParameter::genericParameter,
        [](float value, int /* maxLength */)
        {
            return String((std::round((value / 48.0) * 100)) / 100) + " ms"; // assuming 48khz sample rate
        },
        // std::round(value * 100) / 100;
        nullptr));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "releaseTime", "releaseTime", juce::NormalisableRange<float>(0.0f, 10000.0f, 1.0f, 1.f), 200.0f,
        String(),
        AudioProcessorParameter::genericParameter,
        [](float value, int /* maxLength */)
        {
            return String((std::round((value / 48.0) * 100)) / 100) + " ms"; // assuming 48khz sample rate
        },
        // std::round(value * 100) / 100;
        nullptr));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "knee", "knee", juce::NormalisableRange<float>(0.0f, 50.f, 0.1f, 1.0f), 25.0f,
        String(),
        AudioProcessorParameter::genericParameter,
        [](float value, int /* maxLength */)
        {
            return String((value * 2));
        },
        nullptr));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "inputGain", "inputGain", juce::NormalisableRange<float>(-12.0f, 12.f, 0.1f, 1.f), 0.0f,
        String(),
        AudioProcessorParameter::genericParameter,
        [](float value, int /* maxLength */)
        {
            return String(value) + " dB";
        },
        nullptr));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "outputGain", "outputGain", juce::NormalisableRange<float>(-12.0f, 12.f, 0.1f, 1.f), 0.0f,
        String(),
        AudioProcessorParameter::genericParameter,
        [](float value, int /* maxLength */)
        {
            return String(value) + " dB";
        },
        nullptr));

    layout.add(std::make_unique<juce::AudioParameterFloat>("x", "x", juce::NormalisableRange<float>(0.01f, 1.f, 0.01f, 1.f), 1.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>("y", "y", juce::NormalisableRange<float>(0.01, 1.f, 0.01f, 1.f), 1.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>("clip", "clip", juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f, 1.f), 1.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "transient", "transient", juce::NormalisableRange<float>(0.0f, 10.0f, 0.00f, 1.f), 1.0f,
        String(),
        AudioProcessorParameter::genericParameter,
        [](float value, int /* maxLength */)
        {
            return String(value);
        },
        nullptr));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "sensitivity", "sensitivity", juce::NormalisableRange<float>(0.0f, 22050.0f, 0.00f, 0.5f), 5000.0f,
        String(),
        AudioProcessorParameter::genericParameter,
        [](float value, int /* maxLength */)
        {
            if (value >= 1000)
            {
                return String(value / 1000) + " khz";
            }
            return String(value) + " hz";
        },
        nullptr));

    layout.add(std::make_unique<juce::AudioParameterBool>("makeupGain", "makeupGain", true));
    layout.add(std::make_unique<juce::AudioParameterBool>("oversample", "oversample", false));
    layout.add(std::make_unique<juce::AudioParameterBool>("sidechain", "sidechain", false));

    return layout;
}