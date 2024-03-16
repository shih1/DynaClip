import { View, Text , Canvas} from "react-juce";
import React from 'react';



const LinePlot = () => {
    const handleClick = (event) => {
    console.log("lineplot click");
    };
    const draw = (ctx) => {
    // Begin path
    ctx.beginPath();

    // Move to starting point
    ctx.moveTo(0, 0);

    // Draw a line to a new point
    ctx.lineTo(150, 50);

    // Draw an arc
    ctx.arc(100, 100, 50, 0, Math.PI * 2);

    // Close the path
    ctx.closePath();

    // Set stroke style
    ctx.strokeStyle = 'blue';

    // Set line width
    ctx.lineWidth = 2;

    // Stroke the path
    ctx.stroke();
      };

    return (
        <View {...styles.container}>
        <Canvas width={400} height={300} draw={draw} onClick={handleClick} />

      </View>
    );
  };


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
  
  export default LinePlot;