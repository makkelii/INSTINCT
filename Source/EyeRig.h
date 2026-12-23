#pragma once
#include "FaceRig.h"

namespace instinct {
struct EyeRegion { float x,y,rx,ry,angle; };
inline constexpr EyeRegion eyeRegions[2]={{136.f,120.f,13.f,9.f,.04f},{239.f,101.f,13.f,10.f,-.28f}};
struct EyePixel { FacePoint skin; };
// Inverse deform the actual portrait. The pupil and iris are squeezed between
// moving lids, while the nearby fur follows a continuous, monotonic map.
// The corners remain fixed, while the upper lid travels further than the lower.
inline EyePixel eyeRig(float x,float y,int eye,float openness) {
    auto e=eyeRegions[std::clamp(eye,0,1)];
    float c=std::cos(e.angle),s=std::sin(e.angle),dx=x-e.x,dy=y-e.y;
    float u=c*dx+s*dy,v=-s*dx+c*dy;
    if(std::abs(u)>=e.rx*1.65f||std::abs(v)>=e.ry*2.35f||openness>=1.f)return {{x,y}};
    float influence=film((1.65f-std::abs(u)/e.rx)/.90f);
    float close=(1.f-std::clamp(openness,.035f,1.f))*influence;
    float top=-e.ry+1.50f*e.ry*close,bottom=e.ry-.50f*e.ry*close;
    float bound=e.ry*2.35f,source=v;
    if(v<top)source=-bound+(v+bound)*(bound-e.ry)/(top+bound);
    else if(v>bottom)source=e.ry+(v-bottom)*(bound-e.ry)/(bound-bottom);
    else source=-e.ry+(v-top)*(2*e.ry)/(bottom-top);
    return {{e.x+c*u-s*source,e.y+s*u+c*source}};
}
inline float eyeOpenness(float dial,float blink,float grit){
    return std::clamp((.36f+.64f*unit(dial))*(1.f-.17f*unit(grit))*(1.f-.97f*unit(blink)),.035f,1.f);
}
}
