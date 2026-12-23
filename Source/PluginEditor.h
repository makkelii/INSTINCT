#pragma once
#include "PluginProcessor.h"
#include "Curated.h"
class InstinctEditor final : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit InstinctEditor(InstinctProcessor&);
    ~InstinctEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    struct Style : juce::LookAndFeel_V4 {
        Style();
        
        juce::Font getTextButtonFont(juce::TextButton&,int) override;
        void drawButtonBackground(juce::Graphics&,juce::Button&,const juce::Colour&,bool,bool) override;
        void drawComboBox(juce::Graphics&,int,int,bool,int,int,int,int,juce::ComboBox&) override;
        void drawLinearSlider(juce::Graphics&,int,int,int,int,float,float,float,juce::Slider::SliderStyle,juce::Slider&) override;
        void drawRotarySlider(juce::Graphics&,int,int,int,int,float,float,float,juce::Slider&) override;
    } style;
    InstinctProcessor& proc;
    std::array<juce::TextButton,5> cats;
    juce::ComboBox patches;
    std::array<juce::Slider,3> knobs;
    std::array<juce::Slider,3> strips;
    std::array<bool,3> dragging{};
    std::array<instinct::Patch,3> gestureStart{};
    juce::TextButton generate{"Discover sound"},undo{"Undo"},previous{"<"},next{">"};
    juce::MidiKeyboardComponent keyboard;
    juce::TooltipWindow tips{this,600};
    std::vector<instinct::Patch> history;
    uint32_t seed=0x5ca7a1u;
    int shownCat=-1,shownPatch=-1;
    juce::Image mascot, mouthTexture, muzzleFrame, animated;
    int lastScrunch=-1;
    std::array<int,2> lastEyes{{-1,-1}};
    std::array<float,2> eyePose{{1,1}};
    float meterLevel=0;
    double nextBlink=0;
    float expression=0;
    double lastFrame=0;
    void updatePortrait(float, float, float);
    juce::Rectangle<int> screen,artwork,hero,header,description,nav,keys;
    std::array<juce::Rectangle<int>,3> callout{};
    double blinkStart=-1;
    void browse(int delta);
    void timerCallback() override;
    void commit(instinct::Patch);
    void randomise();
    void refresh();
    void remember();
    void macroGesture(int,bool);
    void macroChanged(int);
    void beginDial(int);
    void endDial(int);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(InstinctEditor)
};
