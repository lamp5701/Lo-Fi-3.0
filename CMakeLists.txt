cmake_minimum_required(VERSION 3.22)

project(LoFi VERSION 1.1.3)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(DEFINED JUCE_PATH AND EXISTS "${JUCE_PATH}/CMakeLists.txt")
    add_subdirectory("${JUCE_PATH}" "${CMAKE_BINARY_DIR}/JUCE")
else()
    include(FetchContent)
    FetchContent_Declare(
        JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.4
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(JUCE)
endif()

juce_add_plugin(LoFi
    COMPANY_NAME "M32 Producciones"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE M32P
    PLUGIN_CODE LoFi
    FORMATS VST3 Standalone
    PRODUCT_NAME "Lo Fi"
)

juce_generate_juce_header(LoFi)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Resources/bg_plate.png")
    set(RES_DIR "Resources")
else()
    set(RES_DIR ".")
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Source/PluginProcessor.cpp")
    set(SRC_DIR "Source")
else()
    set(SRC_DIR ".")
endif()

juce_add_binary_data(LoFiAssets
    SOURCES
        ${RES_DIR}/bg_plate.png
)

target_sources(LoFi
    PRIVATE
        ${SRC_DIR}/PluginProcessor.cpp
        ${SRC_DIR}/PluginEditor.cpp
)

target_compile_definitions(LoFi
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(LoFi
    PRIVATE
        LoFiAssets
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
