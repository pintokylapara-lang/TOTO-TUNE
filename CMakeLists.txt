cmake_minimum_required(VERSION 3.22)

project(TotoTune VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# macOS: binario universal (Intel + Apple Silicon)
if(APPLE)
    set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "Arquitecturas")
    set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "macOS mínimo")
endif()

option(TOTOTUNE_COPY_AFTER_BUILD "Copiar el plugin a la carpeta del sistema al compilar" OFF)

# ---- JUCE ------------------------------------------------------------------
# Para usar una copia local:  -DFETCHCONTENT_SOURCE_DIR_JUCE=/ruta/a/JUCE
include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        9.0.7
    GIT_SHALLOW    TRUE)
FetchContent_MakeAvailable(JUCE)

# ---- Plugin ----------------------------------------------------------------
# AU solo se genera en macOS; en Windows/Linux JUCE lo omite.
juce_add_plugin(TotoTune
    PRODUCT_NAME                  "Toto Tune"
    COMPANY_NAME                  "Toto"
    BUNDLE_ID                     "com.toto.tototune"
    PLUGIN_MANUFACTURER_CODE      Toto
    PLUGIN_CODE                   Ttun
    FORMATS                       VST3 AU Standalone
    IS_SYNTH                      FALSE
    NEEDS_MIDI_INPUT              FALSE
    NEEDS_MIDI_OUTPUT             FALSE
    IS_MIDI_EFFECT                FALSE
    VST3_CATEGORIES               Fx "Pitch Shift"
    AU_MAIN_TYPE                  kAudioUnitType_Effect
    MICROPHONE_PERMISSION_ENABLED TRUE
    MICROPHONE_PERMISSION_TEXT    "Toto Tune necesita el micrófono para procesar tu voz."
    COPY_PLUGIN_AFTER_BUILD       ${TOTOTUNE_COPY_AFTER_BUILD})

target_sources(TotoTune PRIVATE
    Source/PluginProcessor.cpp)

target_include_directories(TotoTune PRIVATE Source)

target_compile_definitions(TotoTune PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0                 # Se revisará en la Fase 3 (API externa en Linux)
    JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(TotoTune
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)
