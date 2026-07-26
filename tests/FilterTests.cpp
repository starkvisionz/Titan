#include "TestFramework.h"

#include <cmath>
#include <cstdint>

#include "titan/filters/StateVariableFilter.h"

using namespace titan;
using Mode = filters::StateVariableFilter::Mode;

namespace
{
filters::StateVariableFilter makeFilter(Mode mode, double cutoff, double reso, double sr = 48000.0)
{
    filters::StateVariableFilter f;
    f.prepare(sr);
    f.setMode(mode);
    f.setCutoff(cutoff);
    f.setResonance(reso);
    f.reset();
    return f;
}
} // namespace

TITAN_TEST(filter_lowPassPassesDc)
{
    auto f = makeFilter(Mode::LowPass, 1000.0, 0.0);
    float out = 0.0f;
    for (int i = 0; i < 4000; ++i) // let it settle
        out = f.processSample(1.0f);
    // A low-pass has unity gain at DC.
    CHECK_NEAR(out, 1.0f, 1e-3);
}

TITAN_TEST(filter_highPassBlocksDc)
{
    auto f = makeFilter(Mode::HighPass, 1000.0, 0.0);
    float out = 0.0f;
    for (int i = 0; i < 4000; ++i)
        out = f.processSample(1.0f);
    // A high-pass rejects DC.
    CHECK_NEAR(out, 0.0f, 1e-3);
}

TITAN_TEST(filter_lowPassRejectsNyquist)
{
    auto f = makeFilter(Mode::LowPass, 500.0, 0.0);
    // Full-scale Nyquist input: alternating +1 / -1.
    float maxAbs = 0.0f;
    for (int i = 0; i < 4000; ++i)
    {
        const float in = (i % 2 == 0) ? 1.0f : -1.0f;
        const float out = f.processSample(in);
        if (i > 2000) // measure after settling
            maxAbs = std::max(maxAbs, std::fabs(out));
    }
    // A 500 Hz low-pass should crush a 24 kHz tone almost entirely.
    CHECK(maxAbs < 0.05f);
}

TITAN_TEST(filter_stableAcrossParameterRange)
{
    // Deterministic pseudo-noise via a small LCG (no Math.random dependency).
    const double cutoffs[] = {40.0, 500.0, 5000.0, 19000.0};
    const double resos[]   = {0.0, 0.5, 0.9, 1.0};

    for (double cutoff : cutoffs)
    {
        for (double reso : resos)
        {
            for (Mode mode : {Mode::LowPass, Mode::HighPass, Mode::BandPass, Mode::Notch})
            {
                auto f = makeFilter(mode, cutoff, reso);
                std::uint32_t state = 0x12345678u;
                for (int i = 0; i < 4000; ++i)
                {
                    state = state * 1664525u + 1013904223u;
                    const float in = (static_cast<float>(state >> 8) / 8388608.0f) - 1.0f; // ~[-1,1]
                    const float out = f.processSample(in);
                    // Finiteness is the true stability property and must hold at
                    // every resonance, including near self-oscillation.
                    CHECK(std::isfinite(out));
                    // Below high resonance, output must also stay bounded. Near
                    // self-oscillation (reso ~1) the ~40 dB resonant peak makes a
                    // tight magnitude bound meaningless, so we only assert
                    // finiteness there.
                    if (reso < 0.95)
                        CHECK(std::fabs(out) < 25.0f);
                }
            }
        }
    }
}

TITAN_TEST(filter_resetClearsState)
{
    auto f = makeFilter(Mode::LowPass, 800.0, 0.7);
    for (int i = 0; i < 500; ++i)
        (void) f.processSample(1.0f);
    f.reset();
    // First sample after reset with zero input should be ~zero (state cleared).
    const float out = f.processSample(0.0f);
    CHECK_NEAR(out, 0.0f, 1e-6);
}
