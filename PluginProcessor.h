#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

struct ChannelPreset
{
    juce::String category;
    juce::String name;
    int topology;     // 0 = IRON CLASS-A, 1 = DISCRETE PUNCH, 2 = HYBRID AIR
    float drive;      // 0.0 .. 1.0
    float cable;      // 0.0 .. 1.0
    float trim;       // 0.0 .. 1.5
    bool phase;
    bool autoGain;
};

class KronosonChannelAudioProcessor : public juce::AudioProcessor
{
public:
    KronosonChannelAudioProcessor();
    ~KronosonChannelAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Kronoson Channel"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return (int) presets.size(); }
    int getCurrentProgram() override { return currentPresetIndex; }
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    const std::vector<ChannelPreset>& getPresets() const { return presets; }
    void loadPreset (int index);
    int getChannelNumber() const { return channelNumber; }

    // Lecturas atómicas para medidores LED y flujo armónico
    std::atomic<float> inputDb      { -60.0f };
    std::atomic<float> outputDb     { -60.0f };
    std::atomic<float> harmonicFlux { 0.0f };

    juce::AudioProcessorValueTreeState apvts;

private:
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    void initPresets();

    static std::atomic<int> instanceCounter;
    int channelNumber = 1;

    // Tolerancias físicas únicas de esta tira de canal (Component Drift real)
    float driftGainL   = 1.0f;
    float driftGainR   = 1.0f;
    float driftCutoffOffset = 0.0f;

    std::vector<ChannelPreset> presets;
    int currentPresetIndex = 0;

    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> cableLowPass;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> topologyToneFilter;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KronosonChannelAudioProcessor)
};
