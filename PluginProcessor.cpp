/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================

//tangent of a line to a circle
float Circle(float x, float h, float k, float r, bool positive = true){
    
    float intermediary = (r * r) - (x * x) + (2 * x * h) - (h * h);
    std::cout << "intermediary "<< intermediary << std::endl;
    if (intermediary < 0){
        std::cout << "negative intermediary!! "<< intermediary << std::endl;
        intermediary = 0 ;
    }
//    if (positive){
        return k + sqrt(intermediary);
//    }
//    else{
//        return k - sqrt(intermediary);
//    }
}

float Dot(Vector A, Vector B)
{
    return A.x*B.x + A.y*B.y;
}

float Cross(Vector A, Vector B)
{
    return A.x*B.y-A.y*B.x;

}

float TransferFunction::transfer(const ChainSettings& chainSettings, const float & channelData){
    
    auto absolute = std::abs(channelData);

    float slope0 = (b.y - a.y) / (b.x - a.x);

    float slope1 = (c.y - b.y) / (c.x - b.x);
    float intercept1 = c.y - slope1 * c.x;

    Vector vector0 = Vector(b, a);
    Vector vector1 = Vector(b, c);
    
    float crossDot = Cross(vector1, vector0) / Dot(vector1, vector0);
    float angleRad = atan(crossDot);

    // correct for angle between
    if (slope0 > slope1){
        angleRad = M_PI - angleRad;
    }
    if (slope1 > slope0){
        angleRad = M_PI + angleRad;
    }

    float distanceFromCircleCenter = radius / sin(angleRad/2.f);
    std::cout <<"distanceFromCircleCenter " << distanceFromCircleCenter << std::endl;
    
    // find circle center
    
    float h, k;
    
    Vector centerVector = Vector(b, c);
    
    //normalize
    centerVector.normalize();

    float rotateAngle = angleRad/2.f;

    centerVector.rotate(-rotateAngle);

    centerVector.scale(distanceFromCircleCenter);

    std::cout << "center Vector Final " << centerVector << std::endl;

    h = centerVector.x + b.x;
    k = centerVector.y + b.y;
    
    Vector vectorToTransition0 = Vector(a, b);

    float scaleDistance = distanceFromCircleCenter*cos(rotateAngle);
    std::cout << "vector to tran 0 " << vectorToTransition0 << std::endl;

    std::cout << "scaleDisatance " << scaleDistance << std::endl;
    std::cout << "mag " << vectorToTransition0.magnitude() << std::endl;

    vectorToTransition0.scale((vectorToTransition0.magnitude() - scaleDistance)/vectorToTransition0.magnitude());

    float transition0 = vectorToTransition0.x;

    // find next transition point
    
    Vector vectorToTransition1 = Vector(b,c);

    vectorToTransition1.scale(scaleDistance/vectorToTransition1.magnitude());
 
    float transition1 = b.x + vectorToTransition1.x;
    float angleDeg = angleRad*180/M_PI;


    std::cout<< "angleDeg " << angleDeg << " degrees" << std::endl;

    
    
    // if you are below
    if (absolute <= transition0){
        return slope0 * channelData;
    }
    
    else if (absolute < transition1  && absolute > transition0 )
    {

        float x =  Circle(channelData, h, k, radius);

        return x;
    }
    else
    {
        return slope1 * channelData + intercept1;
        }
    }


//    // if you are below
//    if (absolute < b.x){
//        return slope0 * channelData;
//    }
//
//    else if (absolute < ( b.x + chainSettings.smooth )   && absolute > ( b.x - chainSettings.smooth ) )
//    {
//        //smoothed function
//        return pow(pow(radius, 2.0f) - pow(channelData - circle_center_x, 2.0f),0.5f)+ circle_center_y;
//
//    }
//    else
//    {
//        return slope1 * channelData + intercept1;
//        }
//    }



float TransferFunction::transferSimple(const ChainSettings & chainSettings, const float & channelData){
    
    float slope0 = (b.y - a.y) / (b.x - a.x);
    float slope1 = (c.y - b.y) / (c.x - b.x);

    float intercept1 = c.y - slope1 * c.x;

    auto absolute = std::abs(channelData);

    // if you are below
    if (absolute < b.x){
        return slope0 * channelData;
    }
    

    else
    {

        return slope1 * channelData + intercept1;
    
        }
        
    }



void TransferFunction::update(const ChainSettings& chainSettings, const float & smoothedSignal){

    
//    c.y = chainSettings.threshold;
    c.y = 1.f - chainSettings.ratio - smoothedSignal;

    if (c.y < 0.f){
        c.y  = 0.f;
    }

    
    b.x = chainSettings.crunch;
    b.y = chainSettings.boom;
    
    // recitifer
    if (c.y  < b.y){
        b.y = c.y;
    }


    radius = chainSettings.smooth / 100.f;

}


float TransferFunction::addSmoothing(const ChainSettings& chainSetting, const float & channelData){

    float radius = (chainSetting.smooth * 2 ) / 100;
    
    // line_0 = m0 x + b0
    float slope0 = (b.y - a.y) / (b.x - a.x);
    float intercept0 = -1.f * radius;
    
    // line 1
    float slope1 = (c.y - b.y) / (c.x - b.x);
    float intercept1 = c.y - slope1 * c.x - radius;
    
    float circle_center_x = (intercept1 - intercept0) / (slope0 - slope1);
    float circle_center_y = slope0 * circle_center_x + intercept0;
    
    return pow(pow(radius, 2.0f) - pow(channelData - circle_center_x, 2.0f),0.5f)+ circle_center_y;
}
 
DynaClipAudioProcessor::DynaClipAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
{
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
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int DynaClipAudioProcessor::getCurrentProgram()
{
    return 0;
}

void DynaClipAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String DynaClipAudioProcessor::getProgramName (int index)
{
    return {};
}

void DynaClipAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void DynaClipAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
    juce::dsp::ProcessSpec spec;
    
    spec.maximumBlockSize = samplesPerBlock;
    
    spec.numChannels = 1;
    
    spec.sampleRate = sampleRate;
    
    auto chainSettings = getChainSettings(apvts);

    attack = chainSettings.attack;
    release = chainSettings.release;

    mySmoothedValue.reset(sampleRate, release);
    mySmoothedValue.setTargetValue(0.0f);
}

void DynaClipAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool DynaClipAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void DynaClipAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    //get settings
       auto chainSettings = getChainSettings(apvts);

       const int numSamples = buffer.getNumSamples();
       const int numChannels = buffer.getNumChannels();


       for (int channel = 0; channel < numChannels; ++channel)
          {
              auto* channelData = buffer.getWritePointer(channel);

              for (int i = 0; i < numSamples;  ++i)
              {
                  float absValue = std::abs(channelData[i]);
                  float absDrivenValue = chainSettings.threshold * absValue;
                  mySmoothedValue.setTargetValue(absDrivenValue);
                  float absDrivenSmoothedValue = mySmoothedValue.getNextValue();
                  float absDrivenSmoothedRatioValue = chainSettings.attack * absDrivenSmoothedValue;

                  //shown on GUI
                  currentAbsValue = absDrivenSmoothedRatioValue;
                  
                   // update transfer function
                  transferFunction.update(chainSettings, absDrivenSmoothedRatioValue);
                  
                  channelData[i] = transferFunction.transferSimple(chainSettings, 0.8f * channelData[i]);

              }
      }
}

//==============================================================================
bool DynaClipAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* DynaClipAudioProcessor::createEditor()
{
    return new DynaClipAudioProcessorEditor (*this);
}

//==============================================================================
void DynaClipAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void DynaClipAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}



ChainSettings getChainSettings(juce::AudioProcessorValueTreeState& apvts){

    ChainSettings settings;

    settings.threshold = apvts.getRawParameterValue("threshold")->load();
    settings.ratio = apvts.getRawParameterValue("ratio")->load();
    settings.attack = apvts.getRawParameterValue("attack")->load();
    settings.release = apvts.getRawParameterValue("release")->load();
    settings.boom = apvts.getRawParameterValue("boom")->load();
    settings.crunch = apvts.getRawParameterValue("crunch")->load();
    settings.smooth = apvts.getRawParameterValue("smooth")->load();


    return settings;
}


juce::AudioProcessorValueTreeState::ParameterLayout DynaClipAudioProcessor::createParameterLayout(){
    
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("threshold",1), "threshold", juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f, 1.f), 0.f));
    
    // this is really the Y of point C
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ratio",1), "ratio", juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f, 1.f), 0.0f));
    // undefined for now
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("attack",1), "attack", juce::NormalisableRange<float>(1.0f, 10.f, 0.1f, 1.f), 1.0f));
    // attack in ms

    layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("release",1), "release", juce::NormalisableRange<float>(0.001f, 0.300f, 0.001f, 1.f), 0.000f));
    // fall in ms

    layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("boom",1), "boom", juce::NormalisableRange<float>(0.01f, 1.f, 0.01f, 1.f), 0.5f));
    // y coordinate of point B
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("crunch",1), "crunch", juce::NormalisableRange<float>(0.01, 1.f, 0.01f, 1.f), 0.5f));
    // x coordinate of point B
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("smooth",1), "smooth", juce::NormalisableRange<float>(0.0f, 50.f, 1.0f, 1.0f), 0.0f));
    // samples to smooth
    
    return layout;
 
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new DynaClipAudioProcessor();
}
