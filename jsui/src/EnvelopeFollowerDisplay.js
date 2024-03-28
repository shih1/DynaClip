import React, { Component } from "react";
import { EventBridge, Image, Text, View, Canvas } from "react-juce";

class EnvelopeFollowerDisplay extends Component {
  constructor(props) {
    super(props);

    this._onTransferFunctionValues = this._onTransferFunctionValues.bind(this);
    this.draw = this.draw.bind(this);
    this._onMeasure = this._onMeasure.bind(this);

    this.state = {
      absValue: 0.0,
      smoothValue: 0.0,
      width: 100,
      height: 100,
      envelope: []
    };
  }

  _onMeasure(e) {
    this.setState({
      width: e.width,
      height: e.height
    });
  }

  componentDidMount() {
    EventBridge.addListener(
      "transferFunctionCoordinates",
      this._onTransferFunctionValues
    );
  }

  componentWillUnmount() {
    EventBridge.removeListener(
      "transferFunctionCoordinates",
      this._onTransferFunctionValues
    );
  }

  _onTransferFunctionValues(bx, by, cx, cy, abs, smooth) {
    this.setState({
      //   bx,
      //   by,
      //   cx,
      //   cy,
      abs,
      smooth
    });
  }

  handleClick = event => {
    console.log("display  click");
    console.log(this.state.width);
    console.log(this.state.height);
  };

  jmap(x, in_min, in_max, out_min, out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
  }

  // the coordinate system has positive Y going DOWN
  draw(ctx) {
    ctx.beginPath();
    let height = this.state.height;

    // Move to starting point
    ctx.moveTo(0, height);

    //create array

    if (this.state.envelope.length >= this.state.width) {
      this.state.envelope.shift();
    }

    if (this.state.envelope.length == 0) {
      this.state.envelope.push(this.state.absValue);
    }

    const outputMin = 0;
    const outputMax = height;

    const map = input => {
      return this.jmap(input, 0.0, 1.0, outputMin, outputMax);
    };

    for (let i = 1; i < this.state.envelope.length; ++i) {
      ctx.lineTo(i, map(this.state.envelope[i]) + height);
    }
    // console.log(this.state.envelope);
    ctx.closePath();

    // Set stroke style
    ctx.strokeStyle = "red";

    // Set line width
    ctx.lineWidth = 2;

    // Stroke the path
    ctx.stroke();
    this.state.envelope.push(this.state.absValue);
  }

  render() {
    const { absValue, smoothValue, width, height } = this.state;

    return (
      <View {...this.props} {...styles.canvas} onMeasure={this._onMeasure}>
        <Canvas
          width={width}
          height={height}
          onDraw={this.draw}
          onClick={this.handleClick}
        />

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
    // interceptClickEvents: false,
    backgroundColor: "#000000",
    alignItems: "center",
    borderColor: "#FFFFFF",
    borderRadius: "2",
    borderWidth: "5"
  }
};

export default EnvelopeFollowerDisplay;
