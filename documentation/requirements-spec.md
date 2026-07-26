# TITAN — Requirements Specification (Phase 0)

This document captures the product requirements for TITAN as numbered, testable
statements. It is the reference against which later phases are built and the
[feature matrix](feature-matrix.md) tracks status. Requirements are grouped by
area; `R-<area>-<n>` identifiers are stable.

TITAN's baseline is **NEXUS3 feature parity**, which it must meet or exceed;
where TITAN deliberately goes beyond that baseline it is marked **(delta)**.

## 1. Synthesis and playback

- **R-SYN-1** At least 64 oscillators per preset; target 128 **(delta)**.
- **R-SYN-2** Multisample playback engines for acoustic and electronic sources.
- **R-SYN-3** Real-time virtual-analog oscillator engines.
- **R-SYN-4** Multi-layer signal architecture; ≥16 layers, target 32 **(delta)**.
- **R-SYN-5** Velocity switching and crossfading.
- **R-SYN-6** Round-robin sample playback.
- **R-SYN-7** Key zones and keyboard splits.
- **R-SYN-8** Per-layer envelopes, filters, tuning, panning, and effects.
- **R-SYN-9** ≥128 simultaneous voices; scalable to 512 by quality mode **(delta)**.
- **R-SYN-10** Disk-streamed sample playback.
- **R-SYN-11** Low-CPU preset playback mode.
- **R-SYN-12** Selectable per-oscillator engine: multisample, virtual-analog,
  wavetable, granular, additive, FM/phase-mod, spectral, physical-modeling,
  noise/texture, live/sidechain input **(delta)**.
- **R-SYN-13** Serial and parallel oscillator routing within a layer **(delta)**.

## 2. Performance and modulation

- **R-MOD-1** Global amplitude and filter modifiers.
- **R-MOD-2** Pitch bend with configurable range.
- **R-MOD-3** Polyphonic, triggered, and legato portamento.
- **R-MOD-4** Vibrato via mod wheel and aftertouch.
- **R-MOD-5** ≥4 assignable macro controls; target 8 **(delta)**.
- **R-MOD-6** ≥2 LFO sources; target 8 **(delta)**.
- **R-MOD-7** ≥20 modulation routing slots; target 64 **(delta)**.
- **R-MOD-8** MIDI CC and host automation.
- **R-MOD-9** Per-layer modulation routing.
- **R-MOD-10** Modulation visualization: source, position, range, polarity,
  animated feedback, and the full assigned-source list per parameter.
- **R-MOD-11** Additional sources: 8 multistage envelopes, 4 random sources,
  4 step sequencers, envelope followers, note/velocity/release-velocity,
  poly aftertouch, MPE, MIDI 2.0-ready resolution **(delta)**.
- **R-MOD-12** Modulation remap curves, lag/smoothing, macro-to-macro routing **(delta)**.

## 3. Sequencing

- **R-SEQ-1** Per-layer and global arpeggiators.
- **R-SEQ-2** ≥256-step patterns.
- **R-SEQ-3** Polyphonic chord sequencing.
- **R-SEQ-4** Piano-roll editor.
- **R-SEQ-5** Ratchets, probability, repeats, conditions, randomization.
- **R-SEQ-6** Per-step velocity, gate, pitch, pan, modulation, articulation.
- **R-SEQ-7** Pattern chaining.
- **R-SEQ-8** MIDI drag-and-drop into a DAW; MIDI file import/export.
- **R-SEQ-9** Generative pattern variations.
- **R-SEQ-10** Scale locking and chord intelligence.

## 4. Rhythmic gating

- **R-GATE-1** 128-step gate modules.
- **R-GATE-2** Independent L / R / mid / side patterns.
- **R-GATE-3** Multiband gating.
- **R-GATE-4** Envelope drawing.
- **R-GATE-5** Audio-triggered gating; sidechain input.
- **R-GATE-6** Probability and humanization.
- **R-GATE-7** Pattern morphing.
- **R-GATE-8** Gate-pattern MIDI export.

## 5. Effects

- **R-FX-1** At least 35 effects modules at launch, spanning EQ/dynamics,
  saturation/distortion, modulation, spectral, reverbs, delays, resonator,
  vocoder, lo-fi, glitch, cabinet/mic simulation, and utility tools
  (see the product plan §2 for the full enumeration).
- **R-FX-2** Serial and parallel effects routing; per-layer and global buses.

## 6. Content, browser, and packaging

- **R-CNT-1** Intelligent preset browser: text/tag/category search, favorites,
  ratings, collections, history, similar-sound and audio-similarity search,
  natural-language search, instant preview at project tempo/key, background
  loading, user notes, cloud sync, offline operation.
- **R-CNT-2** Preset morphing between 2–4 presets with intelligent parameter
  mapping.
- **R-CNT-3** Import WAV/AIFF/FLAC/SFZ/SoundFont, single-cycle waveforms, and
  wavetables; auto pitch/root detection; auto multisample mapping; loop slicing;
  round-robin/velocity layer config; release/pedal samples; articulation maps.
- **R-CNT-4** Package, encrypt, and sign expansion libraries with preview audio,
  artwork, metadata, and licensing; publish via a marketplace.

## 7. Interface

- **R-UI-1** Performance, Instrument (3D hardware), Sound Design, and
  Accessibility views.
- **R-UI-2** Photorealistic 3D hardware interface with PBR materials, animated
  meters/displays, lighting/reflections, and interchangeable skins.
- **R-UI-3** Full interaction model: drag, wheel, fine adjust, double-click
  reset, numeric entry, MIDI learn, parameter lock, touch, tooltips, keyboard
  nav, undo/redo, A/B compare, snapshots.
- **R-UI-4** Accessibility: high-contrast 2D UI, screen-reader support, keyboard
  navigation, scalable text, reduced motion, accessible modulation indicators.
- **R-UI-5** GPU-accelerated rendering with adaptive frame rate and a low-GPU
  compatibility mode. **Rendering must never affect audio responsiveness**;
  audio and rendering systems remain isolated.

## 8. Engineering constraints (non-negotiable)

- **R-ENG-1** The audio thread must not allocate, do file/network I/O, take
  blocking locks, touch the UI, access the database, or run unbounded loops.
- **R-ENG-2** Use preallocated voice pools, lock-free queues, background
  streaming, SIMD, and parameter smoothing.
- **R-ENG-3** Preset files carry layer/oscillator config, modulation graph,
  sequencing data, content dependencies, metadata, versioning, and integrity
  validation (see [preset format](../content/preset-schema/preset-format.md)).
- **R-ENG-4** Cross-platform: VST3 and Standalone first; AU and AAX to follow;
  Windows and macOS supported, with a software-fallback renderer.
