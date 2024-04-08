/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
{

    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "depth", "depth", juce::NormalisableRange<float>(0.0, 1.0), 1.0,
        String(),
        AudioProcessorParameter::genericParameter,
        [](float value, int /* maxLength */)
        {
            return String(value * 100) + " %";
        },
        nullptr));

    // this is really the Y of point C

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "time", "time", juce::NormalisableRange<float>(0.0f, 3000.0f, 1.0f, 1.f), 200.0f,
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
        "transient", "transient", juce::NormalisableRange<float>(0.0f, 10.0f, 0.00f, 1.f), 0.0f,
        String(),
        AudioProcessorParameter::genericParameter,
        [](float value, int /* maxLength */)
        {
            return String(value);
        },
        nullptr));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "sensitivity", "sensitivity", juce::NormalisableRange<float>(0.0f, 22050.0f, 0.00f, 1.f), 1.0f,
        String(),
        AudioProcessorParameter::genericParameter,
        [](float value, int /* maxLength */)
        {
            return String(value) + " hz";
        },
        nullptr));

    layout.add(std::make_unique<juce::AudioParameterBool>("makeupGain", "makeupGain", true));

    layout.add(std::make_unique<juce::AudioParameterBool>("oversample", "oversample", true));
    layout.add(std::make_unique<juce::AudioParameterBool>("sidechain", "sidechain", false));

    return layout;
}
// tangent of a line to a circle
float Circle(float x, float h, float k, float r, bool positive = true)
{

    float intermediary = (r * r) - (x * x) + (2 * x * h) - (h * h);
    if (intermediary < 0)
    {
        intermediary = 0;
    }
    if (positive)
    {
        return k + sqrt(intermediary);
    }
    else
    {
        return k - sqrt(intermediary);
    }
}

float Dot(Vector A, Vector B)
{
    return A.x * B.x + A.y * B.y;
}

float Cross(Vector A, Vector B)
{
    return A.x * B.y - A.y * B.x;
}

float TransferFunction::transfer(const float &channelData)
{

    auto absolute = std::abs(channelData);

    float slope0 = (b.y - a.y) / (b.x - a.x);
    float slope1 = (c.y - b.y) / (c.x - b.x);

    float intercept1 = c.y - slope1 * c.x;

    Vector vector0 = Vector(b, a);
    Vector vector1 = Vector(b, c);

    float crossDot = Cross(vector1, vector0) / Dot(vector1, vector0);
    float angleRad = atan(crossDot);

    // correct for angle between
    if (slope0 > slope1)
    {
        angleRad = M_PI - angleRad;
    }

    if (slope1 > slope0)
    {
        angleRad = M_PI + angleRad;
    }

    float distanceFromCircleCenter = radius / sin(angleRad / 2.f);

    // find circle center
    float h, k;

    Vector centerVector = Vector(b, c);

    // normalize
    centerVector.normalize();

    float rotateAngle = angleRad / 2.f;

    if (slope1 > slope0)
    {
        centerVector.rotate(rotateAngle);
    }
    else
    {
        centerVector.rotate(-rotateAngle);
    }

    centerVector.scale(distanceFromCircleCenter);

    h = centerVector.x + b.x;
    k = centerVector.y + b.y;

    Vector vectorToTransition0 = Vector(a, b);

    float scaleDistance = distanceFromCircleCenter * cos(rotateAngle);

    vectorToTransition0.scale((vectorToTransition0.magnitude() - scaleDistance) / vectorToTransition0.magnitude());

    float transition0 = vectorToTransition0.x;

    // find next transition point

    Vector vectorToTransition1 = Vector(b, c);

    vectorToTransition1.scale(scaleDistance / vectorToTransition1.magnitude());

    float transition1 = b.x + vectorToTransition1.x;
    float angleDeg = angleRad * 180 / M_PI;

    if (absolute <= transition0)
    {
        return slope0 * channelData;
    }

    else if (absolute < transition1 && absolute > transition0)
    {

        if (slope1 > slope0)
        {
            return Circle(channelData, h, k, radius, false);
        }

        return Circle(channelData, h, k, radius);
    }
    else
    {
        float tmp = slope1 * channelData + intercept1;
        if (tmp > 1.0f)
        {
            return 1.0f;
        }
        return tmp;
    }
}

float TransferFunction::transferSimple(const ChainSettings &chainSettings, const float &channelData)
{

    float slope0 = (b.y - a.y) / (b.x - a.x);
    float slope1 = (c.y - b.y) / (c.x - b.x);

    float intercept1 = c.y - slope1 * c.x;

    auto absolute = std::abs(channelData);

    // if you are below
    if (absolute < b.x)
    {
        return slope0 * channelData;
    }

    else
    {

        return slope1 * channelData + intercept1;
    }
}

void TransferFunction::update(const ChainSettings &chainSettings, const float &smoothedSignal)
{

    //    c.y = chainSettings.depth;
    //
    c.y = 1.f - (1 - chainSettings.clip) - smoothedSignal * (chainSettings.transient);

    if (c.y <= 0.f)
    {
        c.y = 0.f;
    }

    b.x = chainSettings.x;
    b.y = chainSettings.y;

    // recitifer
    if (c.y <= b.y)
    {
        b.y = c.y;
    }

    radius = chainSettings.knee / 100.f;
}

float TransferFunction::addSmoothing(const ChainSettings &chainSetting, const float &channelData)
{

    float radius = (chainSetting.knee * 2) / 100;

    // line_0 = m0 x + b0
    float slope0 = (b.y - a.y) / (b.x - a.x);
    float intercept0 = -1.f * radius;

    // line 1
    float slope1 = (c.y - b.y) / (c.x - b.x);
    float intercept1 = c.y - slope1 * c.x - radius;

    float circle_center_x = (intercept1 - intercept0) / (slope0 - slope1);
    float circle_center_y = slope0 * circle_center_x + intercept0;

    return pow(pow(radius, 2.0f) - pow(channelData - circle_center_x, 2.0f), 0.5f) + circle_center_y;
}

DynaClipAudioProcessor::DynaClipAudioProcessor()
    : AudioProcessor(BusesProperties()

                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, JucePlugin_Name, createParameterLayout()),
      oversamplingModule(getTotalNumOutputChannels(), oversamplingFactor, juce::dsp::Oversampling<float>::FilterType::filterHalfBandPolyphaseIIR)
{

    // presetManager = std::make_unique<Service::PresetManager>(apvts);
}

DynaClipAudioProcessor::~DynaClipAudioProcessor()
{
    stopTimer();
}

//==============================================================================
const juce::String DynaClipAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool DynaClipAudioProcessor::acceptsMidi() const
{
#if JucePlugin_WantsMidiInput
    return true;
#else
    return false;
#endif
}

bool DynaClipAudioProcessor::producesMidi() const
{
#if JucePlugin_ProducesMidiOutput
    return true;
#else
    return false;
#endif
}

bool DynaClipAudioProcessor::isMidiEffect() const
{
#if JucePlugin_IsMidiEffect
    return true;
#else
    return false;
#endif
}

double DynaClipAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int DynaClipAudioProcessor::getNumPrograms()
{
    return 1; // NB: some hosts don't cope very well if you tell them there are 0 programs,
              // so this should be at least 1, even if you're not really implementing programs.
}

int DynaClipAudioProcessor::getCurrentProgram()
{
    return 0;
}

void DynaClipAudioProcessor::setCurrentProgram(int index)
{
}

const juce::String DynaClipAudioProcessor::getProgramName(int index)
{
    return {};
}

void DynaClipAudioProcessor::changeProgramName(int index, const juce::String &newName)
{
}

//==============================================================================
void DynaClipAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{

    sampleRateInternal = sampleRate;
    auto chainSettings = getChainSettings(apvts);

    mySmoothedValue.reset(sampleRate, chainSettings.time / 1000.f);
    mySmoothedValue.setCurrentAndTargetValue(0.0f);
    mySmoothedValue.setTargetValue(0.0f);

    filter.coefficients = juce::dsp::IIR::Coefficients<float>::makeFirstOrderHighPass(sampleRateInternal, chainSettings.sensitivity);
    filter.reset();

    dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = samplesPerBlock;
    spec.numChannels = getTotalNumOutputChannels();

    oversamplingModule.initProcessing(samplesPerBlock);
    oversamplingModule.setUsingIntegerLatency(true);
    oversamplingModule.reset();

    setLatencySamples(oversamplingModule.getLatencyInSamples());
    delayLine.setDelay(oversamplingModule.getLatencyInSamples());
}

void DynaClipAudioProcessor::processBlockBypassed(AudioBuffer<float> &buffer, MidiBuffer &midiMessages)
{

    ScopedNoDenormals noDenormals;
    dsp::AudioBlock<float> block(buffer);

    delayLine.process(dsp::ProcessContextReplacing<float>(block));
}

void DynaClipAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any

    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool DynaClipAudioProcessor::isBusesLayoutSupported(const BusesLayout &layouts) const
{
#if JucePlugin_IsMidiEffect
    juce::ignoreUnused(layouts);
    return true;
#else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono() && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

        // This checks if the input layout matches the output layout
#if !JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
#endif

    return true;
#endif
}
#endif

void DynaClipAudioProcessor::process(dsp::AudioBlock<float> &blockToProcess, const ChainSettings &chainSettings)
{
    if (chainSettings.oversample)
    {
        sampleRateInternal *= std::pow(2.0, oversamplingFactor);
        filter.coefficients = juce::dsp::IIR::Coefficients<float>::makeFirstOrderHighPass(sampleRateInternal, chainSettings.sensitivity);
    }

    for (int channel = 0; channel < blockToProcess.getNumChannels(); ++channel)
    {

        auto *channelData = blockToProcess.getChannelPointer(channel);

        for (int i = 0; i < blockToProcess.getNumSamples(); ++i)
        {
            float dryValue = channelData[i];

            float inputGainValue = dryValue * juce::Decibels::decibelsToGain(chainSettings.inputGain);

            // filtered signal
            filteredSmoothTransient = filter.processSample(inputGainValue);

            float absValueRaw = std::abs(inputGainValue);

            float absValueFiltered = std::abs(filteredSmoothTransient);

            mySmoothedValue.setTargetValue(absValueFiltered);
            float absDrivenSmoothedValue = mySmoothedValue.getNextValue();

            // update transfer function
            transferFunction.update(chainSettings, absDrivenSmoothedValue);

            float wetValue = transferFunction.transfer(absValueRaw);

            // handle the negative case
            if (dryValue < 0)
            {
                wetValue *= -1;
            }

            // apply makeup Gain
            if (chainSettings.makeupGain && chainSettings.clip != 1.0f)
            {
                float makeupGainAmount = 1.0f / chainSettings.clip;
                wetValue *= makeupGainAmount;
            }

            // apply output Gain
            wetValue *= juce::Decibels::decibelsToGain(chainSettings.outputGain);

            // Dry Wet Calculation
            float dryWetValue = dryValue * (1.0f - chainSettings.depth) + wetValue * chainSettings.depth;

            channelData[i] = dryWetValue;

            // set atomic variables to send to display
            rawValue = absValueRaw;
            smoothValue = absValueFiltered;
        }
    }
}

void DynaClipAudioProcessor::processBlock(juce::AudioBuffer<float> &buffer, juce::MidiBuffer &midiMessages)
{

    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    // get settings
    auto chainSettings = getChainSettings(apvts);

    const int numSamples = buffer.getNumSamples();
    const int numChannels = buffer.getNumChannels();

    // setup filter

    // oversampling
    juce::dsp::AudioBlock<float> block(buffer);

    juce::dsp::AudioBlock<float> ovBlock = oversamplingModule.processSamplesUp(block);

    if (time != chainSettings.time)
    {
        time = chainSettings.time;

        mySmoothedValue.reset(sampleRateInternal, chainSettings.time / 1000.f);
    }

    // process
    if (chainSettings.oversample)
    {
        process(ovBlock, chainSettings);
    }
    else if (!chainSettings.oversample)
    {
        process(block, chainSettings);
    }

    if (chainSettings.oversample)
    {
        oversamplingModule.processSamplesDown(block);

        sampleRateInternal /= std::pow(2.0, oversamplingFactor);
    }
}

//==============================================================================
bool DynaClipAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor *DynaClipAudioProcessor::createEditor()
{
    // File sourceDir = File(GAINPLUGIN_SOURCE_DIR);
    // File bundle = sourceDir.getChildFile("jsui/build/js/main.js");
    File bundle = File("~/Software/DynaClip/jsui/build/js/main.js");

    auto *editor = new reactjuce::GenericEditor(*this, bundle);

    int width = 600;
    int height = 600;
    int resizeLimitFactor = 3;
    editor->setResizable(true, true);
    editor->setResizeLimits(width, height, width * resizeLimitFactor, height * resizeLimitFactor);
    editor->getConstrainer()->setFixedAspectRatio(float(width) / float(height));
    editor->setSize(width, height);

    // Start timer to dispatch gainPeakValues event to update Meter values
    startTimer(50);

    return editor;
}

//==============================================================================
void DynaClipAudioProcessor::getStateInformation(juce::MemoryBlock &destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
    const auto state = apvts.copyState();
    const auto xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void DynaClipAudioProcessor::setStateInformation(const void *data, int sizeInBytes)
{
    const auto xmlState = getXmlFromBinary(data, sizeInBytes);
    if (xmlState == nullptr)
        return;
    const auto newTree = juce::ValueTree::fromXml(*xmlState);
    apvts.replaceState(newTree);
}

ChainSettings getChainSettings(juce::AudioProcessorValueTreeState &apvts)
{

    ChainSettings settings;

    settings.depth = apvts.getRawParameterValue("depth")->load();
    settings.time = apvts.getRawParameterValue("time")->load();
    settings.inputGain = apvts.getRawParameterValue("inputGain")->load();
    settings.outputGain = apvts.getRawParameterValue("outputGain")->load();
    settings.x = apvts.getRawParameterValue("x")->load();
    settings.y = apvts.getRawParameterValue("y")->load();
    settings.clip = apvts.getRawParameterValue("clip")->load();
    settings.knee = apvts.getRawParameterValue("knee")->load();
    settings.transient = apvts.getRawParameterValue("transient")->load();
    settings.sensitivity = apvts.getRawParameterValue("sensitivity")->load();
    settings.makeupGain = apvts.getRawParameterValue("makeupGain")->load();
    settings.oversample = apvts.getRawParameterValue("oversample")->load();

    return settings;
}

void DynaClipAudioProcessor::timerCallback()
{

    if (auto *editor = dynamic_cast<reactjuce::GenericEditor *>(getActiveEditor()))
    {
        // Dispatch gainPeakValues event used by Meter React component
        // rawValue = 0.5;
        // smoothValue = 0.75;
        editor->getReactAppRoot().dispatchEvent(
            "transferFunctionCoordinates",
            static_cast<float>(getTransferFunction().b.x),
            static_cast<float>(getTransferFunction().b.y),
            static_cast<float>(getTransferFunction().c.x),
            static_cast<float>(getTransferFunction().c.y),
            static_cast<float>(filteredSmoothTransient),
            static_cast<float>(smoothValue));
    }
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor *JUCE_CALLTYPE createPluginFilter()
{
    return new DynaClipAudioProcessor();
}
