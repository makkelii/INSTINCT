#pragma once
#include <algorithm>
#include <cmath>

namespace instinct {
struct FacePoint {float x,y;};
inline float unit(float x){return std::clamp(x,0.f,1.f);}
inline float film(float x){x=unit(x);return x*x*(3-2*x);}
inline float bump(float x,float centre,float width){float z=(x-centre)/width;return std::exp(-z*z);}
inline float plateau(float v,float lo,float hi,float feather){return film((v-lo+feather)/feather)*film((hi+feather-v)/feather);}
struct FacePixel {
    FacePoint skin,inside;
    float shade=1,opening=0;
};
// A single skin texture warped with continuously parameterized muscle regions.
// The second texture is ONLY the interior of a mouth revealed by its moving aperture.
inline FacePixel faceRig(float x,float y,float a){
    a=unit(a);FacePixel out{{x,y},{x,y},1,0};
    if(a<=0||x<125||x>=283||y<123||y>=272)return out;
    float mask=film((x-125)/14.f)*film((283-x)/14.f)*film((y-123)/14.f)*film((272-y)/16.f);
    float nose=plateau(x,170,244,20)*plateau(y,159,212,15);
    float lip=bump(x,204,53)*bump(y,224,16);
    float cheeks=(bump(x,160,20)+bump(x,252,18))*bump(y,205,31);
    // Nose translates without changing width; lip and cheeks travel independently.
    float dy=a*mask*(11.5f*nose+15.f*lip+6.5f*cheeks);
    float dx=a*mask*(x-204.f)*(-.07f*cheeks); // outward bunching of cheek tissue
    // Skin above the rising nose buckles into curved, increasingly deep furrows.
    float fold=0;
    for(int i=0;i<3;i++){
        float width=42.f-i*7.f, cx=201.f+i*1.1f;
        float u=(x-cx)/width;
        if(std::abs(u)>=1)continue;
        float strength=film(1-std::abs(u))*film(a*1.35f-i*.11f);
        float yy=157.f-i*8.6f+7.f*u*u+1.6f*u;
        float d=y-yy;
        // Move upper and lower sides of each fold in opposite directions.
        dy+=mask*a*strength*2.7f*std::exp(-d*d/18.f)*std::tanh(d/.95f);
        // A shaded valley and adjacent lit ridge, not transparent line art.
        fold+=strength*(.63f*bump(d,0,1.35f)-.14f*bump(d,2.4f,1.9f));
    }
    out.skin={x+dx,y+dy};out.shade=std::clamp(1-mask*fold,.35f,1.10f);
    // Real moving mouth aperture. The teeth/interior aren't mixed over the face:
    // they are occluded behind the upper lip until the geometry opens.
    float u=(x-204.f)/49.f;
    if(std::abs(u)<1.f){
        float shape=std::sqrt(std::max(0.f,1-u*u));
        float line=233.f+4.f*(1-u*u);
        float lift=a*(13.f+8.f*(1-u*u)+3.5f*u)*shape;
        float top=line-lift,bottom=line+6.f*a*shape;
        if(bottom>top){
            float coverage=unit((y-top)*1.25f)*unit((bottom-y)*1.25f);
            float v=unit((y-top)/(bottom-top));
            float sx=204.f+u*44.f;
            float syTop=207.f+12.f*(1-u*u)-4.f*u;
            float syBottom=231.f+13.f*(1-u*u);
            out.inside={sx,syTop+(syBottom-syTop)*v};
            out.opening=coverage;
        }
    }
    return out;
}
}
