#pragma once

namespace titan::oscillators
{
/// Common contract for every synthesis engine (§3.1 lists 10 target engines:
/// multisample, virtual-analog, wavetable, granular, additive, FM, spectral,
/// physical-modeling, noise, live-input). Only VirtualAnalogOscillator is
/// implemented in this foundation; the rest will implement this same interface
/// so the VoiceManager and routing graph treat them uniformly.
class IOscillator
{
public:
    virtual ~IOscillator() = default;

    /// Called before rendering starts (allocation is allowed here, not in
    /// process()). Must fully reset internal state.
    virtual void prepare(double sampleRate) = 0;

    /// Set the oscillator frequency in Hz. Real-time safe.
    virtual void setFrequency(double frequencyHz) = 0;

    /// Reset phase/state without reallocating (e.g. on note-on). RT-safe.
    virtual void reset() = 0;

    /// Produce and return the next mono sample in [-1, 1]. RT-safe, no
    /// allocation, no locking, no I/O.
    [[nodiscard]] virtual float processSample() = 0;
};
} // namespace titan::oscillators
