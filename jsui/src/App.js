import React, { Component } from "react";
import { View, Text, Canvas, Image } from "react-juce";
import { Knob, LinearVertical, LinearHorizontal } from "./Knob";
import ParameterToggleButton from "./ParameterToggleButton";
import Label from "./Label";
import Display from "./Display";

function imageLoaded() {
  console.log("Image is loaded!");
}

function imageError(error) {
  console.log(error.name);
  console.log(error.message);
}
const logo_svg = require("./logo.svg");

const pixel_svg = require("./pixel.svg");

class App extends Component {
  constructor(props) {
    super(props);
    this.state = {
      kneeParam: 0.5
    };
  }

  handleKneeParam = newValue => {
    this.setState({ kneeParam: newValue });
  };

  render() {
    const { kneeParam } = this.state;

    console.log("value of knee is " + String(kneeParam));

    return (
      <View {...styles.container}>
        <View {...styles.content}>
          <View {...styles.rowContainer}>

            <Image
              source={pixel_svg}
              onLoad={imageLoaded}
              onError={imageError}
              {...styles.textLogo}
            />
            <Image
              source={logo_svg}
              onLoad={imageLoaded}
              onError={imageError}
              {...styles.logo}
            />
          </View>
          <View {...styles.rowContainer}>
            <Display knee={kneeParam} {...styles.display} />

            <LinearVertical paramId="clip" />

          </View>
          <LinearHorizontal paramId="x" />

          <Knob paramId="inputGain" />
          <Knob paramId="knee" onValueChange={this.handleKneeParam} />

        </View>
      </View>
    );
  }
}

const styles = {
  container: {
    width: "100%",
    height: "100%",
    backgroundColor: "#ff17191f",
    flexDirection: "row" // Arrange children horizontally
  },
  rowContainer: {
    flex: 5.0,
    width: "100%",
    height: "100%",
    backgroundColor: "#ff17191f",
    flexDirection: "row" // Arrange children horizontally
  },
  textView: {
    flex: 1.0,
    width: "100%",
    height: "100%",
    backgroundColor: "#ff17191f",
    justifyContent: "flex-start" /* Aligns text horizontally to the left */,
    alignItems: "flex-start" /* Aligns text vertically to the top */
  },
  content: {
    flex: 1.0,
    flexDirection: "column", // Stack elements vertically
    "justify-content": "center",
    "align-items": "center"
  },
  display: {
    flex: 1.0,
    width: "100%",
    height: "100%"
  },
  textLogo: {
    flex: 1.0,
    width: "100%",
    height: "50%",
    placement: Image.PlacementFlags.left
  },
  logo: {
    flex: 1.0,
    width: "100%",
    height: "100%",
    // aspectRatio: 1.0,
    placement: Image.PlacementFlags.left
  }
};

export default App;
