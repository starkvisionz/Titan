#pragma once

namespace titan::modulation
{
/// Contract for anything that can drive the modulation matrix (§3.3): envelopes,
/// LFOs, random sources, step sequencers, envelope followers, MIDI sources, etc.
/// Only AdsrEnvelope is implemented in this foundation; the 64-slot matrix and
/// the remaining sources are later phases, but they will share this interface so
/// a destination can subscribe to any source uniformly.
class IModulationSource
{
public:
    virtual ~IModulationSource() = default;

    virtual void prepare(double sampleRate) = 0;

    /// Advance one sample and return the current modulation value.
    /// Convention: unipolar sources return [0, 1], bipolar return [-1, 1].
    [[nodiscard]] virtual float getNextValue() = 0;

    /// True while the source is still producing meaningful output (used by the
    /// voice manager to decide when a voice has finished and can be recycled).
    [[nodiscard]] virtual bool isActive() const = 0;
};
} // namespace titan::modulation
