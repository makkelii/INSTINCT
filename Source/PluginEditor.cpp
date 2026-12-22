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
    setColour(ToggleButton::textColourId,muted);setColour(ToggleButton::tickColourId,accent);setColour(ToggleButton::tickDisabledColourId,muted);
    setColour(TooltipWindow::backgroundColourId,paper);setColour(TooltipWindow::textColourId,bg);
}
void InstinctEditor::Style::drawRotarySlider(Graphics& g,int x,int y,int w,int h,float pos,float start,float end,Slider&){
    auto r=Rectangle<float>(float(x),float(y),float(w),float(h)).reduced(9);
    float rad=std::max(3.f,std::min(r.getWidth(),r.getHeight())*.5f-3);auto c=r.getCentre();float angle=start+pos*(end-start);
    for(int i=0;i<=20;++i){
        float a=start+(end-start)*i/20.f;
        g.setColour(i<=pos*20?accent:line);
        g.drawLine(c.x+std::sin(a)*(rad+2),c.y-std::cos(a)*(rad+2),c.x+std::sin(a)*(rad+5),c.y-std::cos(a)*(rad+5),1.2f);
    }
    Path arc;arc.addCentredArc(c.x,c.y,rad-2,rad-2,0,start,end,true);g.setColour(line);g.strokePath(arc,PathStrokeType(2.2f));
    if(pos>.001f){Path active;active.addCentredArc(c.x,c.y,rad-2,rad-2,0,start,angle,true);g.setColour(accent);g.strokePath(active,PathStrokeType(2.7f));}
    auto disk=Rectangle<float>(rad*1.50f,rad*1.50f).withCentre(c);
    g.setColour(Colour(0xff161713));g.fillEllipse(disk.translated(0,2));g.setColour(Colour(0xff393a34));g.fillEllipse(disk);
    g.setColour(Colour(0xff55564d));g.drawEllipse(disk,1);
    auto inner=disk.reduced(5);g.setColour(Colour(0xff30312c));g.fillEllipse(inner);
    Path ptr;ptr.addRoundedRectangle(c.x-2,c.y-rad*.69f,4,rad*.30f,1);ptr.applyTransform(AffineTransform::rotation(angle,c.x,c.y));g.setColour(paper);g.fillPath(ptr);
}
InstinctEditor::InstinctEditor(InstinctProcessor& p):AudioProcessorEditor(p),proc(p),keyboard(p.keyboard,MidiKeyboardComponent::horizontalKeyboard){
    setLookAndFeel(&style);
    mascot=ImageCache::getFromMemory(BinaryData::seppo_jpg,BinaryData::seppo_jpgSize);
    for(int i=0;i<5;++i){
        auto& b=cats[size_t(i)];b.setButtonText(instinct::categories[size_t(i)]);addAndMakeVisible(b);
        b.onClick=[this,i]{auto p=instinct::factoryClassic(i,1);p.gain=proc.getPatch().gain;commit(p);};
    }
    addAndMakeVisible(patches);patches.onChange=[this]{
        int i=patches.getSelectedId()-1;if(i<0||i>22)return;
        auto p=i<20?instinct::factory(proc.getPatch().category,i):instinct::factoryClassic(proc.getPatch().category,i-19);
        p.gain=proc.getPatch().gain;commit(p);
    };
    static const char* descriptions[]={"Analog warmth and harmonic drive","Open up the harmonic spectrum","Detune, drift and modulation","Noise, phase modulation and grit","Stereo chorus, delay and room","Envelope speed and filter transient"};
    for(int i=0;i<6;++i){
        auto& k=knobs[size_t(i)];k.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
        k.setRotaryParameters(MathConstants<float>::pi*1.25f,MathConstants<float>::pi*2.75f,true);
        k.setTextBoxStyle(Slider::TextBoxBelow,false,62,18);k.setDoubleClickReturnValue(true,.5);
        k.textFromValueFunction=[](double v){return String(roundToInt(v*100))+"%";};k.valueFromTextFunction=[](const String& s){return s.getDoubleValue()/100.;};
        k.setTooltip(descriptions[i]);addAndMakeVisible(k);
        attachments[size_t(i)]=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(p.state,instinct::macroIds[size_t(i)],k);
        auto& l=labels[size_t(i)];l.setText(instinct::macroNames[size_t(i)],dontSendNotification);
        l.setJustificationType(Justification::centred);l.setColour(Label::textColourId,ink);l.setFont(type(15,true));addAndMakeVisible(l);
        auto& lock=locks[size_t(i)];lock.setButtonText("Lock");lock.setTooltip("Keep this macro value when generating");addAndMakeVisible(lock);
    }
    for(auto* s:{&gain,&glide}){
        s->setSliderStyle(Slider::LinearHorizontal);s->setTextBoxStyle(Slider::TextBoxRight,false,40,20);
        s->textFromValueFunction=[](double v){return String(roundToInt(v*100))+"%";};s->valueFromTextFunction=[](const String& v){return v.getDoubleValue()/100.;};addAndMakeVisible(*s);
    }
    gainAttach=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(p.state,"gain",gain);
    glideAttach=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(p.state,"glide",glide);
    for(auto* b:{&generate,&variation,&undo,&previous,&next})addAndMakeVisible(*b);
    generate.setColour(TextButton::buttonColourId,accent);generate.setColour(TextButton::textColourOffId,bg);
    generate.onClick=[this]{randomise(true);};variation.onClick=[this]{randomise(false);};
    undo.onClick=[this]{if(!history.empty()){proc.applyPatch(history.back());history.pop_back();refresh();}};
    previous.onClick=[this]{browse(-1);};next.onClick=[this]{browse(1);};
    previous.setTooltip("Previous preset");next.setTooltip("Next preset");
    keyboard.setAvailableRange(36,84);keyboard.setLowestVisibleKey(48);
    keyboard.setColour(MidiKeyboardComponent::whiteNoteColourId,paper);keyboard.setColour(MidiKeyboardComponent::blackNoteColourId,Colour(0xff20211e));
    keyboard.setColour(MidiKeyboardComponent::keyDownOverlayColourId,accent.withAlpha(.8f));addAndMakeVisible(keyboard);
    setResizable(true,true);setResizeLimits(820,570,1500,1000);setSize(1020,680);
    refresh();startTimerHz(30);
}
InstinctEditor::~InstinctEditor(){stopTimer();setLookAndFeel(nullptr);}
void InstinctEditor::commit(instinct::Patch p){if(history.size()>=64)history.erase(history.begin());history.push_back(proc.getPatch());proc.applyPatch(p);refresh();}
void InstinctEditor::randomise(bool fresh){std::array<bool,6> l{};for(int i=0;i<6;++i)l[size_t(i)]=locks[size_t(i)].getToggleState();commit(instinct::variation(proc.getPatch(),seed,l,fresh));}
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
    undo.setEnabled(!history.empty());
}
void InstinctEditor::timerCallback(){refresh();repaint(screen);}
void InstinctEditor::paint(Graphics& g){
    g.fillAll(bg);
    g.setColour(paper);g.fillRect(header);
    g.setColour(bg);g.setFont(type(35,true));g.drawText("INSTINCT",header.getX()+18,header.getY()+7,245,40,Justification::centredLeft);
    g.setFont(type(12));g.drawText("POLYPHONIC SYNTHESIZER",header.getX()+20,header.getY()+48,235,16,Justification::centredLeft);
    g.setColour(accent);g.fillRect(header.getX(),header.getY(),5,header.getHeight());
    g.setColour(panel);g.fillRect(macroPanel);g.fillRect(screen);
    for(int i=1;i<3;++i){int x=macroPanel.getX()+macroPanel.getWidth()*i/3;g.setColour(line);g.drawVerticalLine(x,float(macroPanel.getY()+12),float(macroPanel.getBottom()-12));}
    g.setColour(line);g.drawHorizontalLine(macroPanel.getCentreY(),float(macroPanel.getX()+12),float(macroPanel.getRight()-12));
    g.setColour(paper);g.fillRect(artwork);
    if(mascot.isValid())g.drawImage(mascot,artwork.toFloat(),RectanglePlacement::centred|RectanglePlacement::fillDestination);
    auto p=proc.getPatch();
    g.setColour(paper);g.fillRect(meta);
    auto m=meta.reduced(10,6);g.setColour(bg);g.setFont(type(14,true));
    g.drawText(p.classic?"CLASSICS":"ORIGINALS",m.removeFromTop(19),Justification::centredLeft);
    g.setFont(type(12));g.drawFittedText(p.classic?String(instinct::classicAt(p.category,p.classic).description):"Explore and shape the sound with six macro controls.",m,Justification::topLeft,2);
    auto s=screen.reduced(12,9);
    g.setColour(muted);g.setFont(type(10,true));g.drawText("OUTPUT SIGNAL",s.getX(),s.getY(),110,16,Justification::centredLeft);
    int meterW=54;auto meter=Rectangle<float>(float(s.getRight()-meterW),float(s.getY()+6),float(meterW),5);
    g.setColour(line);g.fillRect(meter);g.setColour(accent);g.fillRect(meter.withWidth(meter.getWidth()*std::sqrt(jlimit(0.f,1.f,proc.peak.load()))));
    auto plot=s.withTrimmedTop(21);g.setColour(line);
    for(int i=0;i<3;++i)g.drawHorizontalLine(plot.getY()+i*plot.getHeight()/2,float(plot.getX()),float(plot.getRight()));
    Path trace;int head=proc.scopeHead.load(std::memory_order_acquire);
    for(int i=0;i<int(proc.scope.size());++i){
        float v=proc.scope[size_t((head+i)%int(proc.scope.size()))].load(std::memory_order_relaxed);
        float x=plot.getX()+plot.getWidth()*float(i)/float(proc.scope.size()-1);
        float y=float(plot.getCentreY())-jlimit(-1.f,1.f,v*2.f)*plot.getHeight()*.47f;
        if(!i)trace.startNewSubPath(x,y);else trace.lineTo(x,y);
    }
    g.setColour(accent);g.strokePath(trace,PathStrokeType(1.6f));
    g.setColour(muted);g.setFont(type(11,true));
    g.drawText("OUTPUT",gain.getX()-62,gain.getY(),60,gain.getHeight(),Justification::centredLeft);
    g.drawText("GLIDE",glide.getX()-50,glide.getY(),48,glide.getHeight(),Justification::centredLeft);
}
void InstinctEditor::resized(){
    auto a=getLocalBounds().reduced(16);
    header=a.removeFromTop(72);auto h=header.reduced(14,18);auto patchControls=h.removeFromRight(std::min(425,h.getWidth()-280));
    previous.setBounds(patchControls.removeFromLeft(35));patchControls.removeFromLeft(5);next.setBounds(patchControls.removeFromRight(35));patchControls.removeFromRight(5);patches.setBounds(patchControls);
    a.removeFromTop(10);auto nav=a.removeFromTop(36);
    for(int i=0;i<5;++i){auto segment=nav.removeFromLeft(nav.getWidth()/(5-i));cats[size_t(i)].setBounds(segment.reduced(2,0));}
    a.removeFromTop(10);keyboard.setBounds(a.removeFromBottom(68));a.removeFromBottom(10);
    transport=a.removeFromBottom(36);auto controls=transport;
    auto out=controls.removeFromLeft(controls.getWidth()/4);out.removeFromLeft(62);gain.setBounds(out);
    auto gl=controls.removeFromLeft(controls.getWidth()/3);gl.removeFromLeft(50);glide.setBounds(gl);
    controls.removeFromLeft(12);undo.setBounds(controls.removeFromLeft(63).reduced(3,0));variation.setBounds(controls.removeFromLeft(controls.getWidth()/2).reduced(3,0));generate.setBounds(controls.reduced(3,0));
    a.removeFromBottom(10);
    auto side=a.removeFromLeft(std::max(206,int(a.getWidth()*.30f)));a.removeFromLeft(10);
    screen=side.removeFromBottom(std::max(60,side.getHeight()/4));side.removeFromBottom(6);
    meta=side.removeFromBottom(60);artwork=side;
    macroPanel=a;auto top=a.removeFromTop(a.getHeight()/2);
    for(int row=0;row<2;++row){
        auto cells=row? a:top;
        for(int col=0;col<3;++col){
            int i=row*3+col;auto cell=cells.removeFromLeft(cells.getWidth()/(3-col)).reduced(8,5);
            labels[size_t(i)].setBounds(cell.removeFromTop(22));
            locks[size_t(i)].setBounds(cell.removeFromBottom(22).withSizeKeepingCentre(65,22));
            knobs[size_t(i)].setBounds(cell);
        }
    }
}
