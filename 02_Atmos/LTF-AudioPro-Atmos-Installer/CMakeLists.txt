cmake_minimum_required(VERSION 3.22)
project(LTFAudioProVST3 VERSION 1.0.0)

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

# Nama produk dibuat "LTF AUDIO PRO ATMOS" supaya tidak menimpa plugin "LTF AUDIO PRO" (channel strip)
# di folder VST3 yang sama.
juce_add_plugin(LTFAudioPro
    COMPANY_NAME "LTF Audio"
    BUNDLE_ID "com.ltfaudio.ltfaudioproatmos"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    PLUGIN_MANUFACTURER_CODE LTFA
    PLUGIN_CODE LADM
    FORMATS VST3 Standalone
    PRODUCT_NAME "LTF AUDIO PRO ATMOS"
    COPY_PLUGIN_AFTER_BUILD TRUE
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/Assets/logo.png"
    VST3_CATEGORIES "Spatial" "Fx" "Tools"
)

juce_generate_juce_header(LTFAudioPro)

target_sources(LTFAudioPro PRIVATE
    Source/PluginProcessor.h
    Source/PluginProcessor.cpp
    Source/PluginEditor.h
    Source/PluginEditor.cpp
)

target_compile_features(LTFAudioPro PRIVATE cxx_std_17)

target_include_directories(LTFAudioPro PRIVATE Source)

target_compile_definitions(LTFAudioPro PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(LTFAudioPro
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
)
