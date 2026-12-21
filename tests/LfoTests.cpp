#include "TestFramework.h"

#include <cmath>

#include "titan/modulation/Lfo.h"

using namespace titan;
using Waveform = modulation::Lfo::Waveform;

namespace
{
modulation::Lfo makeLfo(Waveform wf, double rate, double sr = 48000.0)
{
    modulation::Lfo lfo;
    lfo.prepare(sr);
    lfo.setWaveform(wf);
    lfo.setRate(rate);
    lfo.reset();
    return lfo;
}
} // namespace

TITAN_TEST(lfo_outputIsBipolarAndBounded)
{
    for (auto wf : {Waveform::Sine, Waveform::Triangle, Waveform::Saw,
                    Waveform::Square, Waveform::SampleHold})
    {
        auto lfo = makeLfo(wf, 5.0);
        for (int i = 0; i < 48000; ++i)
        {
            const float v = lfo.getNextValue();
            CHECK(v >= -1.0001f && v <= 1.0001f);
        }
    }
    // Always an active source.
    auto lfo = makeLfo(Waveform::Sine, 1.0);
    CHECK(lfo.isActive());
}

TITAN_TEST(lfo_sineCompletesOneCycleAtRate)
{
    const double sr = 48000.0;
    const double rate = 2.0; // Hz
    auto lfo = makeLfo(Waveform::Sine, rate, sr);

    // Starts near 0 (sin(0)); a quarter cycle later it should be near +1.
    const int quarter = static_cast<int>(sr / rate / 4.0);
    float v = 0.0f;
    for (int i = 0; i < quarter; ++i)
        v = lfo.getNextValue();
    CHECK_NEAR(v, 1.0f, 0.02f);
}

TITAN_TEST(lfo_zeroRateHoldsPhase)
{
    auto lfo = makeLfo(Waveform::Saw, 0.0);
    const float first = lfo.getNextValue();
    for (int i = 0; i < 1000; ++i)
    {
        const float v = lfo.getNextValue();
        CHECK_NEAR(v, first, 1e-6f); // no advance at 0 Hz
    }
}

TITAN_TEST(lfo_resetRetriggersPhase)
{
    auto lfo = makeLfo(Waveform::Saw, 3.0);
    const float first = lfo.getNextValue(); // saw at phase 0 => -1
    for (int i = 0; i < 500; ++i)
        (void) lfo.getNextValue();
    lfo.reset();
    const float afterReset = lfo.getNextValue();
    CHECK_NEAR(first, afterReset, 1e-6f);
}

TITAN_TEST(lfo_sampleHoldStepsAreConstantWithinCycle)
{
    const double sr = 48000.0;
    const double rate = 4.0;
    auto lfo = makeLfo(Waveform::SampleHold, rate, sr);

    const int cycle = static_cast<int>(sr / rate);
    const float held = lfo.getNextValue();
    // The value must stay constant through the rest of the cycle.
    for (int i = 1; i < cycle - 1; ++i)
        CHECK_NEAR(lfo.getNextValue(), held, 1e-6f);
}
