import React, { Component } from "react";
import { EventBridge, Image, Text, View, Canvas } from "react-juce";

import TransferFunction from "./TransferFunction"

class Display extends Component {
  constructor(props) {
    super(props);


    this._onTransferFunctionValues = this._onTransferFunctionValues.bind(this);
    this.draw = this.draw.bind(this);
    this._onMeasure = this._onMeasure.bind(this);

    this.state = {
      bx: 0,
      by: 0,
      cx: 0.0,
      cy: 0.0,
      width: 100,
      height: 100,
    };
  }

  _onMeasure(e) {
    this.setState({
      width: e.width,
      height: e.height,
    });
  }

  componentDidMount() {
    EventBridge.addListener("transferFunctionCoordinates", this._onTransferFunctionValues);
  }

  componentWillUnmount() {
    EventBridge.removeListener("transferFunctionCoordinates", this._onTransferFunctionValues);
  }

  _onTransferFunctionValues(bx, by, cx, cy) {
    // console.log("received callback");
    this.setState({
      bx,
      by,
      cx,
      cy
    });

  }



   handleClick = (event) => {
    console.log("display  click");
    }

    // the coordinate system has positive Y going DOWN 
    draw(ctx){

      // Generate Transfer Function Points
      const array= TransferFunction.generateArray(this.state.bx, this.state.by, this.state.cx, this.state.cy, this.props.knee);

      // console.log(array);
      console.log(array);
      // Plot 




      // Begin path

      
    ctx.beginPath();
    let height = this.state.height;

    // Move to starting point
    ctx.moveTo(0, height);

    // Draw a line to a new point
    ctx.lineTo(this.state.bx*height, height-this.state.by*height);
    
    ctx.lineTo(this.state.cx*height, height-this.state.cy*height);


    // Draw an arc
    // ctx.arc(10, 10, 5, 0, Math.PI * 2);

    // Close the path
    ctx.closePath();

    // Set stroke style
    ctx.strokeStyle = 'white';

    // Set line width
    ctx.lineWidth = 2;

    // Stroke the path
    ctx.stroke();
      }




  render() {
    const { bx, by,cx ,cy,width, height} = this.state;

    // console.log("the knee parameter in display is " + String(this.props.knee));
    return (

      <View {...this.props} onMeasure={this._onMeasure}  >
        <Canvas width={width} height={height} onDraw={this.draw} onClick={this.handleClick} />

      </View>
    );
  }
}

const styles = {
  canvas: {
    flex: 1.0,
    height: "100%",
    width: "100%",
    position: "relative",
    left: 0.0,
    top: 0.0,
    interceptClickEvents: false,
  },
};

export default Display;