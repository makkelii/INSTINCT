#include "PluginEditor.h"
#include <BinaryData.h>
using namespace juce;
namespace {
const Colour bg(0xff20211e),panel(0xff2b2c28),paper(0xffe6decb),accent(0xfff07841),muted(0xffaaa79e),ink(0xfff1ece0),line(0xff484942);
Font type(float h,bool bold=false){return Font(FontOptions(h,bold?Font::bold:Font::plain));}
}
InstinctEditor::Style::Style(){
    setColour(TextButton::buttonColourId,Colour(0xff34352f));setColour(TextButton::buttonOnColourId,paper);
    setColour(TextButton::textColourOffId,ink);setColour(TextButton::textColourOnId,bg);
    setColour(ComboBox::backgroundColourId,Colour(0xff34352f));setColour(ComboBox::outlineColourId,line);setColour(ComboBox::textColourId,ink);
    setColour(PopupMenu::backgroundColourId,panel);setColour(PopupMenu::textColourId,ink);setColour(PopupMenu::highlightedBackgroundColourId,Colour(0xff76452f));
    setColour(Slider::textBoxTextColourId,ink);setColour(Slider::textBoxOutlineColourId,Colours::transparentBlack);setColour(Slider::textBoxBackgroundColourId,Colours::transparentBlack);
    setColour(Slider::thumbColourId,accent);setColour(Slider::trackColourId,accent);
    setColour(TooltipWindow::backgroundColourId,paper);setColour(TooltipWindow::textColourId,bg);
}
void InstinctEditor::Style::drawRotarySlider(Graphics& g,int x,int y,int w,int h,float pos,float start,float end,Slider& slider){
    auto r=Rectangle<float>(float(x),float(y),float(w),float(h)).reduced(8);
    float rad=std::max(3.f,std::min(r.getWidth(),r.getHeight())*.5f-3);auto c=r.getCentre();float angle=start+pos*(end-start);
    bool eye=slider.getComponentID().startsWith("eye");
    if(eye){
        // The illustration remains the knob surface. Close an eyelid over the actual eye.
        const float ew=rad*.78f,eh=rad*.60f;
        auto e=Rectangle<float>(ew,eh).withCentre(c);
        Path eyeShape;eyeShape.addEllipse(e);
        {
            Graphics::ScopedSaveState save(g);g.reduceClipRegion(eyeShape);
            float level=e.getY()+e.getHeight()*(1-pos);
            Path lid;lid.startNewSubPath(e.getX(),e.getY());lid.lineTo(e.getRight(),e.getY());
            lid.lineTo(e.getRight(),level);lid.quadraticTo(c.x,level+eh*.22f,e.getX(),level);lid.closeSubPath();
            g.setColour(Colour(0xff2c2a23));if(pos<.995f)g.fillPath(lid);
            if(pos<.95f&&pos>.03f){Path edge;edge.startNewSubPath(e.getX(),level);edge.quadraticTo(c.x,level+eh*.22f,e.getRight(),level);g.setColour(Colour(0xffc7b89a).withAlpha(.65f));g.strokePath(edge,PathStrokeType(1.f));}
            if(pos<=.03f){g.setColour(Colour(0xffd5c5a6));g.drawLine(e.getX()+ew*.15f,c.y,e.getRight()-ew*.15f,c.y,1.3f);}
        }
        Path track;track.addCentredArc(c.x,c.y,rad,rad,0,start,end,true);
        g.setColour(bg.withAlpha(.65f));g.strokePath(track,PathStrokeType(3.2f));
        if(pos>.001f){Path active;active.addCentredArc(c.x,c.y,rad,rad,0,start,angle,true);g.setColour(accent);g.strokePath(active,PathStrokeType(3.4f,PathStrokeType::curved,PathStrokeType::rounded));}
        g.setColour(paper);g.fillEllipse(c.x+std::sin(angle)*rad-2.5f,c.y-std::cos(angle)*rad-2.5f,5,5);
        if(slider.isMouseOverOrDragging()){g.setColour(accent.withAlpha(.8f));g.drawEllipse(Rectangle<float>(2*rad+9,2*rad+9).withCentre(c),1.f);}
        return;
    }
    for(int i=0;i<=24;++i){
        float a=start+(end-start)*i/24.f;g.setColour(i<=pos*24?accent:line);
        g.drawLine(c.x+std::sin(a)*(rad+1),c.y-std::cos(a)*(rad+1),c.x+std::sin(a)*(rad+5),c.y-std::cos(a)*(rad+5),1.2f);
    }
    Path arc;arc.addCentredArc(c.x,c.y,rad-2,rad-2,0,start,end,true);g.setColour(line);g.strokePath(arc,PathStrokeType(2.2f));
    if(pos>.001f){Path active;active.addCentredArc(c.x,c.y,rad-2,rad-2,0,start,angle,true);g.setColour(accent);g.strokePath(active,PathStrokeType(2.7f));}
    auto disk=Rectangle<float>(rad*1.50f,rad*1.50f).withCentre(c);
    g.setColour(Colour(0xff161713));g.fillEllipse(disk.translated(0,2));g.setColour(Colour(0xff393a34));g.fillEllipse(disk);
    g.setColour(Colour(0xff55564d));g.drawEllipse(disk,1);g.setColour(Colour(0xff30312c));g.fillEllipse(disk.reduced(5));
    Path ptr;ptr.addRoundedRectangle(c.x-2,c.y-rad*.69f,4,rad*.30f,1);ptr.applyTransform(AffineTransform::rotation(angle,c.x,c.y));g.setColour(paper);g.fillPath(ptr);
}
InstinctEditor::InstinctEditor(InstinctProcessor& p):AudioProcessorEditor(p),proc(p),keyboard(p.keyboard,MidiKeyboardComponent::horizontalKeyboard){
    setLookAndFeel(&style);
    mascot=ImageCache::getFromMemory(BinaryData::seppo_jpg,BinaryData::seppo_jpgSize);
    seed=uint32_t(Random::getSystemRandom().nextInt())|1u;
    for(int i=0;i<5;++i){
        auto& b=cats[size_t(i)];b.setButtonText(instinct::categories[size_t(i)]);addAndMakeVisible(b);
        b.onClick=[this,i]{if(proc.getPatch().category!=i){auto n=instinct::factoryClassic(i,1);n.gain=proc.getPatch().gain;commit(n);}};
    }
    addAndMakeVisible(patches);patches.onChange=[this]{
        int i=patches.getSelectedId()-1;if(i<0||i>22)return;
        auto n=i<20?instinct::factory(proc.getPatch().category,i):instinct::factoryClassic(proc.getPatch().category,i-19);
        n.gain=proc.getPatch().gain;commit(n);
    };
    static const char* descriptions[]={"Drag Seppo's left eye: darker and warmer to brighter and clearer","Drag Seppo's right eye: still to animated, with movement and texture","Set the envelope: gentle and flowing to short and punchy","Set the amount of stereo ambience"};
    auto initial=proc.getPatch();
    for(int i=0;i<4;++i){
        auto& k=knobs[size_t(i)];k.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
        k.setRotaryParameters(MathConstants<float>::pi*1.25f,MathConstants<float>::pi*2.75f,true);
        k.setTextBoxStyle(Slider::NoTextBox,false,0,0);k.setRange(0,1,.001);k.setValue(initial.m[instinct::macroPrimary[i]],dontSendNotification);
        k.setComponentID(i<2?(i==0?"eyeTone":"eyeMotion"):instinct::soundMacroNames[i]);
        k.setTooltip(descriptions[i]);k.setMouseDragSensitivity(200);k.setDoubleClickReturnValue(true,.5);
        k.setTitle(instinct::soundMacroNames[i]);addAndMakeVisible(k);
        k.onDragStart=[this,i]{gestureStart[i]=proc.getPatch();remember();dragging[i]=true;macroGesture(i,true);};
        k.onDragEnd=[this,i]{macroGesture(i,false);dragging[i]=false;};
        k.onValueChange=[this,i]{macroChanged(i);};
        auto& l=labels[size_t(i)];l.setJustificationType(Justification::centred);l.setFont(type(13,true));
        l.setColour(Label::textColourId,i<2?bg:ink);
        if(i<2)l.setColour(Label::backgroundColourId,paper.withAlpha(.92f));
        l.setInterceptsMouseClicks(false,false);addAndMakeVisible(l);
    }
    for(auto* b:{&generate,&variation,&undo,&previous,&next,&lockMenu})addAndMakeVisible(*b);
    generate.setColour(TextButton::buttonColourId,accent);generate.setColour(TextButton::textColourOffId,bg);
    generate.onClick=[this]{randomise(true);};variation.onClick=[this]{randomise(false);};
    undo.onClick=[this]{if(!history.empty()){proc.applyPatch(history.back());history.pop_back();refresh();}};
    previous.onClick=[this]{browse(-1);};next.onClick=[this]{browse(1);};lockMenu.onClick=[this]{showLocks();};
    previous.setTooltip("Previous preset");next.setTooltip("Next preset");lockMenu.setTooltip("Keep specific sound characteristics when generating");
    keyboard.setAvailableRange(36,84);keyboard.setLowestVisibleKey(48);
    keyboard.setColour(MidiKeyboardComponent::whiteNoteColourId,paper);keyboard.setColour(MidiKeyboardComponent::blackNoteColourId,Colour(0xff20211e));
    keyboard.setColour(MidiKeyboardComponent::keyDownOverlayColourId,accent.withAlpha(.8f));addAndMakeVisible(keyboard);
    setResizable(true,true);setResizeLimits(820,570,1500,1000);setSize(980,670);
    refresh();startTimerHz(30);
}
InstinctEditor::~InstinctEditor(){stopTimer();for(int i=0;i<4;++i)if(dragging[i])macroGesture(i,false);setLookAndFeel(nullptr);}
void InstinctEditor::remember(){if(history.size()>=64)history.erase(history.begin());history.push_back(proc.getPatch());}
void InstinctEditor::commit(instinct::Patch p){remember();proc.applyPatch(p);refresh();}
void InstinctEditor::macroGesture(int i,bool begin){
    for(int m:{instinct::macroPrimary[i],instinct::macroSecondary[i]})if(m>=0)if(auto* q=proc.state.getParameter(instinct::macroIds[m])){
        if(begin)q->beginChangeGesture();else q->endChangeGesture();
    }
}
void InstinctEditor::macroChanged(int i){
    bool solo=!dragging[i];auto p=solo?proc.getPatch():gestureStart[i];
    if(solo){remember();macroGesture(i,true);}
    auto n=instinct::setSoundMacro(p,i,float(knobs[i].getValue()));
    for(int m:{instinct::macroPrimary[i],instinct::macroSecondary[i]})if(m>=0)if(auto* q=proc.state.getParameter(instinct::macroIds[m]))
        q->setValueNotifyingHost(q->convertTo0to1(n.m[m]));
    if(solo)macroGesture(i,false);refresh();
}
void InstinctEditor::showLocks(){
    PopupMenu menu;for(int i=0;i<4;++i)menu.addItem(i+1,instinct::soundMacroNames[i],true,locks[i]);
    Component::SafePointer<InstinctEditor> self(this);
    menu.showMenuAsync(PopupMenu::Options().withTargetComponent(&lockMenu),[self](int id){
        if(self&&id>=1&&id<=4){self->locks[size_t(id-1)]=!self->locks[size_t(id-1)];int n=int(std::count(self->locks.begin(),self->locks.end(),true));self->lockMenu.setButtonText(n?"Locks ("+String(n)+")":"Locks");self->refresh();}
    });
}
void InstinctEditor::randomise(bool fresh){commit(instinct::variation(proc.getPatch(),seed,instinct::expandLocks(locks),fresh));}
void InstinctEditor::browse(int d){
    auto p=proc.getPatch();int idx=p.classic?19+p.classic:p.index;
    idx=(idx+d+23)%23;auto n=idx<20?instinct::factory(p.category,idx):instinct::factoryClassic(p.category,idx-19);
    n.gain=p.gain;commit(n);
}
void InstinctEditor::refresh(){
    auto p=proc.getPatch();const int item=p.classic?20+p.classic:p.index+1;
    if(shownCat!=p.category){
        shownCat=p.category;shownPatch=-1;
        for(int i=0;i<5;++i)cats[size_t(i)].setToggleState(i==shownCat,dontSendNotification);
        patches.clear(dontSendNotification);patches.addSectionHeading("Classics");
        for(int i=1;i<=3;++i)patches.addItem(instinct::classicAt(shownCat,i).name,20+i);
        patches.addSectionHeading("Originals");
        for(int i=0;i<20;++i)patches.addItem(InstinctProcessor::patchName(shownCat,i),i+1);
    }
    if(shownPatch!=item){shownPatch=item;patches.setSelectedId(item,dontSendNotification);repaint(meta);}
    for(int i=0;i<4;++i){
        if(!dragging[i])knobs[i].setValue(p.m[instinct::macroPrimary[i]],dontSendNotification);
        labels[i].setText(String(instinct::soundMacroNames[i])+"  "+String(roundToInt(knobs[i].getValue()*100))+"%"+(locks[i]?"  *":""),dontSendNotification);
    }
    undo.setEnabled(!history.empty());
}
void InstinctEditor::timerCallback(){refresh();repaint(screen);}
void InstinctEditor::paint(Graphics& g){
    g.fillAll(bg);g.setColour(paper);g.fillRect(header);
    g.setColour(bg);g.setFont(type(34,true));g.drawText("INSTINCT",header.getX()+18,header.getY()+6,250,39,Justification::centredLeft);
    g.setFont(type(11));g.drawText("SOUND EXPLORER",header.getX()+20,header.getY()+44,235,16,Justification::centredLeft);
    g.setColour(accent);g.fillRect(header.getX(),header.getY(),5,header.getHeight());
    g.setColour(paper);g.fillRect(artwork);
    if(mascot.isValid())g.drawImage(mascot,artwork.toFloat(),RectanglePlacement::centred|RectanglePlacement::fillDestination);
    g.setColour(panel);g.fillRect(macroPanel);g.fillRect(screen);
    g.setColour(line);int x=macroPanel.getCentreX();g.drawVerticalLine(x,float(macroPanel.getY()+10),float(macroPanel.getBottom()-10));
    g.setColour(muted);g.setFont(type(11));
    g.drawText("Soft  /  Punchy",macroPanel.getX(),macroPanel.getBottom()-22,macroPanel.getWidth()/2,18,Justification::centred);
    g.drawText("Dry  /  Spacious",x,macroPanel.getBottom()-22,macroPanel.getWidth()/2,18,Justification::centred);
    auto m=meta.reduced(9,5);auto p=proc.getPatch();g.setColour(paper);g.setFont(type(13,true));
    g.drawFittedText(p.classic?String(instinct::classicAt(p.category,p.classic).description):"Turn the eyes to explore the tone and motion.",m,Justification::centredLeft,2);
    auto s=screen.reduced(12,9);g.setColour(muted);g.setFont(type(10,true));g.drawText("OUTPUT SIGNAL",s.getX(),s.getY(),110,16,Justification::centredLeft);
    int meterW=70;auto meter=Rectangle<float>(float(s.getRight()-meterW),float(s.getY()+6),float(meterW),5);
    g.setColour(line);g.fillRect(meter);g.setColour(accent);g.fillRect(meter.withWidth(meter.getWidth()*std::sqrt(jlimit(0.f,1.f,proc.peak.load()))));
    auto plot=s.withTrimmedTop(21);g.setColour(line);for(int i=0;i<3;++i)g.drawHorizontalLine(plot.getY()+i*plot.getHeight()/2,float(plot.getX()),float(plot.getRight()));
    Path trace;int head=proc.scopeHead.load(std::memory_order_acquire);
    for(int i=0;i<int(proc.scope.size());++i){
        float v=proc.scope[size_t((head+i)%int(proc.scope.size()))].load(std::memory_order_relaxed);
        float px=plot.getX()+plot.getWidth()*float(i)/float(proc.scope.size()-1),y=float(plot.getCentreY())-jlimit(-1.f,1.f,v*2.f)*plot.getHeight()*.47f;
        if(!i)trace.startNewSubPath(px,y);else trace.lineTo(px,y);
    }
    g.setColour(accent);g.strokePath(trace,PathStrokeType(1.6f));
}
void InstinctEditor::resized(){
    auto a=getLocalBounds().reduced(16);
    header=a.removeFromTop(66);auto h=header.reduced(14,15);auto patchControls=h.removeFromRight(std::min(425,h.getWidth()-280));
    previous.setBounds(patchControls.removeFromLeft(35));patchControls.removeFromLeft(5);next.setBounds(patchControls.removeFromRight(35));patchControls.removeFromRight(5);patches.setBounds(patchControls);
    a.removeFromTop(10);auto nav=a.removeFromTop(36);
    for(int i=0;i<5;++i){auto segment=nav.removeFromLeft(nav.getWidth()/(5-i));cats[size_t(i)].setBounds(segment.reduced(2,0));}
    a.removeFromTop(10);keyboard.setBounds(a.removeFromBottom(66));a.removeFromBottom(12);
    // Square artwork is the input surface. Eye positions are normalized to the embedded illustration.
    int square=std::min(a.getHeight(),int(a.getWidth()*.51f));artwork=a.removeFromLeft(square).withSizeKeepingCentre(square,square);a.removeFromLeft(12);
    const Point<float> eyeCentres[]={{136.f/360.f,120.f/360.f},{240.f/360.f,101.f/360.f}};
    int eyeSize=jlimit(62,108,roundToInt(square*.235f));
    for(int i=0;i<2;++i){
        auto c=eyeCentres[i];int cx=artwork.getX()+roundToInt(c.x*square),cy=artwork.getY()+roundToInt(c.y*square);
        knobs[i].setBounds(cx-eyeSize/2,cy-eyeSize/2,eyeSize,eyeSize);
        labels[i].setBounds(cx-55,cy-eyeSize/2-24,110,21);
    }
    auto right=a;meta=right.removeFromTop(39);right.removeFromTop(4);
    auto actions=right.removeFromBottom(40);int buttonW=actions.getWidth();
    lockMenu.setBounds(actions.removeFromLeft(std::max(63,buttonW/6)).reduced(2,0));
    undo.setBounds(actions.removeFromLeft(std::max(53,buttonW/7)).reduced(2,0));
    variation.setBounds(actions.removeFromLeft(actions.getWidth()*45/100).reduced(2,0));generate.setBounds(actions.reduced(2,0));
    right.removeFromBottom(9);screen=right.removeFromBottom(jlimit(57,92,right.getHeight()/4));right.removeFromBottom(8);
    macroPanel=right;
    for(int i=2;i<4;++i){
        auto cell=right.removeFromLeft(right.getWidth()/(4-i)).reduced(9,8);
        labels[i].setBounds(cell.removeFromTop(22));cell.removeFromBottom(17);
        knobs[i].setBounds(cell);
    }
}
