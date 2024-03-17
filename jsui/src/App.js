import React, { Component } from "react";
import { View, Text , Canvas, Image} from "react-juce";
import { Knob, LinearVertical,LinearHorizontal } from "./Knob";
import ParameterToggleButton from "./ParameterToggleButton";
// import LinePlot from './LinePlot';
import Display from './Display';
// import { Line } from 'react-chartjs-2';

function imageLoaded() {
  console.log("Image is loaded!");
}

function imageError(error) {
  console.log(error.name);
  console.log(error.message);
}
const logo_svg = require('./logo.svg');

class App extends Component {
 
  constructor(props) {
    super(props);
  }
  
  render() {
    // const logo_svg = '<svg xmlns="http://www.w3.org/2000/svg" width="200" height="100"><rect x="50" y="20" width="100" height="60" fill="blue" /></svg>';
    return (
      <View {...styles.container}>
        <View {...styles.content}>
        <Image
            source={logo_svg}
            onLoad={imageLoaded}
            onError={imageError}
            {...styles.logo}
          />
        <LinearHorizontal paramId="x" />
        <LinearVertical paramId="clip" />
        
        <Knob paramId="inputGain" />
          {/* <LinePlot /> */}
          <Display/>
        </View>
      </View>
    );
  } 
}

const styles = {
  container: {
    width: "100%",
    height: "100%",
    "backgroundColor": "#ff17191f",
  },
  content: {
    flex: 1.0,
    "justify-content": "center",
    "align-items": "center",
  },
  text: {
    "font-size": 18.0,
    "line-spacing": 1.6,
    color: "ff626262",
  },
  logo: {
    flex: 0.0,
    width: "100%",
    aspectRatio: 1.0,
    placement: Image.PlacementFlags.centred,
  },
};

export default App;
