#include "TestFramework.h"

#include <cmath>
#include <vector>

#include "titan/voice_manager/VoiceManager.h"

using namespace titan;

namespace
{
modulation::AdsrEnvelope::Parameters fastEnv()
{
    modulation::AdsrEnvelope::Parameters p;
    p.attackSeconds  = 0.001f;
    p.decaySeconds   = 0.001f;
    p.sustainLevel   = 0.8f;
    p.releaseSeconds = 0.005f;
    return p;
}

float renderPeak(voice_manager::VoiceManagerT<8>& vm, int numSamples)
{
    std::vector<float> buf(static_cast<std::size_t>(numSamples), 0.0f);
    vm.renderAdding(buf.data(), numSamples);
    float peak = 0.0f;
    for (float s : buf)
        peak = std::max(peak, std::fabs(s));
    return peak;
}
} // namespace

TITAN_TEST(voiceManager_noteOnProducesSound)
{
    voice_manager::VoiceManagerT<8> vm;
    vm.prepare(48000.0);
    vm.setEnvelopeParameters(fastEnv());

    CHECK(vm.countActiveVoices() == 0);
    CHECK_NEAR(renderPeak(vm, 256), 0.0f, 1e-6);

    vm.noteOn(60, 1.0f);
    CHECK(vm.countActiveVoices() == 1);
    CHECK(renderPeak(vm, 256) > 0.01f);
}

TITAN_TEST(voiceManager_noteOffReleasesVoice)
{
    voice_manager::VoiceManagerT<8> vm;
    vm.prepare(48000.0);
    vm.setEnvelopeParameters(fastEnv());

    vm.noteOn(64, 1.0f);
    CHECK(vm.countActiveVoices() == 1);

    vm.noteOff(64);
    // Still active during the release tail...
    renderPeak(vm, 32);
    // ...but after enough samples the release completes and the voice frees.
    renderPeak(vm, 2048);
    CHECK(vm.countActiveVoices() == 0);
}

TITAN_TEST(voiceManager_polyphonyAllocatesDistinctVoices)
{
    voice_manager::VoiceManagerT<8> vm;
    vm.prepare(48000.0);
    vm.setEnvelopeParameters(fastEnv());

    vm.noteOn(60, 1.0f);
    vm.noteOn(64, 1.0f);
    vm.noteOn(67, 1.0f);
    CHECK(vm.countActiveVoices() == 3);
}

TITAN_TEST(voiceManager_stealsWhenPoolExhausted)
{
    voice_manager::VoiceManagerT<4> vm;
    vm.prepare(48000.0);
    vm.setEnvelopeParameters(fastEnv());

    // Play more notes than the pool holds; active count must never exceed the
    // pool size (stealing keeps it bounded and allocation-free).
    for (int note = 60; note < 72; ++note)
        vm.noteOn(note, 1.0f);

    CHECK(vm.countActiveVoices() <= 4);
    CHECK(vm.countActiveVoices() == 4);
}

TITAN_TEST(voiceManager_lfoPitchModulationChangesOutput)
{
    // Render the same note twice: once dry, once with a strong LFO->pitch
    // (vibrato) routing. The buffers must differ, proving modulation is wired.
    auto renderNote = [](double pitchDepthSemis) {
        voice_manager::VoiceManagerT<8> vm;
        vm.prepare(48000.0);
        vm.setEnvelopeParameters(fastEnv());
        vm.setLfoWaveform(modulation::Lfo::Waveform::Sine);
        vm.setLfoRate(6.0);
        vm.setPitchModDepthSemitones(pitchDepthSemis);
        vm.noteOn(60, 1.0f);
        std::vector<float> buf(2048, 0.0f);
        vm.renderAdding(buf.data(), 2048);
        return buf;
    };

    const std::vector<float> dry = renderNote(0.0);
    const std::vector<float> wet = renderNote(2.0);

    double diff = 0.0;
    for (std::size_t i = 0; i < dry.size(); ++i)
        diff += std::fabs(dry[i] - wet[i]);
    CHECK(diff > 1.0); // clearly different signals
}

TITAN_TEST(voiceManager_allNotesOffClears)
{
    voice_manager::VoiceManagerT<8> vm;
    vm.prepare(48000.0);
    vm.setEnvelopeParameters(fastEnv());

    vm.noteOn(60, 1.0f);
    vm.noteOn(62, 1.0f);
    vm.allNotesOff();

    std::vector<float> buf(4096, 0.0f);
    vm.renderAdding(buf.data(), 4096);
    CHECK(vm.countActiveVoices() == 0);
}
