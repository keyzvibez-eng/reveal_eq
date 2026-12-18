#pragma once
#include <JuceHeader.h>
#include <array>

class RevolEqAudioProcessor final : public juce::AudioProcessor
{
public:
    RevolEqAudioProcessor();
    ~RevolEqAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "REVOL EQ"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    void startScan();
    void resetScan();
    bool isScanComplete() const { return scanComplete.load(); }
    float getScanProgress() const { return scanProgress.load(); }
    juce::String getAnalysisText() const;
    std::array<float, 5> getSuggestedGains() const;
    void approveSuggestions();
    void bypassApprovedEq(bool shouldBypass) { eqBypassed.store(shouldBypass); }
    bool isEqBypassed() const { return eqBypassed.load(); }

private:
    static constexpr int fftOrder = 11;
    static constexpr int fftSize = 1 << fftOrder;
    juce::dsp::FFT fft { fftOrder };
    juce::dsp::WindowingFunction<float> window { fftSize, juce::dsp::WindowingFunction<float>::hann };
    std::array<float, fftSize> fftBuffer {};
    int fftWritePosition = 0;
    std::array<double, 5> bandEnergy {};
    int analysisFrames = 0;
    std::atomic<bool> scanning { false }, scanRequested { false }, scanComplete { false }, eqBypassed { false };
    std::atomic<float> scanProgress { 0.0f };
    std::atomic<int> scanSamples { 0 };
    std::atomic<int> eqRevision { 0 };
    int appliedEqRevision = -1;
    int targetScanSamples = 0;
    std::array<std::atomic<float>, 5> suggestedGains;
    std::array<std::atomic<float>, 5> approvedGains;
    double currentSampleRate = 44100.0;
    juce::dsp::ProcessorChain<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Filter<float>> filters;
    void analyseFrame();
    void updateFilterCoefficients();
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(RevolEqAudioProcessor)
};
