#include "Engine.h"
#include "ArtworkLayout.h"
#include "FaceRig.h"
#include "EyeRig.h"
#include "Curated.h"
#include <iostream>
#include <cstdlib>
#include <fstream>
#include <string>
#include <chrono>
#include <memory>
using namespace instinct;
void check(bool b,const char* m){if(!b){std::cerr<<"FAIL: "<<m<<'\n';std::exit(1);}}
struct Stats {double energy=0;float peak=0;int samples=0;void add(Stereo x){
    check(std::isfinite(x.l)&&std::isfinite(x.r),"non-finite sample");
    peak=std::max({peak,std::abs(x.l),std::abs(x.r)});check(peak<=.961f,"ceiling");
    energy+=double(x.l)*x.l+double(x.r)*x.r;++samples;
} double rms()const{return std::sqrt(energy/(2*std::max(1,samples)));}};
void le(std::ofstream& f,uint32_t x,int n){for(int i=0;i<n;++i)f.put(char((x>>(i*8))&255));}
void demo(Engine& e,const std::string& path){
    constexpr int rate=44100, seconds=25, n=rate*seconds;
    std::ofstream f(path,std::ios::binary);check(bool(f),"open WAV");
    f.write("RIFF",4);le(f,36+n*4,4);f.write("WAVEfmt ",8);le(f,16,4);le(f,1,2);le(f,2,2);
    le(f,rate,4);le(f,rate*4,4);le(f,4,2);le(f,16,2);f.write("data",4);le(f,n*4,4);
    for(int cat=0;cat<5;++cat){
        e.setPatch(factoryClassic(cat,1));e.prepare(rate);e.setTempo(100);
        int root=cat==0?36:cat==1?60:48;
        for(int i=0;i<rate*5;++i){
            if(cat==2||cat==3){
                if(i==0){for(int x:{0,3,7,10})e.noteOn(0,root+x,.8f);}
                if(i==rate*2){for(int x:{0,3,7,10})e.noteOff(0,root+x);for(int x:{-2,2,5,9})e.noteOn(0,root+x,.8f);}
                if(i==rate*4) e.allOff(0);
            }else{
                constexpr int notes[]{0,7,3,10,7,12,10,3};
                int step=rate/2;
                if(i%step==0&&i<step*8)e.noteOn(0,root+notes[i/step],.83f);
                if(i%step==step*3/4&&i<step*8)e.allOff(0);
            }
            auto x=e.next();float fade=std::min(1.f,float(rate*5-i)/2205.f);
            for(float s:{x.l,x.r})le(f,uint16_t(int16_t(std::clamp(s*fade,-1.f,1.f)*32767.f)),2);
        }
    }
}
int main(int argc,char** argv){
    auto start=std::chrono::steady_clock::now();
    int tested=0;
    for(int w=760;w<=1500;w+=37)for(int h=590;h<=1000;h+=41){
        UIBox canvas{0,0,w-24,h-245};
        auto layout=artworkLayout(canvas.w,canvas.h);
        check(canvas.contains(layout.art),"artwork outside canvas");
        check(layout.art.contains(layout.nose),"nose outside image");
        for(int i=0;i<4;++i){
            check(layout.art.contains(layout.knobs[i]),"hotspot outside image");
            check(!layout.knobs[i].overlaps(layout.nose),"nose overlaps hotspot");
            check(canvas.contains(layout.labels[i]),"label outside canvas");
            UIBox detail=layout.labels[i];detail.y+=detail.h+5;
            check(canvas.contains(detail),"description outside canvas");
            for(int j=0;j<i;++j){
                check(!layout.knobs[i].overlaps(layout.knobs[j]),"hotspots overlap");
                check(!layout.labels[i].overlaps(layout.labels[j]),"labels overlap");
            }
        }
        ++tested;
    }
    std::cout<<tested<<" canvas sizes: artwork, hotspots, nose and labels PASS\n";
    for(int w=640;w<=1100;w+=23)for(int h=568;h<=976;h+=34){
        UIBox canvas{0,0,w-24,h-247};
        auto l=seppoLayout(canvas.w,canvas.h);
        check(canvas.contains(l.nose),"new nose outside canvas");
        for(int i=0;i<3;++i){
            check(canvas.contains(l.knobs[i]),"new control outside canvas");
            if(i<2)check(!l.knobs[i].overlaps(l.nose),"new nose overlap");
            check(canvas.contains(l.labels[i]),"new value label outside canvas");
            UIBox header=l.labels[i];header.y-=22;header.h=20;
            UIBox footer=l.labels[i];footer.y+=35;footer.h=28;
            check(canvas.contains(header)&&canvas.contains(footer),"new callout outside canvas");
            for(int j=0;j<i;++j)check(!l.labels[i].overlaps(l.labels[j]),"new labels overlap");
        }
        check(!l.knobs[0].overlaps(l.knobs[1]),"new eyes overlap");
    }
    std::cout<<"273 SEPPO canvas configurations PASS\n";
    int studioCases=0;
    for(int w=800;w<=1320;w+=10){
        int h=w*7/10;auto l=studioLayout(w,h);UIBox canvas{0,0,w,h};
        for(auto b:{l.header,l.nav,l.portrait,l.controls,l.description,l.screen,l.undo,l.discover,l.keys})
            check(canvas.contains(b)&&b.w>0&&b.h>0,"studio box bounds");
        check(l.portrait.w==l.portrait.h&&!l.portrait.overlaps(l.controls)&&!l.controls.overlaps(l.keys),"studio panel geometry");
        for(int i=0;i<3;i++){
            check(l.controls.contains(l.rows[i])&&l.rows[i].h>=52,"studio sliders undersized");
            check(l.portrait.contains(l.hotspots[i]),"studio hotspot outside art");
            check(!l.rows[i].overlaps(l.description)&&!l.rows[i].overlaps(l.screen),"studio row overlap");
            for(int j=0;j<i;j++)check(!l.hotspots[i].overlaps(l.hotspots[j])&&!l.rows[i].overlaps(l.rows[j]),"studio control overlap");
        }
        studioCases++;
    }
    for(int w=880;w<=1320;w+=10){
        int h=w*7/10;auto l=faceplateLayout(w,h);UIBox canvas{0,0,w,h};
        for(auto b:{l.header,l.nav,l.portrait,l.controls,l.description,l.screen,l.undo,l.discover,l.keys})
            check(canvas.contains(b)&&b.w>0&&b.h>0,"faceplate box bounds");
        check(l.portrait.w==l.portrait.h&&!l.nav.overlaps(l.portrait)&&!l.portrait.overlaps(l.controls)&&!l.controls.overlaps(l.keys),"faceplate panel geometry");
        check(l.nav.contains(l.discover)&&l.nav.contains(l.undo)&&!l.undo.overlaps(l.discover),"faceplate button placement");
        for(int i=0;i<3;i++){
            check(l.controls.contains(l.rows[i])&&l.rows[i].h>=52,"faceplate sliders undersized");
            check(l.portrait.contains(l.hotspots[i]),"faceplate hotspot outside art");
            check(!l.rows[i].overlaps(l.description)&&!l.rows[i].overlaps(l.screen),"faceplate row overlap");
            for(int j=0;j<i;j++)check(!l.hotspots[i].overlaps(l.hotspots[j])&&!l.rows[i].overlaps(l.rows[j]),"faceplate control overlap");
        }
    }
    std::cout<<"45 faceplate sizes: PASS\n";
    for(int eye=0;eye<2;eye++){
        auto e=eyeRegions[eye];
        for(float openness:{.035f,.25f,.5f,.75f,1.f}){
            for(int y=int(e.y)-30;y<=int(e.y)+30;y++)for(int x=int(e.x)-30;x<=int(e.x)+30;x++){
                auto p=eyeRig(x,y,eye,openness).skin;
                check(std::isfinite(p.x)&&std::isfinite(p.y)&&p.x>=0&&p.x<=359&&p.y>=0&&p.y<=359,"eye rig source bounds");
                if(openness==1||std::abs(x-e.x)>28||std::abs(y-e.y)>28)
                    check(p.x==x&&p.y==y,"eye rig neutral or outside changed");
            }
        }
        check(eyeOpenness(0,0,0)<eyeOpenness(1,0,0),"eye openness control");
        check(eyeOpenness(1,1,0)<.05f,"natural blink closure");
        check(eyeOpenness(1,0,1)<eyeOpenness(1,0,0),"grit squint coupling");
        // Source mapping must never fold through itself along the lid travel axis.
        for(float open:{.035f,.25f,.5f,.75f,1.f}){
            float previous=-100;
            for(float q=-23;q<=23;q+=.25f){
                float c=std::cos(e.angle),s=std::sin(e.angle);
                auto p=eyeRig(e.x-s*q,e.y+c*q,eye,open).skin;
                float v=-s*(p.x-e.x)+c*(p.y-e.y);
                check(v>previous,"eye rig fold or inverted skin");previous=v;
            }
        }
    }
    std::cout<<studioCases<<" landscape editor sizes and textured lid motion: PASS\n";
    // Animation is stable, monotonic and returns to a neutral portrait.
    float pose=0;
    for(int i=0;i<80;i++){float prev=pose;pose=expressionStep(pose,1,1.f/60);check(pose>=prev&&pose<=1,"scrunch attack");}
    check(pose>.99f,"scrunch attack does not finish");
    for(int i=0;i<80;i++){float prev=pose;pose=expressionStep(pose,0,1.f/60);check(pose<=prev&&pose>=0,"scrunch return");}
    check(pose<.005f,"scrunch return does not finish");
    int previousArea=-1;
    for(float a:{0.f,.25f,.5f,.75f,1.f}){
        int apertureArea=0;
        for(int y=0;y<360;y++)for(int x=0;x<360;x++){
            auto p=faceRig(x,y,a);
            check(p.opening>=0&&p.opening<=1&&std::isfinite(p.shade),"rig coverage");
            for(auto q:{p.skin,p.inside})check(q.x>=0&&q.x<=359&&q.y>=0&&q.y<=359,"rig source bounds");
            if(a==0||x<125||x>=283||y<123||y>=272)check(p.opening==0&&p.skin.x==x&&p.skin.y==y&&p.shade==1,"neutral or outside skin changes");
            if(p.opening>0)check(p.inside.x>=150&&p.inside.x<259&&p.inside.y>=200&&p.inside.y<249,"mouth texture UV bounds");
            if(p.opening>.99f)++apertureArea;
        }
        check(apertureArea>previousArea,"mouth aperture fails to open geometrically");
        previousArea=apertureArea;
    }
    auto left=faceRig(180,188,1),right=faceRig(230,188,1);
    check(std::abs((right.skin.x-left.skin.x)-50)<2.f,"nose shrinks");
    check(faceRig(201,193,1).skin.y>201,"nose not lifted");
    check(faceRig(204,227,1).opening>.99f,"mouth not revealed");
    std::cout<<"Face rig: skin displacement, nose width, monotonic mouth aperture and easing PASS\n";
    // Engine owns a large wavetable. Keep test instances off the thread stack:
    // MSVC may reserve distinct stack slots for all scoped variables in main.
    auto engine=std::make_unique<Engine>();auto& e=*engine;uint32_t seed=1234567;
    double minRms=1,maxRms=0;float peak=0;
    for(int c=0;c<5;++c)for(int p=0;p<totalPerCategory;++p){
        auto patch=factorySlot(c,p);auto other=factorySlot(c,p);check(patch.m==other.m,"deterministic preset");
        std::array<bool,6> locked{true,false,true,false,false,true};
        auto generated=variation(patch,seed,locked,true);
        check(generated.category==c&&patchSlot(generated)!=patchSlot(patch),"generation category/index");
        for(int j=0;j<6;++j){
            check(generated.m[j]>=0&&generated.m[j]<=1,"macro bounds");
            if(locked[j]) check(generated.m[j]==patch.m[j],"macro lock");
        }
        auto varied=variation(patch,seed,locked,false);
        check(patchSlot(varied)==patchSlot(patch),"variation keeps recipe");
        e.setPatch(patch);e.prepare(44100);e.noteOn(0,c==0?36:57,.85f);
        Stats s;for(int i=0;i<22050;++i)s.add(e.next());
        e.noteOff(0,c==0?36:57);
        for(int i=0;i<11025;++i)s.add(e.next());
        check(s.rms()>.001,"inaudible preset");
        minRms=std::min(minRms,s.rms());maxRms=std::max(maxRms,s.rms());peak=std::max(peak,s.peak);
    }
    std::cout<<"155 factory presets: PASS; RMS "<<minRms<<" .. "<<maxRms<<"; peak "<<peak<<"\n";
    for(int c=0;c<5;++c)for(int i=1;i<=3;++i){
        auto p=factoryClassic(c,i); e.setPatch(p);e.prepare(48000);
        for(int n:{0,3,7,10})e.noteOn(0,(c==0?36:60)+n,.8f);
        Stats s;for(int j=0;j<24000;++j)s.add(e.next());
        e.allOff(0);for(int j=0;j<24000;++j)s.add(e.next());
        check(s.rms()>.001,"classic inaudible");
        std::cout<<classicAt(c,i).name<<": RMS "<<s.rms()<<"; peak "<<s.peak<<"\n";
    }
    for(int c=0;c<5;++c)for(int i=1;i<=stylesPerCategory;++i){
        auto patch=factoryStyle(c,i);e.setPatch(patch);e.prepare(48000);
        int root=c==0?40:60;e.noteOn(0,root,.85f);
        if(c==2||c==3||c==4){e.noteOn(0,root+3,.83f);e.noteOn(0,root+7,.83f);}
        Stats s;for(int j=0;j<48000;++j)s.add(e.next());
        e.allOff(0);for(int j=0;j<12000;++j)s.add(e.next());
        check(s.rms()>.001,"style inaudible");
        std::cout<<categories[c]<<" / "<<styleAt(c,i).name<<": RMS "<<s.rms()<<"; peak "<<s.peak<<"\n";
    }
    // Approximate pitch of the plucked-string model after its excitation phase.
    auto pluck=factoryStyle(0,1);pluck.m[Space]=0;pluck.m[Movement]=0;e.setPatch(pluck);e.prepare(48000);e.noteOn(0,40,.90f);
    std::vector<float> audio(24000);for(int i=0;i<8000;++i)e.next();
    for(auto& x:audio)x=e.next().l;
    float hz=440.f*std::exp2((40.f-69.f)/12.f);
    int expected=int(std::lround(48000/hz)),best=0;double bestCorr=-1;
    for(int lag=expected-12;lag<=expected+12;++lag){
        double x2=0,y2=0,xy=0;for(int i=0;i<12000;++i){double x=audio[i],y=audio[i+lag];x2+=x*x;y2+=y*y;xy+=x*y;}
        double corr=xy/std::sqrt(std::max(1e-14,x2*y2));if(corr>bestCorr){bestCorr=corr;best=lag;}
    }
    check(bestCorr>.8&&std::abs(best-expected)<=6,"plucked-string pitch/correlation");
    std::cout<<"String model pitch: "<<48000.f/best<<" Hz, expected "<<hz<<", corr "<<bestCorr<<"\n";
    for(double rate:{44100.,48000.,96000.}){
        auto p=factory(3,19);p.m.fill(1);p.gain=1;e.setPatch(p);e.prepare(rate);
        for(int i=0;i<32;++i)e.noteOn(i%2,36+i,.99f);
        e.sustain(1,true);e.pitch(0,1);e.pitch(1,-1);
        Stats s;
        for(int i=0;i<int(rate);++i){if(i==int(rate/2)){p.m.fill(0);e.setPatch(p);}s.add(e.next());}
        e.allOff(0);e.sustain(1,false);e.allOff(1);
        Stats tail;for(int i=0;i<int(rate*8);++i){auto x=e.next();if(i>rate*7)tail.add(x);}
        check(tail.rms()<.001,"release did not decay");
        std::cout<<"Stress "<<rate<<" Hz: PASS; peak "<<s.peak<<"; late tail "<<tail.rms()<<"\n";
    }
    for(double rate:{44100.,48000.,96000.})for(int c=0;c<5;++c)for(int i=20;i<totalPerCategory;++i){
        auto patch=factorySlot(c,i);patch.m.fill(1);patch.gain=1;
        e.setPatch(patch);e.prepare(rate);
        for(int n:{0,19,36,48,60,72,84,96,108,127})e.noteOn(0,n,1);
        Stats stress;for(int j=0;j<int(rate*.15);++j)stress.add(e.next());
        e.allOff(0,true);
        for(int j=0;j<int(rate*.05);++j)stress.add(e.next());
    }
    std::cout<<"Classic & Style high/low MIDI and maximum-macro stress: PASS\n";
    for(int c=0;c<5;++c)for(int i=0;i<totalPerCategory;++i){
        auto original=factorySlot(c,i);
        for(int g=0;g<4;++g)for(float val:{0.f,.25f,.5f,.75f,1.f}){
            auto p=setSoundMacro(original,g,val);
            check(p.m[macroPrimary[g]]==val,"performance macro value");
            for(int j=0;j<6;++j){
                check(p.m[j]>=0&&p.m[j]<=1,"performance macro bounds");
                if(j!=macroPrimary[g]&&j!=macroSecondary[g])check(p.m[j]==original.m[j],"unrelated macro changed");
            }
        }
        for(int g=0;g<4;++g){
            std::array<bool,4> groups{};groups[g]=true;
            auto l=expandLocks(groups);auto p=variation(original,seed,l,true);
            for(int j=0;j<6;++j)if(l[j])check(p.m[j]==original.m[j],"group lock failed");
        }
    }
    std::cout<<"Four performance macros: 3100 mappings + 620 group lock tests PASS\n";
    double classicMin=1,classicMax=0;float classicPeak=0;int testedClassic=0;
    for(int c=0;c<5;++c)for(int i=0;i<curatedCount;++i){
        auto anchor=curatedPreset(c,i);
        check(curatedIndex(anchor)==i,"curated roster duplicate or incorrect slot");
        auto discovered=discover(anchor,seed);
        check(curatedIndex(discovered)>=0&&curatedIndex(discovered)!=i,"discover outside roster");
        for(int j=0;j<6;++j)check(discovered.m[j]==curatedPreset(c,curatedIndex(discovered)).m[j],"discover changed preset values");
        for(float tone:{0.f,.5f,1.f})for(float space:{0.f,.5f,1.f})for(float grit:{0.f,.5f,1.f}){
            auto p=setCuratedDial(setCuratedDial(setCuratedDial(anchor,0,tone),1,space),2,grit);
            check(std::abs(dialValue(p,2)-grit)<.001f&&p.grit==grit,"grit mapping");
            bool punchAllowed=(c==0&&patchSlot(p)==30)||(c==4&&patchSlot(p)==21);
            bool movementAllowed=c==1&&(patchSlot(p)==21||patchSlot(p)==26);
            check((movementAllowed||p.m[Movement]==anchor.m[Movement])&&(punchAllowed||p.m[Punch]==anchor.m[Punch]),"unrelated envelope or motion changed");
            check(std::abs(dialValue(p,0)-tone)<.001f&&std::abs(dialValue(p,1)-space)<.001f,"curated control inverse");
            check(p.m[Space]<=spaceVoicing(p).maximum+.001f,"space profile bounds");
            e.setPatch(p);e.prepare(44100);int root=c==0?40:60;e.noteOn(0,root,.85f);
            if(c>=2){e.noteOn(0,root+3,.8f);e.noteOn(0,root+7,.8f);}
            Stats a;for(int j=0;j<26460;++j)a.add(e.next());
            e.allOff(0);for(int j=0;j<4410;++j)a.add(e.next());
            check(a.rms()>.001,"inaudible curated preset endpoint");
            classicMin=std::min(classicMin,a.rms());classicMax=std::max(classicMax,a.rms());classicPeak=std::max(classicPeak,a.peak);++testedClassic;
        }
    }
    std::cout<<testedClassic<<" curated preset/control combinations: PASS; RMS "<<classicMin<<" .. "<<classicMax<<"; peak "<<classicPeak<<"\n";
    double generatedMin=1,generatedMax=0;float generatedPeak=0;
    for(int c=0;c<5;++c){
        auto p=factoryClassic(c,1);std::array<bool,6> locks{};
        for(int step=0;step<50;++step){
            p=variation(p,seed,locks,step%3==0);
            e.setPatch(p);e.prepare(48000);
            e.noteOn(0,c==0?36:60,.85f);
            if(c==2||c==3||c==4){e.noteOn(0,63,.80f);e.noteOn(0,67,.83f);}
            Stats a;for(int j=0;j<24000;++j)a.add(e.next());
            e.allOff(0);for(int j=0;j<4800;++j)a.add(e.next());
            check(a.rms()>.001,"inaudible generated sound");
            generatedMin=std::min(generatedMin,a.rms());generatedMax=std::max(generatedMax,a.rms());generatedPeak=std::max(generatedPeak,a.peak);
        }
    }
    std::cout<<"250 generated/varied sounds: PASS; RMS "<<generatedMin<<" .. "<<generatedMax<<"; peak "<<generatedPeak<<"\n";
    // Level-independent A/B test, same phase/random seed, all preset and knob endpoints.
    // Residual after optimal level matching must be nontrivial, rather than a volume-only change.
    {
        auto engineA=std::make_unique<Engine>(),engineB=std::make_unique<Engine>();
        auto& a=*engineA;auto& b=*engineB;double minShape[3]{1,1,1},minRatio=100,maxRatio=0;int comparisons=0;
        for(int cat=0;cat<5;++cat)for(int i=0;i<curatedCount;++i)for(int dial=0;dial<3;++dial){
            auto p=curatedPreset(cat,i);
            a.setPatch(setCuratedDial(p,dial,0));b.setPatch(setCuratedDial(p,dial,1));
            a.prepare(44100);b.prepare(44100);
            int root=cat==0?36:60;
            a.noteOn(0,root,.85f);b.noteOn(0,root,.85f);
            if(cat>=2)for(int off:{3,7}){a.noteOn(0,root+off,.8f);b.noteOn(0,root+off,.8f);}
            double aa=0,bb=0,ab=0;
            for(int k=0;k<44100;++k){
                if(k==22050){a.allOff(0);b.allOff(0);}
                auto x=a.next(),y=b.next();
                aa+=double(x.l)*x.l+double(x.r)*x.r;bb+=double(y.l)*y.l+double(y.r)*y.r;ab+=double(x.l)*y.l+double(x.r)*y.r;
            }
            double shape=std::sqrt(std::max(0.,1-ab*ab/std::max(1e-12,aa*bb))),ratio=std::sqrt(bb/aa);
            minShape[dial]=std::min(minShape[dial],shape);minRatio=std::min(minRatio,ratio);maxRatio=std::max(maxRatio,ratio);
            if(shape<.07||ratio<.58||ratio>1.85)std::cerr<<curatedInfo(cat,i).name<<" "<<dialNames[dial]<<" Residual "<<shape<<" ratio "<<ratio<<"\n";
            check(shape>=.07,"control endpoint change too small after level matching");
            check(ratio>=.58&&ratio<=1.85,"control endpoint unreasonable level difference");
            ++comparisons;
        }
        std::cout<<comparisons<<" level-matched dial A/B tests: PASS; minimum residual Tone "<<minShape[0]<<", Space "<<minShape[1]<<", Grit "<<minShape[2]<<"; RMS ratios "<<minRatio<<" .. "<<maxRatio<<"\n";
        // Measure the low-frequency side energy of 808 at maximum Space.
        auto p=setCuratedDial(curatedPreset(0,0),1,1);a.setPatch(p);a.prepare(44100);a.noteOn(0,36,.85f);
        double loM=0,loS=0;float m1=0,m2=0,s1=0,s2=0,k=1-std::exp(-2*pi*100/44100.f);
        for(int j=0;j<44100;++j){auto x=a.next();m1+=k*((x.l+x.r)*.5f-m1);m2+=k*(m1-m2);s1+=k*((x.l-x.r)*.5f-s1);s2+=k*(s1-s2);loM+=m2*m2;loS+=s2*s2;}
        double sideRatio=std::sqrt(loS/std::max(1e-12,loM));
        check(sideRatio<.2,"808 low-band side energy too high");
        std::cout<<"808 max Space low-band side/mid RMS ratio: "<<sideRatio<<" PASS\n";
    }
    // A disconnected note must start at its new pitch, rather than glide from a stale note.
    {
        auto engineA=std::make_unique<Engine>(),engineB=std::make_unique<Engine>();
        auto& a=*engineA;auto& b=*engineB;auto p=curatedPreset(0,0);p.m[Space]=0;p.grit=0;p.glide=.8f;
        a.setPatch(p);a.prepare(44100);b.setPatch(p);b.prepare(44100);
        a.noteOn(0,36,.85f);for(int j=0;j<8000;++j)a.next();
        a.noteOff(0,36);for(int j=0;j<44100;++j)a.next();
        a.noteOn(0,48,.85f);b.noteOn(0,48,.85f);
        double aa=0,bb=0,ab=0;
        for(int j=0;j<8000;++j){auto x=a.next(),y=b.next();aa+=x.l*x.l;bb+=y.l*y.l;ab+=x.l*y.l;}
        check(ab/std::sqrt(aa*bb)>.97,"disconnected bass note starts from stale pitch");
        std::cout<<"808 disconnected note pitch: PASS\n";
    }
    // Controlled A/B with identical deterministic note-on history.
    {
        auto engineDry=std::make_unique<Engine>(),engineDirty=std::make_unique<Engine>();
        auto& dry=*engineDry;auto& dirty=*engineDirty;
        auto p=curatedPreset(0,0);p.m[Space]=0;
        dry.setPatch(p);dry.prepare(48000);p.grit=1;dirty.setPatch(p);dirty.prepare(48000);
        dry.noteOn(0,36,.85f);dirty.noteOn(0,36,.85f);
        double difference=0;Stats a,b;
        for(int i=0;i<24000;++i){auto x=dry.next(),y=dirty.next();a.add(x);b.add(y);difference+=std::abs(x.l-y.l);}
        check(difference/24000>.005,"grit has no tangible effect");
        check(b.rms()/a.rms()<2.3,"grit gain jump excessive");
        std::cout<<"Grit 808 A/B: PASS; RMS ratio "<<b.rms()/a.rms()<<"\n";
    }
    for(int i=1;i<=bellCount;i++){
        auto p=factoryBell(i);
        check(p.category==4&&patchSlot(p)==30+i&&factorySlot(4,30+i).bell==i,"bell bank slot roundtrip");
        check(curatedIndex(p)>=0&&recipe(p).model==4+i,"bell bank model");
        for(double rate:{44100.,48000.,96000.}){
            e.setPatch(p);e.prepare(rate);
            for(int n:{0,24,60,96,127})e.noteOn(0,n,.85f);
            Stats st;for(int j=0;j<int(rate*.20);++j)st.add(e.next());
            e.allOff(0);for(int j=0;j<int(rate*.20);++j)st.add(e.next());
            check(st.rms()>.001,"bell high/low note stress");
        }
    }
    std::cout<<"Bell extension slots and three-rate high/low MIDI stress: PASS\n";
    // Isolate MIDI pitch, sustain and release with low FX.
    auto p=factory(0,0);p.m[Space]=0;p.m[Movement]=0;e.setPatch(p);e.prepare(48000);
    e.sustain(0,true);e.noteOn(0,48,1);
    for(int i=0;i<2400;++i)e.next();
    e.noteOff(0,48);Stats held;for(int i=0;i<24000;++i)held.add(e.next());
    check(held.rms()>.005,"sustain failed");
    e.sustain(0,false);Stats quiet;for(int i=0;i<96000;++i){auto x=e.next();if(i>=48000)quiet.add(x);}
    check(quiet.rms()<.0001,"pedal release failed");
    std::cout<<"Sustain/pedal: PASS\n";
    std::cout<<"DSP suite elapsed "<<std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count()<<" s\n";
    if(argc>1){demo(e,argv[1]);std::cout<<"WAV demo written: "<<argv[1]<<'\n';}
}
