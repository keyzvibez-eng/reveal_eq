# REVOL EQ — prototype 0.1

An offline, JUCE-based vocal EQ prototype by Keyzvibez. It provides a real-time FFT-based spectral scan, conservative five-band tonal-balance suggestions, an explicit **APPROVE EQ** action, and bypass.

## Important prototype limitation

The current analyzer is a deterministic DSP heuristic, **not a trained machine-learning model**. It estimates broad spectral balance and suggests gentle EQ moves. It does not yet reliably detect individual sibilant events, narrow resonances, room noise, clipping, or distinguish all vocal styles. Treat suggestions as starting points and audition them. No automatic correction is applied until APPROVE EQ is clicked.

## Formats

CMake target is configured for VST3, AU (macOS), and Standalone. AU is only built on macOS. VST3 is the cross-platform format for FL Studio on macOS/Windows; AU is for Logic Pro on macOS.

## Build manually

Requirements: CMake 3.22+, a C++17 compiler, Git, and JUCE 8.0.6 (fetched by CMake at configure time; internet is needed for the initial build dependency download, not for plugin operation).

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

On macOS, build AU and VST3. On Windows, build VST3. Open the generated plugin in your DAW and route a vocal through it. Press **SCAN VOCAL** while audio is playing for up to 12 seconds, then review the suggested gains and press **APPROVE EQ** to apply them.

## Installer packaging

See [README-INSTALLERS.md](README-INSTALLERS.md). This project includes build recipes for a macOS `.pkg` and Windows `.exe`, but these are not prebuilt or signed installers yet.

## Next engineering steps

1. Correct thread-safety and smooth coefficient updates for production use.
2. Improve the analyzer with time/frequency localization, voiced/unvoiced detection, and calibrated reference profiles.
3. Add adjustable EQ nodes and a proper spectrum/response display.
4. Validate across sample rates, buffer sizes, mono/stereo routing, and DAWs.
5. Train and benchmark an offline model only after collecting properly licensed, consented training/evaluation material.
6. Sign/notarize macOS builds and sign Windows installers before public distribution.
