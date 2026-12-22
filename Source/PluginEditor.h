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
        void drawRotarySlider(juce::Graphics&,int,int,int,int,float,float,float,juce::Slider&) override;
    } style;
    InstinctProcessor& proc;
    std::array<juce::TextButton,5> cats;
    juce::ComboBox patches;
    std::array<juce::Slider,6> knobs;
    std::array<juce::ToggleButton,6> locks;
    std::array<juce::Label,6> labels;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>,6> attachments;
    juce::Slider gain,glide;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> gainAttach,glideAttach;
    juce::TextButton generate{"Generate"},variation{"Variation"},undo{"Undo"},previous{"<"},next{">"};
    juce::MidiKeyboardComponent keyboard;
    juce::TooltipWindow tips{this, 600};
    std::vector<instinct::Patch> history;
    uint32_t seed=0x5ca7a1u;
    int shownCat=-1,shownPatch=-1;
    juce::Image mascot;
    juce::Rectangle<int> screen, artwork, macroPanel, header, meta, transport;
    void browse(int delta);
    void timerCallback() override;
    void commit(instinct::Patch);
    void randomise(bool);
    void refresh();
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(InstinctEditor)
};
