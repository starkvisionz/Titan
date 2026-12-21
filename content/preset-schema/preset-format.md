# TITAN Preset Format

TITAN presets are **versioned JSON** documents (file extension
`.titanpreset.json`). This document defines the v0 schema. Per ADR-0004, every
field the product requires (R-ENG-3) is specified here even where the current
build does not yet read it, so presets authored now stay forward-compatible.

## Top-level shape

```jsonc
{
  "formatVersion": 1,          // integer; gates compatibility
  "metadata": { ... },         // human/browser info (R-CNT-1)
  "engine": { ... },           // the sound: layers, oscillators, modulation
  "sequencing": { ... },       // arp/step/gate data (reserved, R-SEQ/R-GATE)
  "dependencies": [ ... ],     // referenced content (samples/wavetables)
  "integrity": { ... }         // validation (reserved)
}
```

### `metadata`

| Field | Type | Notes |
|-------|------|-------|
| `name` | string | Preset display name. |
| `author` | string | Creator. |
| `category` | string | e.g. "Bass", "Pad", "Lead". |
| `tags` | string[] | Character/style tags (browser filtering). |
| `description` | string | Free text / user notes. |
| `bpm` | number? | Authoring tempo (for preview at project tempo). |
| `key` | string? | Authoring key (e.g. "Cmin"). |
| `rating` | integer? | 0–5. |

### `engine`

```jsonc
"engine": {
  "masterGain": 0.7,           // 0..1  (implemented)
  "concertPitch": 440.0,       // Hz    (implemented)
  "layers": [ /* Layer */ ]    // ≥1; only layer[0] is used today
}
```

**Layer** (only a single layer with a single oscillator is honored in v0; the
array shape is future-proof for the ≥16-layer target, R-SYN-4):

```jsonc
{
  "id": 0,
  "oscillators": [ /* Oscillator */ ],
  "envelope": { /* AdsrEnvelope */ },   // amplitude envelope (implemented)
  "filter": { /* Filter */ },            // state-variable filter (implemented)
  "modulation": { /* Modulation */ },    // LFO + routing (implemented)
  "keyZone": { "low": 0, "high": 127 }, // reserved (R-SYN-7)
  "pan": 0.0,                            // reserved
  "tuning": 0.0                          // reserved, semitones
}
```

**Oscillator**:

```jsonc
{
  "engineType": "virtual-analog",   // one of the 10 engines; only VA in v0
  "waveform": "saw",                 // sine|saw|square|triangle (implemented)
  "level": 1.0,                      // reserved (per-osc mix)
  "detune": 0.0                      // reserved, cents
}
```

**AdsrEnvelope** (all implemented, seconds except `sustain` in 0..1):

```jsonc
{ "attack": 0.01, "decay": 0.10, "sustain": 0.80, "release": 0.20 }
```

**Filter** (all implemented):

```jsonc
{
  "type": "lowpass",   // lowpass|highpass|bandpass|notch
  "cutoff": 20000.0,   // Hz, 20 .. 20000
  "resonance": 0.0     // 0 .. 1 (1 approaches self-oscillation)
}
```

**Modulation** (all implemented). A per-voice LFO with two hard-wired routings.
The generic multi-slot matrix (R-MOD-7) is a later phase; when it arrives these
fields become the first entries in that matrix.

```jsonc
{
  "lfo": {
    "waveform": "sine",  // sine|triangle|saw|square|samplehold
    "rate": 2.0          // Hz, 0.01 .. 20
  },
  "routing": {
    "lfoToCutoff": 0.0,  // octaves of cutoff swing, 0 .. 4
    "lfoToPitch": 0.0    // semitones of pitch swing (vibrato), 0 .. 12
  }
}
```

### `sequencing`, `dependencies`, `integrity` (reserved)

Reserved for later phases and documented so the format is forward-looking:

- `sequencing` — arpeggiator, step sequencer, and rhythmic-gate patterns
  (R-SEQ-*, R-GATE-*).
- `dependencies` — array of `{ "type": "sample|wavetable", "id", "hash" }`
  referencing packaged content (R-CNT-3/4).
- `integrity` — `{ "algorithm": "sha256", "value": "..." }` over the canonical
  serialization, for tamper/corruption detection (R-ENG-3).

## Versioning rules

- `formatVersion` is a monotonically increasing integer.
- A loader must refuse a `formatVersion` it does not understand, but should load
  older versions by applying documented field defaults.
- New optional fields do **not** bump the version; removing or repurposing a
  field does.

See [`examples/init.titanpreset.json`](examples/init.titanpreset.json) for a
complete, current-build-compatible example.
