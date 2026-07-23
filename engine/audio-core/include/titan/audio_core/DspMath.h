#pragma once

#include <cmath>

namespace titan::audio_core
{
/// Core DSP constants and helpers shared across every engine module.
///
/// This header is intentionally free of any framework dependency (no JUCE) so
/// that the engine can be unit-tested without an audio device or plugin host.

inline constexpr double kPi     = 3.14159265358979323846;
inline constexpr double kTwoPi  = 2.0 * kPi;

/// Reference tuning for A4 (MIDI note 69), in Hz. Configurable per-preset later.
inline constexpr double kDefaultConcertPitch = 440.0;

/// Convert a (possibly fractional) MIDI note number to a frequency in Hz using
/// equal temperament. Fractional notes support pitch bend / glide / detune.
[[nodiscard]] inline double midiNoteToFrequency(double midiNote,
                                                double concertPitch = kDefaultConcertPitch) noexcept
{
    return concertPitch * std::pow(2.0, (midiNote - 69.0) / 12.0);
}

/// Clamp helper (std::clamp requires <algorithm>; this keeps the hot path lean).
template <typename T>
[[nodiscard]] inline T clamp(T value, T lo, T hi) noexcept
{
    return value < lo ? lo : (value > hi ? hi : value);
}
} // namespace titan::audio_core
