cmake_minimum_required(VERSION 3.22)

project(TapeGhost VERSION 1.0.2 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(JUCE)                    # the framework lives inside the project

juce_add_plugin(TapeGhost
    COMPANY_NAME              "ArtemiyTrega"          # put your name/studio here
    PLUGIN_MANUFACTURER_CODE  Yrn1                # 4 chars, unique
    PLUGIN_CODE               Tpgs                # 4 chars, unique
    FORMATS                   VST3 Standalone     # what we build
    PRODUCT_NAME              "TapeGhost"
    IS_SYNTH                  TRUE                # it is an instrument
    NEEDS_MIDI_INPUT          TRUE                # receives notes
    IS_MIDI_EFFECT            FALSE
    COPY_PLUGIN_AFTER_BUILD   TRUE                # copy into the system VST3 folder
    VST3_CATEGORIES           Instrument Synth)

# Generate JuceHeader.h - without it the #include <JuceHeader.h>
# line in every source file will not compile.
juce_generate_juce_header(TapeGhost)

target_sources(TapeGhost PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp)

target_include_directories(TapeGhost PRIVATE Source)

target_compile_definitions(TapeGhost PUBLIC
    JUCE_WEB_BROWSER=0                    # do not pull in the web engine
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

# UTF-8 source/execution charset for MSVC. PUBLIC on purpose: juce_add_plugin
# builds VST3/Standalone as separate targets, PRIVATE flags do not reach them.
# Since v1.0.2 all sources are pure ASCII, so this is a safety net only.
if (MSVC)
    target_compile_options(TapeGhost PUBLIC /utf-8)
endif()

target_link_libraries(TapeGhost
    PRIVATE juce::juce_audio_utils          # audio + MIDI + editor base
            juce::juce_dsp                  # IIR filters for the EQ (chapter 9)
    PUBLIC  juce::juce_recommended_config_flags
            juce::juce_recommended_lto_flags
            juce::juce_recommended_warning_flags)
