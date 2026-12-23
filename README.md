# SEPPO v0.12.0 — Classic synth

Formerly INSTINCT. SEPPO is a three-control, curated synthesizer for Windows x64 (VST3 and Standalone), built with C++20 and JUCE 8.0.6. The project is still in the existing INSTINCT repository; internal target, manufacturer code, plugin code, bundle ID and parameter IDs are retained to help existing projects migrate.

## Sound palette

Exactly 45 hand-selected sound archetypes are shown in the normal preset browser (nine per category):

| Bass | Lead | Keys | Pad | Pluck |
|---|---|---|---|---|
| 808 Sub | West Coast Whistle | FM Electric Piano | Vintage Strings | FM Bell |
| Crunch 808 | Super Saw | Reed Electric | Analog Dream | Euro Pluck |
| Mini Bass | Arcade Pulse | House Organ | Digital Halo | Mallet Keys |
| Acid Line | Air Flute | Tonewheel | Choir Mist | Nylon String |
| Fingerstyle Bass | Silk Mono | Clavi Funk | Dark Drone | Kalimba |
| Reese Engine | Retro Octave | Poly Brass | Cinematic Strings | Harp Drop |
| FM Donk | Festival Saw | Dream Keys | Chorus Pad | Crystal Bell |
| Picked Electric | Laser Pulse | Church Pipes | Analog Blanket | Bronze Chime |
| Pure Sub | Digital Bite | Toy Piano | Glass Aurora | Velvet Bell |

These are original synthesized interpretations of familiar instrument types, not recordings or exact branded preset reproductions. All 155 previous recipes remain internally available to restore existing session states, but are not exposed as random presets in the new browser. An old non-curated sound appears as a Project sound until a new classic is selected.

### Three performance controls

- **Tone** (left eye) — wide but bounded preset-specific tonal range. Sine bass adds upper harmonics without changing the note, string models alter pick excitation and damping, drawbars and mallets alter upper partials, other synths alter their filter and waveform.
- **Space** (right eye) — preset-specific width, echo and room sends. 808 and Reese use predominantly upper-harmonic stereo width; fingerstyle bass uses DI-to-room; lead and pluck use more echo; keys and pads use chorus and room. Bass sends and stereo side are high-passed around 145 Hz, reducing low-frequency side energy rather than making a perfect brick-wall mono crossover.
- **Grit** (nose) — bounded parallel asymmetrical saturation with DC blocking and level compensation, from warm bark to crunch. 808 and pulse sounds have additional harmonics for an audible change even if the preset is already saturated. The nose keeps its mass while the bridge wrinkles, cheeks bunch, the upper lip curls and two teeth become visible. A continuously deformed neutral portrait follows automation at 60 Hz. A separately textured mouth opens geometrically below the moving lip; there is no neutral/snarl crossfade.
- **Discover** — picks another curated preset from the selected category. Does not randomize DSP settings. Seppo blinks as feedback.
- **Undo** — restores previous preset or control adjustment. Double-click any control to reset that control to its preset default.
- Existing 13 host parameter IDs and ranges are retained. The new Bell bank selector is separate, with a zero default for previous states. Updated DSP and macro ranges change the sound of older sessions; keep the version used for projects needing identical playback. The UI only offers three bounded musical controls; host automation can still access the previous parameters. Motion, envelope and other design choices are fixed at preset selection, not exposed to excessive randomization.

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

- Engine.h: 16 voices, band-limited morphing wavetable, phase modulation, plucked-string delay feedback, modal percussion, additive drawbars, resonant and formant filters, stereo FX, and 155 stored recipes, including independent saw satellites, dual FM-pair electric keys and exponential bass envelopes.
- Curated.h: selectable 35-sound palette, bounded three-dial mapping, discovery logic.
- PluginProcessor: unchanged legacy parameter IDs, state migration, sample-position MIDI events and audio output.
- PluginEditor / ArtworkLayout / FaceRig: custom portrait instrument, two draggable eyes, scrunching nose, responsive layout and keyboard.
- Tests: validates original 155 stored recipes, generator compatibility, MIDI, pitch tracking, signal levels, curated control combinations, 105 level-matched min/max comparisons, low-band bass side energy, morph coordinates and editor geometry. Numerical tests do not guarantee subjective sound quality.
- The mascot is the previously approved stylized illustration, embedded in the binary.

Oversampling, sample-library-quality acoustic emulation, user preset library and full pluginval/host tests are not implemented. Review JUCE and VST3 dependency licenses and product naming rights before distribution.

## v0.7 sound design notes and research

This release applies general synthesis techniques rather than importing samples, original patches, or proprietary implementation details.

- 808 Sub / Crunch 808: tuned sine foundation with a shorter initial pitch transient and exponential decay; a restrained stereo signal and preset-limited saturation. See [Sound On Sound — Practical Bass Drum Synthesis](https://www.soundonsound.com/techniques/practical-bass-drum-synthesis), [Roland TR-808 manual](https://www.rolandcloud.com/getattachment/29827606-079c-4cf0-9777-e81ef9769868/TR-808-Manual-E.pdf) and [Attack Magazine — 808-Style Booms](https://www.attackmagazine.com/technique/synth-secrets/808-style-booms/).
- Super Saw / ensemble pads: a central oscillator and six independent saw phases, irregular detune spacing and stereo weighted mixing. See [Roland JP-8000 owner's manual](https://static.roland.com/assets/media/pdf/JP-8000_OM.pdf), and the [KVR DSP discussion on detuning and phase](https://www.kvraudio.com/forum/viewtopic.php?start=75&t=258924). Values are original tunings, not claimed to reproduce a hardware oscillator.
- FM Electric Piano / Reed Electric: two phase-modulated pairs; a body component and short tine overtone with velocity and keyboard-dependent modulation. See [Yamaha DX7 owner's manual](https://analogpolyphonic.com/public/files/yamaha-dx7-owners-manual.pdf), [Korg opsix manual](https://cdn.korg.com/us/support/download/files/80ddefbfe42133eb54b7ea75a50c99ac.pdf), and [Dave Bristow's FM interview](https://www.muzines.co.uk/articles/dave-bristow-on-the-yamaha-dx7/6076).
- Fingerstyle Bass: shaped excitation, damped feedback and more restrained body resonance; see [Sound On Sound — Synthesizing Plucked Strings](https://www.soundonsound.com/techniques/synthesizing-plucked-strings).
- House Organ and Mallet Keys use distinct additive drawbar and decaying modal models rather than relying solely on wavetable blends.
- Grit is a separate host-automatable parameter, with smoothed response, preset-specific maximum intensity, dry/wet blend, gain compensation and reduced effect on extreme high notes. Not fully oversampled; some nonlinear aliasing remains possible.

These references support design choices, not a claim of exact emulation. Musical quality remains subjective and needs listening tests in a host.

## v0.8 performance revision

The 30-preset roster and 13 host parameter IDs are unchanged. Tone, Space and Grit use widened but bounded, instrument-aware responses. Space is processed as a separate effect send, with distinct profiles for bass width, acoustic room, lead/pluck echo and pad depth. Tests measure the waveform residual after optimal level matching (not a subjective listening score); separate bounds reject controls that behave only as gain changes. A low-frequency side/mid check measures stereo leakage on the 808 at maximum Space. The v0.8 animation used an eased inverse image warp; v0.9 replaces it with registered neutral and snarl illustration keyframes. The original neutral portrait remains unchanged.

The new sound is not bit-compatible with previous versions. Windows visual/host and subjective listening checks remain necessary.

## v0.9 muzzle-expression artwork (superseded)

The new raised-lip keyframe is an original local edit of the already approved SEPPO portrait, inspired by the descriptive anatomy of DogFACS AU109+110 (nasal bridge wrinkles and dorsal movement of the nose/upper lip). Sources: [DogFACS](https://animalfacs.github.io/DogFACS/), [Waller et al., 2013](https://doi.org/10.1371/journal.pone.0082686), [ASPCA canine body language](https://www.aspcapro.org/resource/canine-body-language-tips). The keyframe is expressive artwork, not a clinical interpretation of canine emotion.

The editor composites a feathered local muzzle mask, with mild separate upper-lip/bridge registration and earlier wrinkle reveal. At Grit=0 the original portrait is unchanged; at Grit=100 the new raised-lip illustration is visible. The outside region, collar, ears, and eyes are preserved; the previous vector wrinkle overlays and nose-shrinking warp are removed. A standalone C++ renderer using the identical morph geometry was visually inspected at 0, 33, 66, and 100 percent. The full JUCE editor and FL Studio still require host testing. DSP and host parameter mappings are unchanged from v0.8.

## v0.10 production-oriented sound and expression revision

- FM Donk: 2:1 phase modulation with a short decaying index, controlled by Tone; Festival Saw: layered detuned oscillator bank and stereo spread; Dream Keys, Chorus Pad and Crystal Bell extend the keys, pad and pluck palette. Chorus Pad uses moving band-limited pulse width and chorus.
- Preset-specific default Space and Grit values; Tone adjusts related attack or motion where musically appropriate. Output trims reduce differences between selected quiet and loud presets.
- Selected electronic basses are monophonic with glide on overlapping notes, without stale pitch glide between separated notes. The 808 retains a protected low-frequency stereo balance with harmonic width.
- FaceRig samples the original skin texture through a continuous inverse deformation; the bridge rises, folds buckle, the nose retains its width, the cheeks and lip move, and a geometrically opening mouth reveals a small cropped texture from the previously approved artwork. Only aperture edges are antialiased; there is no full-portrait or muzzle crossfade.
- Research: general FM synthesis and short-index-envelope bass design, 808 harmonic saturation for small-speaker translation, and pulse-width modulation and chorus for ensemble pads. These are original recipes and tunings, not downloaded or exactly recreated presets.
- Local C++20 tests: 945 preset/control combinations, 105 level-matched dial endpoint comparisons, legacy recipes, bass stereo leakage, MIDI pitch behavior, face geometry, and other regression tests passed (see Tests/results-v0.10.txt). A standalone reference renderer was inspected at four Grit positions. Windows/FL Studio and subjective mix-context listening remain to be verified. Existing project sound can change despite unchanged parameter IDs.


## v0.11 Studio edition (visual update)

- Original approved portrait restored from its high-resolution source at 720 × 720, with the original collar, markings and silhouette unchanged.
- Landscape chassis with individually editable Tone, Space and Grit strips mirrored to the portrait hotspots. There are still only three musical parameters; the strips share their values, host gestures and undo history with the eyes/nose. Double-click either control to reset.
- The eye rig uses a continuous inverse map of the portrait pixels, squeezing the iris between moving upper and lower lids with fixed corners, rather than drawing a flat artificial eyelid. Each eye follows its own macro, with a small Grit squint and occasional blink. The existing geometric muzzle rig is preserved; separate caching prevents eye-only animation from recomputing the muzzle.
- Responsive layout, preset descriptions, keyboard, and segmented peak meter. The 35 curated sounds and DSP code are unchanged.
- Local tests cover 53 new layout sizes, eye mapping bounds, neutral identity, monotonic lid motion, and the original DSP and muzzle regressions. Local C++ reference previews checked at four lid positions; the actual JUCE editor and FL Studio require Windows verification.


## v0.12 — Print edition

- Reworked faceplate: warm matte printed chassis, vertical sound-bank rail, larger central portrait and a single contrasting macro insert. The alternate sliders mirror the same three facial parameters, not additional sound controls.
- Increased nasal lift and cheek compression, curved bridge and lateral furrows, independently raised upper lip, and improved aperture texture coordinates. The original photograph-derived illustration remains the skin source; no chronological image crossfade.
- 45 curated presets (nine per bank). Eight previously hidden voices were selected and given stable performance anchors. Bronze Chime and Velvet Bell are completely new synthesis recipes, giving four distinct bells in Pluck.
- Bronze Chime is an additive modal instrument: eight individually band-limited modes with different decay times and a split resonance for beating. Velvet Bell uses a short 3.5:1 FM modulation envelope, a lower sine body and a velocity-sensitive upper partial. Both have bounded, audible Tone, Space and Grit response and measured level trims.
- Existing slot numbers and parameter ranges remain unchanged. The new parameter only selects the extension bank and is migrated to zero for older saved states. A few previously hidden presets have refined voicing; Pure Sub now uses monophonic overlap/glide handling.
- Research: [Sound On Sound – Synthesizing Bells](https://www.soundonsound.com/techniques/synthesizing-bells), [KVR – Bell synthesis discussion](https://www.kvraudio.com/forum/viewtopic.php?t=542186), [KVR – Retro FM bell discussion](https://www.kvraudio.com/forum/viewtopic.php?t=282646), [Attack Magazine – Garage Bass](https://www.attackmagazine.com/technique/synth-secrets/garage-bass/), [Attack Magazine – Detuned Pad](https://www.attackmagazine.com/technique/synth-secrets/detuned-pad/), [Sound On Sound – Electric piano modeling](https://www.soundonsound.com/techniques/synth-school-part-10). General methods only; no proprietary presets, recordings or implementations copied.
- Local tests exercise all 45 sounds at 27 macro combinations per sound; 135 matched-level endpoint comparisons; 45 new faceplate sizes; bell extension IDs, high/low note stress at three sample rates, previous DSP, MIDI and facial animation regressions. Visual reference renders were reviewed at four Grit levels and the 1000 x 700 default faceplate. These are not screenshots of a running JUCE editor, or proof of host compatibility or subjective audio quality.
