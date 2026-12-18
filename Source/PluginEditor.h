#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class RevolEqAudioProcessorEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit RevolEqAudioProcessorEditor(RevolEqAudioProcessor&);
    ~RevolEqAudioProcessorEditor() override = default;
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    RevolEqAudioProcessor& processor;
    juce::TextButton scanButton { "SCAN VOCAL" }, approveButton { "APPROVE EQ" }, bypassButton { "BYPASS" };
    juce::Label title, subtitle, status, gainLabels[5];
    double progressValue = 0.0;
    juce::ProgressBar progress { progressValue };
    void timerCallback() override;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(RevolEqAudioProcessorEditor)
};
