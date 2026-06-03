cmake_minimum_required(VERSION 3.22)

# Project version
set(PROJECT_VERSION 1.0.0)

# Project name and version
project(AngelicReverseDelay VERSION ${PROJECT_VERSION})

# Export compile commands for IDE support
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(JUCE)

# If JUCE is installed system-wide, uncomment this instead:
# find_package(JUCE CONFIG REQUIRED)

# Plugin formats to build
set(PLUGIN_FORMATS VST3 Standalone)

option(COPY_PLUGIN_AFTER_BUILD "Copy plugin to standard location after building" TRUE)

# Add the plugin target
juce_add_plugin(${PROJECT_NAME}
    # Plugin metadata
    COMPANY_NAME "COMP"   
    IS_SYNTH FALSE                   
    NEEDS_MIDI_INPUT FALSE           
    NEEDS_MIDI_OUTPUT FALSE          
    IS_MIDI_EFFECT FALSE             
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD ${COPY_PLUGIN_AFTER_BUILD}
    
    # Plugin identification codes (must be unique)
    PLUGIN_MANUFACTURER_CODE Angl                     # Four-character manufacturer code
    PLUGIN_CODE Arde                                  # Four-character plugin code
    
    # Plugin formats
    FORMATS ${PLUGIN_FORMATS}
    
    PRODUCT_NAME ${PROJECT_NAME}
    
    # VST3 category
    VST3_CATEGORIES Delay Fx
    
    # AU category (for macOS)
    AU_MAIN_TYPE kAudioUnitType_Effect
)

juce_add_binary_data(AngelicReverseDelayData
    SOURCES
        assets/bg.png
)

# Generate JuceHeader.h for all selected modules
juce_generate_juce_header(${PROJECT_NAME})

# Add source files
target_sources(${PROJECT_NAME}
    PRIVATE
        Source/LookAndFeel.h
        Source/PluginProcessor.cpp
        Source/PluginProcessor.h
        Source/PluginEditor.cpp
        Source/PluginEditor.h
)

# Preprocessor definitions
target_compile_definitions(${PROJECT_NAME}
    PUBLIC
        # JUCE options
        JUCE_WEB_BROWSER=0                            # Disable web browser
        JUCE_USE_CURL=0                               # Disable CURL
        JUCE_VST3_CAN_REPLACE_VST2=0                  # Don't replace VST2
        JUCE_STRICT_REFCOUNTEDPOINTER=1               # Enable strict ref-counted pointer
        
        # Debug options (only in Debug builds)
        $<$<CONFIG:Debug>:JUCE_ENABLE_ALLOCATION_HOOKS=1>
)

# Link JUCE modules
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        AngelicReverseDelayData
        # JUCE modules used in this project
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_plugin_client
        juce::juce_audio_processors
        juce::juce_audio_utils
        juce::juce_core
        juce::juce_data_structures
        juce::juce_dsp
        juce::juce_events
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
    PUBLIC
        # Recommended flags
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# Set C++ compiler warnings
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()

# macOS specific settings
if(APPLE)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY ""
        XCODE_ATTRIBUTE_CODE_SIGNING_REQUIRED NO
    )
endif()