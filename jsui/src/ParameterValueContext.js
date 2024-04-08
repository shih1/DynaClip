import React, {
  createContext,
  useContext,
  useState,
  useCallback,
  useEffect
} from "react";
import { EventBridge } from "react-juce";

export const ParamIds = {
  x: "x",
  clip: "clip",
  inputGain: "inputGain",
  outputGain: "outputGain",
  y: "y",
  depth: "depth",
  time: "time",
  knee: "knee",
  transient: "transient",
  sensitivity: "sensitivity",
  oversample: "oversample",
  makeupGain: "makeupGain",
  sidechain: "sidechain"
};

const defaultValues = {
  x: {
    defaultValue: 0.0,
    currentValue: 0.0,
    stringValue: "loading"
  },
  y: {
    defaultValue: 0.0,
    currentValue: 0.0,
    stringValue: "loading"
  },
  clip: {
    defaultValue: 0.0,
    currentValue: 0.0,
    stringValue: "loading"
  },
  inputGain: {
    defaultValue: 0.0,
    currentValue: 0.0,
    stringValue: "loading"
  },
  outputGain: {
    defaultValue: 0.0,
    currentValue: 0.0,
    stringValue: "loading"
  },
  depth: {
    defaultValue: 0.0,
    currentValue: 0.0,
    stringValue: "loading"
  },
  time: {
    defaultValue: 0.0,
    currentValue: 0.0,
    stringValue: "loading"
  },
  transient: {
    defaultValue: 0.0,
    currentValue: 0.0,
    stringValue: "loading"
  },
  sensitivity: {
    defaultValue: 0.0,
    currentValue: 0.0,
    stringValue: "loading"
  },
  knee: {
    defaultValue: 25.0,
    currentValue: 25.0,
    stringValue: "loading"
  },
  oversample: {
    defaultValue: true,
    currentValue: true,
    stringValue: "loading",
  },
  makeupGain: {
    defaultValue: true,
    currentValue: true,
    stringValue: "loading",
  },
  sidechain: {
    defaultValue: true,
    currentValue: true,
    stringValue: "loading",
  }
};

export const ParameterValueContext = createContext(defaultValues);

export const useParameter = paramId => {
  return useContext(ParameterValueContext)[paramId];
};

export const ParameterValueProvider = ({ children }) => {
  const [params, setParams] = useState(defaultValues);
  const onParameterValueChange = useCallback(
    (index, changedParamId, defaultValue, currentValue, stringValue) => {
      if (!ParamIds[changedParamId]) {
        console.log(changedParamId + " does not exist");
        return;
      }

      setParams(prevParams => ({
        ...prevParams,
        [changedParamId]: {
          index,
          defaultValue,
          currentValue,
          stringValue
        }
      }));
      // console.log(changedParamId + " has been set to " + currentValue);
    },
    []
  );
  useEffect(
    () => {
      EventBridge.addListener("parameterValueChange", onParameterValueChange);
      return () => {
        EventBridge.removeListener(
          "parameterValueChange",
          onParameterValueChange
        );
      };
    },
    [onParameterValueChange]
  );

  return (
    <ParameterValueContext.Provider value={params}>
      {children}
    </ParameterValueContext.Provider>
  );
};
