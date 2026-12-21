#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

#include "titan/audio_core/SmoothedValue.h"
#include "titan/filters/StateVariableFilter.h"
#include "titan/modulation/Lfo.h"
#include "titan/oscillators/VirtualAnalogOscillator.h"
#include "titan/voice_manager/VoiceManager.h"

namespace titan::plugin
{
/// TITAN plugin audio processor.
///
/// This is the thin JUCE bridge over the framework-independent engine: it owns a
/// VoiceManager, exposes the first host-automatable parameters via an
/// AudioProcessorValueTreeState, and drives the engine from processBlock. The
/// processBlock path is allocation-free per the real-time rules (§6.2).
class TitanAudioProcessor final : public juce::AudioProcessor
{
public:
    TitanAudioProcessor();
    ~TitanAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "TITAN"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getValueTreeState() { return apvts_; }

    // Parameter identifiers, shared with the editor.
    static constexpr const char* kParamWaveform   = "waveform";
    static constexpr const char* kParamAttack     = "attack";
    static constexpr const char* kParamDecay      = "decay";
    static constexpr const char* kParamSustain    = "sustain";
    static constexpr const char* kParamRelease    = "release";
    static constexpr const char* kParamGain       = "gain";
    static constexpr const char* kParamFilterType = "filterType";
    static constexpr const char* kParamCutoff     = "cutoff";
    static constexpr const char* kParamResonance  = "resonance";
    static constexpr const char* kParamLfoWave    = "lfoWave";
    static constexpr const char* kParamLfoRate    = "lfoRate";
    static constexpr const char* kParamLfoCutoff  = "lfoToCutoff";
    static constexpr const char* kParamLfoPitch   = "lfoToPitch";

private:
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    void pushParametersToEngine();

    juce::AudioProcessorValueTreeState apvts_;
    voice_manager::VoiceManager        voiceManager_;
    audio_core::SmoothedValue          gainSmoother_;
    juce::AudioBuffer<float>           renderBuffer_; // preallocated mono scratch

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TitanAudioProcessor)
};
} // namespace titan::plugin
