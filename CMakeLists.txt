cmake_minimum_required(VERSION 3.22)
project(INSTINCT VERSION 0.11.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(INSTINCT_BUILD_PLUGIN "Build JUCE VST3 and Standalone targets" ON)
include(CTest)
if(BUILD_TESTING)
    add_executable(InstinctDSPTests Tests/EngineTests.cpp)
    target_include_directories(InstinctDSPTests PRIVATE Source)
    add_test(NAME InstinctDSPTests COMMAND InstinctDSPTests)
endif()

if(INSTINCT_BUILD_PLUGIN)
    # Use an existing JUCE checkout if provided; otherwise fetch pinned release.
    set(JUCE_SOURCE_DIR "" CACHE PATH "Optional local JUCE source checkout")
    if(JUCE_SOURCE_DIR)
        add_subdirectory("${JUCE_SOURCE_DIR}" "${CMAKE_BINARY_DIR}/JUCE")
    else()
        include(FetchContent)
        FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.6 GIT_SHALLOW TRUE)
        FetchContent_MakeAvailable(JUCE)
    endif()
    juce_add_plugin(INSTINCT
        COMPANY_NAME "Instinct Audio"
        BUNDLE_ID "audio.instinct.synth"
        PLUGIN_MANUFACTURER_CODE InAu
        PLUGIN_CODE Ins1
        FORMATS VST3 Standalone
        PRODUCT_NAME "SEPPO"
        IS_SYNTH TRUE
        NEEDS_MIDI_INPUT TRUE
        NEEDS_MIDI_OUTPUT FALSE
        IS_MIDI_EFFECT FALSE
        EDITOR_WANTS_KEYBOARD_FOCUS FALSE
        VST3_CATEGORIES Instrument Synth
        COPY_PLUGIN_AFTER_BUILD FALSE)
    juce_add_binary_data(InstinctArt SOURCES Assets/seppo.jpg Assets/seppo_mouth.jpg)
    juce_generate_juce_header(INSTINCT)
    target_sources(INSTINCT PRIVATE Source/PluginProcessor.cpp Source/PluginEditor.cpp)
    target_compile_definitions(INSTINCT PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
    target_link_libraries(INSTINCT PRIVATE InstinctArt juce::juce_audio_utils juce::juce_audio_processors
        PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
endif()
