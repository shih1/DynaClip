import React, { Component } from "react";
import { View, Text , Canvas} from "react-juce";
import { Knob, LinearVertical,LinearHorizontal } from "./Knob";
import ParameterToggleButton from "./ParameterToggleButton";
// import LinePlot from './LinePlot';
import Display from './Display';
// import { Line } from 'react-chartjs-2';

class App extends Component {

  constructor(props) {
    super(props);
  }
  
  render() {

    return (
      <View {...styles.container}>
        <View {...styles.content}>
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

};

export default App;
