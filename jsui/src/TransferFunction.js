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
const TransferFunction = {
    generateArray: function(bx, by, cx, cy, knee) {
      const result = [];
      for (let i = 0; i < 100; i++) {
        result.push(i * i);
      }
    
      return result;
    }
  };
  
export default TransferFunction;