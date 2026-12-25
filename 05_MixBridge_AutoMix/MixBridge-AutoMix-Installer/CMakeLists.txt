cmake_minimum_required(VERSION 3.22)
project(MixBridgeAutoMix VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Fetch JUCE 8 automatically if JUCE_DIR is not specified locally
include(FetchContent)
if(DEFINED ENV{JUCE_DIR} AND EXISTS "$ENV{JUCE_DIR}/CMakeLists.txt")
    add_subdirectory("$ENV{JUCE_DIR}" JUCE)
else()
    FetchContent_Declare(
        JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.4
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(JUCE)
endif()

juce_add_plugin(MixBridgeAutoMix
    COMPANY_NAME "MixBridge Audio"
    BUNDLE_ID "com.mixbridge.automix"
    PLUGIN_MANUFACTURER_CODE MxBr
    PLUGIN_CODE MbAm
    FORMATS VST3 Standalone
    PRODUCT_NAME "MixBridge AutoMix"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/Assets/logo.png"
    VST3_CATEGORIES Fx Dynamics Mastering EQ
)

# Source memakai #include <JuceHeader.h>, jadi header ini harus dibuat oleh CMake.
juce_generate_juce_header(MixBridgeAutoMix)

target_sources(MixBridgeAutoMix
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
)

target_include_directories(MixBridgeAutoMix PRIVATE Source)

target_compile_definitions(MixBridgeAutoMix
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(MixBridgeAutoMix
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
