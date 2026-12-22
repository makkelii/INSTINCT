#pragma once
#include "PluginProcessor.h"
class InstinctEditor final : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit InstinctEditor(InstinctProcessor&);
    ~InstinctEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    struct Style : juce::LookAndFeel_V4 {
        Style();
        float blink=0;
        juce::Font getTextButtonFont(juce::TextButton&,int) override;
        void drawButtonBackground(juce::Graphics&,juce::Button&,const juce::Colour&,bool,bool) override;
        void drawComboBox(juce::Graphics&,int,int,bool,int,int,int,int,juce::ComboBox&) override;
        void drawRotarySlider(juce::Graphics&,int,int,int,int,float,float,float,juce::Slider&) override;
    } style;
    InstinctProcessor& proc;
    std::array<juce::TextButton,5> cats;
    juce::ComboBox patches;
    std::array<juce::Slider,4> knobs;
    std::array<juce::Label,4> labels;
    std::array<bool,4> locks{},dragging{};
    std::array<instinct::Patch,4> gestureStart{};
    juce::TextButton generate{"Generate"},variation{"Variation"},undo{"Undo"},previous{"<"},next{">"},lockMenu{"Locks"},nose{""};
    juce::MidiKeyboardComponent keyboard;
    juce::TooltipWindow tips{this,600};
    std::vector<instinct::Patch> history;
    uint32_t seed=0x5ca7a1u;
    int shownCat=-1,shownPatch=-1;
    juce::Image mascot;
    juce::Rectangle<int> screen,artwork,hero,header;
    std::array<juce::Rectangle<int>,4> callout{};
    double blinkStart=-1;
    void browse(int delta);
    void timerCallback() override;
    void commit(instinct::Patch);
    void randomise(bool);
    void refresh();
    void remember();
    void macroGesture(int,bool);
    void macroChanged(int);
    void showLocks();
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(InstinctEditor)
};
