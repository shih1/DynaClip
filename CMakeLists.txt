


cmake_minimum_required(VERSION 3.15)


project(DynaClipV2 VERSION 1.0.0)

option(JUCE_BUILD_EXTRAS "Build JUCE Extras" OFF)

add_subdirectory(ext/juce)                    # If you've put JUCE in a subdirectory called JUCE

# add_compile_definitions(DEBUG=1)

juce_add_binary_data(font SOURCES rainyhearts.ttf)


juce_add_plugin(${PROJECT_NAME}
    # VERSION ...                               # Set this if the plugin version is different to the project version

    COMPANY_NAME yoshih                          # Specify the name of the plugin's author
    # IS_SYNTH FALSE                       # Is this a synth or an effect?
    # NEEDS_MIDI_INPUT FALSE               # Does the plugin need midi input?
    # NEEDS_MIDI_OUTPUT FALSE              # Does the plugin need midi output?
#    IS_MIDI_EFFECT FALSE                 # Is this plugin a MIDI effect?
#    EDITOR_WANTS_KEYBOARD_FOCUS FALSE    # Does the editor need keyboard focus?
    COPY_PLUGIN_AFTER_BUILD TRUE        # Should the plugin be installed to a default location after building?
    PLUGIN_MANUFACTURER_CODE Shih              # A four-character manufacturer id with at least one upper-case character
    PLUGIN_CODE abcd                            # A unique four-character plugin id with exactly one upper-case character
                                                # GarageBand 10.3 requires the first letter to be upper-case, and the remaining letters to be lower-case
    
    # HARDENED_RUNTIME_ENABLED FALSE
    # HARDENED_RUNTIME_OPTIONS "com.apple.security.device.audio-input"

#    FORMATS VST3 AU               # The formats to build. Other valid formats are: AAX Unity VST AU AUv3
    FORMATS Standalone VST3 AU
    PRODUCT_NAME "DynaClipV2"
    )        # The name of the final executable, which can differ from the target name


juce_generate_juce_header(DynaClipV2)

# `target_sources` adds source files to a target. We pass the target that needs the sources as the
# first argument, then a visibility parameter for the sources which should normally be PRIVATE.
# Finally, we supply a list of source files that will be built into the target. This is a standard
# CMake command.

target_sources(DynaClipV2
    PRIVATE
        PluginEditor.cpp
        PluginProcessor.cpp
        PresetManager.cpp
        TransferFunction.cpp
        Display.cpp
        dRowAudio_AudioOscilloscope.cpp
        OverlappingOscilloscope.cpp
        ControlSignalDisplay.cpp
        XyPad.cpp
        )



# `target_compile_definitions` adds some preprocessor definitions to our target. In a Projucer
# project, these might be passed in the 'Preprocessor Definitions' field. JUCE modules also make use
# of compile definitions to switch certain features on/off, so if there's a particular feature you
# need that's not on by default, check the module header for the correct flag to set here. These
# definitions will be visible both to your code, and also the JUCE module code, so for new
# definitions, pick unique names that are unlikely to collide! This is a standard CMake command.

target_compile_definitions(DynaClipV2
    PRIVATE
        # JUCE_WEB_BROWSER and JUCE_USE_CURL would be on by default, but you might not need them.
        JUCE_WEB_BROWSER=0  # If you remove this, add `NEEDS_WEB_BROWSER TRUE` to the `juce_add_plugin` call
        JUCE_USE_CURL=0     # If you remove this, add `NEEDS_CURL TRUE` to the `juce_add_plugin` call
        JUCE_VST3_CAN_REPLACE_VST2=0)

# If your target needs extra binary assets, you can add them here. The first argument is the name of
# a new static library target that will include all the binary resources. There is an optional
# `NAMESPACE` argument that can specify the namespace of the generated binary data class. Finally,
# the SOURCES argument should be followed by a list of source files that should be built into the
# static library. These source files can be of any kind (wav data, images, fonts, icons etc.).
# Conversion to binary-data will happen when your target is built.

# juce_add_binary_data(AudioPluginData SOURCES ...)

# `target_link_libraries` links libraries and JUCE modules to other libraries or executables. Here,
# we're linking our executable target to the `juce::juce_audio_utils` module. Inter-module
# dependencies are resolved automatically, so `juce_core`, `juce_events` and so on will also be
# linked automatically. If we'd generated a binary data target above, we would need to link to it
# here too. This is a standard CMake command.

target_link_libraries(DynaClipV2
    PRIVATE
        # AudioPluginData           # If we'd created a binary data target, we'd link to it here
        juce::juce_audio_utils
        juce::juce_dsp
        font
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
        juce::juce_core
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_processors
        juce::juce_graphics
        juce::juce_gui_basics)


