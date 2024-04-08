import React, { Component } from "react";
import { View, Text, Canvas, Image } from "react-juce";
import { Knob, LinearVertical, LinearHorizontal } from "./Knob";
import ParameterToggleButton from "./ParameterToggleButton";
import Label from "./Label";
import Display from "./Display";
import EnvelopeFollowerDisplay from "./EnvelopeFollowerDisplay";
const lightBlue = "#87CEEB";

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

    this._onOversampleToggled = this._onOversampleToggled.bind(this);
    this._onMakeupGainToggled = this._onMakeupGainToggled.bind(this);

    this.state = {
      kneeParam: 0.5,
      oversample: true,
      makeupGain: true
    };
  }

  _onOversampleToggled(toggled) {
    this.setState({
      oversample: toggled,
    });
  }

  _onMakeupGainToggled(toggled) {
    this.setState({
      makeupGain: toggled,
    });
  }

  _handleKneeParam = newValue => {
    this.setState({ kneeParam: newValue });
  };

  render() {
    const oversampleBackgroundColor = this.state.oversample
      ? lightBlue
      : "hsla(162, 97%, 70%, 0)";

    const oversampleTextColor = this.state.oversample
      ? "#17191f"
      : lightBlue;

    const makeupGainBackgroundColor = this.state.makeupGain
      ? lightBlue
      : "hsla(162, 97%, 70%, 0)";

    const makeupGainTextColor = this.state.makeupGain
      ? "#17191f"
      : lightBlue;

    const { kneeParam, oversample } = this.state;

    return (
      <View {...styles.container}>
        <View {...styles.content}>

          <View {...styles.topBar}>

            {/* <Image
              source={pixel_svg}
              onLoad={imageLoaded}
              onError={imageError}
              {...styles.textLogo}
            /> */}
            <Text color="#FFFFFF" fontFamily="rainyhearts" {...styles.textLogo}>
              pixel compress
            </Text>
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
              onValueChange={this._handleKneeParam}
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

          <View
            {...styles.rowContainer}
            borderColor="#FFFFFF"
            borderRadius="5"
            borderWidth="1"
            justifyContent="center"

          >

            <ParameterToggleButton
              paramId="oversample"
              onToggled={this._onOversampleToggled}
              background-color={oversampleBackgroundColor}
              {...styles.oversample_button}
            >
              <Text fontFamily="rainyhearts" color={oversampleTextColor} {...styles.oversample_button_text}>
                oversample
              </Text>
            </ParameterToggleButton>
            <View {...styles.buttonSpacer} />

            <ParameterToggleButton
              paramId="makeupGain"
              onToggled={this._onMakeupGainToggled}
              background-color={makeupGainBackgroundColor}
              {...styles.oversample_button}
            >
              <Text fontFamily="rainyhearts" color={makeupGainTextColor} {...styles.oversample_button_text}>
                makeup gain
              </Text>
            </ParameterToggleButton>

          </View>

        </View>
      </View >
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
    // backgroundColor: "#ff17191f",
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
    fontSize: 20.0,
    placement: Image.PlacementFlags.xLeft,
    backgroundColor: "hsla(240, 100%, 50%, 0.0)"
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
  },
  buttonSpacer: {
    // borderRadius: 5.0,
    // borderWidth: 2.0,
    // borderColor: lightBlue,
    flex: 0.01,
    minWidth: 10.0,
    minHeight: 10.0,

    justifyContent: "center",
    alignItems: "center"
  },
  oversample_button: {
    justifyContent: "center",
    alignItems: "center",
    borderRadius: 5.0,
    borderWidth: 2.0,
    borderColor: lightBlue,
    marginTop: 10,
    minWidth: 30.0,
    minHeight: 30.0,
    width: "20%",
    height: "25%",
    // paddingLeft: 10,
  },
  oversample_button_text: {
    fontSize: 20.0,
    lineSpacing: 1.6,
    fontStyle: Text.FontStyleFlags.bold,
  },
};


export default App;
