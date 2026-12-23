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
}

namespace instinct {
// Landscape instrument chassis. All boxes use the same integer geometry as JUCE.
struct StudioLayout {
    UIBox header,nav,portrait,controls,description,screen,undo,discover,keys;
    std::array<UIBox,3> rows,hotspots;
};
inline StudioLayout studioLayout(int w,int h) {
    StudioLayout l;
    int margin=std::max(14,w/49),gap=std::max(12,w/65);
    int top=margin,headerH=std::clamp(h/10,48,70),navH=std::clamp(h/19,30,40);
    l.header={margin,top,w-2*margin,headerH};top+=headerH+8;
    l.nav={margin,top,w-2*margin,navH};top+=navH+gap;
    int keyH=std::clamp(h/10,49,76);
    l.keys={margin,h-margin-keyH,w-2*margin,keyH};
    int contentH=l.keys.y-top-gap;
    int artSize=std::min(contentH,int((w-2*margin-gap)*.55f));
    l.portrait={margin,top+(contentH-artSize)/2,artSize,artSize};
    l.controls={l.portrait.right()+gap,top,w-margin-l.portrait.right()-gap,contentH};
    int pad=std::clamp(l.controls.w/22,12,22);
    UIBox inner{l.controls.x+pad,l.controls.y+pad,l.controls.w-2*pad,l.controls.h-2*pad};
    int descH=std::clamp(contentH/7,43,66);
    l.description={inner.x,inner.y,inner.w,descH};
    int actionH=std::clamp(contentH/9,34,48),meterH=25;
    l.discover={inner.x+88,inner.bottom()-actionH,inner.w-88,actionH};
    l.undo={inner.x,inner.bottom()-actionH,78,actionH};
    l.screen={inner.x,l.undo.y-meterH-8,inner.w,meterH};
    int rowTop=l.description.bottom()+5,rowH=(l.screen.y-rowTop-6)/3;
    for(int i=0;i<3;i++) l.rows[i]={inner.x,rowTop+i*rowH,inner.w,rowH};
    auto centre=[&](float x,float y,int size){
        return UIBox{l.portrait.x+int(std::lround(x*artSize/360.f))-size/2,
          l.portrait.y+int(std::lround(y*artSize/360.f))-size/2,size,size};
    };
    int size=std::clamp(int(artSize*.19f),53,110);
    l.hotspots[0]=centre(136,120,size);l.hotspots[1]=centre(239,101,size);
    l.hotspots[2]=centre(201,194,size);
    return l;
}
}

namespace instinct {
// Printed instrument faceplate. The bank selector is a narrow rail, the
// portrait remains centred, and the three macro strips form an adjacent column.
inline StudioLayout faceplateLayout(int w,int h){
    StudioLayout l;
    int margin=std::max(14,w/49),gap=std::max(10,w/85),top=margin;
    int headerH=std::clamp(h/10,48,70);
    l.header={margin,top,w-2*margin,headerH};top+=headerH+gap;
    int keyH=std::clamp(h/9,52,80);
    l.keys={margin,h-margin-keyH,w-2*margin,keyH};
    int contentH=l.keys.y-top-gap;
    int railW=std::clamp(w/8,97,145);
    l.nav={margin,top,railW,contentH};
    int artSize=std::min(contentH,int((w-2*margin-railW-2*gap)*.59f));
    l.portrait={l.nav.right()+gap,top+(contentH-artSize)/2,artSize,artSize};
    l.controls={l.portrait.right()+gap,top,w-margin-l.portrait.right()-gap,contentH};
    int pad=std::clamp(l.controls.w/18,12,22);
    UIBox inner{l.controls.x+pad,l.controls.y+pad,l.controls.w-2*pad,l.controls.h-2*pad};
    int descH=std::clamp(contentH/6,54,76);
    l.description={inner.x,inner.y,inner.w,descH};
    l.screen={inner.x,inner.bottom()-30,inner.w,30};
    int rowTop=l.description.bottom()+7,rowH=(l.screen.y-rowTop-5)/3;
    for(int i=0;i<3;i++)l.rows[i]={inner.x,rowTop+i*rowH,inner.w,rowH};
    int actionH=std::clamp(contentH/10,31,43);
    l.undo={l.nav.x,l.nav.bottom()-actionH,l.nav.w,actionH};
    l.discover={l.nav.x,l.undo.y-actionH-5,l.nav.w,actionH};
    auto centre=[&](float x,float y,int size){
        return UIBox{l.portrait.x+int(std::lround(x*artSize/360.f))-size/2,
          l.portrait.y+int(std::lround(y*artSize/360.f))-size/2,size,size};
    };
    int size=std::clamp(int(artSize*.19f),53,110);
    l.hotspots[0]=centre(136,120,size);l.hotspots[1]=centre(239,101,size);
    l.hotspots[2]=centre(201,190,std::clamp(int(artSize*.155f),45,92));
    return l;
}
}
