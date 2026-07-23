#pragma once

#include <cstdint>

#include "titan/audio_core/DspMath.h"
#include "titan/filters/StateVariableFilter.h"
#include "titan/modulation/AdsrEnvelope.h"
#include "titan/oscillators/VirtualAnalogOscillator.h"

namespace titan::voice_manager
{
/// A single synthesiser voice: one oscillator shaped by one amplitude envelope.
///
/// A Voice owns its DSP objects by value so the whole VoiceManager pool is one
/// contiguous, preallocated block — no per-note allocation on the audio thread
/// (§6.2). This is deliberately a "grow me" structure: later phases add more
/// oscillators, a filter, and per-voice modulation here.
class Voice
{
public:
    void prepare(double sampleRate) noexcept
    {
        sampleRate_ = sampleRate;
        oscillator_.prepare(sampleRate);
        filter_.prepare(sampleRate);
        envelope_.prepare(sampleRate);
    }

    void setWaveform(oscillators::VirtualAnalogOscillator::Waveform waveform) noexcept
    {
        oscillator_.setWaveform(waveform);
    }

    void setEnvelopeParameters(const modulation::AdsrEnvelope::Parameters& params) noexcept
    {
        envelope_.setParameters(params);
    }

    void setFilterCutoff(double cutoffHz) noexcept { filter_.setCutoff(cutoffHz); }
    void setFilterResonance(double resonance) noexcept { filter_.setResonance(resonance); }
    void setFilterMode(filters::StateVariableFilter::Mode mode) noexcept { filter_.setMode(mode); }

    /// Start a note. `concertPitch` allows global tuning to be applied.
    void startNote(int midiNote, float velocity, double concertPitch,
                   std::uint32_t startOrder) noexcept
    {
        midiNote_ = midiNote;
        velocity_ = audio_core::clamp(velocity, 0.0f, 1.0f);
        startOrder_ = startOrder;
        oscillator_.setFrequency(audio_core::midiNoteToFrequency(midiNote, concertPitch));
        oscillator_.reset();
        filter_.reset();
        envelope_.reset();
        envelope_.noteOn();
    }

    /// Release the note; the voice keeps sounding through the release tail.
    void stopNote() noexcept
    {
        envelope_.noteOff();
    }

    /// Add this voice's mono output into `buffer` for `numSamples` samples.
    /// Real-time safe: no allocation, no locking, no I/O.
    void renderAdding(float* buffer, int numSamples) noexcept
    {
        if (!isActive())
            return;

        for (int i = 0; i < numSamples; ++i)
        {
            const float env = envelope_.getNextValue();
            const float osc = oscillator_.processSample();
            const float filtered = filter_.processSample(osc);
            buffer[i] += filtered * env * velocity_;
        }
    }

    [[nodiscard]] bool isActive() const noexcept { return envelope_.isActive(); }
    [[nodiscard]] int  getMidiNote() const noexcept { return midiNote_; }
    [[nodiscard]] std::uint32_t getStartOrder() const noexcept { return startOrder_; }

    /// True once the note has been released (used to prefer stealing these).
    [[nodiscard]] bool isReleasing() const noexcept
    {
        return envelope_.getStage() == modulation::AdsrEnvelope::Stage::Release;
    }

private:
    double sampleRate_ = 44100.0;
    int    midiNote_   = -1;
    float  velocity_   = 0.0f;
    std::uint32_t startOrder_ = 0;

    oscillators::VirtualAnalogOscillator oscillator_;
    filters::StateVariableFilter         filter_;
    modulation::AdsrEnvelope             envelope_;
};
} // namespace titan::voice_manager
