import React, { Component } from "react";
import { View, Text , Canvas, Image} from "react-juce";
import { Knob, LinearVertical,LinearHorizontal } from "./Knob";
import ParameterToggleButton from "./ParameterToggleButton";
import Label from "./Label";
import Display from './Display';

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
    this.state = {
      valueFromChild: ''
    };
  }

  handleChildValueChange = (newValue) => {
    this.setState({ valueFromChild: newValue });
  };
  
  render() {

    const { valueFromChild } = this.state;

    console.log("value from child is "+ String(valueFromChild));

    return (
      <View {...styles.container}>
        <View {...styles.content}>
        {/* <Text {...styles.titleText}>Hello, World!</Text> */}

        <Image
            source={logo_svg}
            onLoad={imageLoaded}
            onError={imageError}
            {...styles.logo}
          />

      <View {...styles.rowContainer}>

      <LinearVertical paramId="clip" />

        <Display {...styles.display}/>


      </View>
        <LinearHorizontal paramId="x" />
        
        <Knob paramId="inputGain" /> 
        <Knob paramId="knee" onValueChange={this.handleChildValueChange}/> 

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
    flexDirection: 'row', // Arrange children horizontally
  },
  rowContainer: {

    width: "100%",
    height: "100%",
    "backgroundColor": "#ff17191f",
    flexDirection: 'row', // Arrange children horizontally
  },
  content: {
    flex: 1.0,
    flexDirection: "column", // Stack elements vertically
    "justify-content": "center",
    "align-items": "center",
  },
  titleText: {
    "font-size": 18.0,
    "line-spacing": 1.6,
    color: "ff626262",
  },
  display: {
    flex: 1.0,
    width: "100%",
    height: "100%",
  },
  logo: {
    flex: 1.0,
    width: "100%",  
    height:"80%",
    aspectRatio: 1.0,
    placement: Image.PlacementFlags.left,
  },
};

export default App;
