# Filter Modules

**Status: partial — one filter implemented.**

Per-voice/per-layer filters (requirement R-SYN-8). Pure C++20, framework-
independent, real-time safe.

Implemented:
- **`StateVariableFilter`** — a topology-preserving-transform (TPT / Cytomic)
  state-variable filter with low-pass, high-pass, band-pass, and notch modes,
  configurable cutoff and resonance. Stable across the frequency range and cheap
  enough to run per voice. Implements the `IFilter` interface.

Planned (later phases): ladder filter, comb/formant filters, per-layer serial/
parallel filter routing, filter drive/saturation.

All filters implement `titan::filters::IFilter` so the voice signal path and the
future routing graph can host any of them interchangeably. See
[`documentation/feature-matrix.md`](../../documentation/feature-matrix.md) for status.
