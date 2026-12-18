# REVOL EQ — native installer build workflow (prototype 0.1)

This project is configured to build two native development installers:

- **Intel macOS:** `.pkg` containing x86_64 VST3 and Audio Unit (AU) plugin bundles.
- **Windows x64:** `.exe` containing the VST3 plugin bundle.

The installers are built on native GitHub-hosted runners because this workspace is Linux and cannot produce a genuine macOS `.pkg`/AU binary or a Windows `.exe` using Apple's and Microsoft's native toolchains.

## Build both installers without installing developer tools on your own Mac

1. Create a GitHub repository and upload the contents of this project (the files in this folder, not the ZIP itself).
2. In the repository, open **Actions** and enable GitHub Actions if prompted.
3. Select **Build REVOL EQ installers**.
4. Select **Run workflow** and confirm.
5. Wait for both jobs to finish successfully.
6. Open the completed workflow run and download the two artifacts:
   - `REVOL-EQ-macOS-Intel-PKG`
   - `REVOL-EQ-Windows-x64-EXE`

The workflow uses a native Intel macOS runner (`macos-15-intel`) for the Intel Mac package and a Windows x64 runner for the Windows installer. Availability of hosted runner labels depends on GitHub's current runner offerings and repository plan. If GitHub no longer offers the selected label, change it to an available Intel macOS runner.

## Local macOS build

Requires Xcode Command Line Tools, CMake 3.22+, Git, and network access for the first JUCE fetch:

```bash
packaging/macos/build-installer.sh
```

Output: `build/REVOL-EQ-macOS-Intel.pkg`.

Installs VST3 to `/Library/Audio/Plug-Ins/VST3/` and AU to `/Library/Audio/Plug-Ins/Components/`.

## Local Windows build

Requires Visual Studio 2022 with the Desktop development with C++ workload, CMake, Git, and Inno Setup:

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release --parallel 2
iscc packaging\windows\REVOL-EQ.iss
```

Output: `build/installer/REVOL-EQ-Windows-Setup.exe`.

## Release limitations — read before distribution

These are **unsigned development installers**, not a signed/notarized commercial release. macOS Gatekeeper may warn when installing the package. A commercial Mac release should be signed with an Apple Developer ID Installer certificate and notarized. A commercial Windows release should be code-signed to reduce SmartScreen warnings.

The source has not yet been compiled or DAW-tested on native macOS/Windows runners in this environment. The current scan is a basic DSP spectral-balance heuristic, **not a trained AI model**, and must not be marketed as trained AI. The EQ engine and scan workflow still require audio-thread-safety review, parameter/state automation, mono/stereo and sample-rate testing, DAW compatibility testing, and listening tests before public distribution.
