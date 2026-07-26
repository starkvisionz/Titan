# TITAN — Architecture Decision Records

Short ADRs recording the significant, hard-to-reverse decisions taken for the
foundation. Each has a status and can be superseded by a later ADR.

---

## ADR-0001 — Framework: JUCE via CMake (Option 1)

**Status:** Accepted.

**Context.** The product plan (§5) weighs three options: JUCE with custom GPU
rendering, the raw Steinberg VST3 SDK, and JUCE + a web UI. It marks the JUCE
option as *preferred*.

**Decision.** Use **C++20 + JUCE + CMake**, with JUCE pulled via CMake
`FetchContent` (pinned tag) rather than a vendored submodule. Build **VST3 +
Standalone** first. AU/AAX and the custom GPU renderer are deferred to later
phases.

**Consequences.** JUCE gives cross-platform audio/plugin hosting, parameter
management (APVTS), and UI out of the box, so we build the differentiators
instead of plumbing. FetchContent keeps the tree small and the JUCE version
explicit. The trade-off is a dependency on JUCE's abstractions; we contain this
by keeping the DSP engine framework-independent (ADR-0003).

---

## ADR-0002 — Real-time-safety rules on the audio thread

**Status:** Accepted (enforced from day one).

**Context.** Requirement R-ENG-1/2. Audio glitches from allocation, locks, or
I/O on the audio thread are the most expensive class of bug to retrofit out of a
synth.

**Decision.** The audio thread never allocates, does file/network I/O, takes
blocking locks, touches the UI, accesses the database, or runs unbounded loops.
The foundation already models this: the voice pool is preallocated and fixed
size, the plugin's render scratch buffer is allocated in `prepareToPlay`, and
parameter changes are ramped with a lock-free `SmoothedValue`. UI/host → audio
communication that needs queues will use lock-free structures.

**Consequences.** Some designs are constrained (e.g. voice count is bounded and
stealing is required rather than unbounded allocation). This is the correct
trade for glitch-free audio and matches the spec.

---

## ADR-0003 — Framework-independent engine, thin plugin bridge

**Status:** Accepted.

**Context.** The plan's repository structure (§6.1) separates `engine/` from
`platform/` and `apps/`. We want the DSP to be testable without a plugin host
and reusable across the plugin, standalone, content tools, and future formats.

**Decision.** The `engine/` libraries are **pure C++20 with no JUCE
dependency**. Each is a static library exposing a small interface
(`IOscillator`, `IModulationSource`). `apps/plugin` is a thin JUCE bridge that
owns the engine and translates host/MIDI/parameter events into engine calls.

**Consequences.** Engine unit tests need no audio device or framework and run
anywhere with a C++20 compiler (see `tests/`). New synthesis engines and
modulation sources implement the existing interfaces, so the voice manager and
(future) routing graph treat them uniformly. Deviation from the plan's note to
"wrap juce::ADSR": we implemented a self-contained ADSR instead, to keep the
engine framework-free.

---

## ADR-0004 — Preset format: versioned JSON, forward-declared

**Status:** Accepted.

**Context.** Requirement R-ENG-3 lists everything a preset must eventually carry
(layers, oscillators, modulation graph, sequencing, dependencies, metadata,
versioning, integrity). Only a small subset is wired to code today.

**Decision.** Define a **versioned JSON** preset format now
([preset-format.md](../content/preset-schema/preset-format.md)). Every field the
spec requires is documented and reserved even where unimplemented; the code
reads/writes only the osc + envelope + metadata subset for this phase. A
top-level `formatVersion` gates forward/backward compatibility.

**Consequences.** Presets authored now remain loadable as the format grows.
Integrity validation (hashing) and binary/encrypted packaging (R-CNT-4) build on
top of this JSON core rather than replacing it.

---

## ADR-0005 — Triangle waveform is naive for now

**Status:** Accepted (temporary).

**Context.** Saw and square use PolyBLEP band-limiting. A first attempt at a
band-limited triangle by leaky-integrating the square produced incorrect,
frequency-dependent amplitude.

**Decision.** Ship a **naive triangle** (exactly bounded to [-1, 1]) for the
foundation. Its harmonics roll off at −12 dB/oct so aliasing is mild. Proper
PolyBLAMP band-limiting is tracked in the feature matrix as a Phase 2 item.

**Consequences.** Correct, bounded output now; a known, documented quality
refinement later, rather than a subtly broken oscillator shipped as "done".

---

## ADR-0006 — LFO modulation: control-rate updates, hard-wired routings first

**Status:** Accepted.

**Context.** The first modulation source beyond the amplitude envelope is a
per-voice LFO (R-MOD-6). Two questions: how often to recompute modulated
coefficients on the audio thread, and whether to build the generic 64-slot
modulation matrix (R-MOD-7) now.

**Decision.** The LFO advances every sample (cheap phase increment) but its
value is *applied* to destinations at a **control rate** (every 16 samples),
because recomputing filter/oscillator coefficients — `tan`, `pow` — per sample
per voice is needlessly expensive for a sub-audio modulator. Rather than the
full matrix, ship **two hard-wired routings** — LFO→cutoff (octaves) and
LFO→pitch (semitones/vibrato) — exposed as depth parameters. The generic matrix
stays a Phase 3 item.

**Consequences.** Musical modulation (filter wobble, vibrato) at negligible CPU
cost, retriggered per note. The control-rate granularity is inaudible for LFO
rates but would be too coarse for audio-rate modulation, which the future matrix
will handle per-sample where needed. The preset format already nests these under
a `modulation` object so they migrate cleanly into the matrix later.
