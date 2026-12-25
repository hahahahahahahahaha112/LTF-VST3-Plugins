cmake_minimum_required(VERSION 3.22)
project(LTF_AUDIO_PRO VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Unduh JUCE 8 otomatis (atau set variabel lingkungan JUCE_DIR ke folder JUCE lokal)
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

juce_add_plugin(LTF_AUDIO_PRO
    COMPANY_NAME "LTF Audio"
    BUNDLE_ID "com.ltfaudio.ltfaudiopro"
    PLUGIN_MANUFACTURER_CODE LtfA
    PLUGIN_CODE Lfp1
    FORMATS VST3 Standalone
    PRODUCT_NAME "LTF AUDIO PRO"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/Assets/logo.png"
    VST3_CATEGORIES Fx Dynamics EQ Mastering
)

# Source memakai #include <JuceHeader.h>, jadi header ini harus dibuat oleh CMake.
juce_generate_juce_header(LTF_AUDIO_PRO)

target_sources(LTF_AUDIO_PRO
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
)

target_include_directories(LTF_AUDIO_PRO PRIVATE Source)

target_compile_definitions(LTF_AUDIO_PRO
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(LTF_AUDIO_PRO
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
