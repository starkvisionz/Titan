#pragma once

#include <cmath>
#include <cstdint>

#include "IModulationSource.h"

namespace titan::modulation
{
/// Low-frequency oscillator modulation source (R-MOD-6).
///
/// Free-running, bipolar output in [-1, 1]. Waveforms: sine, triangle, saw,
/// square, and sample-and-hold (stepped random). Real-time safe: after
/// prepare(), no method allocates, locks, or does I/O.
class Lfo final : public IModulationSource
{
public:
    enum class Waveform
    {
        Sine,
        Triangle,
        Saw,
        Square,
        SampleHold
    };

    void prepare(double sampleRate) override
    {
        sampleRate_ = sampleRate > 0.0 ? sampleRate : 44100.0;
        updateIncrement();
        reset();
    }

    void setRate(double rateHz) noexcept
    {
        rateHz_ = rateHz < 0.0 ? 0.0 : rateHz;
        updateIncrement();
    }

    void setWaveform(Waveform waveform) noexcept { waveform_ = waveform; }
    [[nodiscard]] Waveform getWaveform() const noexcept { return waveform_; }

    /// Seed the sample-and-hold RNG so per-voice LFOs can differ. RT-safe.
    void setSeed(std::uint32_t seed) noexcept { rngState_ = seed != 0 ? seed : 1u; }

    /// Retrigger: restart the phase and re-roll the held random value.
    void reset() noexcept
    {
        phase_ = 0.0;
        sampleHoldValue_ = nextRandomBipolar();
    }

    [[nodiscard]] float getNextValue() override
    {
        const float value = evaluate();

        phase_ += increment_;
        if (phase_ >= 1.0)
        {
            phase_ -= 1.0;
            sampleHoldValue_ = nextRandomBipolar(); // step on each cycle
        }
        return value;
    }

    /// LFOs run continuously, so they are always an active modulation source.
    [[nodiscard]] bool isActive() const override { return true; }

private:
    static constexpr double kTwoPi = 6.28318530717958647692;

    void updateIncrement() noexcept
    {
        increment_ = rateHz_ / sampleRate_;
        if (increment_ < 0.0)
            increment_ = 0.0;
    }

    [[nodiscard]] float evaluate() const noexcept
    {
        switch (waveform_)
        {
            case Waveform::Sine:
                return static_cast<float>(std::sin(phase_ * kTwoPi));
            case Waveform::Triangle:
                return static_cast<float>(1.0 - 4.0 * std::fabs(phase_ - 0.5));
            case Waveform::Saw:
                return static_cast<float>(2.0 * phase_ - 1.0);
            case Waveform::Square:
                return phase_ < 0.5 ? 1.0f : -1.0f;
            case Waveform::SampleHold:
                return sampleHoldValue_;
        }
        return 0.0f;
    }

    /// Deterministic LCG -> value in [-1, 1]. No global RNG, no allocation.
    [[nodiscard]] float nextRandomBipolar() noexcept
    {
        rngState_ = rngState_ * 1664525u + 1013904223u;
        return (static_cast<float>(rngState_ >> 8) / 8388608.0f) - 1.0f;
    }

    double sampleRate_ = 44100.0;
    double rateHz_     = 1.0;
    double phase_      = 0.0;
    double increment_  = 1.0 / 44100.0;

    Waveform      waveform_        = Waveform::Sine;
    float         sampleHoldValue_ = 0.0f;
    std::uint32_t rngState_        = 0x1234567u;
};
} // namespace titan::modulation
