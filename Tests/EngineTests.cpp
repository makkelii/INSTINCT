#include "Engine.h"
#include <iostream>
#include <cstdlib>
#include <fstream>
#include <string>
#include <chrono>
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
        e.setPatch(factory(cat,cat*3));e.prepare(rate);e.setTempo(100);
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
    Engine e;uint32_t seed=1234567;
    double minRms=1,maxRms=0;float peak=0;
    for(int c=0;c<5;++c)for(int p=0;p<20;++p){
        auto patch=factory(c,p);auto other=factory(c,p);check(patch.m==other.m,"deterministic preset");
        std::array<bool,6> locked{true,false,true,false,false,true};
        auto generated=variation(patch,seed,locked,true);
        check(generated.category==c&&generated.index!=p,"generation category/index");
        for(int j=0;j<6;++j){
            check(generated.m[j]>=0&&generated.m[j]<=1,"macro bounds");
            if(locked[j]) check(generated.m[j]==patch.m[j],"macro lock");
        }
        auto varied=variation(patch,seed,locked,false);
        check(varied.index==patch.index,"variation keeps recipe");
        e.setPatch(patch);e.prepare(44100);e.noteOn(0,c==0?36:57,.85f);
        Stats s;for(int i=0;i<22050;++i)s.add(e.next());
        e.noteOff(0,c==0?36:57);
        for(int i=0;i<11025;++i)s.add(e.next());
        check(s.rms()>.001,"inaudible preset");
        minRms=std::min(minRms,s.rms());maxRms=std::max(maxRms,s.rms());peak=std::max(peak,s.peak);
    }
    std::cout<<"100 factory presets: PASS; RMS "<<minRms<<" .. "<<maxRms<<"; peak "<<peak<<"\n";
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
