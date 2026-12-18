cmake_minimum_required(VERSION 3.22)
project(REVOL_EQ VERSION 0.1.0)

option(JUCE_BUILD_EXTRAS "Build JUCE extras" OFF)
option(JUCE_BUILD_EXAMPLES "Build JUCE examples" OFF)
include(FetchContent)
FetchContent_Declare(juce GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.6 GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(juce)

juce_add_plugin(REVOL_EQ
    COMPANY_NAME "Keyzvibez"
    BUNDLE_ID "com.keyzvibez.revoleq"
    PLUGIN_MANUFACTURER_CODE Kzvb
    PLUGIN_CODE RvEQ
    FORMATS VST3 AU Standalone
    PRODUCT_NAME "REVOL EQ"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

target_sources(REVOL_EQ PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)
target_compile_features(REVOL_EQ PRIVATE cxx_std_17)
target_compile_definitions(REVOL_EQ PUBLIC
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0
)
target_link_libraries(REVOL_EQ PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags
           juce::juce_recommended_lto_flags
           juce::juce_recommended_warning_flags
)
