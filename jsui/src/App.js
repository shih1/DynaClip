import React, { Component } from "react";
import { View, Text, Canvas, Image } from "react-juce";
import { Knob, LinearVertical, LinearHorizontal } from "./Knob";
import ParameterToggleButton from "./ParameterToggleButton";
import Label from "./Label";
import Display from "./Display";
import EnvelopeFollowerDisplay from "./EnvelopeFollowerDisplay";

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

          <View {...styles.topBar}>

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
          <View {...styles.displaySliderContainer}>
            {/* <View {...styles.emptyVerticalContainer} /> */}

            <LinearVertical paramId="y" />

            <Display
              knee={kneeParam}
              {...styles.display}
              backgroundColor="#000000"
              borderColor="#FFFFFF"
              borderRadius="2"
              borderWidth="5"
            />

            <LinearVertical paramId="clip" />

          </View>
          <View {...styles.xContainer}>
            <LinearHorizontal paramId="x" />
          </View>

          <View {...styles.evcontainer}>
            {/* <EnvelopeFollowerDisplay /> */}
          </View>

          <View
            {...styles.rowContainer}
            borderColor="#FFFFFF"
            borderRadius="5"
            borderWidth="1"
          >

            <Knob paramId="time" label="time" />
            <Knob paramId="transient" label="transient" />
            <Knob paramId="sensitivity" label="sensitivity" />
            <Knob
              paramId="knee"
              label="knee"
              onValueChange={this.handleKneeParam}
            />
          </View>
          <View
            {...styles.rowContainer}
            borderColor="#FFFFFF"
            borderRadius="5"
            borderWidth="1"
          >

            <Knob paramId="inputGain" label="drive" />
            <Knob paramId="depth" label="depth" />
            <Knob paramId="outputGain" label="ceiling" />
          </View>
        </View>
      </View>
    );
  }
}

const styles = {
  container: {
    width: "100%",
    height: "100%",
    backgroundColor: "linear-gradient(45deg, hsla(225, 15%, 11%, 0.3), #17191f 50%)",
    justifyContent: "center",
    alignItems: "center"
  },
  evcontainer: {
    flex: 1.0,
    width: "90%",
    height: "50%",
    backgroundColor: "#000000",
    justifyContent: "center",
    alignItems: "center",
    borderColor: "#FFFFFF",
    borderRadius: "2",
    borderWidth: "5"
  },
  rowContainer: {
    marginTop: 5,
    marginBottom: 5,
    paddingTop: 10,
    paddingBottom: 10,
    width: "100%",
    height: "40%",
    // backgroundColor: "#000000",
    flexDirection: "row" // Arrange children horizontally
  },
  xContainer: {
    width: "50%",
    height: "50%",
    paddingBottom: 30

    // backgroundColor: "#ff17191f"
  },
  displaySliderContainer: {
    marginTop: 10,
    width: "100%",
    height: "100%",
    paddingBottom: 30,
    // backgroundColor: "#000000",
    flexDirection: "row" // Arrange children horizontally
  },
  topBar: {
    marginTop: 50,
    width: "100%",
    height: "20%",
    backgroundColor: "#ff17191f",
    flexDirection: "row" // Arrange children horizontally
  },
  content: {
    flex: 1.0,
    flexDirection: "column",
    justifyContent: "space-around",
    alignItems: "center",
    padding: 24.0,
    maxWidth: 600,
    aspectRatio: 520.0 / 600.0

    // width / hight
  },
  display: {
    flex: 1.0,
    width: "100%",
    height: "100%"
  },
  textLogo: {
    flex: 1.0,
    height: 20.0,
    placement: Image.PlacementFlags.xLeft
  },
  logo: {
    flex: 4.0,
    height: 20.0,
    placement: Image.PlacementFlags.xLeft
  },
  emptyVerticalContainer: {
    flex: 1.0,
    minWidth: 100.0,
    minHeight: 100.0,
    width: "100%",
    height: "100%",
    marginTop: 5,
    marginBottom: 5,
    justifyContent: "center",
    alignItems: "center"
  }
};

export default App;
