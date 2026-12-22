#include "PluginEditor.h"
using namespace juce;
namespace {
const Colour bg(0xff14171b), panel(0xff1d2228), accent(0xffc7e4a5), muted(0xff89959d), ink(0xffedf2eb);
}
InstinctEditor::Style::Style(){
    setColour(TextButton::buttonColourId,Colour(0xff272e35));
    setColour(TextButton::buttonOnColourId,accent);
    setColour(TextButton::textColourOffId,ink);
    setColour(TextButton::textColourOnId,bg);
    setColour(ComboBox::backgroundColourId,Colour(0xff262d33));
    setColour(ComboBox::outlineColourId,Colour(0xff41494e));
    setColour(ComboBox::textColourId,ink);
    setColour(PopupMenu::backgroundColourId,panel);
    setColour(PopupMenu::textColourId,ink);
    setColour(PopupMenu::highlightedBackgroundColourId,Colour(0xff3d5140));
    setColour(Slider::textBoxTextColourId,ink);
    setColour(Slider::textBoxOutlineColourId,Colours::transparentBlack);
    setColour(Slider::textBoxBackgroundColourId,Colours::transparentBlack);
    setColour(Slider::thumbColourId,accent);
    setColour(Slider::trackColourId,accent);
    setColour(ToggleButton::textColourId,muted);
    setColour(ToggleButton::tickColourId,accent);
    setColour(ToggleButton::tickDisabledColourId,muted);
}
void InstinctEditor::Style::drawRotarySlider(Graphics& g,int x,int y,int w,int h,float pos,float start,float end,Slider&){
    auto r=Rectangle<float>(float(x),float(y),float(w),float(h)).reduced(12);
    float rad=std::min(r.getWidth(),r.getHeight())*.5f;
    auto c=r.getCentre();float angle=start+pos*(end-start);
    Path arc;arc.addCentredArc(c.x,c.y,rad,rad,0,start,end,true);
    g.setColour(Colour(0xff39434a));g.strokePath(arc,PathStrokeType(3.5f,PathStrokeType::curved,PathStrokeType::rounded));
    if(pos>.001f){Path active;active.addCentredArc(c.x,c.y,rad,rad,0,start,angle,true);g.setColour(accent);g.strokePath(active,PathStrokeType(3.5f,PathStrokeType::curved,PathStrokeType::rounded));}
    auto disk=Rectangle<float>(rad*1.63f,rad*1.63f).withCentre(c);
    g.setGradientFill(ColourGradient(Colour(0xff3d4650),c.x,disk.getY(),Colour(0xff23282e),c.x,disk.getBottom(),false));g.fillEllipse(disk);
    g.setColour(Colour(0xff58616a));g.drawEllipse(disk,1);
    Path pointer;pointer.addRoundedRectangle(c.x-1.6f,c.y-rad*.69f,3.2f,rad*.28f,1.5f);
    pointer.applyTransform(AffineTransform::rotation(angle,c.x,c.y));
    g.setColour(ink);g.fillPath(pointer);
}
InstinctEditor::InstinctEditor(InstinctProcessor& p):AudioProcessorEditor(p),proc(p),keyboard(p.keyboard,MidiKeyboardComponent::horizontalKeyboard){
    setLookAndFeel(&style);
    for(int i=0;i<5;++i){
        auto& b=cats[size_t(i)];b.setButtonText(instinct::categories[size_t(i)]);addAndMakeVisible(b);
        b.onClick=[this,i]{auto p=instinct::factory(i,0);p.gain=proc.getPatch().gain;commit(p);};
    }
    addAndMakeVisible(patches);patches.onChange=[this]{
        int i=patches.getSelectedId()-1;if(i<0)return;
        auto p=instinct::factory(proc.getPatch().category,i);p.gain=proc.getPatch().gain;commit(p);
    };
    static const char* descriptions[]={"Analog warmth and harmonic drive","Open up the harmonic spectrum","Detune, drift and modulation","Noise, phase modulation and grit","Stereo chorus, delay and room","Envelope speed and filter transient"};
    for(int i=0;i<6;++i){
        auto& k=knobs[size_t(i)];k.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
        k.setRotaryParameters(MathConstants<float>::pi*1.25f,MathConstants<float>::pi*2.75f,true);
        k.setTextBoxStyle(Slider::TextBoxBelow,false,62,20);
        k.textFromValueFunction=[](double v){return String(roundToInt(v*100))+"%";};
        k.valueFromTextFunction=[](const String& s){return s.getDoubleValue()/100.;};
        k.setTooltip(descriptions[i]);addAndMakeVisible(k);
        attachments[size_t(i)]=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(p.state,instinct::macroIds[size_t(i)],k);
        auto& l=labels[size_t(i)];l.setText(instinct::macroNames[size_t(i)],dontSendNotification);
        l.setJustificationType(Justification::centred);l.setColour(Label::textColourId,ink);l.setFont(FontOptions(15.f));addAndMakeVisible(l);
        auto& lock=locks[size_t(i)];lock.setButtonText("Lock");lock.setTooltip("Keep this macro value when generating");addAndMakeVisible(lock);
    }
    for(auto* s:{&gain,&glide}){
        s->setSliderStyle(Slider::LinearHorizontal);s->setTextBoxStyle(Slider::TextBoxRight,false,46,20);
        s->textFromValueFunction=[](double v){return String(roundToInt(v*100))+"%";};
        s->valueFromTextFunction=[](const String& v){return v.getDoubleValue()/100.;};
        addAndMakeVisible(*s);
    }
    gainAttach=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(p.state,"gain",gain);
    glideAttach=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(p.state,"glide",glide);
    for(auto* b:{&generate,&variation,&undo})addAndMakeVisible(*b);
    generate.setColour(TextButton::buttonColourId,accent);generate.setColour(TextButton::textColourOffId,bg);
    generate.onClick=[this]{randomise(true);};variation.onClick=[this]{randomise(false);};
    undo.onClick=[this]{if(!history.empty()){proc.applyPatch(history.back());history.pop_back();refresh();}};
    keyboard.setAvailableRange(36,84);keyboard.setLowestVisibleKey(48);
    keyboard.setColour(MidiKeyboardComponent::whiteNoteColourId,Colour(0xffdce2dc));
    keyboard.setColour(MidiKeyboardComponent::blackNoteColourId,Colour(0xff232a30));
    keyboard.setColour(MidiKeyboardComponent::keyDownOverlayColourId,accent.withAlpha(.8f));
    addAndMakeVisible(keyboard);
    setResizable(true,true);setResizeLimits(720,500,1400,850);setSize(900,560);
    refresh();startTimerHz(30);
}
InstinctEditor::~InstinctEditor(){stopTimer();setLookAndFeel(nullptr);}
void InstinctEditor::commit(instinct::Patch p){
    if(history.size()>=64)history.erase(history.begin());
    history.push_back(proc.getPatch());proc.applyPatch(p);refresh();
}
void InstinctEditor::randomise(bool fresh){
    std::array<bool,6> l{};for(int i=0;i<6;++i)l[size_t(i)]=locks[size_t(i)].getToggleState();
    commit(instinct::variation(proc.getPatch(),seed,l,fresh));
}
void InstinctEditor::refresh(){
    auto p=proc.getPatch();
    if(shownCat!=p.category){
        shownCat=p.category;shownPatch=-1;
        for(int i=0;i<5;++i)cats[size_t(i)].setToggleState(i==shownCat,dontSendNotification);
        patches.clear(dontSendNotification);
        for(int i=0;i<20;++i)patches.addItem(InstinctProcessor::patchName(shownCat,i),i+1);
    }
    if(shownPatch!=p.index){shownPatch=p.index;patches.setSelectedId(shownPatch+1,dontSendNotification);}
    undo.setEnabled(!history.empty());
}
void InstinctEditor::timerCallback(){refresh();repaint(screen);}
void InstinctEditor::paint(Graphics& g){
    g.fillAll(bg);
    g.setColour(accent);g.fillRoundedRectangle(24.f,24.f,5.f,32.f,2.f);
    g.setColour(ink);g.setFont(FontOptions(30.f,Font::bold));g.drawText("INSTINCT",39,16,240,40,Justification::centredLeft);
    g.setColour(muted);g.setFont(FontOptions(11.f));g.drawText("SOUND EXPLORER",40,55,250,17,Justification::centredLeft);
    g.setColour(panel);g.fillRoundedRectangle(screen.toFloat(),12);
    auto s=screen.reduced(15,9);
    g.setColour(muted);g.setFont(FontOptions(11.f));g.drawText("LIVE OUTPUT",s.getX(),s.getY(),120,17,Justification::centredLeft);
    int meterW=76; auto meter=Rectangle<float>(float(s.getRight()-meterW),float(s.getY()+5),float(meterW),6.f);
    g.setColour(Colour(0xff39434a));g.fillRoundedRectangle(meter,3);
    g.setColour(accent);g.fillRoundedRectangle(meter.withWidth(meter.getWidth()*std::sqrt(jlimit(0.f,1.f,proc.peak.load()))),3);
    auto plot=s.withTrimmedTop(23);
    g.setColour(Colour(0xff333c43));
    for(int i=0;i<5;++i){float y=plot.getY()+i*plot.getHeight()/4.f;g.drawHorizontalLine(roundToInt(y),float(plot.getX()),float(plot.getRight()));}
    Path trace;int head=proc.scopeHead.load(std::memory_order_acquire);
    for(int i=0;i<int(proc.scope.size());++i){
        float v=proc.scope[size_t((head+i)%int(proc.scope.size()))].load(std::memory_order_relaxed);
        float x=plot.getX()+plot.getWidth()*float(i)/float(proc.scope.size()-1);
        float y=float(plot.getCentreY())-v*plot.getHeight()*.49f;
        if(i==0)trace.startNewSubPath(x,y);else trace.lineTo(x,y);
    }
    g.setColour(accent);g.strokePath(trace,PathStrokeType(1.7f));
    g.setColour(muted);g.setFont(FontOptions(12.f));
    g.drawText("OUTPUT",gain.getX()-65,gain.getY(),62,gain.getHeight(),Justification::centredLeft);
    g.drawText("GLIDE",glide.getX()-55,glide.getY(),52,glide.getHeight(),Justification::centredLeft);
}
void InstinctEditor::resized(){
    auto area=getLocalBounds().reduced(24);
    auto header=area.removeFromTop(50);patches.setBounds(header.removeFromRight(std::min(290,header.getWidth()/2)).reduced(0,8));
    area.removeFromTop(9);
    auto nav=area.removeFromTop(34);for(int i=0;i<5;++i){auto segment=nav.removeFromLeft(nav.getWidth()/(5-i));cats[size_t(i)].setBounds(segment.reduced(3,0));}
    area.removeFromTop(12);
    auto bottom=area.removeFromBottom(64);keyboard.setBounds(bottom);
    area.removeFromBottom(10);
    auto controls=area.removeFromBottom(35);
    auto out=controls.removeFromLeft(controls.getWidth()/4);out.removeFromLeft(65);gain.setBounds(out);
    auto gl=controls.removeFromLeft(controls.getWidth()/3);gl.removeFromLeft(55);glide.setBounds(gl);
    controls.removeFromLeft(12);undo.setBounds(controls.removeFromLeft(65).reduced(3,0));variation.setBounds(controls.removeFromLeft(controls.getWidth()/2).reduced(3,0));generate.setBounds(controls.reduced(3,0));
    area.removeFromBottom(11);
    screen=area.removeFromTop(juce::jlimit(58,125,area.getHeight()/3));
    area.removeFromTop(9);
    for(int i=0;i<6;++i){
        auto slot=area.removeFromLeft(area.getWidth()/(6-i)).reduced(3,0);
        labels[size_t(i)].setBounds(slot.removeFromTop(22));
        auto lockArea=slot.removeFromBottom(25);locks[size_t(i)].setBounds(lockArea.withSizeKeepingCentre(65,24));
        knobs[size_t(i)].setBounds(slot);
    }
}
