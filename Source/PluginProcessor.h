#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "VirusPresets.h"
#include "VirusDspEngine.h"
#include <atomic>

class VirusTI2AudioProcessor : public juce::AudioProcessor
{
public:
    VirusTI2AudioProcessor();
    ~VirusTI2AudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    using juce::AudioProcessor::processBlock;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 2.8; }

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    void loadPreset(int index);
    void randomizeTrancePatch();
    void requestAudition() noexcept { auditionRequested.store(true); }
    void requestPanic() noexcept { panicRequested.store(true); }
    void setManualBpm(float bpm) noexcept { manualBpm.store(std::clamp(bpm, 90.0f, 180.0f)); }

    int getActiveVoices() const noexcept { return activeVoiceCount.load(); }
    float getHostBpm() const noexcept { return lastHostBpm.load(); }
    bool isBpmPulseOn() const noexcept { return bpmPulseOn.load(); }

    juce::AudioProcessorValueTreeState apvts;

private:
    VirusDsp::VirusEngine engine;
    int currentProgramIndex = 0;

    std::atomic<bool> auditionRequested { false };
    std::atomic<bool> panicRequested    { false };
    std::atomic<int>  activeVoiceCount  { 0 };
    std::atomic<float> manualBpm        { 140.0f };
    std::atomic<float> lastHostBpm      { 140.0f };
    std::atomic<bool> bpmPulseOn        { false };
    double beatAccumulator = 0.0;

    VirusDsp::LiveParams snapshotParams() const noexcept;
    void setParamValue(const char* id, float plainValue);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VirusTI2AudioProcessor)
};
