# POPSI AUDIO – Browser-Only Cloud Build Starter

This repository builds eight original Windows VST3 plugin targets using GitHub Actions.
No compiler, JUCE installation, Visual Studio, or CMake installation is required on your PC.
GitHub's hosted Windows runner downloads JUCE and compiles the project in the cloud.

## Plugins included
1. POPSI EQ PRO
2. POPSI COMP PRO
3. POPSI VOCAL PRO
4. POPSI TUBE PRO
5. POPSI SPACE PRO
6. POPSI ECHO PRO
7. POPSI MASTER PRO
8. POPSI CHANNEL PRO

## Build using only your browser
1. Sign in to GitHub and create a new **public** repository named `popsi-audio`.
2. On the repository page, choose **Add file → Upload files**.
3. Extract this ZIP on the website? GitHub's upload page does not extract ZIP files. Instead, upload the individual project files and folders from the extracted folder, or use GitHub's web editor to add the files.
4. Ensure `.github/workflows/build.yml` is present. GitHub may hide dot-folders in some upload pickers; if so, create the workflow using **Add file → Create new file** and enter `.github/workflows/build.yml` as its filename, then paste the contents from this starter.
5. Open **Actions** → **Build POPSI AUDIO VST3 Bundle** → **Run workflow**.
6. Wait for the run to finish. Open the successful run and download the artifact named `POPSI-AUDIO-Windows-VST3`.

## Important
- This is an initial functional prototype, not a commercial-grade Waves/Slate replacement.
- The current EQ is a starter EQ engine and its graph is a visual preview; it does not yet implement Pro-Q-style draggable nodes, a real FFT spectrum analyzer, or full parametric biquad filtering. Those are planned engineering upgrades.
- The other processors are starting DSP implementations. They need listening tests, metering, parameter refinement, presets, automation checks, and DAW compatibility tests before being described as release quality.
- This workflow builds Windows VST3 only. macOS VST3/AU and installers are separate build targets.
- The plugins are original and are not affiliated with or copies of Waves, Slate Digital, or FabFilter.
