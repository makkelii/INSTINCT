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
    return type(std::min(16.f,height*.48f),b.getComponentID()=="discover"||b.getToggleState());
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
    if(!b.getToggleState()&&b.getComponentID()!="discover"){g.setColour(line.withAlpha(b.isEnabled()?.8f:.35f));g.drawRoundedRectangle(r,3.f,1.f);}
    if(b.getComponentID()=="discover"&&b.isEnabled()){g.setColour(accent.brighter(.20f));g.drawRoundedRectangle(r,3.f,1.f);}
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
        b.onClick=[this,i]{if(proc.getPatch().category!=i){auto n=instinct::curatedPreset(i,0);n.gain=proc.getPatch().gain;commit(n);}};
    }
    addAndMakeVisible(patches);patches.onChange=[this]{
        int i=patches.getSelectedId()-1;if(i<0||i>=instinct::curatedCount)return;
        auto n=instinct::curatedPreset(proc.getPatch().category,i);
        n.gain=proc.getPatch().gain;commit(n);
    };
    static const char* descriptions[]={"Drag the left eye: darker and warmer to brighter, within this preset's range","Drag the right eye: a little more or less room, within this preset's range"};
    auto initial=proc.getPatch();
    for(int i=0;i<2;++i){
        auto& k=knobs[size_t(i)];k.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
        k.setRotaryParameters(MathConstants<float>::pi*1.25f,MathConstants<float>::pi*2.75f,true);
        k.setTextBoxStyle(Slider::NoTextBox,false,0,0);k.setRange(0,1,.001);k.setValue(instinct::dialValue(initial,i),dontSendNotification);
        k.setComponentID(i==0?"eyeTone":"eyeSpace");k.setTooltip(descriptions[i]);k.setMouseDragSensitivity(200);
        k.setTitle(instinct::dialNames[i]);addAndMakeVisible(k);
        k.onDragStart=[this,i]{gestureStart[i]=proc.getPatch();remember();dragging[i]=true;macroGesture(i,true);};
        k.onDragEnd=[this,i]{macroGesture(i,false);dragging[i]=false;};
        k.onValueChange=[this,i]{macroChanged(i);};
        auto& l=values[size_t(i)];l.setJustificationType(i?Justification::centredRight:Justification::centredLeft);
        l.setFont(type(29,true));l.setColour(Label::textColourId,printInk);l.setInterceptsMouseClicks(false,false);addAndMakeVisible(l);
    }
    for(auto* b:{&generate,&undo,&previous,&next,&nose})addAndMakeVisible(*b);
    nose.setComponentID("nose");nose.setTitle("Discover a classic");nose.setTooltip("Click Seppo's nose to find another curated classic");nose.onClick=[this]{randomise();};
    generate.setComponentID("discover");generate.setColour(TextButton::buttonColourId,accent);generate.setColour(TextButton::textColourOffId,bg);
    generate.onClick=[this]{randomise();};undo.onClick=[this]{if(!history.empty()){proc.applyPatch(history.back());history.pop_back();refresh();}};
    previous.onClick=[this]{browse(-1);};next.onClick=[this]{browse(1);};
    previous.setTooltip("Previous classic");next.setTooltip("Next classic");
    keyboard.setAvailableRange(36,84);keyboard.setLowestVisibleKey(36);keyboard.setScrollButtonsVisible(false);
    keyboard.setColour(MidiKeyboardComponent::whiteNoteColourId,paper);keyboard.setColour(MidiKeyboardComponent::blackNoteColourId,Colour(0xff20211e));
    keyboard.setColour(MidiKeyboardComponent::keyDownOverlayColourId,accent.withAlpha(.8f));addAndMakeVisible(keyboard);
    setResizable(true,true);setResizeLimits(640,568,1100,976);
    if(auto* constrainer=getConstrainer())constrainer->setFixedAspectRatio(780.0/692.0);
    setSize(780,692);
    refresh();startTimerHz(30);
}
InstinctEditor::~InstinctEditor(){stopTimer();for(int i=0;i<2;++i)if(dragging[i])macroGesture(i,false);setLookAndFeel(nullptr);}
void InstinctEditor::remember(){if(history.size()>=64)history.erase(history.begin());history.push_back(proc.getPatch());}
void InstinctEditor::commit(instinct::Patch p){remember();proc.applyPatch(p);refresh();}
void InstinctEditor::macroGesture(int i,bool begin){
    auto change=[&](int m){if(auto* q=proc.state.getParameter(instinct::macroIds[m])){if(begin)q->beginChangeGesture();else q->endChangeGesture();}};
    if(i==0)for(int m:instinct::toneParams)change(m);else for(int m:instinct::spaceParams)change(m);
}
void InstinctEditor::macroChanged(int i){
    bool solo=!dragging[i];auto p=solo?proc.getPatch():gestureStart[i];
    if(solo){remember();macroGesture(i,true);}
    auto n=instinct::setCuratedDial(p,i,float(knobs[i].getValue()));
    auto change=[&](int m){if(auto* q=proc.state.getParameter(instinct::macroIds[m]))q->setValueNotifyingHost(q->convertTo0to1(n.m[m]));};
    if(i==0)for(int m:instinct::toneParams)change(m);else for(int m:instinct::spaceParams)change(m);
    if(solo)macroGesture(i,false);refresh();
}
void InstinctEditor::randomise(){
    blinkStart=Time::getMillisecondCounterHiRes();commit(instinct::discover(proc.getPatch(),seed));
}
void InstinctEditor::browse(int d){
    auto p=proc.getPatch();int i=instinct::curatedIndex(p);
    i=i<0?(d>0?0:instinct::curatedCount-1):(i+d+instinct::curatedCount)%instinct::curatedCount;
    auto n=instinct::curatedPreset(p.category,i);n.gain=p.gain;commit(n);
}
void InstinctEditor::refresh(){
    auto p=proc.getPatch();int slot=instinct::patchSlot(p),idx=instinct::curatedIndex(p);
    if(shownCat!=p.category||shownPatch!=slot){
        shownCat=p.category;shownPatch=slot;
        for(int i=0;i<5;++i)cats[size_t(i)].setToggleState(i==shownCat,dontSendNotification);
        patches.clear(dontSendNotification);
        for(int i=0;i<instinct::curatedCount;++i)patches.addItem(instinct::curatedInfo(shownCat,i).name,i+1);
        if(idx<0){
            String name=p.style?String(instinct::styleAt(p.category,p.style).name):p.classic?String(instinct::classicAt(p.category,p.classic).name):InstinctProcessor::patchName(p.category,p.index);
            patches.addSeparator();patches.addItem("Project: "+name,100);patches.setSelectedId(100,dontSendNotification);
            patches.setTooltip("Existing project sound; choose a classic to explore");
        }else{
            patches.setSelectedId(idx+1,dontSendNotification);patches.setTooltip(instinct::curatedInfo(shownCat,idx).description);
        }
        auto anchor=instinct::factorySlot(p.category,slot);
        for(int i=0;i<2;++i)knobs[i].setDoubleClickReturnValue(true,instinct::dialValue(anchor,i));
    }
    for(int i=0;i<2;++i){
        if(!dragging[i])knobs[i].setValue(instinct::dialValue(p,i),dontSendNotification);
        values[i].setText(String(roundToInt(knobs[i].getValue()*100))+"%",dontSendNotification);
    }
    undo.setEnabled(!history.empty());
}
void InstinctEditor::timerCallback(){
    refresh();repaint(screen);
    if(blinkStart>=0){
        auto t=(Time::getMillisecondCounterHiRes()-blinkStart)/270.;
        style.blink=t>=1?0.f:float(std::sin(MathConstants<double>::pi*t));
        knobs[0].repaint();knobs[1].repaint();if(t>=1)blinkStart=-1;
    }
}
void InstinctEditor::paint(Graphics& g){
    g.fillAll(bg);
    g.setColour(ink);auto brand=type(39,true);brand.setExtraKerningFactor(.06f);g.setFont(brand);
    g.drawText("SEPPO",header.getX()+10,header.getY()-1,199,44,Justification::centredLeft);
    g.setColour(accent);g.fillRect(header.getX(),header.getY()+7,4,36);
    g.setColour(muted);g.setFont(type(11,true));g.drawText("CLASSIC SYNTH",header.getX()+12,header.getY()+41,190,17,Justification::centredLeft);
    // Graphic print occupying the whole sheet; slight crop, thoughtful edge blend.
    g.setColour(paper);g.fillRect(hero);
    if(mascot.isValid()){
        Graphics::ScopedSaveState save(g);g.reduceClipRegion(hero);
        g.drawImage(mascot,artwork.toFloat(),RectanglePlacement::centred|RectanglePlacement::fillDestination);
        auto edge=artwork.toFloat();const float blend=std::max(8.f,edge.getWidth()*.06f);
        g.setGradientFill(ColourGradient(paper,edge.getX(),0,paper.withAlpha(0.f),edge.getX()+blend,0,false));
        g.fillRect(Rectangle<float>(edge.getX(),edge.getY(),blend,edge.getHeight()));
        g.setGradientFill(ColourGradient(paper.withAlpha(0.f),edge.getRight()-blend,0,paper,edge.getRight(),0,false));
        g.fillRect(Rectangle<float>(edge.getRight()-blend,edge.getY(),blend,edge.getHeight()));
    }
    const char* descriptors[]={"WARM / BRIGHT","DRY / SPACE"};
    for(int i=0;i<2;++i){
        auto l=callout[i],k=knobs[i].getBounds();bool right=i==1;
        auto just=right?Justification::centredRight:Justification::centredLeft;
        float y=float(k.getCentreY());float x1=float(right?l.getX()-5:l.getRight()+5);
        float x2=float(right?k.getRight()-4:k.getX()+4);
        g.setColour(printInk.withAlpha(.52f));g.drawLine(x1,y,x2,y,1.f);
        g.setColour(accent.darker(.24f));g.fillEllipse(x1-2.f,y-2.f,4,4);
        g.setColour(printInk);g.setFont(type(14,true));g.drawText(String(instinct::dialNames[i]).toUpperCase(),l.translated(0,-22).withHeight(20),just);
        g.setColour(printInk.withAlpha(.78f));g.setFont(type(10,true));g.drawFittedText(descriptors[i],l.translated(0,39).withHeight(19),just,1);
    }
    // A single, useful interaction hint and a minimal audio meter.
    g.setColour(printInk.withAlpha(.8f));g.setFont(type(11));
    g.drawFittedText("Drag eyes.\nTap nose.",Rectangle<int>(hero.getX()+10,hero.getBottom()-42,std::max(70,artwork.getX()-hero.getX()-18),34),Justification::bottomLeft,2);
    auto s=screen.reduced(7,6);g.setColour(muted);g.setFont(type(10,true));g.drawText("OUTPUT",s.removeFromTop(15),Justification::centredLeft);
    auto meter=s.removeFromTop(5).toFloat();g.setColour(line);g.fillRect(meter);
    g.setColour(accent);g.fillRect(meter.withWidth(meter.getWidth()*std::sqrt(jlimit(0.f,1.f,proc.peak.load()))));
}
void InstinctEditor::resized(){
    auto a=getLocalBounds().reduced(12);
    header=a.removeFromTop(62);auto h=header.reduced(3,14);auto patchControls=h.removeFromRight(std::min(400,h.getWidth()-205));
    previous.setBounds(patchControls.removeFromLeft(34));patchControls.removeFromLeft(5);next.setBounds(patchControls.removeFromRight(34));patchControls.removeFromRight(5);patches.setBounds(patchControls);
    a.removeFromTop(3);auto nav=a.removeFromTop(32);
    for(int i=0;i<5;++i){auto segment=nav.removeFromLeft(nav.getWidth()/(5-i));cats[size_t(i)].setBounds(segment.reduced(2,0));}
    a.removeFromTop(8);auto keys=a.removeFromBottom(58);keyboard.setBounds(keys);
    keyboard.setKeyWidth(float(keys.getWidth())/29.f);keyboard.setLowestVisibleKey(36);a.removeFromBottom(8);
    auto actions=a.removeFromBottom(44);screen=actions.removeFromLeft(std::max(90,actions.getWidth()/6));
    actions.removeFromLeft(8);undo.setBounds(actions.removeFromLeft(83).reduced(2,0));generate.setBounds(actions.reduced(3,0));
    a.removeFromBottom(8);hero=a;
    auto l=instinct::seppoLayout(hero.getWidth(),hero.getHeight());
    auto place=[&](instinct::UIBox b){return Rectangle<int>(hero.getX()+b.x,hero.getY()+b.y,b.w,b.h);};
    artwork=place(l.art);nose.setBounds(place(l.nose));
    for(int i=0;i<2;++i){knobs[i].setBounds(place(l.knobs[i]));callout[i]=place(l.labels[i]);values[i].setBounds(callout[i]);}
}
