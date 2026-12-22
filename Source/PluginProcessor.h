#pragma once
#include <JuceHeader.h>
#include "Engine.h"

class InstinctProcessor final : public juce::AudioProcessor {
public:
    InstinctProcessor();
    void prepareToPlay(double,int) override;
    void releaseResources() override {}
    void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&) override;
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "INSTINCT"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 12.; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int,const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*,int) override;
    instinct::Patch getPatch() const;
    void applyPatch(const instinct::Patch&);
    static juce::String patchName(int category,int index);
    juce::AudioProcessorValueTreeState state;
    juce::MidiKeyboardState keyboard;
    std::array<std::atomic<float>,160> scope{};
    std::atomic<int> scopeHead{0};
    std::atomic<float> peak{0.f};
private:
    static juce::AudioProcessorValueTreeState::ParameterLayout layout();
    instinct::Engine engine;
    std::array<std::atomic<float>*,10> params{};
    int scopeCounter=0,writeHead=0;
    void midi(const juce::MidiMessage&);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(InstinctProcessor)
};
