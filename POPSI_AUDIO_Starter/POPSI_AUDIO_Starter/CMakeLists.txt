cmake_minimum_required(VERSION 3.22)
project(POPSI_AUDIO_BUNDLE VERSION 1.0.0)

include(FetchContent)
FetchContent_Declare(
  JUCE
  GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
  GIT_TAG 8.0.6
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

set(POPSI_PLUGINS
  "POPSI_EQ_PRO|PpsE|1|POPSI EQ PRO"
  "POPSI_COMP_PRO|PpsC|2|POPSI COMP PRO"
  "POPSI_VOCAL_PRO|PpsV|3|POPSI VOCAL PRO"
  "POPSI_TUBE_PRO|PpsT|4|POPSI TUBE PRO"
  "POPSI_SPACE_PRO|PpsS|5|POPSI SPACE PRO"
  "POPSI_ECHO_PRO|PpsD|6|POPSI ECHO PRO"
  "POPSI_MASTER_PRO|PpsM|7|POPSI MASTER PRO"
  "POPSI_CHANNEL_PRO|PpsH|8|POPSI CHANNEL PRO"
)

foreach(ENTRY IN LISTS POPSI_PLUGINS)
  string(REPLACE "|" ";" FIELDS "${ENTRY}")
  list(GET FIELDS 0 TARGET_NAME)
  list(GET FIELDS 1 PLUGIN_CODE)
  list(GET FIELDS 2 PLUGIN_KIND)
  list(GET FIELDS 3 PRODUCT_LABEL)

  juce_add_plugin(${TARGET_NAME}
    COMPANY_NAME "POPSI AUDIO"
    BUNDLE_ID "com.popsiaudio.${TARGET_NAME}"
    PLUGIN_MANUFACTURER_CODE Ppsa
    PLUGIN_CODE ${PLUGIN_CODE}
    FORMATS VST3
    PRODUCT_NAME "${PRODUCT_LABEL}"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE
  )

  target_sources(${TARGET_NAME} PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
  )
  target_compile_definitions(${TARGET_NAME} PRIVATE
    POPSI_PLUGIN_KIND=${PLUGIN_KIND}
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
  )
  target_link_libraries(${TARGET_NAME} PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
  )
endforeach()
