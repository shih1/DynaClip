// A reimplementation of the TrasnferFunction from PluginProcessor.cpp in order to draw the UI entirely in JS
// This is a gross violation of repeating code. If the transfer function ever changes there will need to be parallel changes in this class. 

// ===from PluginProcessor.cpp=== 
// struct TransferFunction{
//     yo::Point a{ 0, 0};
//     yo::Point b{ 0.5f,0.5f };
//     yo::Point c{ 1.f,0.5f };
//     float radius;
//     void update(const ChainSettings& chainSettings, const float & smoothedSignal);
    
//     float addSmoothing(const ChainSettings & chainSettings, const float & channelData);
//     float transferSimple(const ChainSettings & chainSettings, const float & channelData);
    
//     float transfer(const float & channelData);
// };
// Update is already passed over in point B and Point C so the only things that need to be replicated in JS is transfer()
    class Point {
        constructor(x = 0, y = 0) {
        this.x = parseFloat(x);
        this.y = parseFloat(y);
        }
    }

function dotProduct(A, B) {
    return A.x * B.x + A.y * B.y;
}

function crossProduct(A, B) {
    return A.x * B.y - A.y * B.x;
}

function Circle(x, h, k, r, positive = true) {
    let intermediary = (r * r) - (x * x) + (2 * x * h) - (h * h);
    if (intermediary < 0) {
        intermediary = 0;
    }
    if (positive) {
        return k + Math.sqrt(intermediary);
    } else {
        return k - Math.sqrt(intermediary);
    }
}

class Vector {
    constructor(origin, dest) {
        this.x = dest.x - origin.x;
        this.y = dest.y - origin.y;
    }

    scale(amount) {
        this.x *= amount;
        this.y *= amount;
    }

    magnitude() {
        return Math.sqrt(this.x * this.x + this.y * this.y);
    }

    normalize() {
        const mag = Math.sqrt(this.x * this.x + this.y * this.y);
        this.x /= mag;
        this.y /= mag;
    }

    rotate(degRadians) {
        const x_tmp = this.x;
        const y_tmp = this.y;
        this.x = x_tmp * Math.cos(degRadians) - y_tmp * Math.sin(degRadians);
        this.y = x_tmp * Math.sin(degRadians) + y_tmp * Math.cos(degRadians);
    }
}


function calculateValue(channelData, slope0, transition0, transition1, slope1, intercept1, h, k, radius) {

    let absolute = Math.abs(channelData);
    if (absolute <= transition0) {
        return slope0 * channelData;
    } else if (absolute < transition1 && absolute > transition0) {
        if (slope1 > slope0) {
            return Circle(channelData, h, k, radius, false);
        }
        return Circle(channelData, h, k, radius);
    } else {
        let tmp = slope1 * channelData + intercept1;
        if (tmp > 1.0) {
            return 1.0;
        }
        return tmp;
    }
}


// Assuming Circle function is defined elsewhere
// function Circle(channelData, h, k, radius, someParameter) {
//    // Implementation of Circle function
// }


const TransferFunction = {
    generateArray: function(bx, by, cx, cy, knee) {
      let ay = 0;
      let ax = 0;

      let a = new Point(ax, ay);
      let b = new Point(bx, by);
      let c = new Point(cx, cy);

      let slope0 = (by - ay) / (bx - ax);
      let slope1 = (cy - by) / (cx - bx);
      
      let intercept1 = cy - slope1 * cx;

      let vector0 = new Vector(b, a);
      let vector1 = new Vector(b, c);

      let crossDot = crossProduct(vector1, vector0) / dotProduct(vector1, vector0);

      let angleRad = Math.atan(crossDot);

      
      if (slope0 > slope1) {
        angleRad = Math.PI - angleRad;
    }
    
    if (slope1 > slope0) {
        angleRad = Math.PI + angleRad;
    }
    //knee here is radius
    let distanceFromCircleCenter = knee / Math.sin(angleRad / 2);

    // find circle center
    let h, k;

    let centerVector = new Vector(b, c);

    // normalize
    centerVector.normalize();

    let rotateAngle = angleRad / 2;

    if (slope1 > slope0) {
        centerVector.rotate(rotateAngle);
    } else {
        centerVector.rotate(-rotateAngle);
    }
    
    centerVector.scale(distanceFromCircleCenter);

    h = centerVector.x + b.x;
    k = centerVector.y + b.y;

    let vectorToTransition0 = new Vector(a,b);

    let scaleDistance = distanceFromCircleCenter * Math.cos(rotateAngle);

    vectorToTransition0.scale((vectorToTransition0.magnitude() - scaleDistance) / vectorToTransition0.magnitude());
    let transition0 = vectorToTransition0.x;

    // find next transition point

    let vectorToTransition1 = new Vector(b,c);

    vectorToTransition1.scale(scaleDistance / vectorToTransition1.magnitude());

    let transition1 = b.x + vectorToTransition1.x;
    let angleDeg = angleRad * 180 / Math.PI;

    //all transition points and parameters found now. Creating the array
    let pixels = 100;
    // const result = new Array(pixels);
    const result = [];

    for (let i = 0; i < pixels; i++) {

        let channelData = i/pixels;
        let point = calculateValue(channelData, slope0, transition0, transition1, slope1, intercept1, h, k, knee);



        result.push(point);
        }

    return result;
    }
  };
  

export default TransferFunction;