#include "TestFramework.h"

#include "titan/modulation/AdsrEnvelope.h"

using namespace titan;
using Stage = modulation::AdsrEnvelope::Stage;

TITAN_TEST(envelope_idleUntilNoteOn)
{
    modulation::AdsrEnvelope env;
    env.prepare(48000.0);
    CHECK(!env.isActive());
    CHECK(env.getStage() == Stage::Idle);
    CHECK_NEAR(env.getNextValue(), 0.0f, 1e-9);
}

TITAN_TEST(envelope_progressesThroughStagesToSustain)
{
    modulation::AdsrEnvelope env;
    env.prepare(48000.0);

    modulation::AdsrEnvelope::Parameters p;
    p.attackSeconds  = 0.001f;
    p.decaySeconds   = 0.001f;
    p.sustainLevel   = 0.5f;
    p.releaseSeconds = 0.001f;
    env.setParameters(p);

    env.noteOn();
    CHECK(env.isActive());
    CHECK(env.getStage() == Stage::Attack);

    // Run long enough to reach sustain (a few ms at 48 kHz).
    for (int i = 0; i < 480; ++i)
        (void) env.getNextValue();

    CHECK(env.getStage() == Stage::Sustain);
    CHECK_NEAR(env.getNextValue(), 0.5f, 1e-3);
}

TITAN_TEST(envelope_releaseReturnsToIdle)
{
    modulation::AdsrEnvelope env;
    env.prepare(48000.0);

    modulation::AdsrEnvelope::Parameters p;
    p.attackSeconds  = 0.001f;
    p.decaySeconds   = 0.001f;
    p.sustainLevel   = 0.8f;
    p.releaseSeconds = 0.001f;
    env.setParameters(p);

    env.noteOn();
    for (int i = 0; i < 480; ++i)
        (void) env.getNextValue();
    CHECK(env.getStage() == Stage::Sustain);

    env.noteOff();
    CHECK(env.getStage() == Stage::Release);

    for (int i = 0; i < 480; ++i)
        (void) env.getNextValue();

    CHECK(env.getStage() == Stage::Idle);
    CHECK(!env.isActive());
}

TITAN_TEST(envelope_attackPeaksAtOne)
{
    modulation::AdsrEnvelope env;
    env.prepare(48000.0);

    modulation::AdsrEnvelope::Parameters p;
    p.attackSeconds  = 0.005f;
    p.decaySeconds   = 1.0f; // slow decay so we can observe the peak
    p.sustainLevel   = 0.0f;
    p.releaseSeconds = 0.01f;
    env.setParameters(p);

    env.noteOn();
    float peak = 0.0f;
    for (int i = 0; i < 480; ++i) // ~10 ms, covers the 5 ms attack
        peak = std::max(peak, env.getNextValue());

    CHECK_NEAR(peak, 1.0f, 1e-2);
}
