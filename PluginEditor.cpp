/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================


void EnvelopeFollowerComponent::timerCallback(){
    repaint();
}

void EnvelopeFollowerComponent::paint (juce::Graphics& g)
{
    using namespace juce;
    
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (Colours::black);
    
    auto responseArea = getLocalBounds();

    auto w = responseArea.getWidth();
    
    if (envelope.size() >= w)
    {
        envelope.erase(envelope.begin());
    }
    
    if (envelope.size() == 0){
        envelope.push_back(audioProcessor.getCurrentAbsValue());
    }

    
    Path responseCurve;
    
    const double outputMin = responseArea.getBottom();
    const double outputMax = responseArea.getY();
    
    auto map = [ outputMin, outputMax] (double input)
    {
        return jmap(input , 0.0, 1.0, outputMin, outputMax);
    };
    
    responseCurve.startNewSubPath(responseArea.getX(), map(envelope.front()));
    
    for (size_t i = 1; i < envelope.size(); ++i) {
        responseCurve.lineTo(responseArea.getX() + i, map(envelope[i]));
    }
    
    g.setColour(Colours::green);
    g.drawRoundedRectangle(responseArea.toFloat(), 4.f, 1.f);
    
    g.setColour(Colours::white);
    g.strokePath(responseCurve, PathStrokeType(2.0f));

    envelope.push_back(audioProcessor.getCurrentAbsValue());

    }


void EnvelopeFollowerComponent::parameterValueChanged (int parameterIndex, float newValue){
    parametersChanged.set(true);
}

EnvelopeFollowerComponent::EnvelopeFollowerComponent(DynaClipAudioProcessor& p): audioProcessor(p){
    const auto& params = audioProcessor.getParameters();
    
    for (auto param : params){
        param->addListener(this);
    }
    startTimerHz(60);
    
    
    
}


EnvelopeFollowerComponent::~EnvelopeFollowerComponent()
{
    const auto& params = audioProcessor.getParameters();
    
    for (auto param : params){
        param->removeListener(this);
    }
}

ResponseCurveComponent::ResponseCurveComponent(DynaClipAudioProcessor& p): audioProcessor(p){
    const auto& params = audioProcessor.getParameters();
    
    for (auto param : params){
        param->addListener(this);
    }
    startTimerHz(120);
}

ResponseCurveComponent::~ResponseCurveComponent()
{
    const auto& params = audioProcessor.getParameters();
    
    for (auto param : params){
        param->removeListener(this);
    }
}

void ResponseCurveComponent::parameterValueChanged (int parameterIndex, float newValue){
    parametersChanged.set(true);
}

void ResponseCurveComponent::timerCallback(){
    // this is where the visual is updated on a 60hz refresh rate
    
    // get the settings from the processor
     a = audioProcessor.getTransferFunction().a;    //transfer the line
     b = audioProcessor.getTransferFunction().b;    //transfer the line
     c = audioProcessor.getTransferFunction().c;    //transfer the line
    // update the transfer Funtion
    transferFunction = audioProcessor.getTransferFunction();
    repaint();


}

//==============================================================================
void ResponseCurveComponent::paint (juce::Graphics& g)
{
    using namespace juce;
    
    auto chainSettings = getChainSettings(audioProcessor.apvts);

    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (Colours::black);
    
    auto responseArea = getLocalBounds();
    auto w = responseArea.getWidth();
        
    std::vector<double> mags;
    
    for(float i = 0; i < w; i++){
        mags.push_back(transferFunction.transfer(chainSettings, i/w));
    }
    
    Path responseCurve;
    
    g.setColour(Colours::white); // set the font color
    
    const double outputMin = responseArea.getBottom();
    const double outputMax = responseArea.getY();

//
//    std::cout << "output min " << responseArea.getBottom() << std::endl;
//    std::cout << "output max " << responseArea.getY() << std::endl;

    
    auto map = [ outputMin, outputMax] (double input)
    {
//                          (min input, max input)
//        return jmap(input , 0.0, 400.0, outputMin, outputMax);
        return jmap(input , 0.0, 1.0, outputMin, outputMax);
    };
    std::cout<< "input "<< mags.front() <<std::endl;

    responseCurve.startNewSubPath(responseArea.getX(), map(mags.front()));
     
    for (size_t i = 1; i < mags.size(); ++i) {
//                std::cout << "X coord  " << responseArea.getX() + i << std::endl;
//                std::cout << " Ycoord  " << map(mags[i]) << std::endl;
        responseCurve.lineTo(responseArea.getX() + i, map(mags[i]));


    }
    
    
    g.setColour(Colours::blue);
    g.strokePath(responseCurve, PathStrokeType(2.0f));

    }

DynaClipAudioProcessorEditor::DynaClipAudioProcessorEditor (DynaClipAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p),
responseCurveComponent(audioProcessor),
envelopeFollowerComponent(audioProcessor),
thresholdSliderAttachment(audioProcessor.apvts, "threshold", thresholdSlider),
ratioSliderAttachment(audioProcessor.apvts, "ratio", ratioSlider),
attackSliderAttachment(audioProcessor.apvts, "attack", attackSlider),
releaseSliderAttachment(audioProcessor.apvts, "release", releaseSlider),
boomSliderAttachment(audioProcessor.apvts, "boom", boomSlider),
crunchSliderAttachment(audioProcessor.apvts, "crunch", crunchSlider),
smoothSliderAttachment(audioProcessor.apvts, "smooth", smoothSlider)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.

    for (auto*comp: getComps())
    {
        addAndMakeVisible(comp);
    }
    
    thresholdLabel.setText ("Threshold", juce::dontSendNotification);
    thresholdLabel.attachToComponent (&thresholdSlider, true);
    thresholdLabel.setJustificationType(juce::Justification::centred);
    thresholdLabel.setFont(juce::Font(16.0f));
    
    
    ratioLabel.setText ("Ratio", juce::dontSendNotification);
    ratioLabel.attachToComponent (&ratioSlider, true);
    ratioLabel.setJustificationType(juce::Justification::centred);
    ratioLabel.setFont(juce::Font(16.0f));
    

    
    attackLabel.setText ("Attack", juce::dontSendNotification);
    attackLabel.attachToComponent (&attackSlider, true);
    attackLabel.setJustificationType(juce::Justification::centred);
    attackLabel.setFont(juce::Font(16.0f));
    
    
    
    
    releaseLabel.setText ("Release", juce::dontSendNotification);
    releaseLabel.attachToComponent (&releaseSlider, true);
    releaseLabel.setJustificationType(juce::Justification::centred);
    releaseLabel.setFont(juce::Font(16.0f));
    
    
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (400, 800);
}

DynaClipAudioProcessorEditor::~DynaClipAudioProcessorEditor()
{
}

//==============================================================================
void DynaClipAudioProcessorEditor::paint (juce::Graphics& g)
{
    using namespace juce;
    
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (Colours::black);

}

void DynaClipAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    // This is generally where you'll want to lay out the positions of any
      // subcomponents in your editor..
      auto bounds = getLocalBounds();
      auto envelopeFollower = bounds.removeFromTop(bounds.getHeight() * 0.25);
      
      auto responseArea = bounds.removeFromTop(bounds.getHeight() * 0.5);

      responseCurveComponent.setBounds(responseArea);
      envelopeFollowerComponent.setBounds(envelopeFollower);

      auto lowCutArea = bounds.removeFromLeft(bounds.getWidth() * 0.33);
      auto highCutArea = bounds.removeFromRight(bounds.getWidth() * 0.5);

      thresholdSlider.setBounds(lowCutArea.removeFromTop(lowCutArea.getHeight()*0.5));
      ratioSlider.setBounds(lowCutArea);
      
      attackSlider.setBounds(highCutArea.removeFromTop(highCutArea.getHeight()*0.5));
      releaseSlider.setBounds(highCutArea);
      
      boomSlider.setBounds(bounds.removeFromTop(bounds.getHeight()*0.33));
      crunchSlider.setBounds(bounds.removeFromTop(bounds.getHeight()*0.5));
      smoothSlider.setBounds(bounds);
      
      
      //position labels
      
      
      juce::Rectangle<int> sliderBounds = thresholdSlider.getBoundsInParent();
      int sliderX = sliderBounds.getX();
      int sliderY = sliderBounds.getY();
      thresholdLabel.setBounds (sliderX+30,  sliderY, thresholdSlider.getTextBoxWidth(),  thresholdSlider.getTextBoxHeight());

      
      sliderBounds = ratioSlider.getBoundsInParent();
      sliderX = sliderBounds.getX();
      sliderY = sliderBounds.getY();
      ratioLabel.setBounds (sliderX+30,  sliderY, ratioSlider.getTextBoxWidth(),  ratioSlider.getTextBoxHeight());

      
      sliderBounds = attackSlider.getBoundsInParent();
      sliderX = sliderBounds.getX();
      sliderY = sliderBounds.getY();
      attackLabel.setBounds (sliderX+30,  sliderY, attackSlider.getTextBoxWidth(),  attackSlider.getTextBoxHeight());

      

      sliderBounds = releaseSlider.getBoundsInParent();
      sliderX = sliderBounds.getX();
      sliderY = sliderBounds.getY();
      releaseLabel.setBounds (sliderX+30,  sliderY, releaseSlider.getTextBoxWidth(),  releaseSlider.getTextBoxHeight());

      
}


std::vector<juce::Component*> DynaClipAudioProcessorEditor::getComps (){
    
    return{
        &thresholdSlider,
        &ratioSlider,
        &attackSlider,
        &releaseSlider,
        &boomSlider,
        &crunchSlider,
        &smoothSlider,
        &responseCurveComponent,
        &envelopeFollowerComponent

    };
}


void ResponseCurveComponent::parameterGestureChanged (int parameterIndex, bool gestureIsStarting){
    
}

