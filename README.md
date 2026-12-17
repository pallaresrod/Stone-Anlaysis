# Stone Analysis

Stone Analysis is a C++ command-line tool for audio frequency analysis and audio steganography. It can:

- find the top **N** frequencies of a WAV file,
- hide a text message inside a WAV file, by adding high-frequency tones,
- extract a message hidden this way.

## Input format

Only **16-bit PCM, mono, 48 kHz WAV** files are accepted, as required by the subject. Any other format is rejected with an error.

The header must be the standard 44-byte header, with the `data` chunk right after `fmt `. See [Known limitations](#known-limitations).

## Build

### Prerequisites
- A C++20 compiler. The Makefile uses `clang++`.
- `make`
- [Criterion](https://github.com/Snaipe/Criterion), only needed for the unit tests.

### Make rules
```bash
make            # builds the stone_analysis binary
make clean      # removes object files
make fclean     # removes object files, the binary, unit_tests and coverage files
make re         # fclean + all
make tests_run  # builds and runs the unit tests (with --coverage)
```

## Usage

```text
USAGE
    ./stone_analysis [--analyze | -a] IN_FILE N
                     [--cypher | -c] IN_FILE OUT_FILE MESSAGE
                     [--decypher | -d] IN_FILE

DESCRIPTION
    IN_FILE     An audio file to be analyzed
    OUT_FILE    Output audio file of the cypher mode
    MESSAGE     The message to hide in the audio file
    N           Number of top frequencies to display
```

`-h` / `--help` prints this help and exits with `0`.

### Analyze: `--analyze` / `-a`
Prints the `N` strongest frequencies, sorted by decreasing magnitude. `N` must be a strictly positive integer.
```console
$> ./stone_analysis --analyze input.wav 3
Top 3 frequencies:
494.0 Hz
330.0 Hz
415.0 Hz
```
If the file contains fewer distinct peaks than `N`, the extra lines are small side lobes of the strongest tones.

### Cypher: `--cypher` / `-c`
Hides `MESSAGE` in `IN_FILE` and writes the result to `OUT_FILE`. The output has exactly the same header and size as the input.
```console
$> ./stone_analysis --cypher input.wav output.wav "Miaou" && du -b *.wav
368492  input.wav
368492  output.wav
```
- **Allowed characters:** letters `a-z` (case-insensitive), digits `0-9` and space.
- **Maximum length:** one character per 4096 samples, minus one chunk reserved for the end marker. That is about 11.7 characters per second of audio. For example, a 3.8-second file holds 43 characters.
- `OUT_FILE` must be a different file from `IN_FILE`.

### Decypher: `--decypher` / `-d`
Prints the hidden message, in uppercase.
```console
$> ./stone_analysis --decypher output.wav | cat -e
MIAOU$
```

## How it works

### FFT
[`src/Fft.cpp`](src/Fft.cpp) implements an iterative radix-2 Cooley-Tukey FFT with bit-reversal permutation. It runs in O(n log n), and the inverse transform is selected with a flag. Inputs whose length is not a power of two are zero-padded to the next power of two. No external audio or Fourier library is used.

### Frequency analysis
1. All samples are loaded and multiplied by a **Hann window**. This reduces spectral leakage, so one tone does not spread over many bins.
2. One FFT is computed over the whole signal.
3. Only **local maxima** of the magnitude spectrum are kept, so each tone is reported once. The 0 Hz (DC) and Nyquist bins are ignored.
4. Each peak's exact frequency is estimated between bins with **Gaussian interpolation** of the log-magnitudes. This compensates for the zero-padding.
5. Peaks are sorted by decreasing magnitude, and the frequencies are printed with one decimal.

### Steganography
The message is encoded by **frequency-shift keying** in the 18–21.7 kHz band:

| Characters | Frequencies |
|---|---|
| `a` … `z` (and `A` … `Z`) | 18000, 18100, …, 20500 Hz |
| `0` … `9` | 20600, …, 21500 Hz |
| space | 21600 Hz |
| end of message (internal) | 21700 Hz |

- **Encoding** ([`src/Cypher.cpp`](src/Cypher.cpp)): the audio is split into chunks of 4096 samples, about 85 ms each. For the *i*-th character, a sine wave at that character's frequency is added to the *i*-th chunk. Its amplitude is 100, about −50 dBFS, and its phase stays continuous from one chunk to the next. After the last character, one more chunk carries the end-of-message tone. Samples are clipped to the 16-bit range. The header is copied byte for byte.
- **Decoding** ([`src/Decypher.cpp`](src/Decypher.cpp)): each chunk goes through an FFT. The strongest bin between 17950 and 21750 Hz is taken, if its magnitude is above a detection threshold. It is then mapped to the nearest character (within ±50 Hz). Decoding stops at the end-of-message tone or at the end of the file.

## Error handling

Errors are printed on the error output, and the program exits with **84**. On success it exits with **0**. Errors include:
- missing, extra or invalid arguments; `N` that is not a positive integer,
- an unreadable or truncated file, or a file that is not 16-bit PCM mono 48 kHz,
- a message with unsupported characters, or too long for the input file,
- an output file that is the same file as the input.

Every cypher check runs before the output file is created, so a failed run leaves no partial file.

## Known limitations

- **Header:** only the standard 44-byte header is supported. Files with extra chunks before `data` (for example `LIST` metadata written by ffmpeg or Audacity) are not parsed correctly.
- **Audibility:** 18–21.7 kHz is near-ultrasonic, so some people, mostly younger listeners, may hear the injected tones.
- **False positives:** decoding a file with no hidden message, or with strong natural content above 18 kHz, can print a few random characters.
- **No inverse FFT in encoding:** the encoder adds tones directly to the samples. The inverse FFT is implemented and unit-tested, but the encoder does not use it.

## Project structure

```text
.
├── include/
│   ├── IStone.hpp          # Common interface of the three modes
│   ├── ArgParser.hpp       # Command-line parsing
│   ├── Analyzer.hpp        # --analyze
│   ├── Cypher.hpp          # --cypher
│   ├── Decypher.hpp        # --decypher
│   ├── ParseFrequency.hpp  # Character <-> frequency table
│   ├── Fft.hpp             # FFT / inverse FFT
│   └── Wavfile.hpp         # WAV header, chunked reading and writing
├── src/                    # Implementations (+ main.cpp)
├── tests/                  # Criterion unit tests
└── Makefile
```

## Tests

```bash
make tests_run
```
The tests cover argument parsing, the FFT and inverse FFT, the frequency table, WAV header validation, the analyzer, and full cypher/decypher round trips, including the error cases. Compiling with `--coverage` produces `.gcno` and `.gcda` files, which `gcovr` or `lcov` can read.

## Developers
Project done by:
- Pol Cortadellas [(@polcortadellas)](https://github.com/polcortadellas)
- Ana Pallarés [(@pallaresrod)](https://github.com/pallaresrod)
