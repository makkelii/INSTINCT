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
