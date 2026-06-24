# Sound Processor

Command-line audio processor written in C++20. Reads WAV files, applies a configurable pipeline of filters, and writes the result back to disk.

## Features

- **Read/write PCM WAV** (mono, 44100 Hz, 16-bit signed)
- **Filters**:
  - `ampl` — amplify signal by a factor
  - `normalize` — scale to a target peak
  - `silence` — insert silence at a given position
  - `timestretch` — change duration with linear interpolation
  - `lowpass` — moving-average smoothing
  - `generator sin` — sine wave generator
  - `generator am` — amplitude-modulated signal
  - `generator fm` — frequency-modulated signal
- **Pipeline architecture** — apply any combination of filters in order
- **CLI** with explicit input/output and per-filter parameters

## Build

Requirements: C++20 compiler (tested with GCC 13 / MinGW), CMake 3.10+.

```bash
cmake -S . -B build
cmake --build build
```

This produces two executables in `build/`:

- `sound_processor` — main CLI
- `test_sound_processor` — unit tests

## Usage

```bash
# Show help
./sound_processor

# Generate a 2-second 440 Hz sine wave
./sound_processor -o sine.wav -f generator sin 440 2000

# Amplify an input file by 1.5x
./sound_processor -i input.wav -o output.wav -f ampl 1.5

# Chain filters: amplify, smooth, then normalize
./sound_processor -i input.wav -o processed.wav -f ampl 2.0 -f lowpass 5 -f normalize
```

## CLI format

```
sound_processor [-i input.wav] [-o output.wav] [-f filter params...] ...
```

- `-i` — input file (optional; if missing, the pipeline starts from empty audio — useful for generators)
- `-o` — output file (optional; if missing, result is discarded)
- `-f filter params...` — append a filter to the pipeline. Multiple `-f` flags are allowed.

## Architecture

```
main.cpp
   |
   v
Application  --> ArgsParser  (parses CLI into FilterDescriptors)
   |
   v
Converter    (builds Pipeline from descriptors using a name -> factory map)
   |
   v
Pipeline     (sequence of IFilter, applied in order)
   |
   v
Waveform     (in-memory vector<int16_t>)
   |
   v
WavReader / WavWriter  (binary WAV I/O)
```

Key design choices:

- **Factory-registry pattern** — `Converter` uses `std::map<std::string, Producer>` to dispatch filter creation by name. Adding a new filter means registering one entry, no `if/else` chains.
- **Polymorphism via `IFilter`** — every filter implements `apply(Waveform&)`. The Pipeline owns filters as `std::unique_ptr<IFilter>` and applies them sequentially.
- **Strong RAII** — `Pipeline` owns filters, copy is deleted, move is default. No manual `new`/`delete` anywhere.

## Tests

Custom minimal test runner in `tests/test_main.cpp` (no external test framework). Covers:

- WAV reading/writing round-trip
- Each filter's algorithm and validation (e.g., rejecting negative factors)
- ArgsParser edge cases
- Converter dispatch and error handling
- Pipeline composition

Run with:

```bash
./build/test_sound_processor
```

## Project layout

```
sound_processor/
├── application/   # CLI parsing + top-level orchestration
├── filters/       # IFilter interface and concrete filters
├── pipeline/      # Pipeline + Converter (factory-registry)
├── waveform/      # Waveform class + WAV binary I/O
├── utils/         # Small helpers (sample clamping)
├── tests/         # Unit tests
└── main.cpp
```
