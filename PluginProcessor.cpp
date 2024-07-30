/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Parameters.h"
#include "dRowAudio_AudioOscilloscope.h"
//=============W=================================================================

DynaClipAudioProcessor::DynaClipAudioProcessor()
    : AudioProcessor(BusesProperties()

                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, JucePlugin_Name, createParameterLayout()),
      oversamplingModule(getTotalNumOutputChannels(), oversamplingFactor, juce::dsp::Oversampling<float>::FilterType::filterHalfBandPolyphaseIIR),
      //   controlSignalDisplay(),
      mixer(32)
{
    controlSignalDisplay.clear();
    controlSignalDisplay.setTraceColour(Colours::green);

    // presetManager = std::make_unique<Service::PresetManager>(apvts);
}

DynaClipAudioProcessor::~DynaClipAudioProcessor()
{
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

    inputGainModule.prepare(spec);
    inputGainModule.setRampDurationSeconds(0.1); // seconds

    outputGainModule.prepare(spec);
    outputGainModule.setRampDurationSeconds(0.1); // seconds

    mixer.setMixingRule(dsp::DryWetMixingRule::linear);
    mixer.setWetLatency(oversamplingModule.getLatencyInSamples());
    mixer.prepare(spec);

    ballisticsFilter.setAttackTime(0);
    ballisticsFilter.setReleaseTime(0);
    ballisticsFilter.setLevelCalculationType(dsp::BallisticsFilterLevelCalculationType::peak);
    ballisticsFilter.prepare(spec);

    rmsLevelDry.reset(sampleRate, 0.5);
    rmsLevelWet.reset(sampleRate, 0.5);
    controlSignal.reset(sampleRate, 0.005); // ramp in seconds

    rmsLevelDry.setTargetValue(-100.f);
    rmsLevelWet.setTargetValue(-100.f);
}

void DynaClipAudioProcessor::processBlockBypassed(AudioBuffer<float> &buffer, MidiBuffer &midiMessages)
{

    ScopedNoDenormals noDenormals;
    dsp::AudioBlock<float> block(buffer);

    delayLine.process(dsp::ProcessContextReplacing<float>(block));
}

void DynaClipAudioProcessor::prepareDsp(const dsp::ProcessSpec &spec)
{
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

            // filtered signal
            float filteredSmoothTransient = filter.processSample(dryValue);
            float absValueFiltered = std::abs(filteredSmoothTransient);

            float ballisticValue = ballisticsFilter.processSample(channel, absValueFiltered);

            float absValueRaw = std::abs(dryValue);

            if (ballisticValue <= controlSignal.getCurrentValue())
            {
                controlSignal.setTargetValue(ballisticValue);
            }
            else
            {
                controlSignal.setCurrentAndTargetValue(ballisticValue);
            }

            // if (ballisticValue > controlSignal.getCurrentValue())
            // {
            //     controlSignal.reset(0);
            // }
            // else
            // {
            // }

            // if (absValueFiltered > controlSignal.getCurrentValue())
            // {
            // }
            // std::cout << ballisticValue << std::endl;
            // controlSignalDisplay.addSample(controlSignal.getCurrentValue());

            controlSignalDisplay.addSample(controlSignal.getCurrentValue());

            // update transfer function
            TransferFunctionUpdate update = TransferFunctionUpdate::createFromChainSettings(chainSettings);
            transferFunction.update(update, controlSignal.getCurrentValue());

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

            // wetValue *= ;

            // Dry Wet Calculation
            // float dryWetValue = dryValue * (1.0f - chainSettings.depth) + wetValue * chainSettings.depth;

            channelData[i] = wetValue;
        }
    }
}

void DynaClipAudioProcessor::processBlock(juce::AudioBuffer<float> &buffer, juce::MidiBuffer &midiMessages)
{

    juce::ScopedNoDenormals noDenormals;

    rmsLevelDry.skip(buffer.getNumSamples());
    rmsLevelWet.skip(buffer.getNumSamples());
    controlSignal.skip(buffer.getNumSamples());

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

    // apply output Gain
    inputGainModule.setGainDecibels(chainSettings.inputGain);
    inputGainModule.process(dsp::ProcessContextReplacing<float>(block));

    const auto rmsLevelDryTmp = Decibels::gainToDecibels(buffer.getRMSLevel(0, 0, buffer.getNumSamples()));

    if (rmsLevelDryTmp <= rmsLevelDry.getCurrentValue())
    {
        rmsLevelDry.setTargetValue(rmsLevelDryTmp);
    }
    else
    {
        rmsLevelDry.setCurrentAndTargetValue(rmsLevelDryTmp);
    }
    mixer.pushDrySamples(block);
    overlappingOscilloscope.oscilloscope0->processBlock(block.getChannelPointer(0), block.getNumSamples());

    juce::dsp::AudioBlock<float> ovBlock = oversamplingModule.processSamplesUp(block);

    ballisticsFilter.setAttackTime(chainSettings.attackTime);
    ballisticsFilter.setReleaseTime(chainSettings.releaseTime);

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

    // apply output Gain
    outputGainModule.setGainDecibels(chainSettings.outputGain);
    outputGainModule.process(dsp::ProcessContextReplacing<float>(block));
    mixer.setWetMixProportion(chainSettings.depth);
    mixer.mixWetSamples(block);
    overlappingOscilloscope.oscilloscope1->processBlock(block.getChannelPointer(0), block.getNumSamples());
    const auto rmsLevelWetTmp = Decibels::gainToDecibels(buffer.getRMSLevel(0, 0, buffer.getNumSamples()));
    if (rmsLevelWetTmp <= rmsLevelWet.getCurrentValue())
    {
        rmsLevelWet.setTargetValue(rmsLevelWetTmp);
    }
    else
    {
        rmsLevelWet.setCurrentAndTargetValue(rmsLevelWetTmp);
    }
}

//==============================================================================
bool DynaClipAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor *DynaClipAudioProcessor::createEditor()
{
    // return new juce::GenericAudioProcessorEditor(*this);
    // File sourceDir = File(GAINPLUGIN_SOURCE_DIR);
    // File bundle = sourceDir.getChildFile("jsui/build/js/main.js");
    // File bundle = File("~/Software/DynaClip/jsui/build/js/main.js");

    auto *editor = new DynaClipAudioProcessorEditor(*this);

    // int width = 600;
    // int height = 600;
    // int resizeLimitFactor = 3;
    // editor->setResizable(true, true);
    // editor->setResizeLimits(width, height, width * resizeLimitFactor, height * resizeLimitFactor);
    // editor->getConstrainer()->setFixedAspectRatio(float(width) / float(height));
    // editor->setSize(width, height);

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
    settings.attackTime = apvts.getRawParameterValue("attackTime")->load();
    settings.releaseTime = apvts.getRawParameterValue("releaseTime")->load();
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

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor *JUCE_CALLTYPE createPluginFilter()
{
    return new DynaClipAudioProcessor();
}
