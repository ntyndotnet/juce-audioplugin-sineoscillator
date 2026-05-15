cmake_minimum_required(VERSION 3.26)

project(sineOsc)

set(CMAKE_CXX_STANDARD 23)

set(SOURCE_FILES
        source/PluginEditor.cpp
        source/PluginEditor.h
        source/PluginProcessor.cpp
        source/PluginProcessor.h
        source/Square.cpp
        source/Square.h
        source/SineWave.cpp
        source/SineWave.h)

add_subdirectory(C:/libs/JUCE/juce-8.0.12-windows/JUCE JUCE)

juce_add_plugin(${PROJECT_NAME}
    VERSION 0.0.0
    COMPANY_NAME ntyn
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE ntyn
    PLUGIN_CODE sosc
    PRODUCT_NAME sineOsc
    FORMATS VST3 Standalone)

target_sources(${PROJECT_NAME}
    PRIVATE
       ${SOURCE_FILES}
)

target_compile_definitions(${PROJECT_NAME}
    PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        juce::juce_audio_utils
        juce::juce_analytics
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_core
        juce::juce_data_structures
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
        juce::juce_dsp
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
