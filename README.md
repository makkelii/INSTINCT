# SEPPO v0.6.0 — Classic synth

Formerly INSTINCT. SEPPO is a two-control, curated synthesizer for Windows x64 (VST3 and Standalone), built with C++20 and JUCE 8.0.6. The project is still in the existing INSTINCT repository; internal target, manufacturer code, plugin code, bundle ID and parameter IDs are retained to help existing projects migrate.

## Sound palette

Exactly 30 hand-selected sound archetypes are shown in the normal preset browser (six per category):

| Bass | Lead | Keys | Pad | Pluck |
|---|---|---|---|---|
| 808 Sub | West Coast Whistle | FM Electric Piano | Vintage Strings | FM Bell |
| Crunch 808 | Super Saw | Reed Electric | Analog Dream | Euro Pluck |
| Mini Bass | Arcade Pulse | House Organ | Digital Halo | Mallet Keys |
| Acid Line | Air Flute | Tonewheel | Choir Mist | Nylon String |
| Fingerstyle Bass | Silk Mono | Clavi Funk | Dark Drone | Kalimba |
| Reese Engine | Retro Octave | Poly Brass | Cinematic Strings | Harp Drop |

These are original synthesized interpretations of familiar instrument types, not recordings or exact branded preset reproductions. All 155 previous recipes remain internally available to restore existing session states, but are not exposed as random presets in the new browser. An old non-curated sound appears as a Project sound until a new classic is selected.

### Two performance controls

- **Tone** (left eye) — darker/warmer to brighter, limited around the selected sound's design. Internally controls brightness, warmth and a small amount of related texture where appropriate.
- **Space** (right eye) — dry to roomy, using category- and preset-specific bounds. Bass ambience is capped at 17% for curated bass sounds.
- **Discover a classic** or click Seppo's nose — picks another curated preset from the selected category. Does not randomize DSP settings. Seppo blinks as feedback.
- **Undo** — restores previous preset or control adjustment. Double-click either eye to reset that control to its preset default.
- All existing host parameters are retained, including the 12 previous parameter IDs. The UI only offers the two bounded musical controls; host automation can still access the previous parameters. Motion, envelope and other design choices are fixed at preset selection, not exposed to excessive randomization.

## Install / update

1. Open the latest successful GitHub Actions run (Windows VST3).
2. Download the `SEPPO-Windows-x64` artifact ZIP and extract it.
3. Close FL Studio and back up your previous `INSTINCT.vst3` bundle **outside** all plugin scan paths. The old and renamed bundle share plugin identity codes; avoid installing both simultaneously.
4. Copy the full new `SEPPO.vst3` bundle to `C:\Program Files\Common Files\VST3\`.
5. FL Studio: Options → Manage plugins → Find installed plugins. Search for SEPPO. Test a new project first; old FL Studio sessions have not yet been verified after the display-name/bundle-name change.
6. Standalone: open `SEPPO.exe` from the Standalone folder.

## Local build

Install Visual Studio 2022 Desktop development with C++, Windows SDK, Git and CMake 3.22+.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release --parallel 2
ctest --test-dir build -C Release --output-on-failure
```

The internal CMake target remains INSTINCT, so artifacts are under `build/INSTINCT_artefacts/Release/`. The produced instrument is named SEPPO. To use a local JUCE checkout add `-DJUCE_SOURCE_DIR=C:/dev/JUCE` at configure time. No network is needed for use after compilation.

DSP-only tests: `cmake -S . -B build-dsp -DINSTINCT_BUILD_PLUGIN=OFF` then build and run CTest.

## Architecture and validation

- Engine.h: 16 voices, band-limited morphing wavetable, phase modulation, plucked-string delay feedback, modal percussion, additive drawbars, resonant and formant filters, stereo FX, and 155 stored recipes.
- Curated.h: selectable 30-sound palette, bounded two-dial mapping, discovery logic.
- PluginProcessor: unchanged legacy parameter IDs, state migration, sample-position MIDI events and audio output.
- PluginEditor / ArtworkLayout: custom portrait instrument, two clickable eyes, clickable nose, responsive layout and keyboard.
- Tests: validates original 155 stored recipes, generator compatibility, MIDI, pitch tracking, signal levels, curated control combinations and editor geometry. Numerical tests do not guarantee subjective sound quality.
- The mascot is the previously approved stylized illustration, embedded in the binary.

Oversampling, sample-library-quality acoustic emulation, user preset library and full pluginval/host tests are not implemented. Review JUCE and VST3 dependency licenses and product naming rights before distribution.
