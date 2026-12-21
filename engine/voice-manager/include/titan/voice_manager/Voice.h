#pragma once

#include <cstdint>

#include "titan/audio_core/DspMath.h"
#include "titan/filters/StateVariableFilter.h"
#include "titan/modulation/AdsrEnvelope.h"
#include "titan/modulation/Lfo.h"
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
        lfo_.prepare(sampleRate);
    }

    void setWaveform(oscillators::VirtualAnalogOscillator::Waveform waveform) noexcept
    {
        oscillator_.setWaveform(waveform);
    }

    void setEnvelopeParameters(const modulation::AdsrEnvelope::Parameters& params) noexcept
    {
        envelope_.setParameters(params);
    }

    /// Sets the *base* (unmodulated) cutoff. The LFO modulates around this.
    void setFilterCutoff(double cutoffHz) noexcept
    {
        baseCutoffHz_ = cutoffHz;
        filter_.setCutoff(cutoffHz);
    }
    void setFilterResonance(double resonance) noexcept { filter_.setResonance(resonance); }
    void setFilterMode(filters::StateVariableFilter::Mode mode) noexcept { filter_.setMode(mode); }

    void setLfoRate(double rateHz) noexcept { lfo_.setRate(rateHz); }
    void setLfoWaveform(modulation::Lfo::Waveform wf) noexcept { lfo_.setWaveform(wf); }
    void setLfoSeed(std::uint32_t seed) noexcept { lfo_.setSeed(seed); }

    /// Depth of LFO -> filter cutoff modulation, in octaves (bipolar).
    void setCutoffModDepthOctaves(double octaves) noexcept { cutoffModOctaves_ = octaves; }
    /// Depth of LFO -> pitch modulation, in semitones (bipolar) — i.e. vibrato.
    void setPitchModDepthSemitones(double semitones) noexcept { pitchModSemitones_ = semitones; }

    /// Start a note. `concertPitch` allows global tuning to be applied.
    void startNote(int midiNote, float velocity, double concertPitch,
                   std::uint32_t startOrder) noexcept
    {
        midiNote_ = midiNote;
        velocity_ = audio_core::clamp(velocity, 0.0f, 1.0f);
        startOrder_ = startOrder;
        baseFrequencyHz_ = audio_core::midiNoteToFrequency(midiNote, concertPitch);
        oscillator_.setFrequency(baseFrequencyHz_);
        oscillator_.reset();
        filter_.reset();
        filter_.setCutoff(baseCutoffHz_);
        lfo_.reset(); // retrigger the LFO per note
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
            // Advance the LFO every sample (cheap) but apply its modulation at a
            // control rate (every kModBlock samples) so we recompute filter/osc
            // coefficients infrequently — the LFO is sub-audio so this is
            // inaudible and keeps the hot path cheap.
            const float lfo = lfo_.getNextValue();
            if ((i % kModBlock) == 0)
                applyModulation(lfo);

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
    /// Control-rate for modulation coefficient updates, in samples.
    static constexpr int kModBlock = 16;

    /// Apply the current LFO value to modulated destinations. RT-safe.
    void applyModulation(float lfo) noexcept
    {
        if (cutoffModOctaves_ != 0.0)
        {
            const double cutoff = baseCutoffHz_ * std::pow(2.0, lfo * cutoffModOctaves_);
            filter_.setCutoff(cutoff);
        }
        if (pitchModSemitones_ != 0.0)
        {
            const double freq = baseFrequencyHz_ * std::pow(2.0, lfo * pitchModSemitones_ / 12.0);
            oscillator_.setFrequency(freq);
        }
    }

    double sampleRate_ = 44100.0;
    int    midiNote_   = -1;
    float  velocity_   = 0.0f;
    std::uint32_t startOrder_ = 0;

    double baseCutoffHz_      = 20000.0;
    double baseFrequencyHz_   = 440.0;
    double cutoffModOctaves_  = 0.0;
    double pitchModSemitones_ = 0.0;

    oscillators::VirtualAnalogOscillator oscillator_;
    filters::StateVariableFilter         filter_;
    modulation::AdsrEnvelope             envelope_;
    modulation::Lfo                      lfo_;
};
} // namespace titan::voice_manager
