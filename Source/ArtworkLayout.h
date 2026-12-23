#pragma once
#include <array>
#include <algorithm>
#include <cmath>

namespace instinct {
struct UIBox {
    int x=0,y=0,w=0,h=0;
    int right() const { return x+w; }
    int bottom() const { return y+h; }
    int cx() const { return x+w/2; }
    int cy() const { return y+h/2; }
    bool contains(UIBox b) const { return b.x>=x&&b.y>=y&&b.right()<=right()&&b.bottom()<=bottom(); }
    bool overlaps(UIBox b) const { return x<b.right()&&right()>b.x&&y<b.bottom()&&bottom()>b.y; }
};
struct ArtworkLayout {
    UIBox art,nose;
    std::array<UIBox,4> knobs,labels;
};
// All positions are relative to the single paper canvas; coordinates refer to the embedded 360x360 asset.
inline ArtworkLayout artworkLayout(int width,int height){
    ArtworkLayout out;
    int square=std::min(height,int(width*.67f));
    out.art={(width-square)/2,(height-square)/2,square,square};
    auto centre=[&](float x,float y,int size){
        int cx=out.art.x+int(std::lround(x*square/360.f)),cy=out.art.y+int(std::lround(y*square/360.f));
        return UIBox{cx-size/2,cy-size/2,size,size};
    };
    constexpr float points[4][2]={{136,120},{240,101},{148,294},{213,312}};
    out.nose=centre(201,194,std::clamp(int(std::lround(square*.17f)),52,106));
    int labelW=std::clamp(out.art.x-20,92,170);
    for(int i=0;i<4;++i){
        int size=i<2?std::clamp(int(std::lround(square*.21f)),58,108):std::clamp(int(std::lround(square*.166f)),49,92);
        out.knobs[i]=centre(points[i][0],points[i][1],size);
        int lx=i%2?out.art.right()+8:out.art.x-labelW-8;
        out.labels[i]={lx,out.knobs[i].cy()-25,labelW,23};
    }
    return out;
}
}

namespace instinct {
struct SeppoLayout {
    UIBox art,nose;
    std::array<UIBox,3> knobs,labels;
};
// Art is slightly oversized vertically for a print-like crop. Three responsive hotspots.
inline SeppoLayout seppoLayout(int width,int height) {
    SeppoLayout out;
    int square=std::min(int(height*1.04f),int(width*.73f));
    out.art={(width-square)/2,(height-square)/2,square,square};
    auto centre=[&](float x,float y,int size){
        int cx=out.art.x+int(std::lround(x*square/360.f)),cy=out.art.y+int(std::lround(y*square/360.f));
        return UIBox{cx-size/2,cy-size/2,size,size};
    };
    int size=std::clamp(int(std::lround(square*.205f)),58,110);
    out.knobs[0]=centre(136,120,size);out.knobs[1]=centre(240,101,size);
    out.nose=centre(201,194,std::clamp(int(std::lround(square*.17f)),52,100));
    out.knobs[2]=out.nose;
    int labelW=std::clamp(out.art.x-14,70,152);
    for(int i=0;i<2;++i){
        int x=i?width-10-labelW:10;
        out.labels[i]={x,out.knobs[i].cy()-14,labelW,36};
    }
    out.labels[2]={10,out.nose.cy()+30,labelW,36};
    return out;
}
}

namespace instinct {
struct MuzzlePoint { float x,y; };
inline float expressionStep(float current,float target,float seconds){
    target=std::clamp(target,0.f,1.f);
    float k=1.f-std::exp(-std::clamp(seconds,0.f,.1f)/(target>current?.065f:.11f));
    float value=current+(target-current)*k;
    return std::abs(value-target)<.001f?target:value;
}
inline MuzzlePoint muzzleWarp(float x,float y,float a){
    a=std::clamp(a,0.f,1.f);
    float dx=(x-201.f)/66.f,dy=(y-193.f)/60.f;
    float w=std::max(0.f,1.f-dx*dx-dy*dy);w*=w;
    // Lift, narrow and compress the snout; soft falloff preserves the portrait.
    return {x+(x-201.f)*.40f*a*w,y+21.f*a*w+(y-193.f)*.26f*a*w};
}
}
