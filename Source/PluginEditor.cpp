#include "PluginEditor.h"

RevolEqAudioProcessorEditor::RevolEqAudioProcessorEditor(RevolEqAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(640, 430);
    title.setText("REVOL EQ", juce::dontSendNotification);
    title.setFont(juce::Font(juce::FontOptions(30.0f, juce::Font::bold)));
    title.setColour(juce::Label::textColourId, juce::Colour(0xfff4f5f7));
    addAndMakeVisible(title);
    subtitle.setText("OFFLINE VOCAL INTELLIGENCE  •  KEYZVIBEZ", juce::dontSendNotification);
    subtitle.setFont(juce::Font(juce::FontOptions(11.0f)));
    subtitle.setColour(juce::Label::textColourId, juce::Colour(0xff9da5b4));
    addAndMakeVisible(subtitle);
    for (auto* b : { &scanButton, &approveButton, &bypassButton })
    {
        b->setColour(juce::TextButton::buttonColourId, juce::Colour(0xff242b38));
        b->setColour(juce::TextButton::textColourOffId, juce::Colour(0xfff4f5f7));
        addAndMakeVisible(*b);
    }
    scanButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff8b5cf6));
    scanButton.onClick = [this] { processor.startScan(); };
    approveButton.onClick = [this] { processor.approveSuggestions(); };
    bypassButton.onClick = [this] { processor.bypassApprovedEq(!processor.isEqBypassed()); };
    status.setText("Ready to scan. Play a vocal, then press SCAN.", juce::dontSendNotification);
    status.setColour(juce::Label::textColourId, juce::Colour(0xffc8ced8));
    status.setJustificationType(juce::Justification::topLeft);
    addAndMakeVisible(status);
    for (auto& l : gainLabels)
    {
        l.setColour(juce::Label::textColourId, juce::Colour(0xffd8dce5));
        l.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(l);
    }
    addAndMakeVisible(progress);
    startTimerHz(8);
}

void RevolEqAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff10141c));
    g.setColour(juce::Colour(0xff252d3a));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(10.0f), 14.0f, 1.0f);
    g.setColour(juce::Colour(0xff8b5cf6));
    g.fillRoundedRectangle(juce::Rectangle<float>(28, 115, 584, 2), 1.0f);
    g.setColour(juce::Colour(0xff1a202b));
    g.fillRoundedRectangle(juce::Rectangle<float>(28, 205, 584, 105), 10.0f);
    g.setColour(juce::Colour(0xff7c8798));
    g.setFont(11.0f);
    g.drawText("SUGGESTED CORRECTIONS", 42, 215, 220, 18, juce::Justification::left);
    g.drawText("AI ANALYSIS", 28, 325, 120, 18, juce::Justification::left);
}

void RevolEqAudioProcessorEditor::resized()
{
    title.setBounds(28, 22, 300, 42);
    subtitle.setBounds(30, 66, 400, 22);
    scanButton.setBounds(28, 132, 180, 44);
    approveButton.setBounds(220, 132, 180, 44);
    bypassButton.setBounds(412, 132, 200, 44);
    for (int i = 0; i < 5; ++i) gainLabels[i].setBounds(35 + i * 115, 244, 105, 42);
    progress.setBounds(28, 350, 584, 18);
    status.setBounds(28, 374, 584, 42);
}

void RevolEqAudioProcessorEditor::timerCallback()
{
    progressValue = processor.getScanProgress();
    status.setText(processor.getAnalysisText(), juce::dontSendNotification);
    const auto gains = processor.getSuggestedGains();
    const juce::StringArray names { "LOW END", "MUD", "BOX", "PRESENCE", "AIR" };
    for (int i = 0; i < 5; ++i)
        gainLabels[i].setText(names[i] + "\n" + (gains[(size_t)i] >= 0.0f ? "+" : "") + juce::String(gains[(size_t)i], 1) + " dB", juce::dontSendNotification);
    bypassButton.setButtonText(processor.isEqBypassed() ? "EQ BYPASSED" : "BYPASS EQ");
    approveButton.setEnabled(processor.isScanComplete());
    repaint();
}
