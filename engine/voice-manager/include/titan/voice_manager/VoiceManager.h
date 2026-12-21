#pragma once

#include <array>
#include <cstdint>

#include "Voice.h"

namespace titan::voice_manager
{
/// Polyphonic voice allocator.
///
/// Holds a fixed, preallocated pool of voices (default 128, the spec's minimum
/// simultaneous-voice target, §2). Note-on picks a free voice or steals one;
/// note-off releases matching voices. Nothing here allocates on the audio
/// thread. Voice count is a compile-time template parameter so the pool is a
/// single contiguous array with no indirection.
template <std::size_t MaxVoices = 128>
class VoiceManagerT
{
public:
    static constexpr std::size_t kMaxVoices = MaxVoices;

    void prepare(double sampleRate) noexcept
    {
        sampleRate_ = sampleRate;
        nextStartOrder_ = 0;
        std::uint32_t seed = 0x9E3779B9u;
        for (auto& voice : voices_)
        {
            voice.prepare(sampleRate);
            voice.setWaveform(waveform_);
            voice.setEnvelopeParameters(envParams_);
            voice.setFilterCutoff(filterCutoff_);
            voice.setFilterResonance(filterResonance_);
            voice.setFilterMode(filterMode_);
            voice.setLfoRate(lfoRate_);
            voice.setLfoWaveform(lfoWaveform_);
            voice.setCutoffModDepthOctaves(cutoffModOctaves_);
            voice.setPitchModDepthSemitones(pitchModSemitones_);
            voice.setLfoSeed(seed); // distinct S&H stream per voice
            seed += 0x9E3779B9u;
        }
    }

    void setConcertPitch(double concertPitch) noexcept { concertPitch_ = concertPitch; }

    void setWaveform(oscillators::VirtualAnalogOscillator::Waveform waveform) noexcept
    {
        waveform_ = waveform;
        for (auto& voice : voices_)
            voice.setWaveform(waveform);
    }

    void setEnvelopeParameters(const modulation::AdsrEnvelope::Parameters& params) noexcept
    {
        envParams_ = params;
        for (auto& voice : voices_)
            voice.setEnvelopeParameters(params);
    }

    void setFilterCutoff(double cutoffHz) noexcept
    {
        filterCutoff_ = cutoffHz;
        for (auto& voice : voices_)
            voice.setFilterCutoff(cutoffHz);
    }

    void setFilterResonance(double resonance) noexcept
    {
        filterResonance_ = resonance;
        for (auto& voice : voices_)
            voice.setFilterResonance(resonance);
    }

    void setFilterMode(filters::StateVariableFilter::Mode mode) noexcept
    {
        filterMode_ = mode;
        for (auto& voice : voices_)
            voice.setFilterMode(mode);
    }

    void setLfoRate(double rateHz) noexcept
    {
        lfoRate_ = rateHz;
        for (auto& voice : voices_)
            voice.setLfoRate(rateHz);
    }

    void setLfoWaveform(modulation::Lfo::Waveform wf) noexcept
    {
        lfoWaveform_ = wf;
        for (auto& voice : voices_)
            voice.setLfoWaveform(wf);
    }

    void setCutoffModDepthOctaves(double octaves) noexcept
    {
        cutoffModOctaves_ = octaves;
        for (auto& voice : voices_)
            voice.setCutoffModDepthOctaves(octaves);
    }

    void setPitchModDepthSemitones(double semitones) noexcept
    {
        pitchModSemitones_ = semitones;
        for (auto& voice : voices_)
            voice.setPitchModDepthSemitones(semitones);
    }

    /// Start a note, allocating (or stealing) a voice. RT-safe.
    void noteOn(int midiNote, float velocity) noexcept
    {
        Voice& voice = voices_[chooseVoiceIndex()];
        voice.startNote(midiNote, velocity, concertPitch_, nextStartOrder_++);
    }

    /// Release every voice currently playing `midiNote`. RT-safe.
    void noteOff(int midiNote) noexcept
    {
        for (auto& voice : voices_)
            if (voice.isActive() && !voice.isReleasing() && voice.getMidiNote() == midiNote)
                voice.stopNote();
    }

    /// Immediately release all voices (e.g. host panic / all-notes-off).
    void allNotesOff() noexcept
    {
        for (auto& voice : voices_)
            if (voice.isActive())
                voice.stopNote();
    }

    /// Render the summed mono output of all voices into `buffer`.
    /// Caller is responsible for zeroing `buffer` first if needed.
    void renderAdding(float* buffer, int numSamples) noexcept
    {
        for (auto& voice : voices_)
            voice.renderAdding(buffer, numSamples);
    }

    [[nodiscard]] std::size_t countActiveVoices() const noexcept
    {
        std::size_t n = 0;
        for (const auto& voice : voices_)
            if (voice.isActive())
                ++n;
        return n;
    }

private:
    /// Free voice if one exists; otherwise steal. Preference order for stealing:
    /// a releasing voice (already fading), else the oldest-started voice.
    [[nodiscard]] std::size_t chooseVoiceIndex() noexcept
    {
        std::size_t freeIndex = kMaxVoices;
        std::size_t releasingIndex = kMaxVoices;
        std::size_t oldestIndex = 0;
        std::uint32_t oldestOrder = UINT32_MAX;

        for (std::size_t i = 0; i < kMaxVoices; ++i)
        {
            const Voice& voice = voices_[i];

            if (!voice.isActive())
            {
                freeIndex = i;
                break;
            }

            if (voice.isReleasing() && releasingIndex == kMaxVoices)
                releasingIndex = i;

            if (voice.getStartOrder() < oldestOrder)
            {
                oldestOrder = voice.getStartOrder();
                oldestIndex = i;
            }
        }

        if (freeIndex != kMaxVoices)
            return freeIndex;
        if (releasingIndex != kMaxVoices)
            return releasingIndex;
        return oldestIndex;
    }

    double sampleRate_   = 44100.0;
    double concertPitch_ = audio_core::kDefaultConcertPitch;
    std::uint32_t nextStartOrder_ = 0;

    oscillators::VirtualAnalogOscillator::Waveform waveform_ =
        oscillators::VirtualAnalogOscillator::Waveform::Saw;
    modulation::AdsrEnvelope::Parameters envParams_{};

    double filterCutoff_    = 20000.0;
    double filterResonance_ = 0.0;
    filters::StateVariableFilter::Mode filterMode_ =
        filters::StateVariableFilter::Mode::LowPass;

    double lfoRate_          = 1.0;
    double cutoffModOctaves_ = 0.0;
    double pitchModSemitones_ = 0.0;
    modulation::Lfo::Waveform lfoWaveform_ = modulation::Lfo::Waveform::Sine;

    std::array<Voice, MaxVoices> voices_{};
};

/// The default 128-voice manager used by the plugin.
using VoiceManager = VoiceManagerT<128>;
} // namespace titan::voice_manager
