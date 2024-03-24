import React from "react";
import ParameterSlider from "./ParameterSlider";
import { Slider } from "react-juce";
import Label from "./Label";
import { useParameter } from "./ParameterValueContext";
import { View } from "react-juce";

const sliderFillColor = "#87CEEB";
const sliderTrackColor = "#FFFFFF";
const drawRotary = Slider.drawRotary(sliderTrackColor, sliderFillColor);
const drawLinearVertical = Slider.drawLinearVertical(
  sliderTrackColor,
  sliderFillColor
);
const drawLinearHorizontal = Slider.drawLinearHorizontal(
  sliderTrackColor,
  sliderFillColor
);

const Knob = ({ paramId, onValueChange }) => {
  const { stringValue, currentValue } = useParameter(paramId);
  return (
    <View {...styles.container}>
      <ParameterSlider
        paramId={paramId}
        value={currentValue}
        onDraw={drawRotary}
        onClick={value => console.log("Slider value changed: " + currentValue)}
        mapDragGestureToValue={Slider.rotaryGestureMap}
        onValueChange={onValueChange}
        {...styles.slider}
      />
      <Label value={stringValue} {...styles.label} />
      <Label value={paramId} {...styles.paramLabel} />

    </View>
  );
};

const LinearVertical = ({ paramId }) => {
  const { stringValue, currentValue } = useParameter(paramId);
  return (
    <View {...styles.verticalContainer}>
      <ParameterSlider
        paramId={paramId}
        value={currentValue}
        onDraw={drawLinearVertical}
        onClick={value => console.log("Slider value changed: " + currentValue)}
        mapDragGestureToValue={Slider.linearVerticalGestureMap}
        {...styles.verticalSlider}
      />
      <Label value={stringValue} {...styles.label} />
      <Label value={paramId} {...styles.paramLabel} />

    </View>
  );
};

const LinearHorizontal = ({ paramId }) => {
  const { stringValue, currentValue } = useParameter(paramId);
  return (
    <View {...styles.container}>
      <ParameterSlider
        paramId={paramId}
        value={currentValue}
        onDraw={drawLinearHorizontal}
        onClick={value => console.log("Slider value changed: " + currentValue)}
        mapDragGestureToValue={Slider.linearVerticalGestureMap}
        {...styles.horizontalSlider}
      />
      <Label value={stringValue} {...styles.label} />
      <Label value={"saturate"} {...styles.paramLabel} />

    </View>
  );
};

const styles = {
  container: {
    minWidth: 25.0,
    minHeight: 25.0,
    width: "100%",
    height: "100%",
    // marginTop: 15,
    // marginBottom: 15,
    justifyContent: "center",
    alignItems: "center"
  },
  slider: {
    width: "100%",
    height: "100%"
  },
  verticalContainer: {
    flex: 1.0,
    minWidth: 100.0,
    minHeight: 100.0,
    width: "100%",
    height: "100%",
    marginTop: 5,
    marginBottom: 5,
    justifyContent: "center",
    alignItems: "center"
  },
  verticalSlider: {
    width: "25%",
    height: "100%"
  },
  horizontalSlider: {
    width: "100%",
    height: "50%"
  },
  label: {
    width: "100%",
    height: "100%",
    flex: 1.0,
    justifyContent: "center",
    alignItems: "center",
    interceptClickEvents: false,
    position: "absolute"
  },
  paramLabel: {
    width: "100%",
    height: "100%",
    flex: 1.0,
    flexDirection: "column", // Stack elements vertically
    justifyContent: "center",
    alignItems: "center",
    interceptClickEvents: false,
    position: "absolute",
    top: "40%" // Position label vertically centered
    // transform: [{ translateY: "50%" }], // Move label upwards by 50% of its own height
  }
};
export { Knob, LinearVertical, LinearHorizontal };
