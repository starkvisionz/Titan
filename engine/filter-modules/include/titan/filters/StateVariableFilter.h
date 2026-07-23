#pragma once

#include <cmath>

#include "IFilter.h"

namespace titan::filters
{
/// Topology-preserving-transform (TPT) state-variable filter, after Andrew
/// Simper's (Cytomic) design. Numerically stable across the full frequency
/// range and cheap enough to run per-voice.
///
/// A single sample yields low-, band-, high-pass, and notch outputs
/// simultaneously; `setMode` selects which one `processSample` returns.
/// Real-time safe: after prepare(), no method allocates, locks, or does I/O.
class StateVariableFilter final : public IFilter
{
public:
    enum class Mode
    {
        LowPass,
        HighPass,
        BandPass,
        Notch
    };

    void prepare(double sampleRate) override
    {
        sampleRate_ = sampleRate > 0.0 ? sampleRate : 44100.0;
        reset();
        updateCoefficients();
    }

    /// Cutoff in Hz. Clamped to a safe range below Nyquist. RT-safe.
    void setCutoff(double cutoffHz) noexcept
    {
        cutoffHz_ = cutoffHz;
        updateCoefficients();
    }

    /// Resonance in [0, 1]; 1 approaches self-oscillation. RT-safe.
    void setResonance(double resonance) noexcept
    {
        resonance_ = resonance < 0.0 ? 0.0 : (resonance > 1.0 ? 1.0 : resonance);
        updateCoefficients();
    }

    void setMode(Mode mode) noexcept { mode_ = mode; }
    [[nodiscard]] Mode getMode() const noexcept { return mode_; }

    void reset() override
    {
        ic1eq_ = 0.0;
        ic2eq_ = 0.0;
    }

    [[nodiscard]] float processSample(float input) override
    {
        const double v0 = static_cast<double>(input);
        const double v3 = v0 - ic2eq_;
        const double v1 = a1_ * ic1eq_ + a2_ * v3;
        const double v2 = ic2eq_ + a2_ * ic1eq_ + a3_ * v3;

        // Update integrator states (trapezoidal).
        ic1eq_ = 2.0 * v1 - ic1eq_;
        ic2eq_ = 2.0 * v2 - ic2eq_;

        double out = 0.0;
        switch (mode_)
        {
            case Mode::LowPass:  out = v2; break;
            case Mode::BandPass: out = v1; break;
            case Mode::HighPass: out = v0 - k_ * v1 - v2; break;
            case Mode::Notch:    out = v0 - k_ * v1; break;
        }
        return static_cast<float>(out);
    }

private:
    void updateCoefficients() noexcept
    {
        // Keep cutoff strictly inside (0, Nyquist) for a well-defined tan().
        const double nyquist = 0.5 * sampleRate_;
        const double fc = cutoffHz_ < 1.0 ? 1.0 : (cutoffHz_ > nyquist * 0.99 ? nyquist * 0.99 : cutoffHz_);

        const double g = std::tan(kPi * fc / sampleRate_);
        // Map resonance [0,1] -> damping k [2, ~0]. Higher resonance = lower k.
        k_ = 2.0 - 1.99 * resonance_;

        a1_ = 1.0 / (1.0 + g * (g + k_));
        a2_ = g * a1_;
        a3_ = g * a2_;
    }

    static constexpr double kPi = 3.14159265358979323846;

    double sampleRate_ = 44100.0;
    double cutoffHz_   = 1000.0;
    double resonance_  = 0.0;

    // Coefficients.
    double k_  = 2.0;
    double a1_ = 0.0;
    double a2_ = 0.0;
    double a3_ = 0.0;

    // Integrator state.
    double ic1eq_ = 0.0;
    double ic2eq_ = 0.0;

    Mode mode_ = Mode::LowPass;
};
} // namespace titan::filters
