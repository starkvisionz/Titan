# TITAN — Feature Matrix

Status of each capability against the [requirements](requirements-spec.md) and
the roadmap phase (product plan §7). This makes explicit what the foundation
delivers versus what remains planned — the foundation is a small fraction of the
full product by design.

Legend: ✅ done · 🟡 partial · ⬜ planned

| Area | Capability | Req | Phase | Status |
|------|------------|-----|-------|--------|
| Build | JUCE/CMake build, VST3 + Standalone | R-ENG-4 | 1 | ✅ |
| Build | AU / AAX formats | R-ENG-4 | 5+ | ⬜ |
| Engine | Virtual-analog oscillator (PolyBLEP) | R-SYN-3 | 1 | ✅ |
| Engine | Band-limited triangle (PolyBLAMP) | R-SYN-3 | 2 | 🟡 |
| Engine | Multisample playback + disk streaming | R-SYN-2, R-SYN-10 | 2 | ⬜ |
| Engine | Wavetable / granular / additive / FM / spectral / physical-modeling | R-SYN-12 | 2–3 | ⬜ |
| Engine | Noise / live-input engines | R-SYN-12 | 3 | ⬜ |
| Engine | Multi-layer architecture (≥16, target 32) | R-SYN-4 | 2 | ⬜ |
| Engine | Serial/parallel oscillator routing | R-SYN-13 | 3 | ⬜ |
| Voices | Preallocated pool, voice stealing | R-SYN-9, R-ENG-2 | 1 | ✅ |
| Voices | 128 simultaneous voices | R-SYN-9 | 1 | ✅ |
| Voices | Scalable polyphony to 512 by quality mode | R-SYN-9 | 4 | ⬜ |
| Filters | State-variable filter (LP/HP/BP/Notch, TPT) | R-SYN-8 | 2 | ✅ |
| Filters | Ladder / multimode / per-layer filter routing | R-SYN-8 | 2 | ⬜ |
| Mod | ADSR amplitude envelope | R-MOD-1 | 1 | ✅ |
| Mod | RT-safe parameter smoothing | R-ENG-2 | 1 | ✅ |
| Mod | LFO source (sine/tri/saw/square/S&H), per-voice | R-MOD-6 | 2 | ✅ |
| Mod | LFO routing → filter cutoff + pitch (vibrato) | R-MOD-4/9 | 2 | ✅ |
| Mod | Generic modulation matrix (target 64 slots) | R-MOD-7 | 3 | ⬜ |
| Mod | Macros (8), more LFOs (8), MSEGs, random, step seq | R-MOD-5/11 | 3 | ⬜ |
| Mod | MPE / MIDI 2.0 / poly aftertouch | R-MOD-11 | 3 | ⬜ |
| Mod | Modulation visualization | R-MOD-10 | 4 | ⬜ |
| Perf | Pitch bend, portamento, vibrato | R-MOD-2/3/4 | 2 | ⬜ |
| Seq | Arpeggiator, piano-roll, 256-step patterns | R-SEQ-* | 3 | ⬜ |
| Seq | MIDI import/export, drag-and-drop | R-SEQ-8 | 3 | ⬜ |
| Gate | 128-step rhythmic gate, LRMS, multiband | R-GATE-* | 3 | ⬜ |
| FX | 35+ effects modules | R-FX-1 | 3 | ⬜ |
| FX | Serial/parallel routing, buses | R-FX-2 | 3 | ⬜ |
| Plugin | Host-automatable parameters (APVTS) | R-MOD-8 | 1 | ✅ |
| Plugin | DAW session state save/recall | R-ENG-3 | 1 | ✅ |
| Content | Preset format v0 (schema + versioning) | R-ENG-3 | 1 | 🟡 |
| Content | Preset browser (search/tags/similarity/NL) | R-CNT-1 | 4 | ⬜ |
| Content | Preset morphing (2–4 presets) | R-CNT-2 | 4 | ⬜ |
| Content | Sample/wavetable import + auto-mapping | R-CNT-3 | 4 | ⬜ |
| Content | Expansion packaging / encryption / marketplace | R-CNT-4 | 4+ | ⬜ |
| Content | Cloud sync + offline | R-CNT-1 | 4+ | ⬜ |
| UI | Minimal 2D parameter editor | R-UI-1 | 1 | ✅ |
| UI | Performance / Instrument / Sound Design views | R-UI-1 | 4 | ⬜ |
| UI | 3D hardware interface (PBR, GPU renderer) | R-UI-2/5 | 4+ | ⬜ |
| UI | Full interaction model (MIDI learn, A/B, snapshots) | R-UI-3 | 4 | ⬜ |
| UI | Accessibility view | R-UI-4 | 4 | ⬜ |
| Tests | Engine unit tests (dependency-free) | — | 1 | ✅ |

## Phase reference (product plan §7)

- **Phase 0** — product definition (this spec, feature matrix, ADRs, preset format).
- **Phase 1** — prototype: oscillator, sampler, envelope, modulation routing,
  preset system, 3D UI prototype. *(oscillator + envelope + voice manager +
  preset seed done here.)*
- **Phase 2** — core engine: voice manager, oscillator engines, layers, filters,
  modulation system, disk streaming.
- **Phase 3** — sequencing, modulation sources, effects, routing.
- **Phase 4** — content and browser.
- **Phase 5+** — platform breadth, 3D interface, marketplace, cloud.
