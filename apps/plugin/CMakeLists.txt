# TITAN plugin target: builds VST3 + Standalone via JUCE.
#
# AU is macOS-only and AAX requires the proprietary Avid SDK; both are left for
# a later platform phase. The plugin is a thin bridge over the framework-
# independent engine libraries in engine/.
juce_add_plugin(TitanPlugin
    PRODUCT_NAME "TITAN"
    COMPANY_NAME "Starkvisionz"
    BUNDLE_ID "com.starkvisionz.titan"
    PLUGIN_MANUFACTURER_CODE "Strk"
    PLUGIN_CODE "Ttn1"
    FORMATS VST3 Standalone
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

target_sources(TitanPlugin PRIVATE
    src/PluginProcessor.cpp
    src/PluginEditor.cpp
)

target_compile_features(TitanPlugin PRIVATE cxx_std_20)

target_compile_definitions(TitanPlugin PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(TitanPlugin PRIVATE
    titan::voice_manager
    titan::oscillator_engines
    titan::modulation_system
    titan::audio_core
    juce::juce_audio_utils
    juce::juce_audio_processors
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
