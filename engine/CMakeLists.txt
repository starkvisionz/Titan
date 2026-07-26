# Engine modules. Only the modules with implemented code are added as build
# targets. The remaining directories (sampler-engine, granular-engine,
# wavetable-engine, physical-modeling-engine, sequencing-system,
# effects-modules, spatial-audio) are placeholders for later phases and each
# carries a README describing its eventual responsibility.
add_subdirectory(audio-core)
add_subdirectory(oscillator-engines)
add_subdirectory(modulation-system)
add_subdirectory(filter-modules)
add_subdirectory(voice-manager)
