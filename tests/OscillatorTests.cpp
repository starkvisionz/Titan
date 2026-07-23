#include "TestFramework.h"

#include <cmath>

#include "titan/oscillators/VirtualAnalogOscillator.h"

using namespace titan;
using Waveform = oscillators::VirtualAnalogOscillator::Waveform;

namespace
{
oscillators::VirtualAnalogOscillator makeOsc(Waveform wf, double freq, double sr = 48000.0)
{
    oscillators::VirtualAnalogOscillator osc;
    osc.prepare(sr);
    osc.setWaveform(wf);
    osc.setFrequency(freq);
    osc.reset();
    return osc;
}
} // namespace

TITAN_TEST(oscillator_outputStaysBounded)
{
    for (auto wf : {Waveform::Sine, Waveform::Saw, Waveform::Square, Waveform::Triangle})
    {
        auto osc = makeOsc(wf, 440.0);
        for (int i = 0; i < 48000; ++i)
        {
            const float s = osc.processSample();
            // PolyBLEP can slightly overshoot ±1 at the correction; allow margin.
            CHECK(s <= 1.5f && s >= -1.5f);
        }
    }
}

TITAN_TEST(oscillator_sineApproximatesReference)
{
    const double sr = 48000.0;
    const double freq = 100.0;
    auto osc = makeOsc(Waveform::Sine, freq, sr);

    double maxErr = 0.0;
    const int samples = static_cast<int>(sr / freq); // one period
    for (int i = 0; i < samples; ++i)
    {
        const double expected = std::sin(2.0 * M_PI * freq * i / sr);
        const double got = osc.processSample();
        maxErr = std::max(maxErr, std::fabs(expected - got));
    }
    CHECK(maxErr < 1e-3);
}

TITAN_TEST(oscillator_sawHasZeroDcOverPeriod)
{
    const double sr = 48000.0;
    const double freq = 200.0;
    auto osc = makeOsc(Waveform::Saw, freq, sr);

    // Average over several whole periods should be close to zero DC.
    const int periods = 20;
    const int samples = static_cast<int>(periods * sr / freq);
    double sum = 0.0;
    for (int i = 0; i < samples; ++i)
        sum += osc.processSample();
    CHECK_NEAR(sum / samples, 0.0, 0.05);
}

TITAN_TEST(oscillator_resetReturnsToStart)
{
    auto osc = makeOsc(Waveform::Saw, 440.0);
    const float first = osc.processSample();
    for (int i = 0; i < 100; ++i)
        (void) osc.processSample();
    osc.reset();
    const float afterReset = osc.processSample();
    CHECK_NEAR(first, afterReset, 1e-6);
}
