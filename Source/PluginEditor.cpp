#include "PluginEditor.h"
#include <BinaryData.h>
#include "ArtworkLayout.h"
using namespace juce;
namespace {
const Colour bg(0xff20211e),panel(0xff2b2c28),paper(0xffe8ddc4),accent(0xfff07841),muted(0xffaaa79e),ink(0xfff1ece0),line(0xff484942);
const Colour printInk(0xff302b23);
Font type(float h,bool bold=false){return Font(FontOptions("Segoe UI",h,bold?Font::bold:Font::plain));}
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
Font InstinctEditor::Style::getTextButtonFont(TextButton& b,int height) {
    return type(std::min(16.f,height*.48f),b.getButtonText()=="Generate"||b.getToggleState());
}
void InstinctEditor::Style::drawButtonBackground(Graphics& g,Button& b,const Colour& colour,bool hovered,bool down) {
    auto r=b.getLocalBounds().toFloat().reduced(.5f);
    if(b.getComponentID()=="nose"){
        auto contact=r.reduced(5.f);g.setColour(hovered||down?accent:paper.withAlpha(.43f));
        g.drawEllipse(contact,hovered||down?2.5f:1.f);
        if(down){g.setColour(accent.withAlpha(.18f));g.fillEllipse(contact);}
        return;
    }
    Colour c=b.getToggleState()?b.findColour(TextButton::buttonOnColourId):colour;
    if(hovered)c=c.brighter(.10f);if(down)c=c.darker(.14f);
    if(!b.isEnabled())c=c.withAlpha(.46f);
    g.setColour(c);g.fillRoundedRectangle(r,3.f);
    if(!b.getToggleState()&&b.getButtonText()!="Generate"){g.setColour(line.withAlpha(b.isEnabled()?.8f:.35f));g.drawRoundedRectangle(r,3.f,1.f);}
    if(b.getButtonText()=="Generate"&&b.isEnabled()){g.setColour(accent.brighter(.20f));g.drawRoundedRectangle(r,3.f,1.f);}
}
void InstinctEditor::Style::drawComboBox(Graphics& g,int w,int h,bool down,int,int,int,int,ComboBox& box) {
    auto r=Rectangle<float>(0,0,float(w),float(h)).reduced(.5f);
    g.setColour(box.findColour(ComboBox::backgroundColourId));g.fillRoundedRectangle(r,3.f);
    g.setColour(down?accent:line);g.drawRoundedRectangle(r,3.f,1.f);
    Path arrow;float cx=float(w)-18.f,cy=float(h)*.5f;
    arrow.startNewSubPath(cx-5,cy-2);arrow.lineTo(cx,cy+3);arrow.lineTo(cx+5,cy-2);
    g.setColour(ink);g.strokePath(arrow,PathStrokeType(1.7f,PathStrokeType::curved,PathStrokeType::rounded));
}
void InstinctEditor::Style::drawRotarySlider(Graphics& g,int x,int y,int w,int h,float pos,float start,float end,Slider& slider){
    auto r=Rectangle<float>(float(x),float(y),float(w),float(h)).reduced(5);
    float rad=std::max(3.f,std::min(r.getWidth(),r.getHeight())*.5f-3);auto c=r.getCentre();float angle=start+pos*(end-start);
    bool eye=slider.getComponentID().startsWith("eye");
    bool buckle=slider.getComponentID()=="buckle";
    if(eye){
        // The illustration itself is the control surface; the eyelid changes with tone/motion.
        float open=pos*(1-blink);
        const float ew=rad*.78f,eh=rad*.61f;
        auto e=Rectangle<float>(ew,eh).withCentre(c);
        Path eyeShape;eyeShape.addEllipse(e);
        {
            Graphics::ScopedSaveState save(g);g.reduceClipRegion(eyeShape);
            float level=e.getY()+e.getHeight()*(1-open);
            Path lid;lid.startNewSubPath(e.getX(),e.getY());lid.lineTo(e.getRight(),e.getY());
            lid.lineTo(e.getRight(),level);lid.quadraticTo(c.x,level+eh*.22f,e.getX(),level);lid.closeSubPath();
            g.setColour(Colour(0xff2c2a23));if(open<.995f)g.fillPath(lid);
            if(open<.95f&&open>.03f){Path edge;edge.startNewSubPath(e.getX(),level);edge.quadraticTo(c.x,level+eh*.22f,e.getRight(),level);g.setColour(Colour(0xffc7b89a).withAlpha(.68f));g.strokePath(edge,PathStrokeType(1.1f));}
            if(open<=.03f){g.setColour(Colour(0xffd5c5a6));g.drawLine(e.getX()+ew*.15f,c.y,e.getRight()-ew*.15f,c.y,1.3f);}
        }
    } else {
        // Buckle and tag: tiny moving needle embedded in the existing collar hardware.
        float needle=rad*(buckle?.43f:.37f);
        g.setColour(printInk.withAlpha(.87f));g.fillEllipse(Rectangle<float>(needle*1.25f,needle*1.25f).withCentre(c));
        g.setColour(paper);g.drawLine(c.x,c.y,c.x+std::sin(angle)*needle*.51f,c.y-std::cos(angle)*needle*.51f,2.f);
    }
    // Shared ink/orange arc and marker make all four hotspots discoverable.
    Path track;track.addCentredArc(c.x,c.y,rad,rad,0,start,end,true);
    g.setColour(paper.withAlpha(.84f));g.strokePath(track,PathStrokeType(4.5f));
    g.setColour(printInk.withAlpha(.70f));g.strokePath(track,PathStrokeType(2.f));
    if(pos>.001f){Path active;active.addCentredArc(c.x,c.y,rad,rad,0,start,angle,true);g.setColour(accent.darker(.18f));g.strokePath(active,PathStrokeType(3.2f,PathStrokeType::curved,PathStrokeType::rounded));}
    g.setColour(printInk);g.fillEllipse(c.x+std::sin(angle)*rad-3.1f,c.y-std::cos(angle)*rad-3.1f,6.2f,6.2f);
    g.setColour(paper);g.fillEllipse(c.x+std::sin(angle)*rad-1.6f,c.y-std::cos(angle)*rad-1.6f,3.2f,3.2f);
    if(slider.isMouseOverOrDragging()){g.setColour(accent);g.drawEllipse(Rectangle<float>(2*rad+8,2*rad+8).withCentre(c),1.2f);}
}
InstinctEditor::InstinctEditor(InstinctProcessor& p):AudioProcessorEditor(p),proc(p),keyboard(p.keyboard,MidiKeyboardComponent::horizontalKeyboard){
    setLookAndFeel(&style);
    mascot=ImageCache::getFromMemory(BinaryData::seppo_jpg,BinaryData::seppo_jpgSize);
    seed=uint32_t(Random::getSystemRandom().nextInt())|1u;
    for(int i=0;i<5;++i){
        auto& b=cats[size_t(i)];b.setButtonText(instinct::categories[size_t(i)]);addAndMakeVisible(b);
        b.onClick=[this,i]{if(proc.getPatch().category!=i){auto n=instinct::factoryStyle(i,1);n.gain=proc.getPatch().gain;commit(n);}};
    }
    addAndMakeVisible(patches);patches.onChange=[this]{
        int i=patches.getSelectedId()-1;if(i<0||i>=instinct::totalPerCategory)return;
        auto n=instinct::factorySlot(proc.getPatch().category,i);
        n.gain=proc.getPatch().gain;commit(n);
    };
    static const char* descriptions[]={"Drag the left eye: darker and warmer to brighter and clearer","Drag the right eye: still to animated","Drag the collar buckle: gentle to punchy","Drag the collar tag: dry to spacious"};
    auto initial=proc.getPatch();
    for(int i=0;i<4;++i){
        auto& k=knobs[size_t(i)];k.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
        k.setRotaryParameters(MathConstants<float>::pi*1.25f,MathConstants<float>::pi*2.75f,true);
        k.setTextBoxStyle(Slider::NoTextBox,false,0,0);k.setRange(0,1,.001);k.setValue(initial.m[instinct::macroPrimary[i]],dontSendNotification);
        k.setComponentID(i==0?"eyeTone":i==1?"eyeMotion":i==2?"buckle":"tag");
        k.setTooltip(descriptions[i]);k.setMouseDragSensitivity(200);k.setDoubleClickReturnValue(true,.5);
        k.setTitle(instinct::soundMacroNames[i]);addAndMakeVisible(k);
        k.onDragStart=[this,i]{gestureStart[i]=proc.getPatch();remember();dragging[i]=true;macroGesture(i,true);};
        k.onDragEnd=[this,i]{macroGesture(i,false);dragging[i]=false;};
        k.onValueChange=[this,i]{macroChanged(i);};
        auto& l=labels[size_t(i)];l.setJustificationType(i%2?Justification::centredRight:Justification::centredLeft);l.setFont(type(17,true));
        l.setColour(Label::textColourId,printInk);
        l.setInterceptsMouseClicks(false,false);addAndMakeVisible(l);
    }
    for(auto* b:{&generate,&variation,&undo,&previous,&next,&lockMenu,&nose})addAndMakeVisible(*b);
    nose.setComponentID("nose");nose.setTitle("Generate sound");nose.setTooltip("Click Seppo's nose to generate a sound");nose.onClick=[this]{randomise(true);};
    generate.setColour(TextButton::buttonColourId,accent);generate.setColour(TextButton::textColourOffId,bg);
    generate.onClick=[this]{randomise(true);};variation.onClick=[this]{randomise(false);};
    undo.onClick=[this]{if(!history.empty()){proc.applyPatch(history.back());history.pop_back();refresh();}};
    previous.onClick=[this]{browse(-1);};next.onClick=[this]{browse(1);};lockMenu.onClick=[this]{showLocks();};
    previous.setTooltip("Previous preset");next.setTooltip("Next preset");lockMenu.setTooltip("Keep specific sound characteristics when generating");
    keyboard.setAvailableRange(36,84);keyboard.setLowestVisibleKey(36);keyboard.setScrollButtonsVisible(false);
    keyboard.setColour(MidiKeyboardComponent::whiteNoteColourId,paper);keyboard.setColour(MidiKeyboardComponent::blackNoteColourId,Colour(0xff20211e));
    keyboard.setColour(MidiKeyboardComponent::keyDownOverlayColourId,accent.withAlpha(.8f));addAndMakeVisible(keyboard);
    setResizable(true,true);setResizeLimits(760,590,1500,1000);setSize(940,720);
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
void InstinctEditor::randomise(bool fresh){
    if(fresh)blinkStart=Time::getMillisecondCounterHiRes();
    commit(instinct::variation(proc.getPatch(),seed,instinct::expandLocks(locks),fresh));
}
void InstinctEditor::browse(int d){
    auto p=proc.getPatch();int slot=instinct::patchSlot(p);
    // Browser order matches the menu: Styles, Classics, Originals.
    int order=slot>=23?slot-23:slot>=20?instinct::stylesPerCategory+slot-20:instinct::stylesPerCategory+3+slot;
    order=(order+d+instinct::totalPerCategory)%instinct::totalPerCategory;
    int idx=order<instinct::stylesPerCategory?23+order:order<instinct::stylesPerCategory+3?20+order-instinct::stylesPerCategory:order-instinct::stylesPerCategory-3;
    auto n=instinct::factorySlot(p.category,idx);
    n.gain=p.gain;commit(n);
}
void InstinctEditor::refresh(){
    auto p=proc.getPatch();const int item=instinct::patchSlot(p)+1;
    if(shownCat!=p.category){
        shownCat=p.category;shownPatch=-1;
        for(int i=0;i<5;++i)cats[size_t(i)].setToggleState(i==shownCat,dontSendNotification);
        patches.clear(dontSendNotification);patches.addSectionHeading("Styles");
        for(int i=1;i<=instinct::stylesPerCategory;++i)patches.addItem(instinct::styleAt(shownCat,i).name,23+i);
        patches.addSectionHeading("Classics");
        for(int i=1;i<=3;++i)patches.addItem(instinct::classicAt(shownCat,i).name,20+i);
        patches.addSectionHeading("Originals");
        for(int i=0;i<20;++i)patches.addItem(InstinctProcessor::patchName(shownCat,i),i+1);
    }
    if(shownPatch!=item){shownPatch=item;patches.setSelectedId(item,dontSendNotification);
        patches.setTooltip(p.style?String(instinct::styleAt(p.category,p.style).description):p.classic?String(instinct::classicAt(p.category,p.classic).description):"Choose a sound");}
    for(int i=0;i<4;++i){
        if(!dragging[i])knobs[i].setValue(p.m[instinct::macroPrimary[i]],dontSendNotification);
        labels[i].setText(String(instinct::soundMacroNames[i])+"  "+String(roundToInt(knobs[i].getValue()*100))+"%"+(locks[i]?"  *":""),dontSendNotification);
    }
    undo.setEnabled(!history.empty());
}
void InstinctEditor::timerCallback(){
    refresh();repaint(screen);
    if(blinkStart>=0){
        auto t=(Time::getMillisecondCounterHiRes()-blinkStart)/270.;
        style.blink=t>=1?0.f:float(std::sin(MathConstants<double>::pi*t));
        knobs[0].repaint();knobs[1].repaint();
        if(t>=1)blinkStart=-1;
    }
}
void InstinctEditor::paint(Graphics& g){
    g.fillAll(bg);
    g.setColour(ink);auto brand=type(29,true);brand.setExtraKerningFactor(.055f);g.setFont(brand);
    g.drawText("INSTINCT",header.getX()+9,header.getY(),235,header.getHeight(),Justification::centredLeft);
    g.setColour(accent);g.fillRect(header.getX(),header.getCentreY()-14,3,28);
    // One uninterrupted paper surface; the portrait is the functional heart.
    g.setColour(paper);g.fillRect(hero);
    if(mascot.isValid()){
        g.drawImage(mascot,artwork.toFloat(),RectanglePlacement::centred|RectanglePlacement::fillDestination);
        // Seamless ink-on-paper edges, without another card or photo frame.
        const float blend=std::max(6.f,artwork.getWidth()*.045f);
        auto edge=artwork.toFloat();
        g.setGradientFill(ColourGradient(paper,edge.getX(),0,paper.withAlpha(0.f),edge.getX()+blend,0,false));
        g.fillRect(Rectangle<float>(edge.getX(),edge.getY(),blend,edge.getHeight()));
        g.setGradientFill(ColourGradient(paper.withAlpha(0.f),edge.getRight()-blend,0,paper,edge.getRight(),0,false));
        g.fillRect(Rectangle<float>(edge.getRight()-blend,edge.getY(),blend,edge.getHeight()));
    }
    const char* descriptor[]={"Warm  /  Bright","Still  /  Alive","Soft  /  Punchy","Dry  /  Spacious"};
    for(int i=0;i<4;++i){
        auto l=callout[i];auto k=knobs[i].getBounds();bool right=i%2;
        float y=float(k.getCentreY());float x1=float(right?l.getX()-5:l.getRight()+5);
        float x2=float(right?k.getRight()-3:k.getX()+3);
        g.setColour(printInk.withAlpha(.57f));g.drawLine(x1,y,x2,y,1.f);
        g.setColour(accent.darker(.20f));g.fillEllipse(x1-2.f,y-2.f,4.f,4.f);
        g.setColour(printInk.withAlpha(.75f));g.setFont(type(12));
        g.drawText(descriptor[i],l.translated(0,l.getHeight()+5),right?Justification::centredRight:Justification::centredLeft);
    }
    g.setColour(printInk.withAlpha(.62f));g.setFont(type(11));
    int hintW=std::max(96,artwork.getX()-hero.getX()-22);
    g.drawFittedText("Drag eyes & collar.\nClick nose to generate.",{hero.getX()+12,hero.getY()+8,hintW,39},Justification::topLeft,3);
    // Compact sound activity meter, no waveform panel taking space from the artwork.
    auto s=screen.reduced(6,4);g.setColour(muted);g.setFont(type(10,true));
    g.drawText("OUTPUT",s.removeFromTop(13),Justification::centredLeft);
    auto meter=s.removeFromTop(5).toFloat();g.setColour(line);g.fillRect(meter);
    g.setColour(accent);g.fillRect(meter.withWidth(meter.getWidth()*std::sqrt(jlimit(0.f,1.f,proc.peak.load()))));
    auto plot=s.withTrimmedTop(4);Path trace;int head=proc.scopeHead.load(std::memory_order_acquire);
    for(int i=0;i<int(proc.scope.size());++i){
        float v=proc.scope[size_t((head+i)%int(proc.scope.size()))].load(std::memory_order_relaxed);
        float px=plot.getX()+plot.getWidth()*float(i)/float(proc.scope.size()-1),y=float(plot.getCentreY())-jlimit(-1.f,1.f,v*2.f)*plot.getHeight()*.47f;
        if(!i)trace.startNewSubPath(px,y);else trace.lineTo(px,y);
    }
    g.setColour(paper.withAlpha(.7f));g.strokePath(trace,PathStrokeType(1.f));
}
void InstinctEditor::resized(){
    auto a=getLocalBounds().reduced(12);
    header=a.removeFromTop(50);auto h=header.reduced(3,8);auto patchControls=h.removeFromRight(std::min(440,h.getWidth()-250));
    previous.setBounds(patchControls.removeFromLeft(35));patchControls.removeFromLeft(5);next.setBounds(patchControls.removeFromRight(35));patchControls.removeFromRight(5);patches.setBounds(patchControls);
    a.removeFromTop(5);auto nav=a.removeFromTop(32);
    for(int i=0;i<5;++i){auto segment=nav.removeFromLeft(nav.getWidth()/(5-i));cats[size_t(i)].setBounds(segment.reduced(2,0));}
    a.removeFromTop(8);auto keys=a.removeFromBottom(64);keyboard.setBounds(keys);
    keyboard.setKeyWidth(float(keys.getWidth())/29.f);keyboard.setLowestVisibleKey(36);a.removeFromBottom(8);
    auto actions=a.removeFromBottom(46);int buttonW=actions.getWidth();
    screen=actions.removeFromLeft(std::max(84,buttonW/8));
    actions.removeFromLeft(8);
    lockMenu.setBounds(actions.removeFromLeft(std::max(65,buttonW/9)).reduced(2,0));
    undo.setBounds(actions.removeFromLeft(std::max(56,buttonW/10)).reduced(2,0));
    variation.setBounds(actions.removeFromLeft(actions.getWidth()*38/100).reduced(3,0));generate.setBounds(actions.reduced(3,0));
    a.removeFromBottom(8);hero=a;
    auto l=instinct::artworkLayout(hero.getWidth(),hero.getHeight());
    auto place=[&](instinct::UIBox b){return Rectangle<int>(hero.getX()+b.x,hero.getY()+b.y,b.w,b.h);};
    artwork=place(l.art);nose.setBounds(place(l.nose));
    for(int i=0;i<4;++i){
        knobs[i].setBounds(place(l.knobs[i]));
        callout[i]=place(l.labels[i]);labels[i].setBounds(callout[i]);
    }
}
