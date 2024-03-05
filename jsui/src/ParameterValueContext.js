import React, {
    createContext,
    useContext,
    useState,
    useCallback,
    useEffect,
  } from "react";
  import { EventBridge } from "react-juce";
  
  export const ParamIds = {
    depth: "depth",
  };
  
  const defaultValues = {
    depth: {
      defaultValue: 0.0,
      currentValue: 0.0,
      stringValue: "loadin",
    },
  };
  
  export const ParameterValueContext = createContext(defaultValues);
  
  export const useParameter = (paramId) => {
    return useContext(ParameterValueContext)[paramId];
  };
  
  export const ParameterValueProvider = ({ children }) => {
    
    const [params, setParams] = useState(defaultValues);

    const onParameterValueChange = useCallback(
      (index, changedParamId, defaultValue, currentValue, stringValue) => {
        console.log("received event");
        if (!ParamIds[changedParamId]) {
          console.log(changedParamId + " does not exist");
          return;}

        setParams((prevParams) => ({
          ...prevParams,
          [changedParamId]: {
            index,
            defaultValue,
            currentValue,
            stringValue,
          },
        }));
        console.log(changedParamId + " has been set to " + currentValue);
        
      },
      []
    );
    useEffect(() => {
      console.log("add listener");

      EventBridge.addListener("parameterValueChange", onParameterValueChange);
      return () => {
        console.log("remove listener");
        EventBridge.removeListener(
          "parameterValueChange",
          onParameterValueChange
        );
      };
    }, [onParameterValueChange]);
  
    return (
      <ParameterValueContext.Provider value={params}>
        {children}
      </ParameterValueContext.Provider>
    );
  };