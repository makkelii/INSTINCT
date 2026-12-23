#pragma once
#include "Engine.h"

namespace instinct {
// Nine selected sound archetypes per category. Other legacy recipes remain loadable by old sessions.
inline constexpr int curatedCount=9;
// Original slots 0..19, Classics 20..22, Styles 23..30.
inline constexpr int roster[5][curatedCount]={
    {20,28,22,21,23,29,30,24,27}, // 808 Sub, Crunch 808, Mini Bass, Acid Line, Fingerstyle, Reese
    {20,21,22,24,23,30,26,25,28}, // Whistle, Super Saw, Pulse, Flute, Silk, Octave
    {20,24,21,25,27,22,30,26,29}, // FM piano, reed, house organ, tonewheel, clavi, brass
    {20,21,22,25,26,27,29,23,24}, // strings, analog, digital, choir, drone, cinematic
    {20,21,22,23,25,28,27,31,32}  // bell, pluck, mallet, nylon, kalimba, harp
};
inline int curatedIndex(const Patch& p){
    int slot=patchSlot(p);
    for(int i=0;i<curatedCount;++i)if(roster[std::clamp(p.category,0,4)][i]==slot)return i;
    return -1;
}
inline Patch curatedPreset(int c,int i){
    c=std::clamp(c,0,4);i=std::clamp(i,0,curatedCount-1);
    auto p=factorySlot(c,roster[c][i]);
    // Mix-ready starting points in normalized UI coordinates. No extra effect chain required.
    constexpr float wet[5][9]={{.10f,.12f,.10f,.15f,.14f,.22f,.13f,.11f,.09f},
        {.31f,.29f,.19f,.34f,.23f,.27f,.32f,.21f,.27f},{.28f,.22f,.24f,.27f,.13f,.24f,.35f,.35f,.28f},
        {.55f,.52f,.59f,.55f,.49f,.52f,.42f,.52f,.59f},{.36f,.31f,.26f,.31f,.27f,.40f,.48f,.53f,.37f}};
    constexpr float dirt[5][9]={{.05f,.24f,.12f,.14f,.05f,.18f,.12f,.09f,.03f},
        {.02f,.06f,.08f,.02f,.05f,.06f,.08f,.11f,.07f},{.04f,.14f,.08f,.08f,.10f,.06f,.04f,.04f,.02f},
        {.02f,.02f,.02f,.01f,.03f,.02f,.09f,.02f,.025f},{.03f,.06f,.02f,.02f,.03f,.02f,.01f,.025f,.03f}};
    p.m[Space]=wet[c][i]*spaceVoicing(p).maximum;p.grit=dirt[c][i];
    return p;
}
inline const Classic& curatedInfo(int c,int i) {
    int slot=roster[std::clamp(c,0,4)][std::clamp(i,0,curatedCount-1)];
    return slot>=31?bellAt(slot-30):slot>=23?styleAt(c,slot-22):classicAt(c,slot-19);
}
inline Patch discover(Patch current,uint32_t& seed){
    int old=curatedIndex(current),pick=int(rand01(seed)*curatedCount);
    if(pick==old)pick=(pick+1+int(rand01(seed)*(curatedCount-1)))%curatedCount;
    auto p=curatedPreset(current.category,pick);p.gain=current.gain;return p;
}
// Keep every adjustment near the designed sound, rather than exposing the DSP limits.
struct Range {float lo,hi;};
inline constexpr std::array<int,5> toneParams{Brightness,Warmth,Texture,Movement,Punch};
inline constexpr std::array<int,1> spaceParams{Space};
inline constexpr std::array<const char*,3> dialNames{"Tone","Space","Grit"};
inline Patch dialAnchor(const Patch& p){
    int i=curatedIndex(p);return i>=0?curatedPreset(p.category,i):factorySlot(p.category,patchSlot(p));
}
inline Range curatedRange(const Patch& p,int dial){
    if(dial==2)return {0.f,1.f};
    auto a=dialAnchor(p);int c=std::clamp(p.category,0,4);
    if(dial==0){
        constexpr float depth[]{.34f,.31f,.32f,.33f,.31f};
        float base=a.m[Brightness],d=depth[c];return {clip(base-d,.10f,.90f),clip(base+d,.10f,.94f)};
    }
    return {0.f,spaceVoicing(p).maximum};
}
inline float dialValue(const Patch& p,int dial){
    if(dial==2)return clip(p.grit);
    auto r=curatedRange(p,dial);float v=p.m[dial==0?Brightness:Space];
    return clip((v-r.lo)/std::max(.0001f,r.hi-r.lo));
}
inline const char* dialDescription(const Patch& p,int dial){
    if(dial==1)return spaceVoicing(p).description;
    int slot=patchSlot(p);
    if(dial==0){
        if(p.category==0&&(slot==20||slot==28))return "Sub / harmonics";
        if(p.category==0&&slot==30)return "Round / donk";
        if(p.category==1&&(slot==21||slot==26))return "Smooth / anthem";
        if(p.category==4&&slot==21)return "Soft / snappy";
        if(p.category==4&&slot>=31)return "Soft / metallic";
        if(p.category==2&&(slot==20||slot==24))return "Soft / bell attack";
        if(p.category==0&&slot==23)return "Finger / bite";
        return "Warm / bright";
    }
    if(p.category==0&&(slot==20||slot==28||slot==29))return "Clean / crunch";
    if(p.category==2&&(slot==20||slot==24))return "Clean / bark";
    return "Clean / driven";
}
inline Patch setCuratedDial(Patch p,int dial,float norm){
    if(dial==2){p.grit=clip(norm);return p;}
    auto a=dialAnchor(p);auto bounds=curatedRange(p,dial);
    float v=mix(bounds.lo,bounds.hi,clip(norm));
    if(dial==0){
        float delta=v-a.m[Brightness];p.m[Brightness]=v;
        p.m[Warmth]=clip(a.m[Warmth]-.62f*delta);
        auto r=recipe(a);float textureLink=r.driveBoost>0?.14f:r.pmDepth>0?.22f:0.f;
        p.m[Texture]=clip(a.m[Texture]+textureLink*delta);
        int slot=patchSlot(p);
        // Couple only the important performance dimensions of a particular instrument.
        if((p.category==0&&slot==30)||(p.category==4&&slot==21)){
            p.m[Punch]=clip(a.m[Punch]+.45f*delta,.15f,.95f);
        }
        if(p.category==1&&(slot==21||slot==26))p.m[Movement]=clip(a.m[Movement]+.52f*delta,.18f,.85f);
    }else p.m[Space]=v;
    return p;
}
}
