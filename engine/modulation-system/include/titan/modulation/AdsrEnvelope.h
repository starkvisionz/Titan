#pragma once

#include "IModulationSource.h"

namespace titan::modulation
{
/// Classic Attack-Decay-Sustain-Release envelope, unipolar output in [0, 1].
///
/// Implemented as a pure-C++ modulation source (no framework dependency) so it
/// can be unit-tested in isolation and reused by any engine module. Stages use
/// per-sample linear ramps; times are configured in seconds.
class AdsrEnvelope final : public IModulationSource
{
public:
    struct Parameters
    {
        float attackSeconds  = 0.01f;
        float decaySeconds   = 0.10f;
        float sustainLevel   = 0.80f; // [0, 1]
        float releaseSeconds = 0.20f;
    };

    enum class Stage
    {
        Idle,
        Attack,
        Decay,
        Sustain,
        Release
    };

    void prepare(double sampleRate) override
    {
        sampleRate_ = sampleRate > 0.0 ? sampleRate : 44100.0;
        reset();
        recalculateRates();
    }

    void setParameters(const Parameters& params) noexcept
    {
        params_ = params;
        recalculateRates();
    }

    [[nodiscard]] const Parameters& getParameters() const noexcept { return params_; }
    [[nodiscard]] Stage getStage() const noexcept { return stage_; }

    void reset() noexcept
    {
        stage_ = Stage::Idle;
        level_ = 0.0f;
    }

    /// Begin the envelope from the attack stage.
    void noteOn() noexcept
    {
        stage_ = Stage::Attack;
    }

    /// Enter the release stage from wherever we currently are.
    void noteOff() noexcept
    {
        if (stage_ != Stage::Idle)
            stage_ = Stage::Release;
    }

    [[nodiscard]] float getNextValue() override
    {
        switch (stage_)
        {
            case Stage::Idle:
                return 0.0f;

            case Stage::Attack:
                level_ += attackRate_;
                if (level_ >= 1.0f)
                {
                    level_ = 1.0f;
                    stage_ = Stage::Decay;
                }
                break;

            case Stage::Decay:
                level_ -= decayRate_;
                if (level_ <= params_.sustainLevel)
                {
                    level_ = params_.sustainLevel;
                    stage_ = Stage::Sustain;
                }
                break;

            case Stage::Sustain:
                level_ = params_.sustainLevel;
                break;

            case Stage::Release:
                level_ -= releaseRate_;
                if (level_ <= 0.0f)
                {
                    level_ = 0.0f;
                    stage_ = Stage::Idle;
                }
                break;
        }

        return level_;
    }

    [[nodiscard]] bool isActive() const override { return stage_ != Stage::Idle; }

private:
    void recalculateRates() noexcept
    {
        attackRate_  = rateFor(params_.attackSeconds, 1.0f);
        decayRate_   = rateFor(params_.decaySeconds, 1.0f - params_.sustainLevel);
        releaseRate_ = rateFor(params_.releaseSeconds, params_.sustainLevel > 0.0f ? params_.sustainLevel : 1.0f);
    }

    /// Per-sample increment to traverse `distance` over `seconds`.
    [[nodiscard]] float rateFor(float seconds, float distance) const noexcept
    {
        const double samples = static_cast<double>(seconds) * sampleRate_;
        if (samples <= 1.0)
            return distance <= 0.0f ? 1.0f : distance; // effectively instant
        return static_cast<float>(distance / samples);
    }

    double     sampleRate_  = 44100.0;
    Parameters params_{};
    Stage      stage_       = Stage::Idle;
    float      level_       = 0.0f;
    float      attackRate_  = 1.0f;
    float      decayRate_   = 1.0f;
    float      releaseRate_ = 1.0f;
};
} // namespace titan::modulation
