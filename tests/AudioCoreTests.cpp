#include "TestFramework.h"

#include "titan/audio_core/DspMath.h"
#include "titan/audio_core/SmoothedValue.h"

using namespace titan;

TITAN_TEST(midiNoteToFrequency_referencePitches)
{
    // A4 (MIDI 69) is 440 Hz by definition.
    CHECK_NEAR(audio_core::midiNoteToFrequency(69), 440.0, 1e-9);
    // One octave down / up halves / doubles the frequency.
    CHECK_NEAR(audio_core::midiNoteToFrequency(57), 220.0, 1e-9);
    CHECK_NEAR(audio_core::midiNoteToFrequency(81), 880.0, 1e-9);
    // A0 (MIDI 21) ≈ 27.5 Hz.
    CHECK_NEAR(audio_core::midiNoteToFrequency(21), 27.5, 1e-6);
}

TITAN_TEST(midiNoteToFrequency_alternateConcertPitch)
{
    CHECK_NEAR(audio_core::midiNoteToFrequency(69, 432.0), 432.0, 1e-9);
}

TITAN_TEST(smoothedValue_rampsLinearlyToTarget)
{
    audio_core::SmoothedValue sv;
    sv.reset(1000.0, 0.010); // 10 ms -> 10 samples at 1 kHz
    sv.setCurrentAndTarget(0.0f);
    sv.setTarget(1.0f);

    CHECK(sv.isSmoothing());

    float last = 0.0f;
    for (int i = 0; i < 10; ++i)
    {
        const float v = sv.getNextValue();
        CHECK(v >= last); // monotonically increasing
        last = v;
    }

    CHECK_NEAR(sv.getCurrentValue(), 1.0f, 1e-6);
    CHECK(!sv.isSmoothing());
    // Stays put once the ramp completes.
    CHECK_NEAR(sv.getNextValue(), 1.0f, 1e-6);
}

TITAN_TEST(smoothedValue_zeroRampIsInstant)
{
    audio_core::SmoothedValue sv;
    sv.reset(48000.0, 0.0);
    sv.setCurrentAndTarget(0.2f);
    sv.setTarget(0.9f);
    CHECK(!sv.isSmoothing());
    CHECK_NEAR(sv.getNextValue(), 0.9f, 1e-6);
}
