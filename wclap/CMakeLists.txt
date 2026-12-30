# Cocoa Delay as a WCLAP. See docs/iplug2.md in circuit-forge.
cmake_minimum_required(VERSION 3.25)
project(cocoa-delay VERSION 1.0.1 LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CIRCUIT_FORGE "${CMAKE_CURRENT_LIST_DIR}/../../circuit-forge" CACHE PATH "circuit-forge checkout")

set(ROOT "${CMAKE_CURRENT_LIST_DIR}/..")
set(PLUGIN "${ROOT}/source")
set(CIRCUIT_FORGE_IPLUG "${ROOT}/iPlug2")
include("${CIRCUIT_FORGE}/cmake/circuit-forge-iplug.cmake")

add_executable(cocoa_delay "${PLUGIN}/CocoaDelay.cpp" "${PLUGIN}/Filter.cpp" "${PLUGIN}/Knob.cpp" "${PLUGIN}/Presets.cpp" "${PLUGIN}/StatefulDrive.cpp")
set(BUNDLE "${CMAKE_BINARY_DIR}/cocoa-delay.wclap")
if(EMSCRIPTEN)
    file(GLOB resources "${PLUGIN}/resources/img/*.png")
    circuit_forge_iplug_editor(cocoa_delay BUNDLE "${BUNDLE}" INFO "${CMAKE_CURRENT_LIST_DIR}"
        RESOURCES ${resources} "${CIRCUIT_FORGE_IPLUG}/Examples/IPlugEffect/resources/fonts/Roboto-Regular.ttf")
else()
    circuit_forge_iplug_module(cocoa_delay BUNDLE "${BUNDLE}" INFO "${CMAKE_CURRENT_LIST_DIR}")
    target_compile_definitions(cocoa_delay PRIVATE CLAP_FEATURES=CLAP_PLUGIN_FEATURE_AUDIO_EFFECT,CLAP_PLUGIN_FEATURE_DELAY,CLAP_PLUGIN_FEATURE_STEREO
        CLAP_DESCRIPTION="A warm, lively delay with drift, ducking, panning, filters and drive")
endif()
