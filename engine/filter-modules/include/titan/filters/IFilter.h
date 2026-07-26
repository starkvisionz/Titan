#pragma once

namespace titan::filters
{
/// Common contract for filter modules (R-SYN-8). The foundation ships one
/// implementation (StateVariableFilter); ladder and other multimode filters
/// will implement the same interface so the voice signal path and (future)
/// routing graph can host any of them interchangeably.
class IFilter
{
public:
    virtual ~IFilter() = default;

    virtual void prepare(double sampleRate) = 0;

    /// Reset internal state without reallocating (e.g. on note-on). RT-safe.
    virtual void reset() = 0;

    /// Process one mono sample. RT-safe: no allocation, locking, or I/O.
    [[nodiscard]] virtual float processSample(float input) = 0;
};
} // namespace titan::filters
