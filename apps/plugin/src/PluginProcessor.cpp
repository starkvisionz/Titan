#include "PluginProcessor.h"

#include "PluginEditor.h"

namespace titan::plugin
{
using Waveform = oscillators::VirtualAnalogOscillator::Waveform;

namespace
{
constexpr float kGainRampSeconds = 0.02f;

Waveform waveformFromChoice(int choice) noexcept
{
    switch (choice)
    {
        case 0:  return Waveform::Sine;
        case 1:  return Waveform::Saw;
        case 2:  return Waveform::Square;
        case 3:  return Waveform::Triangle;
        default: return Waveform::Saw;
    }
}

using FilterMode = filters::StateVariableFilter::Mode;

FilterMode filterModeFromChoice(int choice) noexcept
{
    switch (choice)
    {
        case 0:  return FilterMode::LowPass;
        case 1:  return FilterMode::HighPass;
        case 2:  return FilterMode::BandPass;
        case 3:  return FilterMode::Notch;
        default: return FilterMode::LowPass;
    }
}

using LfoWave = modulation::Lfo::Waveform;

LfoWave lfoWaveFromChoice(int choice) noexcept
{
    switch (choice)
    {
        case 0:  return LfoWave::Sine;
        case 1:  return LfoWave::Triangle;
        case 2:  return LfoWave::Saw;
        case 3:  return LfoWave::Square;
        case 4:  return LfoWave::SampleHold;
        default: return LfoWave::Sine;
    }
}
} // namespace

TitanAudioProcessor::TitanAudioProcessor()
    : juce::AudioProcessor(BusesProperties().withOutput("Output",
                                                        juce::AudioChannelSet::stereo(),
                                                        true)),
      apvts_(*this, nullptr, "TITAN", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout TitanAudioProcessor::createParameterLayout()
{
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<AudioParameterChoice>(
        ParameterID{kParamWaveform, 1}, "Waveform",
        StringArray{"Sine", "Saw", "Square", "Triangle"}, 1));

    const auto secondsRange = NormalisableRange<float>(0.001f, 5.0f, 0.0f, 0.3f);
    layout.add(std::make_unique<AudioParameterFloat>(
        ParameterID{kParamAttack, 1}, "Attack", secondsRange, 0.01f));
    layout.add(std::make_unique<AudioParameterFloat>(
        ParameterID{kParamDecay, 1}, "Decay", secondsRange, 0.10f));
    layout.add(std::make_unique<AudioParameterFloat>(
        ParameterID{kParamSustain, 1}, "Sustain",
        NormalisableRange<float>(0.0f, 1.0f, 0.0f), 0.80f));
    layout.add(std::make_unique<AudioParameterFloat>(
        ParameterID{kParamRelease, 1}, "Release", secondsRange, 0.20f));

    layout.add(std::make_unique<AudioParameterChoice>(
        ParameterID{kParamFilterType, 1}, "Filter Type",
        StringArray{"Low Pass", "High Pass", "Band Pass", "Notch"}, 0));
    // Cutoff 20 Hz .. 20 kHz on a logarithmic taper.
    layout.add(std::make_unique<AudioParameterFloat>(
        ParameterID{kParamCutoff, 1}, "Cutoff",
        NormalisableRange<float>(20.0f, 20000.0f, 0.0f, 0.25f), 20000.0f));
    layout.add(std::make_unique<AudioParameterFloat>(
        ParameterID{kParamResonance, 1}, "Resonance",
        NormalisableRange<float>(0.0f, 1.0f, 0.0f), 0.0f));

    layout.add(std::make_unique<AudioParameterChoice>(
        ParameterID{kParamLfoWave, 1}, "LFO Wave",
        StringArray{"Sine", "Triangle", "Saw", "Square", "S&H"}, 0));
    // LFO rate 0.01 .. 20 Hz on a logarithmic taper.
    layout.add(std::make_unique<AudioParameterFloat>(
        ParameterID{kParamLfoRate, 1}, "LFO Rate",
        NormalisableRange<float>(0.01f, 20.0f, 0.0f, 0.3f), 2.0f));
    // LFO -> cutoff depth, in octaves (bipolar swing around the base cutoff).
    layout.add(std::make_unique<AudioParameterFloat>(
        ParameterID{kParamLfoCutoff, 1}, "LFO>Cutoff",
        NormalisableRange<float>(0.0f, 4.0f, 0.0f), 0.0f));
    // LFO -> pitch depth, in semitones (vibrato).
    layout.add(std::make_unique<AudioParameterFloat>(
        ParameterID{kParamLfoPitch, 1}, "LFO>Pitch",
        NormalisableRange<float>(0.0f, 12.0f, 0.0f), 0.0f));

    layout.add(std::make_unique<AudioParameterFloat>(
        ParameterID{kParamGain, 1}, "Master Gain",
        NormalisableRange<float>(0.0f, 1.0f, 0.0f), 0.7f));

    return layout;
}

void TitanAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    voiceManager_.prepare(sampleRate);
    gainSmoother_.reset(sampleRate, kGainRampSeconds);
    gainSmoother_.setCurrentAndTarget(
        apvts_.getRawParameterValue(kParamGain)->load());

    // Preallocate the mono render scratch buffer so processBlock never allocates.
    renderBuffer_.setSize(1, samplesPerBlock, false, false, true);

    pushParametersToEngine();
}

bool TitanAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto& out = layouts.getMainOutputChannelSet();
    return out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo();
}

void TitanAudioProcessor::pushParametersToEngine()
{
    const int waveformChoice =
        static_cast<int>(apvts_.getRawParameterValue(kParamWaveform)->load());
    voiceManager_.setWaveform(waveformFromChoice(waveformChoice));

    modulation::AdsrEnvelope::Parameters env;
    env.attackSeconds  = apvts_.getRawParameterValue(kParamAttack)->load();
    env.decaySeconds   = apvts_.getRawParameterValue(kParamDecay)->load();
    env.sustainLevel   = apvts_.getRawParameterValue(kParamSustain)->load();
    env.releaseSeconds = apvts_.getRawParameterValue(kParamRelease)->load();
    voiceManager_.setEnvelopeParameters(env);

    const int filterChoice =
        static_cast<int>(apvts_.getRawParameterValue(kParamFilterType)->load());
    voiceManager_.setFilterMode(filterModeFromChoice(filterChoice));
    voiceManager_.setFilterCutoff(apvts_.getRawParameterValue(kParamCutoff)->load());
    voiceManager_.setFilterResonance(apvts_.getRawParameterValue(kParamResonance)->load());

    const int lfoChoice =
        static_cast<int>(apvts_.getRawParameterValue(kParamLfoWave)->load());
    voiceManager_.setLfoWaveform(lfoWaveFromChoice(lfoChoice));
    voiceManager_.setLfoRate(apvts_.getRawParameterValue(kParamLfoRate)->load());
    voiceManager_.setCutoffModDepthOctaves(apvts_.getRawParameterValue(kParamLfoCutoff)->load());
    voiceManager_.setPitchModDepthSemitones(apvts_.getRawParameterValue(kParamLfoPitch)->load());
}

void TitanAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                       juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    const int numSamples = buffer.getNumSamples();

    // Apply the latest UI/host parameters to the engine (cheap, no allocation).
    pushParametersToEngine();
    gainSmoother_.setTarget(apvts_.getRawParameterValue(kParamGain)->load());

    // Route MIDI to the voice manager. Sample-accurate note timing within a
    // block is a later refinement; for the foundation we apply events up front.
    for (const auto metadata : midiMessages)
    {
        const auto msg = metadata.getMessage();
        if (msg.isNoteOn())
            voiceManager_.noteOn(msg.getNoteNumber(), msg.getFloatVelocity());
        else if (msg.isNoteOff())
            voiceManager_.noteOff(msg.getNoteNumber());
        else if (msg.isAllNotesOff() || msg.isAllSoundOff())
            voiceManager_.allNotesOff();
    }

    // Render voices into the preallocated mono scratch buffer.
    float* mono = renderBuffer_.getWritePointer(0);
    juce::FloatVectorOperations::clear(mono, numSamples);
    voiceManager_.renderAdding(mono, numSamples);

    // Apply smoothed master gain and fan out to all output channels.
    for (int i = 0; i < numSamples; ++i)
        mono[i] *= gainSmoother_.getNextValue();

    const int numOutChannels = buffer.getNumChannels();
    for (int ch = 0; ch < numOutChannels; ++ch)
        buffer.copyFrom(ch, 0, mono, numSamples);
}

juce::AudioProcessorEditor* TitanAudioProcessor::createEditor()
{
    return new TitanAudioProcessorEditor(*this);
}

void TitanAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    if (auto state = apvts_.copyState(); state.isValid())
    {
        const std::unique_ptr<juce::XmlElement> xml(state.createXml());
        copyXmlToBinary(*xml, destData);
    }
}

void TitanAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (const std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes)); xml != nullptr)
        if (xml->hasTagName(apvts_.state.getType()))
            apvts_.replaceState(juce::ValueTree::fromXml(*xml));
}
} // namespace titan::plugin

// The plugin entry point JUCE's VST3/Standalone wrappers call.
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new titan::plugin::TitanAudioProcessor();
}
