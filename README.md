# TITAN

TITAN is a next-generation hybrid VST3 software instrument — multisample
playback, virtual-analog / wavetable / granular / spectral / physical-modeling
synthesis, deep modulation and sequencing, and a realistic hardware-style
interface. The long-term product vision is captured in
[`documentation/requirements-spec.md`](documentation/requirements-spec.md).

> **Status: foundation (Phase 0 + first slice of Phase 1).**
> This repository currently contains a real, compiling foundation — the module
> structure, a JUCE/CMake build, and a minimal but working synthesiser (one
> anti-aliased oscillator + ADSR envelope through a real-time-safe 128-voice
> manager). The vast majority of the product described in the spec is
> **planned, not yet built** — see the
> [feature matrix](documentation/feature-matrix.md) for exactly what is done vs.
> planned, mapped to the roadmap.

## What works today

- **Engine** (`engine/`, pure C++20, no framework dependency):
  - `audio-core` — DSP math, RT-safe parameter smoothing.
  - `oscillator-engines` — PolyBLEP band-limited virtual-analog oscillator
    (sine / saw / square / triangle).
  - `modulation-system` — ADSR envelope and a per-voice LFO
    (sine / triangle / saw / square / sample-and-hold).
  - `filter-modules` — TPT state-variable filter (low/high/band-pass, notch)
    with cutoff and resonance.
  - `voice-manager` — 128-voice preallocated polyphonic pool with voice
    stealing; allocation-free render path (osc → filter → amp envelope), with
    the LFO routed to filter cutoff and pitch (vibrato).
- **Plugin** (`apps/plugin/`) — a JUCE `AudioProcessor` (VST3 + Standalone) that
  bridges the engine to a host, with host-automatable parameters (waveform,
  ADSR, master gain) and DAW session state recall.
- **Tests** (`tests/`) — dependency-free unit tests for the engine DSP/logic.

## Repository layout

The tree follows the architecture in the product spec (§6.1). Directories
without code yet contain a `README.md` describing their eventual scope.

```
apps/         plugin (built), standalone, content-manager, expansion-builder
engine/       audio-core, voice-manager, oscillator-engines, sampler-engine,
              granular-engine, wavetable-engine, physical-modeling-engine,
              filter-modules, modulation-system, sequencing-system,
              effects-modules, spatial-audio
interface/    component-system, gpu-renderer, instrument-view,
              accessibility-view, visualization
content/      preset-schema, database, package-format, encryption
platform/     vst3, au, aax, windows, macos
tests/        engine unit tests
tools/        developer tooling
documentation/ requirements, feature matrix, architecture decisions
```

## Building

Requires CMake ≥ 3.22 and a C++20 compiler.

### Engine + tests only (no JUCE, no network)

Fast, self-contained — good for CI and for working on DSP:

```sh
cmake -B build-engine -DTITAN_BUILD_PLUGIN=OFF -DTITAN_BUILD_TESTS=ON
cmake --build build-engine
ctest --test-dir build-engine --output-on-failure
```

### Full plugin (fetches JUCE)

JUCE is pulled automatically via CMake `FetchContent` (pinned tag, override with
`-DJUCE_TAG=...`):

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Outputs a `TITAN.vst3` and the standalone application under `build/`.

**Linux build dependencies** (JUCE GUI): on Debian/Ubuntu install
`libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxext-dev
libfreetype6-dev libfontconfig1-dev libasound2-dev` before configuring.

### Trying it in a DAW

1. Build the plugin as above.
2. Copy `TITAN.vst3` into your VST3 folder (e.g. `~/.vst3` on Linux,
   `~/Library/Audio/Plug-Ins/VST3` on macOS,
   `%CommonProgramFiles%\VST3` on Windows) — or set `COPY_PLUGIN_AFTER_BUILD`.
3. Load TITAN on an instrument track and play: you should hear an anti-aliased
   saw through the filter, shaped by the ADSR. Sweep the cutoff and resonance,
   dial in the LFO (try LFO→Cutoff for filter wobble or LFO→Pitch for vibrato),
   automate the master gain and ADSR params; save and reload the project to
   confirm state recall.

## Documentation

- [`documentation/requirements-spec.md`](documentation/requirements-spec.md) — product requirements.
- [`documentation/feature-matrix.md`](documentation/feature-matrix.md) — feature → phase → status.
- [`documentation/architecture-decisions.md`](documentation/architecture-decisions.md) — ADRs.
- [`content/preset-schema/preset-format.md`](content/preset-schema/preset-format.md) — preset format.
