#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Curated.h"

using namespace juce;
AudioProcessorValueTreeState::ParameterLayout InstinctProcessor::layout() {
    AudioProcessorValueTreeState::ParameterLayout p;
    auto defaults=instinct::curatedPreset(2,0);
    for(int i=0;i<6;++i) p.add(std::make_unique<AudioParameterFloat>(
        ParameterID{instinct::macroIds[i],1},instinct::macroNames[i],NormalisableRange<float>{0,1,.001f},defaults.m[i]));
    p.add(std::make_unique<AudioParameterFloat>(ParameterID{"gain",1},"Output",NormalisableRange<float>{0,1,.001f},defaults.gain));
    p.add(std::make_unique<AudioParameterFloat>(ParameterID{"glide",1},"Glide",NormalisableRange<float>{0,1,.001f},defaults.glide));
    p.add(std::make_unique<AudioParameterChoice>(ParameterID{"category",1},"Category",StringArray{"Bass","Lead","Keys","Pad","Pluck"},2));
    p.add(std::make_unique<AudioParameterInt>(ParameterID{"patch",1},"Patch",0,19,0));
    p.add(std::make_unique<AudioParameterInt>(ParameterID{"classic",1},"Classic preset",0,3,1));
    p.add(std::make_unique<AudioParameterInt>(ParameterID{"style",1},"Style preset",0,instinct::stylesPerCategory,0));
    p.add(std::make_unique<AudioParameterFloat>(ParameterID{"grit",1},"Grit",NormalisableRange<float>{0,1,.001f},defaults.grit));
    p.add(std::make_unique<AudioParameterInt>(ParameterID{"bell",1},"Bell bank",0,instinct::bellCount,0));
    return p;
}
InstinctProcessor::InstinctProcessor()
    :AudioProcessor(BusesProperties().withOutput("Output",AudioChannelSet::stereo(),true)),
     state(*this,nullptr,"INSTINCT_STATE",layout()) {
    for(int i=0;i<6;++i) params[i]=state.getRawParameterValue(instinct::macroIds[i]);
    params[6]=state.getRawParameterValue("gain");params[7]=state.getRawParameterValue("glide");
    params[8]=state.getRawParameterValue("category");params[9]=state.getRawParameterValue("patch");params[10]=state.getRawParameterValue("classic");params[11]=state.getRawParameterValue("style");params[12]=state.getRawParameterValue("grit");params[13]=state.getRawParameterValue("bell");
}
instinct::Patch InstinctProcessor::getPatch() const {
    instinct::Patch p;
    for(int i=0;i<6;++i) p.m[i]=params[i]->load();
    p.gain=params[6]->load();p.glide=params[7]->load();p.category=int(params[8]->load());p.index=int(params[9]->load());p.classic=int(params[10]->load());p.style=int(params[11]->load());p.grit=params[12]->load();p.bell=int(params[13]->load());
    return p;
}
void InstinctProcessor::applyPatch(const instinct::Patch& p) {
    auto set=[&](const char* id,float v){if(auto* q=state.getParameter(id)){q->beginChangeGesture();q->setValueNotifyingHost(q->convertTo0to1(v));q->endChangeGesture();}};
    set("category",float(p.category));set("patch",float(p.index));set("classic",float(p.classic));set("style",float(p.style));set("bell",float(p.bell));
    for(int i=0;i<6;++i) set(instinct::macroIds[i],p.m[i]);
    set("gain",p.gain);set("glide",p.glide);set("grit",p.grit);
}
String InstinctProcessor::patchName(int c,int i) {
    static const char* names[20]={"Velvet","Midnight","Halo","Amber","Silk","Afterglow","Ghost","Neon","Drift","Glass","Dusk","Satin","Ivory","Nova","Haze","Chrome","Cloud","Ember","Orbit","Moonlight"};
    return String(names[jlimit(0,19,i)])+" "+instinct::categories[size_t(jlimit(0,4,c))];
}
bool InstinctProcessor::isBusesLayoutSupported(const BusesLayout& b) const {
    return b.getMainOutputChannelSet()==AudioChannelSet::stereo() || b.getMainOutputChannelSet()==AudioChannelSet::mono();
}
void InstinctProcessor::prepareToPlay(double rate,int) {
    engine.setPatch(getPatch());engine.prepare(rate);
    scopeHead.store(0);writeHead=scopeCounter=0;peak.store(0);
    for(auto& x:scope)x.store(0);
    keyboard.reset();
}
void InstinctProcessor::midi(const MidiMessage& m) {
    int ch=jlimit(0,15,m.getChannel()-1);
    if(m.isNoteOn()) engine.noteOn(ch,m.getNoteNumber(),m.getFloatVelocity());
    else if(m.isNoteOff()) engine.noteOff(ch,m.getNoteNumber());
    else if(m.isPitchWheel()) engine.pitch(ch,float(m.getPitchWheelValue()-8192)/8192.f);
    else if(m.isController()){
        if(m.getControllerNumber()==64) engine.sustain(ch,m.getControllerValue()>=64);
        else if(m.getControllerNumber()==120) engine.allOff(ch,true);
        else if(m.getControllerNumber()==123) engine.allOff(ch);
        else if(m.getControllerNumber()==121){engine.sustain(ch,false);engine.pitch(ch,0);}
    }
}
void InstinctProcessor::processBlock(AudioBuffer<float>& b,MidiBuffer& ms) {
    ScopedNoDenormals noDenormals;
    b.clear();engine.setPatch(getPatch());
    if(auto* ph=getPlayHead()) if(auto pos=ph->getPosition()) if(auto bpm=pos->getBpm()) engine.setTempo(*bpm);
    keyboard.processNextMidiBuffer(ms,0,b.getNumSamples(),true);
    int prev=0;float level=0;
    auto render=[&](int end){
        for(int i=prev;i<end;++i){
            auto s=engine.next();
            if(b.getNumChannels()==1) b.setSample(0,i,(s.l+s.r)*.5f);
            else if(b.getNumChannels()>=2){b.setSample(0,i,s.l);b.setSample(1,i,s.r);}
            level=std::max(level,std::max(std::abs(s.l),std::abs(s.r)));
            if(++scopeCounter>=6){scopeCounter=0;scope[size_t(writeHead)].store((s.l+s.r)*.5f,std::memory_order_relaxed);writeHead=(writeHead+1)%int(scope.size());}
        }
        prev=end;
    };
    for(const auto meta:ms){render(jlimit(prev,b.getNumSamples(),meta.samplePosition));midi(meta.getMessage());}
    render(b.getNumSamples());
    scopeHead.store(writeHead,std::memory_order_release);
    peak.store(std::max(level,peak.load()*.87f),std::memory_order_relaxed);
    ms.clear();
}
void InstinctProcessor::getStateInformation(MemoryBlock& dest) {
    auto xml=state.copyState().createXml();copyXmlToBinary(*xml,dest);
}
void InstinctProcessor::setStateInformation(const void* data,int bytes) {
    if(auto xml=getXmlFromBinary(data,bytes)) if(xml->hasTagName(state.state.getType().toString())) {
        auto tree=ValueTree::fromXml(*xml);
        for(const char* id:{"classic","style","grit","bell"})if(!tree.getChildWithProperty("id",id).isValid()){
            ValueTree param("PARAM");param.setProperty("id",id,nullptr);param.setProperty("value",0,nullptr);
            tree.appendChild(param,nullptr);
        }
        state.replaceState(tree);
    }
}
AudioProcessorEditor* InstinctProcessor::createEditor(){return new InstinctEditor(*this);}
AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new InstinctProcessor();}
