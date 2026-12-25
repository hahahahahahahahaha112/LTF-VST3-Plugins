cmake_minimum_required(VERSION 3.22)
project(LtfAudioProAutoDeNoise VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Fetch JUCE 8 automatically if JUCE_DIR is not specified locally.
if(DEFINED JUCE_DIR)
    add_subdirectory(${JUCE_DIR} JUCE)
else()
    include(FetchContent)
    FetchContent_Declare(
        JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.4
    )
    FetchContent_MakeAvailable(JUCE)
endif()

juce_add_plugin(LtfAudioProAutoDeNoise
    COMPANY_NAME "LTF Audio"
    COMPANY_WEBSITE "https://ltfaudio.local"
    BUNDLE_ID "com.ltfaudio.autodenisepro"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/Assets/logo.png"
    PLUGIN_MANUFACTURER_CODE LtfA
    PLUGIN_CODE LADN
    FORMATS VST3 Standalone
    PRODUCT_NAME "LTF AUDIO PRO - AUTO DE-NOISE"
    VST3_CATEGORIES Fx Restoration
)

target_sources(LtfAudioProAutoDeNoise
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginProcessor.h
        Source/PluginEditor.cpp
        Source/PluginEditor.h
)

target_compile_definitions(LtfAudioProAutoDeNoise
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_STRICT_REFCOUNTEDPOINTER=1
)

target_link_libraries(LtfAudioProAutoDeNoise
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
