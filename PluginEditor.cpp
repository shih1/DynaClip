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
//    g.fillAll (Colour (0xB8B8B8));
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
    

//    g.drawRounded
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
    
    setInterceptsMouseClicks(true, true);
    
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

void ResponseCurveComponent::mouseDown(const juce::MouseEvent& event)
{
    // This function is called when the mouse button is pressed
    // Add your code here to handle the click event
//    juce::AlertWindow::showMessageBox(juce::AlertWindow::InfoIcon,
//                                      "Clickable Box",
//                                      "Box Clicked!");
    int relativeX = event.getMouseDownX();
    int relativeY = event.getMouseDownY();
    std::cout <<"click detected" << std::endl;
    std::cout <<"X: " << relativeX << std::endl;
    std::cout <<"Y: " << relativeY << std::endl;
    
    float y = (getHeight()-relativeY)/getHeight();
    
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

//=============================Drawing Waveshaper=================================================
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
        mags.push_back(transferFunction.transfer( i/w));
    }
    
    Path responseCurve;
    
    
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

    responseCurve.startNewSubPath(responseArea.getX(), map(mags.front()));
     
    for (size_t i = 1; i < mags.size(); ++i) {
//                std::cout << "X coord  " << responseArea.getX() + i << std::endl;
//                std::cout << " Ycoord  " << map(mags[i]) << std::endl;
        responseCurve.lineTo(responseArea.getX() + i, map(mags[i]));


    }
    
    
    g.setColour(Colours::white);
    g.strokePath(responseCurve, PathStrokeType(2.0f));

    }

//
//
//void OtherLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height, float sliderPos,
//                                         const float rotaryStartAngle, const float rotaryEndAngle, juce::Slider&) {
//    auto radius = (float) juce::jmin (width / 2, height / 2) - 4.0f;
//    auto centreX = (float) x + (float) width  * 0.5f;
//    auto centreY = (float) y + (float) height * 0.5f;
//    auto rx = centreX - radius;
//    auto ry = centreY - radius;
//    auto rw = radius * 2.0f;
//    auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
//    
//    
//    // fill
//    g.setColour (juce::Colours::black);
//    g.fillEllipse (rx, ry, rw, rw);
//
//    // outline
//    g.setColour (juce::Colours::white);
//    g.drawEllipse (rx, ry, rw, rw, 1.0f);
//    
//    juce::Path p;
//    auto pointerLength = radius * 0.4f;
//    auto pointerThickness = 2.0f;
//    p.addRectangle (-pointerThickness * 0.5f, -radius, pointerThickness, pointerLength);
//    p.applyTransform (juce::AffineTransform::rotation (angle).translated (centreX, centreY));
//    
//    // pointer
//    g.setColour (juce::Colours::white);
//    g.fillPath (p);
//
//    
//    
//}


DynaClipAudioProcessorEditor::DynaClipAudioProcessorEditor (DynaClipAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p),

makeupGainButton("makeupGain", juce::Colours::black, juce::Colours::black , juce::Colours::black),
oversampleButton("oversample", juce::Colours::black, juce::Colours::black , juce::Colours::black),
responseCurveComponent(audioProcessor),
envelopeFollowerComponent(audioProcessor),
depthSliderAttachment(audioProcessor.apvts, "depth", depthSlider),
timeSliderAttachment(audioProcessor.apvts, "time", timeSlider),
kneeSliderAttachment(audioProcessor.apvts, "knee", kneeSlider),
inputGainSliderAttachment(audioProcessor.apvts, "inputGain", inputGainSlider),
outputGainSliderAttachment(audioProcessor.apvts, "outputGain", outputGainSlider),
xSliderAttachment(audioProcessor.apvts, "x", xSlider),
ySliderAttachment(audioProcessor.apvts, "y", ySlider),
clipSliderAttachment(audioProcessor.apvts, "clip", clipSlider),
makeupGainButtonAttachment(audioProcessor.apvts, "makeupGain", makeupGainButton),
oversampleButtonAttachment(audioProcessor.apvts, "oversample", oversampleButton),
presetManager(audioProcessor.apvts),
presetPanel(presetManager)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
//    setLookAndFeel (&otherLookAndFeel);

    
    DynaClipAudioProcessorEditor::setResizable(true, true);
    DynaClipAudioProcessorEditor::setResizeLimits(500, 250, 1000, 800);
    
    for (auto*comp: getComps())
    {
        addAndMakeVisible(comp);
    }
    
    dryWetLabel.setText ("d/w", juce::dontSendNotification);
    dryWetLabel.attachToComponent (&depthSlider, true);
    dryWetLabel.setJustificationType(juce::Justification::centred);
    dryWetLabel.setFont(juce::Font(12.0f));
    
    
    timeLabel.setText ("smooth", juce::dontSendNotification);
    timeLabel.attachToComponent (&timeSlider, true);
    timeLabel.setJustificationType(juce::Justification::centred);
    timeLabel.setFont(juce::Font(12.0f));
    
    kneeLabel.setText ("knee", juce::dontSendNotification);
    kneeLabel.attachToComponent (&kneeSlider, true);
    kneeLabel.setJustificationType(juce::Justification::centred);
    kneeLabel.setFont(juce::Font(12.0f));

    
    inputGainLabel.setText ("inputGain (dB)", juce::dontSendNotification);
    inputGainLabel.attachToComponent (&inputGainSlider, true);
    inputGainLabel.setJustificationType(juce::Justification::centred);
    inputGainLabel.setFont(juce::Font(12.0f));
    
    
    
    
    outputGainLabel.setText ("outputGain (dB)", juce::dontSendNotification);
    outputGainLabel.attachToComponent (&outputGainSlider, true);
    outputGainLabel.setJustificationType(juce::Justification::centred);
    outputGainLabel.setFont(juce::Font(12.0f));

    
    
    
    yLabel.setText ("Y", juce::dontSendNotification);
    yLabel.attachToComponent (&ySlider, true);
    yLabel.setJustificationType(juce::Justification::centredBottom);
    yLabel.setFont(juce::Font(12.0f));
    
    
    xLabel.setText ("X", juce::dontSendNotification);
    xLabel.attachToComponent (&xSlider, true);
    xLabel.setJustificationType(juce::Justification::centredLeft);
    xLabel.setFont(juce::Font(12.0f));
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    
    titleLabel.setText ("dynamic clip", juce::dontSendNotification);
    titleLabel.setJustificationType(juce::Justification::left);
    titleLabel.setFont(juce::Font(16.0f));
    addAndMakeVisible (titleLabel);

    
    juce::Path path;
  juce::Rectangle<float> area (0, 0, 20, 20);
  path.addRoundedRectangle (area, 20);
    
    makeupGainButton.setShape(path, true, true, false);
    makeupGainButton.shouldUseOnColours(true);
    
    makeupGainButton.setClickingTogglesState(true);

    makeupGainButton.setOnColours(juce::Colours::green, juce::Colours::green,juce::Colours::green);
    
    makeupGainLabel.setText("makeup gain", juce::dontSendNotification);
    makeupGainLabel.setJustificationType(juce::Justification::centredLeft);
    makeupGainLabel.attachToComponent (&makeupGainButton, true);
    makeupGainLabel.setFont(juce::Font(12.0f));
    addAndMakeVisible (makeupGainLabel);


    oversampleButton.setShape(path, true, true, false);
    oversampleButton.shouldUseOnColours(true);
    
    oversampleButton.setClickingTogglesState(true);

    oversampleButton.setOnColours(juce::Colours::green, juce::Colours::green,juce::Colours::green);
    
    oversampleLabel.setText("oversample", juce::dontSendNotification);
    oversampleLabel.setJustificationType(juce::Justification::centredLeft);
    oversampleLabel.attachToComponent (&oversampleButton, true);
    oversampleLabel.setFont(juce::Font(12.0f));
//    addAndMakeVisible (oversampleLabel);
    //look and feel color
//    otherLookAndFeel.setColour (juce::Slider::thumbColourId, juce::Colours::black);
//    xSlider.setLookAndFeel (&otherLookAndFeel);

    setSize (500, 800);
}

DynaClipAudioProcessorEditor::~DynaClipAudioProcessorEditor()
{
}

//==============================================================================
void DynaClipAudioProcessorEditor::paint (juce::Graphics& g)
{
    using namespace juce;
    
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (Colours::grey);

}

void DynaClipAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    // This is generally where you'll want to lay out the positions of any
      // subcomponents in your editor..
      auto bounds = getLocalBounds();
    auto topBuffer = bounds.removeFromTop(bounds.getHeight() * 0.05);
    auto botBuffer = bounds.removeFromBottom(bounds.getHeight() * 0.05);
    auto leftBuffer = bounds.removeFromLeft(bounds.getHeight() * 0.05);
    auto rightBuffer = bounds.removeFromRight(bounds.getHeight() * 0.05);
    
    // preset
    auto presetPanelArea = bounds.removeFromTop(bounds.getHeight()*0.10);
    
    presetPanel.setBounds(presetPanelArea);

    
    auto panel = bounds.removeFromBottom(bounds.getHeight() * 0.2);
        
    auto depthArea = panel.removeFromLeft(panel.getWidth()*0.20);
    depthSlider.setBounds(depthArea);
    
    auto timeArea = panel.removeFromLeft(panel.getWidth()*0.25);
    timeSlider.setBounds(timeArea);

    auto kneeArea = panel.removeFromLeft(panel.getWidth()*0.33);
    kneeSlider.setBounds(kneeArea);
    
    auto inputGainArea = panel.removeFromLeft(panel.getWidth()*0.5);
    inputGainSlider.setBounds(inputGainArea);

    outputGainSlider.setBounds(panel);
    

    auto envelopeFollower = bounds.removeFromBottom(bounds.getHeight() * 0.15);
    auto envelopeFollowerRightEdge = envelopeFollower.removeFromRight(envelopeFollower.getWidth() * 0.05);
    auto envelopeFollowerLeftEdge = envelopeFollower.removeFromLeft(envelopeFollower.getWidth() * 0.05);

//      auto responseArea = bounds.removeFromTop(bounds.getHeight() * 0.7);
    auto responseArea = bounds;
    
    auto topBarArea = responseArea.removeFromTop(responseArea.getHeight()*0.05);
    auto makeupGainButtonArea = topBarArea.removeFromRight(topBarArea.getWidth()*0.10);
    makeupGainButton.setBounds(makeupGainButtonArea);

    auto textBuffer = topBarArea.removeFromRight(topBarArea.getWidth()*0.10);
    auto oversampleButtonArea = topBarArea.removeFromRight(topBarArea.getWidth()*0.10);

    oversampleButton.setBounds(oversampleButtonArea);
    
    titleLabel.setBounds(topBarArea);

    
    
    auto xSliderArea = responseArea.removeFromBottom(responseArea.getHeight()*0.05);
    xSliderArea.removeFromLeft(xSliderArea.getWidth()*.05);
    xSliderArea.removeFromRight(xSliderArea.getWidth()*.05);

    auto ySliderArea = responseArea.removeFromLeft(panel.getWidth()*0.20);
    auto clipSliderArea = responseArea.removeFromRight(panel.getWidth()*0.20);
    
    auto topBufferResponseArea = responseArea.removeFromTop(panel.getHeight()*0.05);
    
    ySlider.setBounds(ySliderArea);
    xSlider.setBounds(xSliderArea);
    clipSlider.setBounds(clipSliderArea);

      responseCurveComponent.setBounds(responseArea);
      envelopeFollowerComponent.setBounds(envelopeFollower);
//
//      auto lowCutArea = bounds.removeFromLeft(bounds.getWidth() * 0.33);
//      auto highCutArea = bounds.removeFromRight(bounds.getWidth() * 0.5);
//
//      thresholdSlider.setBounds(lowCutArea.removeFromTop(lowCutArea.getHeight()*0.5));
//      timeSlider.setBounds(lowCutArea);
//
//      inputGainSlider.setBounds(highCutArea.removeFromTop(highCutArea.getHeight()*0.5));
//      outputGainSlider.setBounds(highCutArea);
//
//      xSlider.setBounds(bounds.removeFromTop(bounds.getHeight()*0.33));
//      ySlider.setBounds(bounds.removeFromTop(bounds.getHeight()*0.5));
//      kneeSlider.setBounds(bounds);
//
      
      //position labels
      
//
      juce::Rectangle<int> sliderBounds = depthSlider.getBoundsInParent();
      int sliderX = sliderBounds.getX();
      int sliderY = sliderBounds.getY();
      dryWetLabel.setBounds (sliderX-20,  sliderY, depthSlider.getTextBoxWidth(),  depthSlider.getTextBoxHeight());

//
      sliderBounds = timeSlider.getBoundsInParent();
      sliderX = sliderBounds.getX();
      sliderY = sliderBounds.getY();
      timeLabel.setBounds (sliderX-10,  sliderY, timeSlider.getTextBoxWidth(),  timeSlider.getTextBoxHeight());
//
//
    sliderBounds = kneeSlider.getBoundsInParent();
    sliderX = sliderBounds.getX();
    sliderY = sliderBounds.getY();
    kneeLabel.setBounds (sliderX-20,  sliderY, kneeSlider.getTextBoxWidth(),  kneeSlider.getTextBoxHeight());
    
    sliderBounds = inputGainSlider.getBoundsInParent();
    sliderX = sliderBounds.getX();
    sliderY = sliderBounds.getY();
    inputGainLabel.setBounds (sliderX-10,  sliderY, inputGainSlider.getTextBoxWidth(),  inputGainSlider.getTextBoxHeight());

    sliderBounds = outputGainSlider.getBoundsInParent();
    sliderX = sliderBounds.getX();
    sliderY = sliderBounds.getY();
    outputGainLabel.setBounds (sliderX-10,  sliderY, outputGainSlider.getTextBoxWidth(),  outputGainSlider.getTextBoxHeight());
    
    
//    sliderBounds = ySlider.getBoundsInParent();
//    sliderX = sliderBounds.getX();
//    sliderY = sliderBounds.getY();
//    yLabel.setBounds (sliderX+10,  sliderY, ySlider.getTextBoxWidth(),  ySlider.getTextBoxHeight());
//
    
//      sliderBounds = inputGainSlider.getBoundsInParent();
//      sliderX = sliderBounds.getX();
//      sliderY = sliderBounds.getY();
//      inputGainLabel.setBounds (sliderX+30,  sliderY, inputGainSlider.getTextBoxWidth(),  inputGainSlider.getTextBoxHeight());

    

      
}


std::vector<juce::Component*> DynaClipAudioProcessorEditor::getComps (){
    
    return{
        &depthSlider,
        &timeSlider,
        &kneeSlider,
        &inputGainSlider,
        &outputGainSlider,
        &xSlider,
        &ySlider,
        &clipSlider,
        &responseCurveComponent,
        &envelopeFollowerComponent,
        &makeupGainButton,
//        &oversampleButton,
        &presetPanel
    };
}


void ResponseCurveComponent::parameterGestureChanged (int parameterIndex, bool gestureIsStarting){
    
}

