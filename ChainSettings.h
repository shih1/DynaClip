#pragma once

struct ChainSettings
{
    float depth{0};
    float attackTime{0};  // Ramp time for JUCE smoothed value, used in PrepareToPlay
    float releaseTime{0}; // Ramp time for JUCE smoothed value, used in PrepareToPlay
    float knee{0};
    float inputGain{0};
    float outputGain{0};
    float x{0};
    float y{0};
    float clip{0};
    float transient{0};
    float sensitivity{0};
    bool makeupGain = true;
    bool oversample = true;
    bool sidechain = false;
};