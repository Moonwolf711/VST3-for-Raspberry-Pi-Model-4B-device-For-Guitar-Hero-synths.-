cmake_minimum_required(VERSION 3.15)

project(RNBO_VST3_Plugin VERSION 1.0.0)

# JUCE Configuration
set(JUCE_ENABLE_MODULE_SOURCE_GROUPS ON)
set(JUCE_USE_WINRT_MIDI OFF)
set(JUCE_BUILD_EXTRAS OFF)

# Find JUCE
find_package(JUCE CONFIG REQUIRED)

# Plugin Formats
set(JUCE_FORMATS VST3)

# Plugin Characteristics
set(JUCE_CHARACTERISTICS
    "Plugin"
    "Synth"
    "MidiEffect"
)

# Create Plugin
juce_add_plugin(RNBO_VST3_Plugin
    VERSION "1.0.0"
    DESCRIPTION "RNBO VST3 Plugin for Guitar Hero Synth"
    PLUGIN_MANUFACTURER_CODE "RNBO"
    PLUGIN_CODE "RNBO"
    FORMATS ${JUCE_FORMATS}
    CHARACTERISTICS ${JUCE_CHARACTERISTICS}

    # Plugin Settings
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE

    # VST3 Settings
    VST3_CATEGORIES "Instrument|Synthesizer"
    VST_NUM_MIDI_INS 1
    VST_NUM_MIDI_OUTS 0
)

# Source Files
target_sources(RNBO_VST3_Plugin PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    Source/RNBOEngine.cpp
    Source/ParameterManager.cpp
    Source/GuitarHeroBridge.cpp
)

# Include Paths
target_include_directories(RNBO_VST3_Plugin PRIVATE
    Source/
    ../exports/
    ../raspberry-pi/builds/
)

# Compile Definitions
target_compile_definitions(RNBO_VST3_Plugin PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_USE_MP3AUDIOFORMAT=0
    JUCE_USE_LAME_AUDIO_FORMAT=0
    JUCE_USE_WINDOWS_MEDIA_FORMAT=0
)

# Link Libraries
target_link_libraries(RNBO_VST3_Plugin PRIVATE
    juce::juce_audio_utils
    juce::juce_gui_extra
)

# JUCE Dependencies
add_dependencies(RNBO_VST3_Plugin JUCE::juce_recommended_config_flags JUCE::juce_recommended_lto_flags JUCE::juce_recommended_warning_flags)

# Copy RNBO Export Files
configure_file(../exports/patch.export.json ${CMAKE_BINARY_DIR}/exports/patch.export.json COPYONLY)

# Install
install(TARGETS RNBO_VST3_Plugin
    LIBRARY DESTINATION "lib"
    RUNTIME DESTINATION "bin"
)

install(FILES ${CMAKE_BINARY_DIR}/exports/patch.export.json
    DESTINATION "bin"
)