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


const TransferFunction = {
    generateArray: function(bx, by, cx, cy, knee) {
      const result = [];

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

      let angleDeg = angleRad * 180 / 3.14; 
      
      console.log("angle Deg: " + String(angleDeg));

      for (let i = 0; i < 100; i++) {
        result.push(i * i);
      }
    
      return result;
    }
  };
  
// float TransferFunction::transfer(const float &channelData)
// {

//     auto absolute = std::abs(channelData);

//     float slope0 = (b.y - a.y) / (b.x - a.x);
//     float slope1 = (c.y - b.y) / (c.x - b.x);

//     float intercept1 = c.y - slope1 * c.x;

//     Vector vector0 = Vector(b, a);
//     Vector vector1 = Vector(b, c);

//     float crossDot = Cross(vector1, vector0) / Dot(vector1, vector0);
//     float angleRad = atan(crossDot);

//     // correct for angle between
//     if (slope0 > slope1)
//     {
//         angleRad = M_PI - angleRad;
//     }

//     if (slope1 > slope0)
//     {
//         angleRad = M_PI + angleRad;
//     }

//     float distanceFromCircleCenter = radius / sin(angleRad / 2.f);

//     // find circle center
//     float h, k;

//     Vector centerVector = Vector(b, c);

//     // normalize
//     centerVector.normalize();

//     float rotateAngle = angleRad / 2.f;

//     if (slope1 > slope0)
//     {
//         centerVector.rotate(rotateAngle);
//     }
//     else
//     {
//         centerVector.rotate(-rotateAngle);
//     }

//     centerVector.scale(distanceFromCircleCenter);

//     h = centerVector.x + b.x;
//     k = centerVector.y + b.y;

//     Vector vectorToTransition0 = Vector(a, b);

//     float scaleDistance = distanceFromCircleCenter * cos(rotateAngle);

//     vectorToTransition0.scale((vectorToTransition0.magnitude() - scaleDistance) / vectorToTransition0.magnitude());

//     float transition0 = vectorToTransition0.x;

//     // find next transition point

//     Vector vectorToTransition1 = Vector(b, c);

//     vectorToTransition1.scale(scaleDistance / vectorToTransition1.magnitude());

//     float transition1 = b.x + vectorToTransition1.x;
//     float angleDeg = angleRad * 180 / M_PI;

//     if (absolute <= transition0)
//     {
//         return slope0 * channelData;
//     }

//     else if (absolute < transition1 && absolute > transition0)
//     {

//         if (slope1 > slope0)
//         {
//             return Circle(channelData, h, k, radius, false);
//         }

//         return Circle(channelData, h, k, radius);
//     }
//     else
//     {
//         float tmp = slope1 * channelData + intercept1;
//         if (tmp > 1.0f)
//         {
//             return 1.0f;
//         }
//         return tmp;
//     }
// }

export default TransferFunction;