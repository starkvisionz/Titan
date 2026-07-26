#pragma once

#include <cmath>

#include "IOscillator.h"

namespace titan::oscillators
{
/// Band-limited virtual-analog oscillator.
///
/// Saw and square are anti-aliased with PolyBLEP (polynomial band-limited step),
/// which suppresses the harsh aliasing a naive discontinuous ramp/pulse would
/// produce. Sine is computed directly. Triangle currently uses a naive form —
/// its harmonics already roll off at -12 dB/oct so aliasing is mild; PolyBLAMP
/// band-limiting for the triangle is a later refinement (tracked in the feature
/// matrix).
///
/// Real-time safe: after prepare(), no method allocates, locks, or does I/O.
class VirtualAnalogOscillator final : public IOscillator
{
public:
    enum class Waveform
    {
        Sine,
        Saw,
        Square,
        Triangle
    };

    void prepare(double sampleRate) override
    {
        sampleRate_ = sampleRate > 0.0 ? sampleRate : 44100.0;
        reset();
        updatePhaseIncrement();
    }

    void setFrequency(double frequencyHz) override
    {
        frequencyHz_ = frequencyHz;
        updatePhaseIncrement();
    }

    void setWaveform(Waveform waveform) noexcept { waveform_ = waveform; }
    [[nodiscard]] Waveform getWaveform() const noexcept { return waveform_; }

    void reset() override
    {
        phase_ = 0.0;
    }

    [[nodiscard]] float processSample() override
    {
        const double t = phase_; // normalised phase in [0, 1)
        float sample = 0.0f;

        switch (waveform_)
        {
            case Waveform::Sine:
                sample = static_cast<float>(std::sin(t * kTwoPiLocal));
                break;

            case Waveform::Saw:
                // Naive saw in [-1, 1] minus the PolyBLEP correction at the wrap.
                sample = static_cast<float>((2.0 * t - 1.0) - polyBlep(t));
                break;

            case Waveform::Square:
                sample = static_cast<float>(square());
                break;

            case Waveform::Triangle:
                // Naive triangle, exactly bounded to [-1, 1]: rises from -1 at
                // phase 0 to +1 at phase 0.5, then back down.
                sample = static_cast<float>(1.0 - 4.0 * std::fabs(t - 0.5));
                break;
        }

        phase_ += phaseIncrement_;
        if (phase_ >= 1.0)
            phase_ -= 1.0;

        return sample;
    }

private:
    static constexpr double kTwoPiLocal = 6.28318530717958647692;

    void updatePhaseIncrement() noexcept
    {
        phaseIncrement_ = frequencyHz_ / sampleRate_;
        // Guard against absurd values keeping the phase from wrapping.
        if (phaseIncrement_ < 0.0)
            phaseIncrement_ = 0.0;
        if (phaseIncrement_ > 0.5)
            phaseIncrement_ = 0.5;
    }

    /// PolyBLEP residual for the discontinuity at phase wrap (0/1 boundary).
    [[nodiscard]] double polyBlep(double t) const noexcept
    {
        const double dt = phaseIncrement_;
        if (dt <= 0.0)
            return 0.0;

        if (t < dt) // just after a discontinuity
        {
            const double x = t / dt;
            return x + x - x * x - 1.0;
        }
        if (t > 1.0 - dt) // just before the next discontinuity
        {
            const double x = (t - 1.0) / dt;
            return x * x + x + x + 1.0;
        }
        return 0.0;
    }

    /// Band-limited square via two PolyBLEP-corrected edges half a cycle apart.
    [[nodiscard]] double square() const noexcept
    {
        double value = phase_ < 0.5 ? 1.0 : -1.0;
        value += polyBlep(phase_);
        double t2 = phase_ + 0.5;
        if (t2 >= 1.0)
            t2 -= 1.0;
        value -= polyBlep(t2);
        return value;
    }

    double   sampleRate_     = 44100.0;
    double   frequencyHz_    = 440.0;
    double   phase_          = 0.0;
    double   phaseIncrement_ = 440.0 / 44100.0;
    Waveform waveform_       = Waveform::Saw;
};
} // namespace titan::oscillators
