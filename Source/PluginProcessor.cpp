#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <numeric>
#include <utility>

namespace
{
constexpr std::array<float, 5> centres { 120.0f, 280.0f, 650.0f, 2500.0f, 9000.0f };
constexpr std::array<const char*, 5> labels { "LOW END", "MUD", "BOX", "PRESENCE", "AIR" };
}

RevolEqAudioProcessor::RevolEqAudioProcessor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                      .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
    for (auto& g : suggestedGains) g.store(0.0f);
    for (auto& g : approvedGains) g.store(0.0f);
}

void RevolEqAudioProcessor::prepareToPlay(double sr, int)
{
    currentSampleRate = sr;
    juce::dsp::ProcessSpec spec { sr, 512, (juce::uint32) getTotalNumOutputChannels() };
    filters.prepare(spec);
    updateFilterCoefficients();
    resetScan();
}

void RevolEqAudioProcessor::releaseResources() {}

void RevolEqAudioProcessor::startScan()
{
    // The UI thread only posts a request. Audio-thread-owned FFT state is
    // initialized inside processBlock to avoid racing the audio callback.
    scanComplete.store(false);
    scanProgress.store(0.0f);
    scanRequested.store(true);
}

void RevolEqAudioProcessor::resetScan()
{
    scanRequested.store(false);
    scanning.store(false);
    scanComplete.store(false);
    scanProgress.store(0.0f);
    for (auto& g : suggestedGains) g.store(0.0f);
}

void RevolEqAudioProcessor::analyseFrame()
{
    std::array<float, fftSize * 2> data {};
    std::copy(fftBuffer.begin(), fftBuffer.end(), data.begin());
    window.multiplyWithWindowingTable(data.data(), fftSize);
    fft.performFrequencyOnlyForwardTransform(data.data());

    constexpr std::array<std::pair<float, float>, 5> ranges {{
        { 45.0f, 180.0f }, { 180.0f, 400.0f }, { 400.0f, 1100.0f },
        { 1800.0f, 4500.0f }, { 6500.0f, 14000.0f }
    }};
    for (size_t b = 0; b < ranges.size(); ++b)
    {
        const int lo = juce::jlimit(1, fftSize / 2 - 1, (int) (ranges[b].first * fftSize / currentSampleRate));
        const int hi = juce::jlimit(lo + 1, fftSize / 2, (int) (ranges[b].second * fftSize / currentSampleRate));
        double sum = 0.0;
        for (int k = lo; k < hi; ++k) sum += data[(size_t) k] * data[(size_t) k];
        bandEnergy[b] += sum / (double) (hi - lo);
    }
    ++analysisFrames;
}

void RevolEqAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = getTotalNumOutputChannels();
    for (int ch = getTotalNumInputChannels(); ch < channels; ++ch) buffer.clear(ch, 0, buffer.getNumSamples());

    if (scanRequested.exchange(false))
    {
        for (auto& e : bandEnergy) e = 0.0;
        analysisFrames = 0;
        fftWritePosition = 0;
        fftBuffer.fill(0.0f);
        scanSamples.store(0);
        targetScanSamples = (int) (currentSampleRate * 12.0); // analyse up to 12 seconds
        scanProgress.store(0.0f);
        scanning.store(true);
    }

    if (scanning.load())
    {
        const int n = buffer.getNumSamples();
        for (int i = 0; i < n; ++i)
        {
            float mono = 0.0f;
            for (int ch = 0; ch < getTotalNumInputChannels(); ++ch) mono += buffer.getSample(ch, i);
            mono /= (float) juce::jmax(1, getTotalNumInputChannels());
            fftBuffer[(size_t) fftWritePosition++] = mono;
            if (fftWritePosition == fftSize) { analyseFrame(); fftWritePosition = 0; }
        }
        const int done = scanSamples.fetch_add(n) + n;
        scanProgress.store(juce::jlimit(0.0f, 1.0f, (float) done / (float) juce::jmax(1, targetScanSamples)));
        if (done >= targetScanSamples)
        {
            scanning.store(false);
            const double total = std::accumulate(bandEnergy.begin(), bandEnergy.end(), 0.0);
            const double avg = total / 5.0;
            for (size_t i = 0; i < 5; ++i)
            {
                const double ratio = (bandEnergy[i] + 1.0e-12) / (avg + 1.0e-12);
                // Conservative heuristic recommendations, not a trained ML model.
                float gain = (float) (-3.0 * std::log10(juce::jmax(0.15, ratio)));
                gain = juce::jlimit(-3.0f, 3.0f, gain);
                if (i == 3 || i == 4) gain = juce::jlimit(-2.0f, 2.0f, gain);
                suggestedGains[i].store(gain);
            }
            scanProgress.store(1.0f);
            scanComplete.store(true);
        }
    }

    if (eqRevision.load() != appliedEqRevision)
    {
        updateFilterCoefficients();
        appliedEqRevision = eqRevision.load();
    }

    if (!eqBypassed.load())
    {
        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> context(block);
        filters.process(context);
    }
}

void RevolEqAudioProcessor::updateFilterCoefficients()
{
    const std::array<float, 5> q { 0.707f, 1.0f, 1.0f, 0.9f, 0.707f };
    for (size_t i = 0; i < 5; ++i)
    {
        const float gain = approvedGains[i].load();
        auto coeff = juce::dsp::IIR::Coefficients<float>::makePeakFilter(currentSampleRate, centres[i], q[i], juce::Decibels::decibelsToGain(gain));
        if (i == 0) *filters.get<0>().coefficients = *coeff;
        else if (i == 1) *filters.get<1>().coefficients = *coeff;
        else if (i == 2) *filters.get<2>().coefficients = *coeff;
        else if (i == 3) *filters.get<3>().coefficients = *coeff;
        else *filters.get<4>().coefficients = *coeff;
    }
}

void RevolEqAudioProcessor::approveSuggestions()
{
    for (size_t i = 0; i < 5; ++i) approvedGains[i].store(suggestedGains[i].load());
    eqRevision.fetch_add(1);
}

std::array<float, 5> RevolEqAudioProcessor::getSuggestedGains() const
{
    std::array<float, 5> result {};
    for (size_t i = 0; i < 5; ++i) result[i] = suggestedGains[i].load();
    return result;
}

juce::String RevolEqAudioProcessor::getAnalysisText() const
{
    if (!scanComplete.load()) return scanning.load() ? "Listening... analysing the incoming vocal" : "Ready to scan. Play a vocal, then press SCAN.";
    const auto gains = getSuggestedGains();
    juce::String result = "Scan complete. Suggested broad tonal balance:\n";
    for (size_t i = 0; i < 5; ++i)
        result += juce::String(labels[i]) + ": " + (gains[i] >= 0.0f ? "+" : "") + juce::String(gains[i], 1) + " dB\n";
    result += "These are starting points, not guaranteed fixes. Audition before approving.";
    return result;
}

void RevolEqAudioProcessor::getStateInformation(juce::MemoryBlock& dest)
{
    juce::MemoryOutputStream out(dest, true);
    for (auto& g : approvedGains) out.writeFloat(g.load());
}

void RevolEqAudioProcessor::setStateInformation(const void* data, int size)
{
    juce::MemoryInputStream in(data, (size_t) size, false);
    for (auto& g : approvedGains) if (!in.isExhausted()) g.store(in.readFloat());
    eqRevision.fetch_add(1);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new RevolEqAudioProcessor(); }
