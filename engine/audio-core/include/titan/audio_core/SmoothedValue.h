#pragma once

#include "DspMath.h"

namespace titan::audio_core
{
/// Real-time-safe linear parameter smoother.
///
/// Per the spec (§6.2) the audio thread must not allocate or block. Parameter
/// changes coming from the UI/host are ramped over a fixed time so we never get
/// zipper noise, and every operation here is O(1) and allocation-free.
class SmoothedValue
{
public:
    SmoothedValue() = default;

    /// Prepare the smoother. `rampSeconds` is the time to glide to a new target.
    void reset(double sampleRate, double rampSeconds) noexcept
    {
        sampleRate_ = sampleRate > 0.0 ? sampleRate : 44100.0;
        rampSeconds_ = rampSeconds < 0.0 ? 0.0 : rampSeconds;
        rampLengthSamples_ = static_cast<int>(rampSeconds_ * sampleRate_);
        countdown_ = 0;
        step_ = 0.0f;
    }

    /// Jump immediately to a value with no ramp (e.g. on prepareToPlay).
    void setCurrentAndTarget(float value) noexcept
    {
        current_ = target_ = value;
        countdown_ = 0;
        step_ = 0.0f;
    }

    /// Set a new target; the value ramps toward it over the configured time.
    void setTarget(float newTarget) noexcept
    {
        if (newTarget == target_)
            return;

        target_ = newTarget;

        if (rampLengthSamples_ <= 0)
        {
            current_ = target_;
            countdown_ = 0;
            return;
        }

        countdown_ = rampLengthSamples_;
        step_ = (target_ - current_) / static_cast<float>(rampLengthSamples_);
    }

    /// Advance one sample and return the smoothed value.
    [[nodiscard]] float getNextValue() noexcept
    {
        if (countdown_ <= 0)
            return current_;

        current_ += step_;
        if (--countdown_ == 0)
            current_ = target_;

        return current_;
    }

    [[nodiscard]] float getCurrentValue() const noexcept { return current_; }
    [[nodiscard]] float getTargetValue() const noexcept  { return target_; }
    [[nodiscard]] bool  isSmoothing() const noexcept     { return countdown_ > 0; }

private:
    double sampleRate_        = 44100.0;
    double rampSeconds_       = 0.0;
    int    rampLengthSamples_ = 0;
    int    countdown_         = 0;
    float  current_           = 0.0f;
    float  target_            = 0.0f;
    float  step_              = 0.0f;
};
} // namespace titan::audio_core
