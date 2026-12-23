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
    float lip=plateau(x,180,231,28)*bump(y,218,23);
    float cheeks=(bump(x,165,23)+bump(x,250,20))*bump(y,191,35);
    // Nose translates without changing width; lip and cheeks travel independently.
    float dy=a*mask*(17.0f*nose+15.f*lip+10.f*cheeks);
    float dx=a*mask*(x-204.f)*(-.055f*cheeks); // outward bunching of cheek tissue
    // Skin above the rising nose buckles into curved, increasingly deep furrows.
    float fold=0;
    for(int i=0;i<3;i++){
        float width=49.f-i*8.f, cx=201.f+i*1.0f;
        float u=(x-cx)/width;
        if(std::abs(u)>=1)continue;
        float strength=film((1-std::abs(u))/.48f)*film(a*1.38f-i*.125f);
        float yy=156.f-i*8.0f+17.f*u*u+2.6f*u;
        float d=y-yy;
        // Move upper and lower sides of each fold in opposite directions.
        dy+=mask*a*strength*2.3f*std::exp(-d*d/24.f)*std::tanh(d/1.45f);
        // A shaded valley and adjacent lit ridge, not transparent line art.
        fold+=strength*(.49f*bump(d,0,1.8f)-.15f*bump(d,2.8f,2.4f));
    }
    // Lateral lip elevators bunch skin alongside the nose, forming two
    // short curved furrows that connect the bridge to the raised jowls.
    for(int side:{-1,1}){
        float v=(y-183.f)/30.f;
        if(std::abs(v)>=1.f)continue;
        float curve=204.f+side*(45.f-9.f*v*v+4.f*v);
        float d=x-curve;
        float strength=film((1-std::abs(v))/.65f)*film(a);
        dx+=mask*strength*2.7f*std::exp(-d*d/27.f)*std::tanh(d/1.5f);
        fold+=strength*(.37f*bump(d,0,2.1f)-.12f*bump(d,float(side)*3.f,2.3f));
    }
    out.skin={x+dx,y+dy};out.shade=std::clamp(1-mask*fold,.35f,1.10f);
    // Real moving mouth aperture. The teeth/interior aren't mixed over the face:
    // they are occluded behind the upper lip until the geometry opens.
    float u=(x-204.f)/49.f;
    if(std::abs(u)<1.f){
        float shape=std::pow(std::max(0.f,1-u*u),.85f);
        float line=231.f+5.f*(1-u*u);
        float lift=a*(13.f+20.f*std::abs(u)+5.f*u)*shape;
        float top=line-lift,bottom=line+7.f*a*shape;
        if(bottom>top){
            float coverage=unit((y-top)*.72f)*unit((bottom-y)*.72f);
            float v=unit((y-top)/(bottom-top));
            float sx=204.f+u*49.f;
            float syTop=205.f+13.f*(1-u*u)-5.f*u;
            float syBottom=218.f+13.f*(1-u*u)-2.f*u;
            out.inside={sx,syTop+(syBottom-syTop)*v};
            out.opening=coverage;
        }
    }
    return out;
}
}
