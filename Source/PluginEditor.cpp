#include "PluginEditor.h"
#include <BinaryData.h>
#include "ArtworkLayout.h"
#include "FaceRig.h"
#include "EyeRig.h"
using namespace juce;
namespace {
const Colour bg(0xffd5c9b0),panel(0xff272924),paper(0xffe8ddc6),accent(0xffc65a2d),muted(0xffb5b4a7),ink(0xfff0eee6),rule(0xff464840),dark(0xff181a16),chassisInk(0xff26251f);
Font type(float h,bool bold=false){return Font(FontOptions("Segoe UI",h,bold?Font::bold:Font::plain));}
Font tracked(float h){auto f=type(h,true);f.setExtraKerningFactor(.11f);return f;}
}
InstinctEditor::Style::Style(){
    setColour(TextButton::buttonColourId,panel);setColour(TextButton::buttonOnColourId,panel);
    setColour(TextButton::textColourOffId,ink);setColour(TextButton::textColourOnId,ink);
    setColour(ComboBox::backgroundColourId,dark);setColour(ComboBox::outlineColourId,rule);setColour(ComboBox::textColourId,ink);
    setColour(PopupMenu::backgroundColourId,panel);setColour(PopupMenu::textColourId,ink);setColour(PopupMenu::highlightedBackgroundColourId,Colour(0xff69432f));
    setColour(Slider::thumbColourId,accent);setColour(Slider::trackColourId,accent);
    setColour(TooltipWindow::backgroundColourId,paper);setColour(TooltipWindow::textColourId,bg);
}
Font InstinctEditor::Style::getTextButtonFont(TextButton& b,int height) {
    return type(std::min(15.f,height*.40f),b.getComponentID()=="discover"||b.getToggleState());
}
void InstinctEditor::Style::drawButtonBackground(Graphics& g,Button& b,const Colour& colour,bool hovered,bool down) {
    auto r=b.getLocalBounds().toFloat().reduced(.6f);
    if(b.getComponentID()=="category"){
        if(b.getToggleState()){
            g.setColour(chassisInk);g.fillRect(r);
            g.setColour(accent);g.fillRect(r.removeFromLeft(4.f));
        }else if(hovered){g.setColour(chassisInk.withAlpha(.10f));g.fillRect(r);}
        if(!b.getToggleState()){g.setColour(chassisInk.withAlpha(.18f));g.fillRect(r.removeFromBottom(1.f));}
        return;
    }
    auto c=colour;
    if(hovered)c=c.brighter(.10f);if(down)c=c.darker(.14f);
    if(!b.isEnabled())c=c.withAlpha(.25f);
    g.setColour(c);g.fillRect(r);
    if(b.getComponentID()!="discover"){g.setColour(rule);g.drawRect(r,1.f);}
}
void InstinctEditor::Style::drawComboBox(Graphics& g,int w,int h,bool down,int,int,int,int,ComboBox& box) {
    auto r=Rectangle<float>(0,0,float(w),float(h)).reduced(.6f);
    g.setColour(box.findColour(ComboBox::backgroundColourId));g.fillRect(r);
    g.setColour(down?accent:rule);g.drawRect(r,1.f);
    Path arrow;float cx=float(w)-18.f,cy=float(h)*.5f;
    arrow.startNewSubPath(cx-5,cy-2);arrow.lineTo(cx,cy+3);arrow.lineTo(cx+5,cy-2);
    g.setColour(muted);g.strokePath(arrow,PathStrokeType(1.5f,PathStrokeType::curved,PathStrokeType::rounded));
}
void InstinctEditor::Style::drawLinearSlider(Graphics& g,int x,int y,int w,int h,float pos,float,float,Slider::SliderStyle,Slider& slider){
    float cy=float(y)+float(h)*.5f;
    float start=float(x)+4.f,end=float(x+w)-4.f;
    float p=std::clamp(pos,start,end);
    g.setColour(dark);g.fillRect(start,cy-2.f,end-start,4.f);
    for(int i=0;i<=10;i++){float xx=start+(end-start)*i/10.f;g.setColour(muted.withAlpha(i%5==0?.58f:.28f));g.fillRect(xx,cy+6.f,1.f,i%5==0?4.f:2.f);}
    g.setColour(accent);if(p>start)g.fillRect(start,cy-2.f,p-start,4.f);
    g.setColour(slider.isMouseOverOrDragging()?ink:paper);
    g.fillRect(p-3.f,cy-7.f,6.f,14.f);
}
void InstinctEditor::Style::drawRotarySlider(Graphics& g,int x,int y,int w,int h,float pos,float start,float end,Slider& slider){
    auto r=Rectangle<float>(float(x),float(y),float(w),float(h)).reduced(6);
    float rad=std::max(3.f,std::min(r.getWidth(),r.getHeight())*.5f-3);auto c=r.getCentre();float angle=start+pos*(end-start);
    bool active=slider.isMouseOverOrDragging()||slider.hasKeyboardFocus(false);
    // Keep idle markings very small: the portrait, not a row of drawn knobs, is the instrument.
    if(!active){
        float px=c.x+rad*.82f,py=c.y+rad*.66f;
        g.setColour(dark.withAlpha(.72f));g.fillEllipse(px-4,py-4,8,8);
        g.setColour(accent);g.fillEllipse(px-2.5f,py-2.5f,5,5);
        return;
    }
    Path track;track.addCentredArc(c.x,c.y,rad,rad,0,start,end,true);
    g.setColour(dark.withAlpha(.8f));g.strokePath(track,PathStrokeType(4.0f));
    g.setColour(paper.withAlpha(.85f));g.strokePath(track,PathStrokeType(1.2f));
    if(pos>.001f){Path arc;arc.addCentredArc(c.x,c.y,rad,rad,0,start,angle,true);g.setColour(accent);g.strokePath(arc,PathStrokeType(3.2f,PathStrokeType::curved,PathStrokeType::rounded));}
    g.setColour(paper);g.fillEllipse(c.x+std::sin(angle)*rad-2.6f,c.y-std::cos(angle)*rad-2.6f,5.2f,5.2f);
}
InstinctEditor::InstinctEditor(InstinctProcessor& p):AudioProcessorEditor(p),proc(p),keyboard(p.keyboard,MidiKeyboardComponent::horizontalKeyboard){
    setLookAndFeel(&style);
    mascot=ImageCache::getFromMemory(BinaryData::seppo_jpg,BinaryData::seppo_jpgSize);
    if(mascot.isValid())mascot=mascot.rescaled(720,720,Graphics::highResamplingQuality);
    mouthTexture=ImageCache::getFromMemory(BinaryData::seppo_mouth_jpg,BinaryData::seppo_mouth_jpgSize);
    seed=uint32_t(Random::getSystemRandom().nextInt())|1u;
    for(int i=0;i<5;++i){
        auto& b=cats[size_t(i)];b.setButtonText(instinct::categories[size_t(i)]);b.setComponentID("category");b.setColour(TextButton::textColourOnId,paper);b.setColour(TextButton::textColourOffId,chassisInk);addAndMakeVisible(b);
        b.onClick=[this,i]{if(proc.getPatch().category!=i){auto n=instinct::curatedPreset(i,0);n.gain=proc.getPatch().gain;commit(n);}};
    }
    addAndMakeVisible(patches);patches.onChange=[this]{
        int i=patches.getSelectedId()-1;if(i<0||i>=instinct::curatedCount)return;
        auto n=instinct::curatedPreset(proc.getPatch().category,i);
        n.gain=proc.getPatch().gain;commit(n);
    };
    static const char* descriptions[]={"Drag the left eye: darker and warmer to brighter, within this preset's range","Drag the right eye: a little more or less room, within this preset's range","Drag the nose: add harmonics and warmth; limited for each sound"};
    auto initial=proc.getPatch();
    for(int i=0;i<3;++i){
        auto& k=knobs[size_t(i)];k.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
        k.setRotaryParameters(MathConstants<float>::pi*1.25f,MathConstants<float>::pi*2.75f,true);
        k.setTextBoxStyle(Slider::NoTextBox,false,0,0);k.setRange(0,1,.001);k.setValue(instinct::dialValue(initial,i),dontSendNotification);
        k.setComponentID(i==0?"eyeTone":i==1?"eyeSpace":"noseGrit");k.setTooltip(descriptions[i]);k.setMouseCursor(MouseCursor::UpDownResizeCursor);k.setMouseDragSensitivity(200);
        k.setTitle(instinct::dialNames[i]);addAndMakeVisible(k);
        k.onDragStart=[this,i]{beginDial(i);};
        k.onDragEnd=[this,i]{endDial(i);};
        k.onValueChange=[this,i]{macroChanged(i);};
        auto& strip=strips[size_t(i)];
        strip.setSliderStyle(Slider::LinearHorizontal);
        strip.setTextBoxStyle(Slider::NoTextBox,false,0,0);
        strip.setRange(0,1,.001);strip.setValue(k.getValue(),dontSendNotification);
        strip.setTitle(instinct::dialNames[i]);strip.setTooltip(descriptions[i]);strip.setMouseCursor(MouseCursor::LeftRightResizeCursor);
        strip.setColour(Slider::backgroundColourId,rule);
        strip.setColour(Slider::trackColourId,accent);
        strip.setColour(Slider::thumbColourId,ink);
        strip.onDragStart=[this,i]{beginDial(i);};
        strip.onDragEnd=[this,i]{endDial(i);};
        strip.onValueChange=[this,i]{
            knobs[i].setValue(strips[i].getValue(),dontSendNotification);macroChanged(i);
        };
        addAndMakeVisible(strip);
    }
    for(auto* b:{&generate,&undo,&previous,&next})addAndMakeVisible(*b);
    generate.setComponentID("discover");generate.setColour(TextButton::buttonColourId,accent);generate.setColour(TextButton::textColourOffId,ink);
    generate.setButtonText("Discover");undo.setColour(TextButton::buttonColourId,bg);undo.setColour(TextButton::textColourOffId,chassisInk);
    generate.onClick=[this]{randomise();};undo.onClick=[this]{if(!history.empty()){proc.applyPatch(history.back());history.pop_back();refresh();}};
    previous.onClick=[this]{browse(-1);};next.onClick=[this]{browse(1);};
    previous.setTooltip("Previous classic");next.setTooltip("Next classic");
    keyboard.setAvailableRange(36,84);keyboard.setLowestVisibleKey(36);keyboard.setScrollButtonsVisible(false);
    keyboard.setColour(MidiKeyboardComponent::whiteNoteColourId,paper);keyboard.setColour(MidiKeyboardComponent::blackNoteColourId,Colour(0xff171814));
    keyboard.setColour(MidiKeyboardComponent::keySeparatorLineColourId,Colour(0xffa69f8e));
    keyboard.setColour(MidiKeyboardComponent::mouseOverKeyOverlayColourId,accent.withAlpha(.29f));
    keyboard.setColour(MidiKeyboardComponent::textLabelColourId,Colour(0xff6a6255));
    keyboard.setColour(MidiKeyboardComponent::keyDownOverlayColourId,accent.withAlpha(.8f));addAndMakeVisible(keyboard);
    setResizable(true,true);setResizeLimits(880,616,1320,924);
    if(auto* constrainer=getConstrainer())constrainer->setFixedAspectRatio(10.0/7.0);
    setSize(1000,700);
    refresh();expression=float(knobs[2].getValue());
    for(int i=0;i<2;++i)eyePose[i]=instinct::eyeOpenness(float(knobs[i].getValue()),0,expression);
    updatePortrait(expression,eyePose[0],eyePose[1]);lastFrame=Time::getMillisecondCounterHiRes();nextBlink=lastFrame+4200;startTimerHz(60);
}
InstinctEditor::~InstinctEditor(){stopTimer();for(int i=0;i<3;++i)if(dragging[i])macroGesture(i,false);setLookAndFeel(nullptr);}
void InstinctEditor::remember(){if(history.size()>=64)history.erase(history.begin());history.push_back(proc.getPatch());}
void InstinctEditor::commit(instinct::Patch p){remember();proc.applyPatch(p);refresh();}
void InstinctEditor::macroGesture(int i,bool begin){
    auto change=[&](int m){if(auto* q=proc.state.getParameter(instinct::macroIds[m])){if(begin)q->beginChangeGesture();else q->endChangeGesture();}};
    if(i==0)for(int m:instinct::toneParams)change(m);else if(i==1)for(int m:instinct::spaceParams)change(m);else if(auto* q=proc.state.getParameter("grit")){if(begin)q->beginChangeGesture();else q->endChangeGesture();}
}
void InstinctEditor::beginDial(int i){gestureStart[i]=proc.getPatch();remember();dragging[i]=true;macroGesture(i,true);}
void InstinctEditor::endDial(int i){if(dragging[i]){macroGesture(i,false);dragging[i]=false;}}
void InstinctEditor::macroChanged(int i){
    bool solo=!dragging[i];auto p=solo?proc.getPatch():gestureStart[i];
    if(solo){remember();macroGesture(i,true);}
    auto n=instinct::setCuratedDial(p,i,float(knobs[i].getValue()));
    auto change=[&](int m){if(auto* q=proc.state.getParameter(instinct::macroIds[m]))q->setValueNotifyingHost(q->convertTo0to1(n.m[m]));};
    if(i==0)for(int m:instinct::toneParams)change(m);else if(i==1)for(int m:instinct::spaceParams)change(m);else if(auto* q=proc.state.getParameter("grit"))q->setValueNotifyingHost(n.grit);
    if(solo)macroGesture(i,false);refresh();repaint(hero);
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
        shownCat=p.category;shownPatch=slot;repaint(hero);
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
        auto anchor=instinct::dialAnchor(p);
        for(int i=0;i<3;++i){knobs[i].setDoubleClickReturnValue(true,instinct::dialValue(anchor,i));strips[i].setDoubleClickReturnValue(true,instinct::dialValue(anchor,i));}
    }
    for(int i=0;i<3;++i){
        auto before=knobs[i].getValue();
        if(!dragging[i])knobs[i].setValue(instinct::dialValue(p,i),dontSendNotification);
        strips[i].setValue(knobs[i].getValue(),dontSendNotification);
        if(before!=knobs[i].getValue())repaint(callout[i]);
    }
    undo.setEnabled(!history.empty());
}
void InstinctEditor::timerCallback(){
    refresh();
    double now=Time::getMillisecondCounterHiRes();float dt=float((now-lastFrame)/1000.);
    expression=instinct::expressionStep(expression,float(knobs[2].getValue()),dt);
    lastFrame=now;
    if(blinkStart<0&&now>=nextBlink)blinkStart=now;
    float blink=0;
    if(blinkStart>=0){
        float t=float((now-blinkStart)/220.);
        if(t>=1){blinkStart=-1;nextBlink=now+3800+Random::getSystemRandom().nextInt(2900);}
        else blink=std::sin(MathConstants<float>::pi*std::clamp(t,0.f,1.f));
    }
    for(int i=0;i<2;++i){
        auto target=instinct::eyeOpenness(float(knobs[i].getValue()),0,expression);
        eyePose[i]=instinct::expressionStep(eyePose[i],target,dt);
    }
    updatePortrait(expression,std::max(.035f,eyePose[0]*(1-.97f*blink)),std::max(.035f,eyePose[1]*(1-.97f*blink)));
    float target=std::clamp(proc.peak.load(),0.f,1.f);
    meterLevel=std::max(target,meterLevel*std::exp(-std::clamp(dt,0.f,.1f)*7.f));
    repaint(screen);
}
void InstinctEditor::updatePortrait(float amount,float left,float right){
    if(!mascot.isValid()||!mouthTexture.isValid())return;
    int step=roundToInt(jlimit(0.f,1.f,amount)*96.f);
    std::array<int,2> eyes{{roundToInt(left*96.f),roundToInt(right*96.f)}};
    bool muzzleChanged=step!=lastScrunch;
    if(!muzzleChanged&&eyes==lastEyes)return;
    auto sample=[](const Image::BitmapData& bitmap,instinct::FacePoint p,float scale){
        float xx=p.x*scale,yy=p.y*scale;
        int ix=std::clamp(int(xx),0,bitmap.width-2),iy=std::clamp(int(yy),0,bitmap.height-2);
        float fx=std::clamp(xx-ix,0.f,1.f),fy=std::clamp(yy-iy,0.f,1.f);
        auto top=bitmap.getPixelColour(ix,iy).interpolatedWith(bitmap.getPixelColour(ix+1,iy),fx);
        auto bot=bitmap.getPixelColour(ix,iy+1).interpolatedWith(bitmap.getPixelColour(ix+1,iy+1),fx);
        return top.interpolatedWith(bot,fy);
    };
    constexpr float scale=2.f;
    if(muzzleChanged){
        lastScrunch=step;muzzleFrame=mascot.createCopy();
        if(step>0){
            Image::BitmapData src(mascot,Image::BitmapData::readOnly);
            Image::BitmapData mouth(mouthTexture,Image::BitmapData::readOnly);
            Image::BitmapData dst(muzzleFrame,Image::BitmapData::readWrite);
            for(int y=246;y<544;++y)for(int x=250;x<566;++x){
                auto pose=instinct::faceRig(float(x)/scale,float(y)/scale,step/96.f);
                auto skin=sample(src,pose.skin,scale);
                auto shade=[&](uint8 v){return uint8(std::clamp(int(std::lround(float(v)*pose.shade)),0,255));};
                auto pixel=Colour(shade(skin.getRed()),shade(skin.getGreen()),shade(skin.getBlue()));
                if(pose.opening>0.f)pixel=pixel.interpolatedWith(sample(mouth,{pose.inside.x-150.f,pose.inside.y-200.f},1.f),pose.opening);
                dst.setPixelColour(x,y,pixel);
            }
        }
    }
    // Eye deformations are applied after the muzzle, using the same continuous skin texture.
    // Separate cache avoids recalculating the muzzle when only an eye moves.
    animated=muzzleFrame.createCopy();
    Image::BitmapData src(muzzleFrame,Image::BitmapData::readOnly);
    Image::BitmapData dst(animated,Image::BitmapData::readWrite);
    for(int i=0;i<2;++i){
        auto e=instinct::eyeRegions[i];
        if(eyes[i]>=96)continue;
        int cx=roundToInt(e.x*scale),cy=roundToInt(e.y*scale);
        for(int y=cy-58;y<=cy+58;++y)for(int x=cx-58;x<=cx+58;++x){
            auto p=instinct::eyeRig(float(x)/scale,float(y)/scale,i,eyes[i]/96.f);
            if(p.skin.x==float(x)/scale&&p.skin.y==float(y)/scale)continue;
            dst.setPixelColour(x,y,sample(src,p.skin,scale));
        }
    }
    lastEyes=eyes;repaint(artwork);
}
void InstinctEditor::paint(Graphics& g){
    g.fillAll(bg);
    g.setColour(chassisInk.withAlpha(.32f));
    g.drawHorizontalLine(header.getBottom()+2,float(header.getX()),float(header.getRight()));
    auto brand=Font(FontOptions("Georgia",std::clamp(header.getHeight()*.79f,35.f,52.f),Font::bold));brand.setExtraKerningFactor(-.055f);
    g.setFont(brand);g.setColour(chassisInk);
    g.drawText("SEPPO",header.withWidth(230).translated(0,-3),Justification::centredLeft);
    g.setColour(accent);g.fillRect(header.getX(),header.getBottom()-5,48,3);
    // Flat engraved rail, not a row of floating cards.
    g.setColour(chassisInk.withAlpha(.25f));g.drawHorizontalLine(nav.getY(),float(nav.getX()),float(nav.getRight()));
    g.setFont(tracked(10));g.setColour(chassisInk);
    g.drawText("SOUND BANK",nav.withHeight(24),Justification::centredLeft);
    g.setColour(chassisInk);g.fillRect(artwork.expanded(2));
    g.setColour(paper);g.fillRect(artwork);
    if(mascot.isValid())g.drawImage(animated.isValid()?animated:mascot,artwork.toFloat(),RectanglePlacement::stretchToFit);
    g.setColour(chassisInk);g.drawRect(artwork.expanded(1),1);
    // Single dark anodized insert, with ruled macro rows.
    g.setColour(panel);g.fillRect(hero);
    g.setColour(dark);g.drawRect(hero,1);
    auto patch=proc.getPatch();int idx=instinct::curatedIndex(patch);
    String detail=idx>=0?String(instinct::curatedInfo(patch.category,idx).description):String("Saved project sound");
    auto d=description;
    auto category=d.removeFromTop(17);
    g.setFont(tracked(11));g.setColour(accent);g.drawText("DRAG EYES / NOSE",category,Justification::centredLeft);
    g.setColour(ink);g.setFont(type(14));g.drawFittedText(detail,d.reduced(0,2),Justification::topLeft,2);
    for(int i=0;i<3;++i){
        auto r=callout[i];g.setColour(rule);g.drawHorizontalLine(r.getY(),float(r.getX()),float(r.getRight()));
        auto top=r.removeFromTop(std::clamp(r.getHeight()/3,19,25));
        g.setColour(ink);g.setFont(type(15,true));g.drawText(instinct::dialNames[i],top,Justification::centredLeft);
        g.setColour(paper);g.setFont(type(16));g.drawText(String(roundToInt(knobs[i].getValue()*100))+"%",top,Justification::centredRight);
        auto desc=r.removeFromBottom(std::clamp(r.getHeight()/2,14,20));
        g.setColour(muted);g.setFont(type(11.5f));g.drawFittedText(instinct::dialDescription(patch,i),desc,Justification::centredLeft,1);
    }
    auto m=screen;g.setColour(muted);g.setFont(tracked(10));g.drawText("OUT",m.removeFromLeft(43),Justification::centredLeft);
    auto db=Decibels::gainToDecibels(meterLevel,-60.f);
    auto value=m.removeFromRight(58);g.setFont(type(10));g.drawText(meterLevel>.001f?String(db,1)+" dB":"— dB",value,Justification::centredRight);
    m=m.reduced(0,9);
    constexpr int n=24;
    for(int i=0;i<n;++i){auto segment=m.removeFromLeft(m.getWidth()/(n-i));float level=(db+60.f)/60.f;
        g.setColour(level>float(i)/n?(i>21?accent:Colour(0xffbdb9a0)):rule);
        g.fillRect(segment.reduced(1,0));}
    g.setColour(chassisInk);g.drawRect(keys.expanded(2),2);
}
void InstinctEditor::resized(){
    auto l=instinct::faceplateLayout(getWidth(),getHeight());
    auto box=[](instinct::UIBox b){return Rectangle<int>(b.x,b.y,b.w,b.h);};
    header=box(l.header);nav=box(l.nav);artwork=box(l.portrait);hero=box(l.controls);description=box(l.description);
    keys=box(l.keys);screen=box(l.screen);
    auto h=header.reduced(0,9);auto patchesArea=h.removeFromRight(std::min(440,h.getWidth()-210));
    previous.setBounds(patchesArea.removeFromLeft(42));patchesArea.removeFromLeft(6);
    next.setBounds(patchesArea.removeFromRight(42));patchesArea.removeFromRight(6);patches.setBounds(patchesArea);
    auto segments=nav.withTrimmedTop(28);
    segments.setBottom(l.discover.y-12);
    int rowH=std::min(64,segments.getHeight()/5);
    for(int i=0;i<5;++i)cats[i].setBounds(segments.removeFromTop(rowH).reduced(0,2));
    keyboard.setBounds(keys);keyboard.setKeyWidth(float(keys.getWidth())/29.f);keyboard.setLowestVisibleKey(36);
    undo.setBounds(box(l.undo));generate.setBounds(box(l.discover));
    for(int i=0;i<3;++i){
        knobs[i].setBounds(box(l.hotspots[i]));callout[i]=box(l.rows[i]);
        auto r=callout[i];r.removeFromTop(std::clamp(r.getHeight()/3,19,25));r.removeFromBottom(std::clamp(r.getHeight()/2,14,20));
        strips[i].setBounds(r);
    }
}
