cmake_minimum_required(VERSION 3.22)
project(UniMPE VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set JUCE_DIR to your JUCE checkout, or provide it with -DJUCE_DIR=...
if(DEFINED JUCE_DIR)
    add_subdirectory(${JUCE_DIR} JUCE)
else()
    message(FATAL_ERROR "Set JUCE_DIR to your JUCE folder, e.g. -DJUCE_DIR=C:/JUCE")
endif()

juce_add_plugin(UniMPE
    COMPANY_NAME "Mxzen"
    BUNDLE_ID "com.mxzen.unimpe"
    PLUGIN_MANUFACTURER_CODE Mxzn
    PLUGIN_CODE UnMp
    FORMATS VST3
    PRODUCT_NAME "UniMPE"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(UniMPE)

target_sources(UniMPE PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/MPEEngine.h
    Source/NoteModel.h
)

target_compile_definitions(UniMPE PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(UniMPE PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_processors
    juce::juce_gui_extra
    PUBLIC juce::juce_recommended_config_flags
           juce::juce_recommended_lto_flags
           juce::juce_recommended_warning_flags
)
