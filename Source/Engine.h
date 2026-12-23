#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>
#include <numbers>

namespace instinct {
constexpr float pi = std::numbers::pi_v<float>;
inline float mix(float a,float b,float t) { return a+(b-a)*t; }
inline float clip(float x,float lo=0.f,float hi=1.f) { return std::clamp(x,lo,hi); }
inline float rand01(uint32_t& s) { s ^= s<<13; s ^= s>>17; s ^= s<<5; return float(s>>8)/16777216.f; }
enum Macro { Warmth, Brightness, Movement, Texture, Space, Punch, Count };
inline constexpr std::array<const char*,5> categories{"Bass","Lead","Keys","Pad","Pluck"};
inline constexpr std::array<const char*,6> macroNames{"Warmth","Brightness","Movement","Texture","Space","Punch"};
inline constexpr std::array<const char*,6> macroIds{"warmth","brightness","movement","texture","space","punch"};
struct Patch {
    int category=2, index=0;
    std::array<float,6> m{.65f,.4f,.3f,.2f,.25f,.5f};
    float gain=.72f, glide=.0f;
    int classic=0; // original bank or legacy Classics
    int style=0;   // separate bank; preserves legacy host parameter ranges
    float grit=0; // independent, normalized character control
    int bell=0; // extension bank; existing host ranges never change
};
struct Recipe {
    float wave, second, blend, detune, attack, decay, sustain, release, cutoff, fm, sub;
    float resonance=0, filterEnv=0, pitchDrop=0, pmDepth=0, pmRatio=2, pmDecay=.3f, octaveBlend=0, octaveRatio=2, vibrato=0, waveFlex=1;
    bool resetPhase=false;
    // New models default off: old sound recipes keep their original timbre.
    int model=0; // 0 wavetable/PM, 1 plucked string, 2 modal percussion, 3 drawbar, 4 dual FM, 5 additive tower bell, 6 glass FM
    float stringDecay=1.5f,stringDamp=.4f,pick=.3f,bodyMix=.14f;
    float air=0,formant=0,formantMix=0,driveBoost=0,modelGain=1;
    float ensemble=0, gritLimit=.34f;
    bool exponential=false,pwm=false;
};
// Original recreations of familiar synthesis techniques; no recordings or samples.
struct Classic {
    const char* name;
    const char* description;
    Recipe r;
    std::array<float,6> macros;
    float glide;
};
inline constexpr Classic classics[5][3]={
 {
  {"808 Sub", "Long sine bass with a falling pitch transient", {0,0,0,0,.003f,.85f,.07f,.22f,2200,0,0,0,0,24,0,2,.3f,0,2,0,0,true}, {.58f,.52f,0,.16f,0,.75f},.10f},
  {"Acid Line", "Resonant saw with an exponential filter sweep", {.67f,.67f,0,0,.003f,.25f,.66f,.08f,390,0,.10f,.83f,3.8f,0,0,2,.3f,0,2,0,.2f,true}, {.63f,.50f,.12f,.25f,.06f,.76f},.15f},
  {"Mini Bass", "Rounded analogue dual-oscillator bass", {.68f,1,.29f,3,.006f,.27f,.75f,.15f,700,0,.35f,.25f,1.6f,0,0,2,.3f,.14f,.5f,0,.4f,true}, {.70f,.45f,.13f,.24f,.05f,.66f},.07f}
 },
 {
  {"West Coast Whistle", "Slippery G-funk sine lead", {.03f,.25f,.06f,1,.009f,.24f,.90f,.14f,5500,0,0,0,0,0,0,2,.3f,0,2,.32f,.15f,true}, {.26f,.65f,.58f,.03f,.28f,.42f},.32f},
  {"Super Saw", "Wide detuned trance lead", {.67f,.67f,.62f,23,.012f,.28f,.83f,.42f,4900,0,.02f,.08f,.65f,0,0,2,.3f,.16f,1,.06f,.2f,false}, {.34f,.78f,.52f,.18f,.42f,.5f},.03f},
  {"Arcade Pulse", "Bright square-wave videogame-era lead", {1,1,.11f,3,.005f,.17f,.78f,.09f,6900,0,0,.08f,.5f,0,0,2,.3f,0,2,.16f,.12f,true}, {.30f,.71f,.25f,.12f,.16f,.65f},.04f}
 },
 {
  {"FM Electric Piano", "Velocity-sensitive metallic attack and mellow body", {0,0,.08f,3,.004f,.90f,.24f,.35f,6700,0,0,0,0,0,.20f,3,.24f,.05f,2,0,0,true}, {.45f,.60f,.18f,.53f,.31f,.43f},0},
  {"House Organ", "Octave and fifth drawbar-style organ", {.04f,.05f,.10f,1,.007f,.12f,.91f,.055f,8500,0,.10f,0,0,0,0,2,.3f,.54f,3,0,.1f,true}, {.39f,.66f,.11f,.07f,.15f,.4f},0},
  {"Poly Brass", "Punchy analogue synth-brass chords", {.67f,.67f,.40f,8,.014f,.31f,.76f,.23f,800,0,.02f,.36f,3.1f,0,0,2,.3f,.18f,2,0,.22f,false}, {.56f,.59f,.28f,.16f,.24f,.65f},0}
 },
 {
  {"Vintage Strings", "Ensemble-style chorus with gentle filter attack", {.67f,.67f,.48f,11,.27f,.7f,.88f,1.2f,3700,0,0,.15f,.40f,0,0,2,.3f,.24f,2,.04f,.32f,false}, {.58f,.47f,.61f,.07f,.66f,.21f},0},
  {"Analog Dream", "Warm, wide saw and triangle atmosphere", {.40f,.67f,.48f,17,.42f,1.4f,.78f,1.7f,1800,0,.06f,.15f,.8f,0,0,2,.3f,.10f,.5f,.07f,.45f,false}, {.69f,.38f,.62f,.10f,.67f,.14f},0},
  {"Digital Halo", "Shimmering phase-modulated ambient pad", {.02f,.32f,.32f,9,.31f,1.4f,.81f,1.6f,6500,0,0,0,0,0,.13f,2.01f,1.8f,.12f,2,.04f,.12f,false}, {.34f,.72f,.45f,.42f,.73f,.12f},0}
 },
 {
  {"FM Bell", "Inharmonic bell with a decaying metal overtone", {0,0,.04f,2,.003f,.72f,.02f,.66f,9300,0,0,0,0,0,.25f,2.76f,.36f,0,2,0,0,true}, {.29f,.70f,.18f,.46f,.40f,.61f},0},
  {"Euro Pluck", "Short filtered saw chords with a bright attack", {.67f,.67f,.44f,14,.004f,.16f,.02f,.21f,520,0,0,.44f,4.7f,0,0,2,.3f,.12f,2,0,.25f,false}, {.40f,.68f,.36f,.15f,.37f,.78f},0},
  {"Mallet Keys", "Soft woody, pitched percussion", {.29f,.02f,.17f,2,.004f,.26f,.01f,.26f,4500,0,0,0,0,0,.09f,3.97f,.11f,.14f,2,0,.2f,true}, {.57f,.44f,.14f,.28f,.27f,.53f},0}
 }
};
inline const Classic& classicAt(int c,int i){return classics[std::clamp(c,0,4)][std::clamp(i-1,0,2)];}
inline Patch factoryClassic(int c,int i) {
    Patch p; p.category=std::clamp(c,0,4);p.classic=std::clamp(i,1,3);
    const auto& preset=classicAt(p.category,p.classic);p.m=preset.macros;p.glide=preset.glide;return p;
}
// Distinct sound families. These are synthesized from scratch, not sample libraries.
inline constexpr Recipe synth(float wave,float second,float blend,float detune,float attack,float decay,
                              float sustain,float release,float cutoff,float resonance=0,float env=0,float sub=0) {
    Recipe r{wave,second,blend,detune,attack,decay,sustain,release,cutoff,0,sub};
    r.resonance=resonance;r.filterEnv=env;return r;
}
inline constexpr Recipe stringSound(float decay,float damper,float pick,float attack,float release,float cutoff,float gain,float body=.13f) {
    auto r=synth(.24f,.2f,0,0,attack,decay,.9f,release,cutoff);
    r.model=1;r.stringDecay=decay;r.stringDamp=damper;r.pick=pick;r.bodyMix=body;r.modelGain=gain;r.resetPhase=true;r.waveFlex=.25f;return r;
}
inline constexpr Recipe modalSound(float decay,float bright,float cutoff,float pmRatio,float pmDepth,float gain,float release=.25f) {
    auto r=synth(0,.1f,0,0,.003f,decay,.02f,release,cutoff);
    r.model=2;r.pick=bright;r.pmRatio=pmRatio;r.pmDepth=pmDepth;r.pmDecay=decay*.45f;r.modelGain=gain;r.resetPhase=true;r.waveFlex=0;return r;
}
inline constexpr Recipe organSound(float bright,float cutoff,float detune,float gain) {
    auto r=synth(0,0,.18f,detune,.006f,.13f,.95f,.065f,cutoff);
    r.model=3;r.pick=bright;r.modelGain=gain;r.waveFlex=0;r.resetPhase=true;return r;
}
inline constexpr Recipe driven(Recipe r,float d,float gain=1) {r.driveBoost=d;r.modelGain=gain;return r;}
inline constexpr Recipe pmSound(Recipe r,float depth,float ratio,float time) {r.pmDepth=depth;r.pmRatio=ratio;r.pmDecay=time;return r;}
inline constexpr Recipe airy(Recipe r,float noise,float formant=0,float formMix=0) {r.air=noise;r.formant=formant;r.formantMix=formMix;return r;}
inline constexpr Recipe dropping(Recipe r,float semitones) {r.pitchDrop=semitones;r.resetPhase=true;r.waveFlex=0;return r;}
inline constexpr Recipe octave(Recipe r,float blend,float ratio) {r.octaveBlend=blend;r.octaveRatio=ratio;return r;}
inline constexpr Recipe vibrato(Recipe r,float depth) {r.vibrato=depth;return r;}
inline constexpr int stylesPerCategory=8, totalPerCategory=31;
inline constexpr Classic styles[5][stylesPerCategory]={
 {
  {"Fingerstyle Bass","Round picked string, mellow electric-bass body",stringSound(3.2f,.66f,.12f,.004f,.18f,2900,1.35f),{.70f,.42f,.04f,.07f,.04f,.53f},0},
  {"Picked Electric","Bright pick attack and sustained electric bass",stringSound(2.5f,.26f,.58f,.003f,.14f,5200,1.45f),{.54f,.65f,.06f,.12f,.05f,.75f},0},
  {"Palm Muted","Short, damped bass-guitar notes",stringSound(.48f,.80f,.30f,.003f,.06f,2200,1.55f,.08f),{.66f,.45f,.04f,.08f,.03f,.87f},0},
  {"Upright Wood","Soft acoustic double-bass inspired plucked string",stringSound(2.1f,.86f,.13f,.012f,.28f,1600,1.5f,.22f),{.75f,.30f,.04f,.05f,.10f,.40f},0},
  {"Pure Sub","Deep clean sine bottom with long sustain",dropping(synth(0,0,0,0,.009f,1.1f,.88f,.18f,2200),4),{.50f,.44f,0,0,0,.35f},.10f},
  {"Crunch 808","Long distorted trap bass with pitch impact",driven(dropping(synth(0,0,0,0,.003f,1.8f,.28f,.22f,3700),28),5.2f,2.15f),{.32f,.74f,.06f,.82f,0,.70f},.19f},
  {"Reese Engine","Beating, wide distorted saw bass",driven(synth(.67f,.67f,.72f,31,.009f,.35f,.86f,.18f,1450,.24f,1.3f,.23f),2.3f,1.50f),{.45f,.65f,.72f,.55f,.09f,.48f},.08f},
  {"FM Donk","Round UK garage-style FM bass with a short metallic attack",driven(pmSound(synth(0,0,0,0,.003f,.18f,.34f,.09f,2400,.18f,1.25f,0),.35f,2.f,.10f),.65f,1.4f),{.52f,.55f,.04f,.52f,.10f,.76f},.08f}
 },
 {
  {"Silk Mono","Smooth single-voice analog-like lead",vibrato(synth(.30f,.08f,.18f,2,.014f,.28f,.87f,.18f,4100,.12f,.5f),.23f),{.63f,.50f,.33f,.08f,.21f,.45f},.19f},
  {"Air Flute","Breathy, focused flute-inspired lead",airy(vibrato(synth(0,.10f,.10f,1,.065f,.28f,.86f,.30f,4600),.38f),.16f,1700,.10f),{.35f,.63f,.55f,.17f,.43f,.27f},.08f},
  {"Laser Pulse","Focused bright pulse lead with filter sweep",driven(synth(1,1,.18f,5,.004f,.19f,.80f,.12f,2100,.56f,2.1f),.7f,1.05f),{.35f,.75f,.24f,.38f,.15f,.78f},.07f},
  {"Festival Saw","Huge festival-style detuned saw",octave(synth(.67f,.67f,.75f,28,.012f,.35f,.84f,.30f,7200,.10f,.35f),.23f,2),{.30f,.80f,.63f,.12f,.38f,.50f},.04f},
  {"Radio Voice","Vowel-like resonant synth lead",airy(pmSound(synth(.67f,1,.24f,4,.012f,.24f,.78f,.19f,5500,.12f,.3f),.11f,2,.9f),.025f,760,.68f),{.45f,.56f,.40f,.35f,.19f,.53f},.10f},
  {"Digital Bite","Bright digital FM lead with metallic edge",pmSound(synth(.02f,.25f,.18f,8,.004f,.30f,.75f,.25f,8500),.22f,3.01f,.75f),{.28f,.77f,.40f,.59f,.24f,.66f},.06f},
  {"Hollow Reed","Nasal, expressive square and triangle lead",vibrato(synth(1,.32f,.36f,2,.040f,.24f,.82f,.24f,3300,.25f,.6f),.32f),{.53f,.52f,.45f,.16f,.31f,.33f},.12f},
  {"Retro Octave","Octave-stacked synth lead",octave(synth(.67f,.32f,.30f,8,.009f,.24f,.81f,.23f,4300,.16f,.75f),.26f,.5f),{.58f,.61f,.38f,.18f,.28f,.58f},.05f}
 },
 {
  {"Tine Electric","Velocity-driven electric-piano tine",pmSound(synth(0,.06f,.06f,3,.004f,1.20f,.22f,.30f,6700),.23f,3.01f,.29f),{.48f,.60f,.17f,.48f,.30f,.42f},0},
  {"Reed Electric","Warm, gritty electric-piano reed",driven(pmSound(synth(.23f,.14f,.10f,3,.005f,.85f,.25f,.28f,3500),.12f,2,.22f),.85f,1.12f),{.67f,.44f,.13f,.32f,.27f,.46f},0},
  {"Tonewheel","Harmonic drawbar-inspired organ",organSound(.41f,6100,6,1.03f),{.45f,.56f,.38f,.13f,.22f,.40f},0},
  {"Church Pipes","Bright sustained pipe-organ blend",organSound(.79f,9500,1,.95f),{.28f,.76f,.07f,.09f,.47f,.25f},0},
  {"Clavi Funk","Tight picked, string-like clavinet",stringSound(.68f,.20f,.70f,.003f,.08f,6700,1.55f,.02f),{.43f,.72f,.06f,.20f,.08f,.80f},0},
  {"Honky Tines","Bouncy detuned struck keys",pmSound(synth(.25f,.1f,.43f,13,.004f,.67f,.16f,.23f,4800),.12f,2.02f,.22f),{.60f,.52f,.42f,.28f,.20f,.56f},0},
  {"Toy Piano","Small struck inharmonic metal tines",modalSound(.72f,.65f,7900,2.7f,.10f,1.05f,.28f),{.43f,.66f,.09f,.20f,.28f,.62f},0},
  {"Dream Keys","Gentle wide keys with glassy sustain",pmSound(synth(.08f,.33f,.35f,8,.025f,1.2f,.48f,.75f,5700),.11f,2.01f,.85f),{.55f,.51f,.46f,.23f,.62f,.24f},0}
 },
 {
  {"Analog Blanket","Slow warm enveloping analog pad",synth(.45f,.67f,.49f,20,.62f,1.5f,.83f,1.8f,1350,.10f,.4f,.12f),{.76f,.32f,.53f,.06f,.61f,.10f},0},
  {"Glass Aurora","Shimmering digital phase-modulated pad",pmSound(synth(0,.28f,.46f,12,.37f,1.8f,.86f,2.0f,8500),.14f,3.01f,2.5f),{.30f,.76f,.50f,.42f,.79f,.14f},0},
  {"Choir Mist","Soft vowel-colored choral-like texture",airy(synth(.32f,.67f,.37f,10,.60f,1.5f,.91f,2.2f,4300),.055f,610,.65f),{.56f,.47f,.45f,.14f,.75f,.10f},0},
  {"Dark Drone","Dark, weighty two-octave atmospheric pad",octave(synth(.67f,.32f,.42f,14,.86f,1.6f,.87f,2.0f,640,.22f,.15f,.17f),.24f,.5f),{.76f,.28f,.47f,.23f,.69f,.08f},0},
  {"Cinematic Strings","Layered detuned saw ensemble",octave(synth(.67f,.67f,.65f,18,.24f,1.0f,.88f,1.65f,3800,.05f,.32f),.21f,2),{.53f,.61f,.65f,.05f,.68f,.24f},0},
  {"Air Bed","Soft flute-like cloud with audible breath",airy(synth(.08f,.13f,.25f,7,.80f,1.4f,.85f,2.4f,8500),.22f,1700,.18f),{.33f,.70f,.50f,.23f,.80f,.08f},0},
  {"Chorus Pad","Vintage pulse-width movement and chorus",synth(.67f,.67f,.46f,5,.25f,1.5f,.78f,1.20f,2200,.15f,.35f,.13f),{.67f,.46f,.68f,.08f,.48f,.24f},0},
  {"Horizon Brass","Slow-opening bright synth brass pad",synth(.67f,1,.37f,10,.38f,.92f,.85f,1.2f,920,.22f,1.6f,.06f),{.55f,.70f,.33f,.11f,.55f,.28f},0}
 },
 {
  {"Nylon String","Rounded finger-plucked nylon-like string",stringSound(1.38f,.64f,.17f,.003f,.42f,6100,1.35f,.04f),{.62f,.52f,.07f,.07f,.32f,.59f},0},
  {"Steel Pluck","Bright ringing pick with metallic string body",stringSound(1.72f,.27f,.65f,.003f,.48f,8400,1.25f,.04f),{.36f,.72f,.11f,.19f,.39f,.66f},0},
  {"Kalimba","Short metallic thumb-piano-like strike",modalSound(.52f,.39f,7000,2.76f,.055f,1.16f,.25f),{.55f,.56f,.07f,.19f,.29f,.67f},0},
  {"Marimba","Woody pitched mallet with soft overtones",modalSound(.25f,.15f,3900,3.98f,.07f,1.28f,.20f),{.68f,.42f,.05f,.10f,.23f,.65f},0},
  {"Crystal Bell","Long ringing inharmonic bell",modalSound(1.70f,.88f,9500,2.71f,.20f,.86f,.85f),{.24f,.77f,.11f,.43f,.61f,.40f},0},
  {"Harp Drop","Gentle acoustic-like ringing string",stringSound(2.25f,.45f,.14f,.004f,.75f,6600,1.19f,.08f),{.54f,.59f,.13f,.05f,.61f,.44f},0},
  {"Neon Stab","Sharp resonant synth-pluck chords",synth(.67f,.67f,.46f,16,.003f,.16f,.03f,.20f,540,.62f,4.4f),{.34f,.75f,.31f,.22f,.32f,.84f},0},
  {"Bubble Pop","Rounded liquid FM pluck",pmSound(synth(0,.32f,.16f,3,.003f,.22f,.04f,.30f,3900,.20f,.8f),.18f,2.01f,.16f),{.56f,.54f,.25f,.41f,.42f,.71f},0}
 }
};
inline const Classic& styleAt(int c,int i) {return styles[std::clamp(c,0,4)][std::clamp(i-1,0,stylesPerCategory-1)];}
inline Patch factoryStyle(int category,int index) {
    Patch p;p.category=std::clamp(category,0,4);p.style=std::clamp(index,1,stylesPerCategory);
    const auto& preset=styleAt(p.category,p.style);p.m=preset.macros;p.glide=preset.glide;return p;
}
inline constexpr int bellCount=2;
inline constexpr Recipe bellSound(int model,float cutoff,float decay,float release,float gain) {
    auto r=synth(0,0,0,0,.003f,decay,.018f,release,cutoff);
    r.model=model;r.waveFlex=0;r.resetPhase=true;r.modelGain=gain;r.gritLimit=.52f;
    // The modal decay has its own time constants; use the standard amp release
    // and a long, gentle overall envelope rather than prematurely gating the strike.
    r.exponential=false;return r;
}
inline constexpr Classic bells[bellCount]={
    {"Bronze Chime","Tuned bronze bell, shifting inharmonics and long resonant tail",
        bellSound(5,9300,3.8f,1.9f,.93f),{.40f,.60f,.10f,.20f,.49f,.31f},0},
    {"Velvet Bell","Intimate 80s-style FM bell, soft fundamental and glassy strike",
        bellSound(6,7800,1.12f,.58f,.87f),{.47f,.64f,.11f,.27f,.39f,.55f},0}
};
inline const Classic& bellAt(int i){return bells[std::clamp(i-1,0,bellCount-1)];}
inline Patch factoryBell(int i){Patch p;p.category=4;p.bell=std::clamp(i,1,bellCount);p.m=bellAt(p.bell).macros;return p;}
inline int patchSlot(const Patch& p){return p.category==4&&p.bell?30+std::clamp(p.bell,1,bellCount):p.style?23+p.style-1:p.classic?19+p.classic:p.index;}
inline Recipe recipe(const Patch& p) {
    if(p.category==4&&p.bell)return bellAt(p.bell).r;
    if(p.style || p.classic) {
        auto r=p.style?styleAt(p.category,p.style).r:classicAt(p.category,p.classic).r;
        int slot=patchSlot(p);
        // Original voicings inspired by familiar synthesis techniques; do not copy factory data.
        if(p.category==0){
            r.gritLimit=.72f;
            if(slot==20||slot==28){r.attack=.002f;r.decay=slot==20?1.7f:2.1f;r.sustain=slot==20?.22f:.30f;r.pitchDrop=slot==20?13.f:19.f;r.exponential=true;r.modelGain=slot==20?1.6f:1.75f;r.gritLimit=1.f;}
            if(slot==21){r.resonance=.79f;r.filterEnv=4.2f;r.decay=.19f;r.gritLimit=.78f;}
            if(slot==23){r.pick=.19f;r.bodyMix=.10f;r.gritLimit=.27f;}
            if(slot==29){r.ensemble=.40f;r.detune=18.f;r.gritLimit=.9f;}
            if(slot==30){r.waveFlex=0;r.resetPhase=true;r.exponential=true;r.gritLimit=.68f;r.pmRatio=2.f;r.pmDecay=.10f;}
        }else if(p.category==1){
            r.gritLimit=.55f;
            if(slot==21||slot==26){r.ensemble=slot==26?.86f:.78f;r.detune=slot==26?34.f:24.f;r.modelGain=1.28f;if(slot==26){r.octaveBlend=.23f;r.octaveRatio=2.f;}}
            if(slot==20){r.attack=.012f;r.vibrato=.43f;r.gritLimit=.16f;}
            if(slot==24){r.air=.075f;r.gritLimit=.20f;}
        }else if(p.category==2){
            r.gritLimit=.42f;
            if(slot==20||slot==23||slot==24){r.model=4;r.attack=.003f;r.decay=1.35f;r.sustain=.20f;r.exponential=true;r.blend=0;r.modelGain=1.26f;r.pick=slot==24?.65f:.37f;r.pmRatio=slot==24?2.f:3.f;r.gritLimit=slot==24?.60f:.32f;}
            if(slot==21){r.model=3;r.pick=.38f;r.blend=0;r.sub=0;r.octaveBlend=0;r.release=.045f;}
            if(slot==29){r.exponential=true;r.modelGain*=1.22f;}
            if(slot==22){r.ensemble=.42f;r.detune=7.f;}
        }else if(p.category==3){
            r.gritLimit=.22f;
            if(slot==20||slot==21||slot==27){r.ensemble=slot==21?.47f:.66f;r.detune=slot==21?13.f:17.f;r.modelGain=1.25f;}
            if(slot==29){r.pwm=true;r.waveFlex=.22f;r.modelGain=1.1f;}
            if(slot==23){r.ensemble=.40f;r.detune=19.f;r.modelGain=1.17f;}
        }else if(p.category==4){
            r.gritLimit=.24f;
            if(slot==21){r.ensemble=.40f;r.detune=12.f;}
            if(slot==22){r.model=2;r.pick=.13f;r.pmRatio=3.98f;r.pmDepth=0;r.exponential=true;r.modelGain=1.25f;}
            if(slot==20){r.exponential=true;r.decay=1.15f;}
        }
        // Level trims measured on representative monophonic notes or three-note chords.
        // Leave dynamic envelopes intact; do not normalize every note individually.
        if(p.category==0){if(slot==20)r.modelGain*=.93f;if(slot==28)r.modelGain*=1.24f;if(slot==21)r.modelGain*=1.26f;if(slot==23)r.modelGain*=.85f;if(slot==30)r.modelGain*=1.40f;}
        if(p.category==1){if(slot==20)r.modelGain*=.82f;if(slot==22)r.modelGain*=.89f;if(slot==30)r.modelGain*=1.10f;}
        if(p.category==3&&(slot==25||slot==26))r.modelGain*=1.55f;
        if(p.category==4){if(slot==23)r.modelGain*=.78f;if(slot==28)r.modelGain*=.76f;if(slot==27)r.modelGain*=.87f;}
        return r;
    }
    constexpr Recipe bases[]{
        {.22f,.90f,.20f,3,.006f,.24f,.77f,.12f,1000,.025f,.48f},
        {.72f,.42f,.31f,8,.014f,.28f,.72f,.22f,3700,.06f,.06f},
        {.20f,.52f,.28f,5,.018f,.68f,.42f,.38f,3000,.14f,.08f},
        {.48f,.78f,.36f,14,.32f,1.3f,.77f,1.4f,2400,.04f,.04f},
        {.38f,.82f,.24f,6,.004f,.22f,.06f,.24f,4500,.09f,.05f}};
    auto r=bases[std::clamp(p.category,0,4)];
    uint32_t s=0x9e3779b9u+uint32_t(p.index+1)*1627u+uint32_t(p.category)*599u;
    auto vary=[&](float v,float amount){return clip(v+(rand01(s)-.5f)*amount);};
    r.wave=vary(r.wave,.50f); r.second=vary(r.second,.54f);
    r.blend=vary(r.blend,.25f); r.detune*=mix(.45f,1.65f,rand01(s));
    r.attack*=mix(.55f,1.65f,rand01(s)); r.decay*=mix(.6f,1.6f,rand01(s));
    r.release*=mix(.6f,1.6f,rand01(s)); r.cutoff*=mix(.62f,1.55f,rand01(s));
    r.fm*=mix(.35f,1.8f,rand01(s)); return r;
}
// Performance effect ranges use musical intent, not arbitrary normalized DSP bounds.
struct SpaceVoicing {float width,echo,room,maximum;const char* description;};
inline SpaceVoicing spaceVoicing(const Patch& p){
    int slot=patchSlot(p);
    switch(p.category){
        case 0:
            if(slot==20||slot==28)return {.91f,.02f,.10f,.90f,"Mono / wide harmonics"};
            if(slot==23||slot==24||slot==25||slot==26)return {.28f,.04f,.72f,.80f,"DI / room"};
            if(slot==29)return {1.00f,.03f,.20f,.90f,"Focused / wide"};
            if(slot==30)return {.27f,.09f,.47f,.75f,"Dry / room"};
            return {.72f,.20f,.27f,.85f,"Dry / stereo"};
        case 1:
            if(slot==21||slot==26)return {.78f,.38f,.48f,.94f,"Focused / wide"};
            return {.30f,.84f,.49f,.95f,"Dry / echo"};
        case 2:return {.57f,.13f,.64f,.90f,"Dry / room"};
        case 3:if(slot==29)return {.95f,.10f,.64f,.95f,"Dry / chorus"};return {.72f,.23f,.90f,1.f,"Near / vast"};
        default:if(slot==31)return {.39f,.21f,.96f,.95f,"Near / hall"};if(slot==32)return {.52f,.42f,.75f,.95f,"Dry / trails"};return {.27f,.70f,.69f,.95f,"Dry / trails"};
    }
}
inline Patch factory(int category,int index) {
    Patch p; p.category=std::clamp(category,0,4); p.index=std::clamp(index,0,19);
    constexpr float base[5][6]={{.63f,.38f,.21f,.27f,.10f,.8f},{.43f,.65f,.43f,.38f,.3f,.65f},
        {.68f,.43f,.34f,.23f,.38f,.42f},{.58f,.39f,.66f,.22f,.65f,.18f},{.42f,.67f,.42f,.32f,.38f,.8f}};
    uint32_t s=0x8ac14f7u+uint32_t(category*101+index*7919);
    for(int i=0;i<6;++i) p.m[i]=clip(base[p.category][i]+(rand01(s)-.5f)*.38f,.04f,.94f);
    p.glide=p.category==0?.08f:p.category==1?.11f:0.f;
    return p;
}
inline Patch factorySlot(int category,int slot){
    if(category==4&&slot>=31)return factoryBell(slot-30);
    slot=std::clamp(slot,0,totalPerCategory-1);
    return slot<20?factory(category,slot):slot<23?factoryClassic(category,slot-19):factoryStyle(category,slot-22);
}
// Four performance macros, mapped to the original six automatable parameters.
enum SoundMacro { Tone, Motion, Shape, Room, SoundMacroCount };
inline constexpr std::array<int,4> macroPrimary{Brightness,Movement,Punch,Space};
inline constexpr std::array<int,4> macroSecondary{Warmth,Texture,-1,-1};
inline constexpr std::array<const char*,4> soundMacroNames{"Tone","Motion","Shape","Space"};
inline Patch setSoundMacro(Patch p,int group,float value) {
    group=std::clamp(group,0,3);value=clip(value);
    int primary=macroPrimary[group],secondary=macroSecondary[group];
    float delta=value-p.m[primary];
    p.m[primary]=value;
    if(secondary>=0) {
        float coupling=group==Tone?-.42f:(p.category==0?.18f:.34f);
        p.m[secondary]=clip(p.m[secondary]+delta*coupling);
    }
    return p;
}
inline std::array<bool,6> expandLocks(const std::array<bool,4>& l) {
    std::array<bool,6> out{};
    for(int g=0;g<4;++g)if(l[g]) {
        out[macroPrimary[g]]=true;
        if(macroSecondary[g]>=0)out[macroSecondary[g]]=true;
    }
    return out;
}
inline Patch variation(Patch p,uint32_t& seed,const std::array<bool,6>& locked,bool fresh) {
    auto n=p;
    if(fresh) {
        // Favour independent style designs: fresh sounds change actual synthesis families.
        float choice=rand01(seed);
        int slot=choice<.68f?23+int(rand01(seed)*stylesPerCategory):choice<.87f?20+int(rand01(seed)*3):int(rand01(seed)*20);
        if(slot==patchSlot(p))slot=slot>=23?23+(slot-23+1)%stylesPerCategory:slot>=20?20+(slot-20+1)%3:(slot+1)%20;
        n=factorySlot(p.category,slot);
    }
    n.gain=p.gain; if(!fresh)n.glide=p.glide;
    const auto anchor=factorySlot(n.category,patchSlot(n));
    for(int g=0;g<4;++g){
        int i=macroPrimary[g];float base=anchor.m[i],cur=n.m[i];
        // An anchored excursion prevents repeatedly generated variations drifting to extremes.
        float radius=n.category==0&&g==Room?.13f:.29f;
        float low=std::min(cur,clip(base-radius)),high=std::max(cur,clip(base+radius));
        float amount=fresh?.18f:.30f;
        if(g==Room&&n.category==0)amount*=.55f;
        float val=clip(cur+(rand01(seed)-.5f)*amount,low,high);
        n=setSoundMacro(n,g,val);
    }
    for(int i=0;i<6;++i)if(locked[i])n.m[i]=p.m[i];
    return n;
}
struct Tables {
    static constexpr int N=1024, Levels=10;
    std::array<std::array<std::array<float,N+1>,4>,Levels> table{};
    Tables() {
        for(int l=0;l<Levels;++l) {
            int harmonics=1<<l;
            for(int w=0;w<4;++w) {
                auto& t=table[l][w]; float peak=0;
                for(int i=0;i<N;++i) {
                    float a=2*pi*float(i)/N, v=0;
                    for(int h=1;h<=harmonics;++h) {
                        float c=0;
                        if(w==0) c=h==1?1.f:0.f;
                        if(w==1 && h%2) c=((h%4==1)?1.f:-1.f)/float(h*h);
                        if(w==2) c=((h%2)?1.f:-1.f)/float(h);
                        if(w==3 && h%2) c=1.f/float(h);
                        if(c!=0) v+=c*std::sin(a*h);
                    }
                    t[i]=v; peak=std::max(peak,std::abs(v));
                }
                for(int i=0;i<N;++i) t[i]/=std::max(.01f,peak);
                t[N]=t[0];
            }
        }
    }
    float read(float phase,float shape,int level) const {
        phase-=std::floor(phase); float x=phase*N;
        int i=std::min(int(x),N-1);
        float w=clip(shape)*3; int a=std::min(int(w),2);
        auto& t=table[std::clamp(level,0,Levels-1)];
        return mix(mix(t[a][i],t[a][i+1],x-i),mix(t[a+1][i],t[a+1][i+1],x-i),w-a);
    }
};
struct Stereo { float l=0,r=0; };
class Engine {
    struct Voice {
        int note=-1,ch=0,stage=0; bool held=false,sustained=false; uint64_t age=0;
        float velocity=0,env=0,freq=440,target=440,phase=0,left=0,right=0,mod=0,sub=0,lfo=0;
        float filterL=0,filterR=0,filter2L=0,filter2R=0,rel=0,lastL=0,lastR=0;
        float octave=0, time=0, ic1L=0,ic2L=0,ic1R=0,ic2R=0;
        size_t stringPos=0,stringAge=0;
        float stringPrevious=0,form1a=0,form1b=0,form2a=0,form2b=0,body=0;
        Recipe sound{}; int category=2;
        std::array<float,6> stack{};
        std::array<float,8> bellPhase{};
        float tine=0,tineMod=0,gritL=0,gritR=0,gritDcL=0,gritDcR=0;
        bool quickRelease=false;float sweepScale=1;
    };
    struct Delay {
        std::vector<float> b; size_t pos=0;
        void init(size_t n) { b.assign(n,0); pos=0; }
        float read(float samples) const {
            float p=float(pos)-clip(samples,1.f,float(b.size()-2)); if(p<0) p+=float(b.size());
            size_t i=size_t(p); return mix(b[i],b[(i+1)%b.size()],p-float(i));
        }
        void write(float x) { b[pos]=x;if(++pos==b.size()) pos=0; }
    };
    Tables tables;
    std::array<Voice,16> voices{};
    std::vector<float> strings; size_t stringStride=0;
    std::array<bool,16> pedal{};
    std::array<float,16> bend{};
    std::array<float,16> lastFreq{};
    Delay dl,dr,cl,cr;
    std::array<Delay,4> rv;
    std::array<float,4> damp{};
    Patch target{},smooth{};
    Recipe currentRecipe{};
    float sr=48000, smoothing=.001f, fxphase=0,tempo=120, outNorm=1;
    SpaceVoicing fxVoice=spaceVoicing(target);
    float bassMix=0,fxWidth=0,fxEcho=0,fxRoom=0,lowSide=0,lowSide2=0,hpCoeff=0,gritDcK=0,gritFilterK=0;
    std::array<float,2> sendLow{},sendLow2{};
    Stereo stolenTail{};
    uint64_t clock=0; uint32_t rng=0x731adf2u;
    static float hz(int n) { return 440.f*std::exp2(float(n-69)/12.f); }
    static void advance(float& p,float step) { p+=step;p-=std::floor(p); }
    void release(Voice& v) { if(v.stage && v.stage!=4) { v.stage=4;v.rel=v.env; } }
public:
    void prepare(double rate) {
        sr=float(std::clamp(rate,8000.,384000.)); smoothing=1-std::exp(-1/(.025f*sr));
        stringStride=size_t(sr/5.f)+8;strings.assign(stringStride*voices.size(),0);
        dl.init(size_t(sr*1.6f)+8); dr.init(size_t(sr*1.6f)+8);
        cl.init(size_t(sr*.05f)+8);cr.init(size_t(sr*.05f)+8);
        constexpr float times[]{.0297f,.0371f,.0411f,.0533f};
        for(int i=0;i<4;++i) rv[i].init(size_t(sr*times[i])+4);
        voices={};pedal={};bend={};lastFreq={};damp={};clock=0;fxphase=0;outNorm=1;stolenTail={};
        smooth=target; currentRecipe=recipe(target);rng=0x731adf2u;
        fxVoice=spaceVoicing(target);bassMix=target.category==0?1.f:0.f;
        fxWidth=fxVoice.width;fxEcho=fxVoice.echo;fxRoom=fxVoice.room;
        hpCoeff=1-std::exp(-2*pi*145.f/sr);gritDcK=1-std::exp(-2*pi*9.f/sr);gritFilterK=std::min(.85f,1-std::exp(-2*pi*std::min(9500.f,sr*.30f)/sr));sendLow={};sendLow2={};lowSide=lowSide2=0;
    }
    void setPatch(Patch p) {
        if(p.index!=target.index || p.category!=target.category || p.classic!=target.classic || p.style!=target.style || p.bell!=target.bell) currentRecipe=recipe(p);
        target=p;fxVoice=spaceVoicing(p);
    }
    void setTempo(double bpm) { tempo=float(std::clamp(bpm,45.,240.)); }
    void noteOn(int ch,int n,float vel) {
        ch=std::clamp(ch,0,15);
        Voice* v=nullptr;
        for(auto& x:voices) if(x.stage==0){v=&x;break;}
        if(!v) v=&*std::min_element(voices.begin(),voices.end(),[](auto& a,auto& b){
            if((a.stage==4)!=(b.stage==4)) return a.stage==4;
            return a.stage==4?a.env<b.env:a.age<b.age;
        });
        if(v->stage){stolenTail.l+=v->lastL;stolenTail.r+=v->lastR;}
        *v={};v->ch=ch;v->note=n;v->age=++clock;v->stage=1;v->held=true;
        v->velocity=std::pow(clip(vel),.65f);v->target=hz(n);
        bool legato=false;
        for(auto& q:voices)if(&q!=v&&q.stage&&q.held&&q.ch==ch)legato=true;
        v->freq=target.glide>.001f&&lastFreq[ch]>0&&legato?lastFreq[ch]:v->target; lastFreq[ch]=v->target;
        v->phase=rand01(rng); v->left=v->phase;v->right=v->phase;v->sub=v->phase;
        v->mod=rand01(rng);v->lfo=rand01(rng);v->sound=currentRecipe;v->category=target.category;
        v->octave=v->phase;
        int slot=patchSlot(target);
        bool mono=target.category==0&&(slot==20||slot==21||slot==22||slot==28||slot==29||slot==30||slot==27);
        if(mono){
            for(auto& q:voices)if(&q!=v&&q.stage&&q.ch==ch){
                q.held=false;q.sustained=false;q.quickRelease=true;release(q);
            }
            if(legato)v->sweepScale=0;
        }
        if(v->sound.ensemble>0)for(auto& ph:v->stack)ph=rand01(rng);
        if(v->sound.resetPhase) v->phase=v->left=v->right=v->sub=v->mod=v->octave=v->lfo=0;
    }
    void noteOff(int ch,int n) {
        for(auto& v:voices) if(v.stage&&v.ch==ch&&v.note==n&&v.held) {
            v.held=false; if(pedal[ch]) v.sustained=true; else release(v);
        }
    }
    void sustain(int ch,bool on) { pedal[ch]=on;if(!on) for(auto& v:voices) if(v.ch==ch&&v.sustained){v.sustained=false;release(v);} }
    void allOff(int ch,bool hard=false) { pedal[ch]=false;lastFreq[ch]=0;for(auto& v:voices) if(v.ch==ch){v.held=false;v.sustained=false;if(hard){v.stage=0;}else release(v);} }
    void pitch(int ch,float v){bend[ch]=clip(v,-1,1)*2;}
    Stereo next() {
        for(int i=0;i<6;++i) smooth.m[i]+=(target.m[i]-smooth.m[i])*smoothing;
        smooth.gain+=(target.gain-smooth.gain)*smoothing;
        smooth.glide+=(target.glide-smooth.glide)*smoothing;
        smooth.grit+=(target.grit-smooth.grit)*smoothing;
        auto& m=smooth.m; float warm=m[0],bright=m[1],motion=m[2],tex=m[3],space=m[4],punch=m[5];
        Stereo o=stolenTail; float voiceCount=0;
        stolenTail.l*=1-std::min(1.f,1/(.003f*sr));stolenTail.r*=1-std::min(1.f,1/(.003f*sr));
        for(auto& v:voices) {
            if(!v.stage) continue;
            const auto& r=v.sound;
            v.time+=1/sr;
            float a=std::max(.003f,r.attack*mix(2.0f,.45f,punch));
            float d=std::max(.035f,r.decay*mix(1.5f,.62f,punch));
            float su=clip(r.sustain*mix(1.18f,.76f,punch));
            float re=v.quickRelease?.008f:std::max(.025f,r.release*mix(1.6f,.68f,punch));
            if(v.stage==1){v.env+=1/(a*sr);if(v.env>=1){v.env=1;v.stage=2;}}
            else if(v.stage==2){if(r.exponential)v.env=su+(1-su)*std::exp(-std::max(0.f,v.time-a)*4.f/d);else v.env-=(1-su)/(d*sr);if(v.env<=su+.0005f){v.env=su;v.stage=3;}}
            else if(v.stage==3) v.env+=(su-v.env)*smoothing;
            else {v.env-=std::max(.00001f,v.rel)/(re*sr);if(v.env<=0){v.stage=0;continue;}}
            if(smooth.glide<.001f) v.freq=v.target;
            else v.freq+=(v.target-v.freq)*(1-std::exp(-1/(sr*mix(.008f,.38f,smooth.glide))));
            float lfo=std::sin(v.lfo*2*pi);
            advance(v.lfo,mix(.17f,5.2f,motion)/sr);
            float sweep=r.pitchDrop*v.sweepScale*std::exp(-v.time/.025f);
            float vib=r.vibrato*motion*std::min(1.f,v.time/.16f);
            float f=v.freq*std::exp2((bend[v.ch]+lfo*(motion*.10f+vib)+sweep)/12.f);
            f=std::min(f,sr*.20f);
            float detune=r.detune*mix(.5f,1.8f,motion);
            float fL=f*std::exp2(-detune/1200.f),fR=f*std::exp2(detune/1200.f);
            // Conservative harmonic limit also leaves room for phase modulation.
            int level=std::clamp(int(std::floor(std::log2(std::max(1.f,sr*.30f/(f*1.04f))))),0,Tables::Levels-1);
            float pm=r.pmDepth*std::exp(-v.time/std::max(.02f,r.pmDecay))*mix(.45f,1.5f,tex)*mix(.4f,1.f,v.velocity);
            if(v.category==0&&r.pmDepth>.30f&&r.pmRatio==2.f)pm*=mix(.45f,1.35f,bright);
            // Reduce modulation at very high notes to avoid excessive foldback.
            pm*=clip((sr*.38f-f*r.pmRatio)/(sr*.12f));
            float phaseMod=std::sin(v.mod*2*pi)*(r.fm*tex*.20f+pm);
            float wave=clip(r.wave+((bright-.5f)*.43f-(warm-.5f)*.20f)*r.waveFlex);
            float c=tables.read(v.phase+phaseMod,wave,level);
            float l=tables.read(v.left+phaseMod,r.second,level),rr=tables.read(v.right+phaseMod,r.second,level);
            if(r.resetPhase&&r.pitchDrop>0&&r.wave<.05f){
                // Add only upper harmonics to the sine; the sub fundamental stays intact.
                float h=clip((bright-.12f)/.78f);
                float harmonic=(2*f<sr*.4f?.29f*std::sin(4*pi*v.phase):0.f)+(3*f<sr*.4f?.21f*std::sin(6*pi*v.phase):0.f)+(5*f<sr*.4f?.10f*std::sin(10*pi*v.phase):0.f);
                c+=h*harmonic;l=rr=c;
            }
            if(v.category==1&&r.wave<.06f&&r.vibrato>.25f&&3*f<sr*.37f){
                c+=.16f*clip((bright-.18f)/.72f)*std::sin(v.phase*6*pi);
            }
            if(r.pwm){
                // Band-limited pulse from two phase-shifted saws; a gentle LFO changes duty cycle.
                float duty=clip(.43f+lfo*.15f*motion+(bright-.5f)*.13f,.19f,.78f);
                auto pulse=[&](float ph){
                    return (tables.read(ph,.6666667f,level)-tables.read(ph+duty,.6666667f,level))*.68f;
                };
                c=mix(c,pulse(v.phase),.68f);l=mix(l,pulse(v.left),.68f);rr=mix(rr,pulse(v.right),.68f);
            }
            float sub=std::sin(v.sub*2*pi)*r.sub;
            float oct=std::sin(v.octave*2*pi)*r.octaveBlend;
            // The string is a fractional-delay feedback model with a shaped pluck excitation.
            if(r.model==1 && stringStride>4) {
                size_t base=size_t(&v-voices.data())*stringStride;
                float damp=clip(r.stringDamp*mix(1.05f,.55f,bright),.03f,.95f);
                float delay=clip(sr/f-damp,2.f,float(stringStride-3));
                float read=float(v.stringPos)-delay;if(read<0)read+=float(stringStride);
                size_t ri=size_t(read);
                bool filled=v.stringAge>=size_t(std::ceil(delay))+1;
                float noise=(rand01(rng)*2-1);
                // An initial period combines harmonics and pick noise, then recirculates and decays.
                float exc=.52f*std::sin(v.phase*2*pi)+mix(.12f,.46f,bright)*tables.read(v.phase,.67f,level)+noise*(.03f+r.pick*mix(.12f,.40f,bright));
                float y=filled?mix(strings[base+ri],strings[base+(ri+1)%stringStride],read-float(ri)):exc;
                float filtered=mix(y,v.stringPrevious,damp);v.stringPrevious=y;
                float stringDecay=r.stringDecay*mix(1.50f,.65f,punch);
                float fb=std::exp(-2.5f/(std::max(5.f,f)*std::max(.08f,stringDecay)));
                strings[base+v.stringPos]=filled?filtered*fb:exc;
                v.stringPos=(v.stringPos+1)%stringStride;v.stringAge=std::min(v.stringAge+1,stringStride);
                float body=std::sin(v.phase*2*pi)*std::exp(-v.time/std::max(.08f,stringDecay*.4f));
                c=mix(y,body,r.bodyMix)*1.12f;
                l=rr=c;sub=oct=0;
            } else if(r.model==2) {
                // Inharmonic modal/struck instrument: partials die at different rates.
                float baseTone=std::sin(v.phase*2*pi), metal=std::sin(v.mod*2*pi)*clip((sr*.43f-f*r.pmRatio)/(sr*.08f));
                float upper=2*f<sr*.43f?std::sin(v.phase*4*pi):0.f;
                float third=3*f<sr*.43f?std::sin(v.phase*6*pi):0.f;
                float decay=std::max(.035f,r.decay);
                float hit=std::exp(-v.time/(decay*.25f));
                c=.66f*baseTone+(.12f+.46f*r.pick)*mix(.48f,1.35f,bright)*metal*std::exp(-v.time/(decay*.63f))
                    +upper*.20f*hit*mix(.4f,1.4f,bright)+third*.10f*r.pick*hit*mix(.4f,1.5f,bright);
                l=rr=c;sub=oct=0;
            } else if(r.model==5) {
                // Bronze-like tuned modes. The strike's inharmonic partials fade
                // sooner than the tuned body; a split mode creates natural beating.
                constexpr float ratio[]{.5f,1.f,1.196f,1.999f,2.008f,2.51f,3.14f,4.21f};
                constexpr float weight[]{.16f,.66f,.11f,.22f,.13f,.12f,.10f,.08f};
                constexpr float tau[]{2.8f,2.5f,.5f,1.5f,1.35f,.48f,.25f,.095f};
                float sum=0;
                for(int j=0;j<8;++j){
                    float ff=f*ratio[j];
                    float anti=clip((sr*.43f-ff)/(sr*.08f));
                    float colour=j<2?1.f:mix(.22f,1.65f,bright)*mix(.60f,1.25f,v.velocity);
                    sum+=weight[j]*colour*anti*std::sin(v.bellPhase[j]*2*pi)*std::exp(-v.time/tau[j]);
                    advance(v.bellPhase[j],std::min(ff/sr,.48f));
                }
                c=sum;l=rr=c;sub=oct=0;
            } else if(r.model==6) {
                // Independent carrier and 3.5:1 modulator, with a warmer
                // pitched body below the brief metallic FM strike.
                float keyScale=clip(1.15f-.17f*std::log2(std::max(55.f,f)/220.f),.24f,1.3f);
                float index=(.20f+1.25f*bright)*mix(.4f,1.f,v.velocity)*keyScale;
                index*=std::exp(-v.time/.19f)*clip((sr*.35f-f*3.5f)/(sr*.12f));
                float core=std::sin(v.phase*2*pi+index*std::sin(v.bellPhase[0]*2*pi));
                float low=std::sin(v.bellPhase[1]*2*pi);
                float overtone=std::sin(v.bellPhase[2]*2*pi)*std::exp(-v.time/.14f)*clip((sr*.42f-f*5.01f)/(sr*.1f));
                c=.85f*core+.20f*low+.24f*bright*overtone;
                advance(v.bellPhase[0],std::min(f*3.5f/sr,.48f));
                advance(v.bellPhase[1],f*.5f/sr);
                advance(v.bellPhase[2],std::min(f*5.01f/sr,.48f));
                l=rr=c;sub=oct=0;
            } else if(r.model==4) {
                // Two FM pairs: sustained body and short velocity-sensitive tine strike.
                float keyScale=clip(1.2f-std::log2(std::max(55.f,f)/220.f)*.15f,.35f,1.3f);
                float index=(.12f+.72f*bright)*v.velocity*v.velocity*keyScale;
                float anti=clip((sr*.39f-f*r.pmRatio)/(sr*.14f));
                float bodyIndex=(.09f+.29f*std::exp(-v.time/.23f))*index*anti;
                float hitIndex=(.16f+.84f*r.pick)*index*std::exp(-v.time/.12f)*anti;
                float body=std::sin(2*pi*v.phase+2*pi*bodyIndex*std::sin(2*pi*v.mod));
                float tine=std::sin(2*pi*v.tine+2*pi*hitIndex*std::sin(2*pi*v.tineMod));
                c=.82f*body+.32f*tine*v.velocity*std::exp(-v.time/.31f)*clip((sr*.4f-f*5.01f)/(sr*.12f));
                advance(v.tine,std::min(f*2.002f/sr,.45f));advance(v.tineMod,std::min(f*5.01f/sr,.45f));
                l=rr=c;sub=oct=0;
            } else if(r.model==3) {
                // Drawbar harmonics band-limited individually.
                auto partial=[&](int h,float gain){return f*h<sr*.43f?std::sin(v.phase*2*pi*h)*gain:0.f;};
                float harmonics=mix(.40f,1.80f,bright);
                c=partial(1,.56f)+partial(2,.27f)+harmonics*(partial(3,.23f*r.pick)+partial(4,.25f*r.pick)+partial(6,.13f*r.pick)+partial(8,.09f*r.pick));
                l=rr=c;sub=oct=0;
            }
            if(r.ensemble>0) {
                // Six independently phased saw satellites plus the central oscillator;
                // unequal pitch spacing reduces synchronized beating.
                constexpr float cents[]{-.98f,-.53f,-.19f,.17f,.57f,1.03f};
                float sl=0,srgt=0;
                for(int j=0;j<6;++j){
                    float sf=f*std::exp2(cents[j]*detune*2.4f/1200.f);
                    int lev=std::clamp(int(std::floor(std::log2(std::max(1.f,sr*.30f/sf)))),0,Tables::Levels-1);
                    float sample=tables.read(v.stack[j],.6666667f,lev);
                    float pan=(j%2==0?.78f:.22f);
                    sl+=sample*pan;srgt+=sample*(1-pan);
                    advance(v.stack[j],sf/sr);
                }
                l=mix(c,sl*.36f,r.ensemble);rr=mix(c,srgt*.36f,r.ensemble);
            }
            advance(v.phase,f/sr);advance(v.left,fL/sr);advance(v.right,fR/sr);advance(v.mod,std::min(r.pmRatio*f/sr,.48f));advance(v.sub,f*.5f/sr);advance(v.octave,std::min(r.octaveRatio*f/sr,.48f));
            float noise=(rand01(rng)*2-1)*(tex*tex*.032f+r.air*mix(.5f,1.3f,tex));
            float xL=c*(1-r.blend)+l*r.blend+sub+noise+oct;
            float xR=c*(1-r.blend)+rr*r.blend+sub+noise+oct;
            if(v.category==0){float mid=(xL+xR)*.5f;xL=mix(mid,xL,.32f);xR=mix(mid,xR,.32f);}
            if(r.formant>0) {
                // Two damped band-pass resonances supply vowel/reed-like color.
                auto band=[&](float x,float hz,float& s1,float& s2){
                    float t=std::tan(pi*clip(hz,100.f,sr*.37f)/sr),q=.38f;
                    float a=1/(1+t*(t+q)),b=t*a,d=t*b;
                    float v3=x-s2,v1=a*s1+b*v3,v2=s2+b*s1+d*v3;s1=2*v1-s1;s2=2*v2-s2;return v1*q;
                };
                float center=r.formant*mix(.75f,1.35f,bright),input=(xL+xR)*.5f;
                float vocal=band(input,center,v.form1a,v.form1b)+.7f*band(input,center*2.35f,v.form2a,v.form2b);
                xL=mix(xL,vocal*1.8f,r.formantMix);xR=mix(xR,vocal*1.8f,r.formantMix);
            }
            float toneSlope=(v.category==3&&r.cutoff<900.f)?3.1f:4.4f;
            float cutoff=clip(r.cutoff*std::exp2((bright-.5f)*toneSlope-(warm-.5f)*1.4f+v.env*punch*.9f+lfo*motion*.34f+r.filterEnv*std::exp(-v.time/std::max(.03f,d)))*std::sqrt(f/220.f),60.f,sr*.40f);
            float k=1-std::exp(-2*pi*cutoff/sr);
            if(r.resonance>0) {
                // Topology-preserving state-variable lowpass, stable under moving cutoff.
                float g=std::tan(pi*cutoff/sr), q=2.f-1.82f*r.resonance;
                float a1=1/(1+g*(g+q)),a2=g*a1,a3=g*a2;
                auto filter=[&](float x,float& i1,float& i2) {
                    float v3=x-i2,v1=a1*i1+a2*v3,v2=i2+a2*i1+a3*v3;
                    i1=2*v1-i1;i2=2*v2-i2;return v2;
                };
                v.filter2L=filter(xL,v.ic1L,v.ic2L);v.filter2R=filter(xR,v.ic1R,v.ic2R);
            } else {
                v.filterL+=k*(xL-v.filterL);v.filterR+=k*(xR-v.filterR);
                v.filter2L+=k*(v.filterL-v.filter2L);v.filter2R+=k*(v.filterR-v.filter2R);
            }
            float baseDrive=1+warm*.8f+tex*1.3f;
            float drive=baseDrive+r.driveBoost*mix(.65f,1.5f,tex);
            constexpr float categoryGain[]{1.25f,1.3f,1.05f,1.f,1.65f};
            float amp=v.env*v.velocity*.29f*categoryGain[v.category]*r.modelGain;
            float compensation=r.driveBoost>0?std::sqrt(baseDrive*drive):drive;
            v.lastL=std::tanh(v.filter2L*drive)/compensation*amp;
            v.lastR=std::tanh(v.filter2R*drive)/compensation*amp;
            // Character is independent of Tone: parallel saturation before the amp envelope.
            // Acoustic/pad voices get a restrained effect; trap and Reese can be aggressive.
            float grit=clip(smooth.grit)*std::max(.42f,r.gritLimit)*clip((sr*.4f-f)/(sr*.20f));
            float gDrive=drive+12.f*grit;
            // Uneven saturation contributes even harmonics in addition to the odd harmonics.
            // Normalize to the original drive compensation, so Grit is not a volume fader.
            float bias=.62f*grit;
            float extra=0;
            if((r.wave>.92f||r.pitchDrop>0)&&r.model==0){
                // Already-square or already-heavy basses need another harmonic dimension,
                // rather than just clipping the same flat waveform again.
                if(2*f<sr*.36f)extra+=.20f*std::sin(4*pi*v.phase);
                if(3*f<sr*.36f)extra+=.09f*std::sin(6*pi*v.phase);
            }
            auto character=[&](float x,float clean,float& mem,float& dc){
                float wet=(std::tanh(x*gDrive+bias)-std::tanh(bias))*(.92f/compensation);
                dc+=gritDcK*(wet-dc);
                mem+=gritFilterK*(wet-dc-mem);
                return mix(clean,mem*amp,clip(grit*.90f,0.f,.85f))+extra*amp*grit;
            };
            if(grit>.0001f){
                v.lastL=character(v.filter2L,v.lastL,v.gritL,v.gritDcL);
                v.lastR=character(v.filter2R,v.lastR,v.gritR,v.gritDcR);
            }else{v.gritL=v.gritR=v.gritDcL=v.gritDcR=0;}
            o.l+=v.lastL;o.r+=v.lastR;
            voiceCount+=v.env;
        }
        float norm=1/std::sqrt(std::max(1.f,voiceCount*.65f));
        outNorm+=(norm-outNorm)*smoothing; o.l*=outNorm;o.r*=outNorm;
        advance(fxphase,.31f/sr);
        // Space is a proper send, not a barely audible delay mix. Its profile tracks the preset.
        bassMix+=((target.category==0?1.f:0.f)-bassMix)*smoothing;
        fxWidth+=(fxVoice.width-fxWidth)*smoothing;
        fxEcho+=(fxVoice.echo-fxEcho)*smoothing;
        fxRoom+=(fxVoice.room-fxRoom)*smoothing;
        Stereo dry=o,send=o;
        if(bassMix>.0001f){
            // Two serial high-pass stages on the bass send. Generate audible upper harmonics
            // from sub-only patches; this signal never replaces the dry fundamental.
            float mid=(o.l+o.r)*.5f;
            float upper=std::tanh(mid*14.f)*.21f-mid*.35f;
            auto high=[&](float x,int i){
                sendLow[i]+=hpCoeff*(x-sendLow[i]);float h=x-sendLow[i];
                sendLow2[i]+=hpCoeff*(h-sendLow2[i]);return h-sendLow2[i];
            };
            send.l=mix(o.l,high(o.l+upper,0),bassMix);
            send.r=mix(o.r,high(o.r+upper,1),bassMix);
        }else{sendLow={};sendLow2={};}
        float cL=cl.read(sr*(.012f+.0035f*std::sin(fxphase*2*pi)));
        float cR=cr.read(sr*(.019f+.0045f*std::sin((fxphase+.5f)*2*pi)));
        cl.write(send.l);cr.write(send.r);
        float width=space*fxWidth;
        // Wet-only modulation on bass; gentle dry blending for other instruments.
        o.l=dry.l+width*(cL*(.84f+.55f*bassMix)-dry.l*.24f*(1-bassMix));
        o.r=dry.r+width*(cR*(.84f+.55f*bassMix)-dry.r*.24f*(1-bassMix));
        float dt=60.f/tempo*.75f*sr;
        float dL=dl.read(dt),dR=dr.read(dt*1.33f);
        float delayWet=space*fxEcho*.62f,fb=.22f+space*fxEcho*.36f;
        dl.write(send.l+dR*fb);dr.write(send.r+dL*fb);
        o.l+=dL*delayWet;o.r+=dR*delayWet;
        float q[4];float sum=0;
        for(int i=0;i<4;++i){q[i]=rv[i].read(float(rv[i].b.size()-2));sum+=q[i];}
        for(int i=0;i<4;++i){
            damp[i]+=.24f*((q[i]-sum*.5f)-damp[i]);
            rv[i].write((i%2?send.r:send.l)*.34f+damp[i]*(.54f+space*fxRoom*.27f));
        }
        o.l+=(q[0]+q[1]-q[2])*.77f*space*fxRoom;
        o.r+=(q[2]+q[3]-q[0])*.77f*space*fxRoom;
        // M/S high-pass on bass side only, preserving low-end mono compatibility.
        float mid=(o.l+o.r)*.5f,side=(o.l-o.r)*.5f;
        lowSide+=hpCoeff*(side-lowSide);float hi=side-lowSide;
        lowSide2+=hpCoeff*(hi-lowSide2);
        side=mix(side,hi-lowSide2,bassMix);
        o={mid+side,mid-side};
        // Soft safety ceiling, not a mastering limiter.
        return {std::tanh(o.l*smooth.gain*1.6f)*.96f,std::tanh(o.r*smooth.gain*1.6f)*.96f};
    }
};
} // namespace instinct
