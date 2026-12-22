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
    int classic=0; // 0 = original bank; 1..3 = hand-designed classic recipes
};
struct Recipe {
    float wave, second, blend, detune, attack, decay, sustain, release, cutoff, fm, sub;
    float resonance=0, filterEnv=0, pitchDrop=0, pmDepth=0, pmRatio=2, pmDecay=.3f, octaveBlend=0, octaveRatio=2, vibrato=0, waveFlex=1;
    bool resetPhase=false;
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
inline Recipe recipe(const Patch& p) {
    if(p.classic) return classicAt(p.category,p.classic).r;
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
inline Patch factory(int category,int index) {
    Patch p; p.category=std::clamp(category,0,4); p.index=std::clamp(index,0,19);
    constexpr float base[5][6]={{.63f,.38f,.21f,.27f,.10f,.8f},{.43f,.65f,.43f,.38f,.3f,.65f},
        {.68f,.43f,.34f,.23f,.38f,.42f},{.58f,.39f,.66f,.22f,.65f,.18f},{.42f,.67f,.42f,.32f,.38f,.8f}};
    uint32_t s=0x8ac14f7u+uint32_t(category*101+index*7919);
    for(int i=0;i<6;++i) p.m[i]=clip(base[p.category][i]+(rand01(s)-.5f)*.38f,.04f,.94f);
    p.glide=p.category==0?.08f:p.category==1?.11f:0.f;
    return p;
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
        // Bias toward the independently designed Classics instead of unrestricted noise.
        if(rand01(seed)<.48f){
            int i=1+int(rand01(seed)*3);
            if(i==p.classic)i=i%3+1;
            n=factoryClassic(p.category,i);
        } else {
            int i=int(rand01(seed)*20);
            if(!p.classic&&i==p.index)i=(i+1)%20;
            n=factory(p.category,i);
        }
    }
    n.gain=p.gain; if(!fresh)n.glide=p.glide;
    const auto anchor=n.classic?factoryClassic(n.category,n.classic):factory(n.category,n.index);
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
        Recipe sound{}; int category=2;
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
    std::array<bool,16> pedal{};
    std::array<float,16> bend{};
    std::array<float,16> lastFreq{};
    Delay dl,dr,cl,cr;
    std::array<Delay,4> rv;
    std::array<float,4> damp{};
    Patch target{},smooth{};
    Recipe currentRecipe{};
    float sr=48000, smoothing=.001f, fxphase=0,tempo=120, outNorm=1;
    Stereo stolenTail{};
    uint64_t clock=0; uint32_t rng=0x731adf2u;
    static float hz(int n) { return 440.f*std::exp2(float(n-69)/12.f); }
    static void advance(float& p,float step) { p+=step;p-=std::floor(p); }
    void release(Voice& v) { if(v.stage && v.stage!=4) { v.stage=4;v.rel=v.env; } }
public:
    void prepare(double rate) {
        sr=float(std::clamp(rate,8000.,384000.)); smoothing=1-std::exp(-1/(.025f*sr));
        dl.init(size_t(sr*1.6f)+8); dr.init(size_t(sr*1.6f)+8);
        cl.init(size_t(sr*.05f)+8);cr.init(size_t(sr*.05f)+8);
        constexpr float times[]{.0297f,.0371f,.0411f,.0533f};
        for(int i=0;i<4;++i) rv[i].init(size_t(sr*times[i])+4);
        voices={};pedal={};bend={};lastFreq={};damp={};clock=0;fxphase=0;outNorm=1;stolenTail={};
        smooth=target; currentRecipe=recipe(target);
    }
    void setPatch(Patch p) {
        if(p.index!=target.index || p.category!=target.category || p.classic!=target.classic) currentRecipe=recipe(p);
        target=p;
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
        v->freq=target.glide>.001f&&lastFreq[ch]>0?lastFreq[ch]:v->target; lastFreq[ch]=v->target;
        v->phase=rand01(rng); v->left=v->phase;v->right=v->phase;v->sub=v->phase;
        v->mod=rand01(rng);v->lfo=rand01(rng);v->sound=currentRecipe;v->category=target.category;
        v->octave=v->phase;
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
            float re=std::max(.025f,r.release*mix(1.6f,.68f,punch));
            if(v.stage==1){v.env+=1/(a*sr);if(v.env>=1){v.env=1;v.stage=2;}}
            else if(v.stage==2){v.env-= (1-su)/(d*sr);if(v.env<=su){v.env=su;v.stage=3;}}
            else if(v.stage==3) v.env+=(su-v.env)*smoothing;
            else {v.env-=std::max(.00001f,v.rel)/(re*sr);if(v.env<=0){v.stage=0;continue;}}
            if(smooth.glide<.001f) v.freq=v.target;
            else v.freq+=(v.target-v.freq)*(1-std::exp(-1/(sr*mix(.008f,.38f,smooth.glide))));
            float lfo=std::sin(v.lfo*2*pi);
            advance(v.lfo,mix(.17f,5.2f,motion)/sr);
            float sweep=r.pitchDrop*std::exp(-v.time/.025f);
            float vib=r.vibrato*motion*std::min(1.f,v.time/.16f);
            float f=v.freq*std::exp2((bend[v.ch]+lfo*(motion*.10f+vib)+sweep)/12.f);
            f=std::min(f,sr*.20f);
            float detune=r.detune*mix(.5f,1.8f,motion);
            float fL=f*std::exp2(-detune/1200.f),fR=f*std::exp2(detune/1200.f);
            // Conservative harmonic limit also leaves room for phase modulation.
            int level=std::clamp(int(std::floor(std::log2(std::max(1.f,sr*.30f/(f*1.04f))))),0,Tables::Levels-1);
            float pm=r.pmDepth*std::exp(-v.time/std::max(.02f,r.pmDecay))*mix(.45f,1.5f,tex)*mix(.4f,1.f,v.velocity);
            // Reduce modulation at very high notes to avoid excessive foldback.
            pm*=clip((sr*.38f-f*r.pmRatio)/(sr*.12f));
            float phaseMod=std::sin(v.mod*2*pi)*(r.fm*tex*.20f+pm);
            float wave=clip(r.wave+((bright-.5f)*.27f-(warm-.5f)*.16f)*r.waveFlex);
            float c=tables.read(v.phase+phaseMod,wave,level);
            float l=tables.read(v.left+phaseMod,r.second,level),rr=tables.read(v.right+phaseMod,r.second,level);
            float sub=std::sin(v.sub*2*pi)*r.sub;
            float oct=std::sin(v.octave*2*pi)*r.octaveBlend;
            advance(v.phase,f/sr);advance(v.left,fL/sr);advance(v.right,fR/sr);advance(v.mod,std::min(r.pmRatio*f/sr,.48f));advance(v.sub,f*.5f/sr);advance(v.octave,std::min(r.octaveRatio*f/sr,.48f));
            float noise=(rand01(rng)*2-1)*tex*tex*.032f;
            float xL=c*(1-r.blend)+l*r.blend+sub+noise+oct;
            float xR=c*(1-r.blend)+rr*r.blend+sub+noise+oct;
            float cutoff=clip(r.cutoff*std::exp2((bright-.5f)*4.4f-(warm-.5f)*1.4f+v.env*punch*.9f+lfo*motion*.34f+r.filterEnv*std::exp(-v.time/std::max(.03f,d)))*std::sqrt(f/220.f),60.f,sr*.40f);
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
            float drive=1+warm*.8f+tex*1.3f;
            constexpr float categoryGain[]{1.25f,1.3f,1.05f,1.f,1.65f};
            float amp=v.env*v.velocity*.29f*categoryGain[v.category];
            v.lastL=std::tanh(v.filter2L*drive)/drive*amp;
            v.lastR=std::tanh(v.filter2R*drive)/drive*amp;
            o.l+=v.lastL;o.r+=v.lastR;
            voiceCount+=v.env;
        }
        float norm=1/std::sqrt(std::max(1.f,voiceCount*.65f));
        outNorm+=(norm-outNorm)*smoothing; o.l*=outNorm;o.r*=outNorm;
        advance(fxphase,.31f/sr);
        float chorus=space*(.06f+motion*.17f);
        float l=cl.read(sr*(.012f+.0035f*std::sin(fxphase*2*pi)));
        float r=cr.read(sr*(.017f+.0035f*std::sin((fxphase+.5f)*2*pi)));
        cl.write(o.l);cr.write(o.r);o.l=mix(o.l,l,chorus);o.r=mix(o.r,r,chorus);
        float dt=60.f/tempo*.75f*sr;
        float dL=dl.read(dt),dR=dr.read(dt*1.33f);
        float delayWet=space*space*.24f, fb=.20f+space*.33f;
        dl.write(o.l+dR*fb);dr.write(o.r+dL*fb);
        o.l+=dL*delayWet;o.r+=dR*delayWet;
        float q[4];float sum=0;
        for(int i=0;i<4;++i){q[i]=rv[i].read(float(rv[i].b.size()-2));sum+=q[i];}
        for(int i=0;i<4;++i){
            damp[i]+=.24f*((q[i]-sum*.5f)-damp[i]);
            rv[i].write((i%2?o.r:o.l)*.18f+damp[i]*(.55f+space*.20f));
        }
        o.l+=(q[0]+q[1]-q[2])*.34f*space;o.r+=(q[2]+q[3]-q[0])*.34f*space;
        // Soft safety ceiling, not a mastering limiter.
        return {std::tanh(o.l*smooth.gain*1.6f)*.96f,std::tanh(o.r*smooth.gain*1.6f)*.96f};
    }
};
} // namespace instinct
