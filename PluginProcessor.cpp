#include "PluginProcessor.h"
#include "PluginEditor.h"

std::atomic<int> KronosonChannelAudioProcessor::instanceCounter { 0 };

KronosonChannelAudioProcessor::KronosonChannelAudioProcessor()
    : AudioProcessor (BusesProperties()
                     .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                     .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "Parameters", createParameterLayout())
{
    channelNumber = ++instanceCounter;

    // Generar tolerancias físicas únicas (Component Drift) basadas en el número de canal
    juce::Random rng (7600 + channelNumber * 137);
    driftGainL = 1.0f + (rng.nextFloat() - 0.5f) * 0.016f;        // ±0.8% ganancia L
    driftGainR = 1.0f + (rng.nextFloat() - 0.5f) * 0.016f;        // ±0.8% ganancia R
    driftCutoffOffset = (rng.nextFloat() - 0.5f) * 850.0f;        // ±425 Hz variación condensador

    initPresets();
}

KronosonChannelAudioProcessor::~KronosonChannelAudioProcessor()
{
    if (instanceCounter > 0)
        --instanceCounter;
}

void KronosonChannelAudioProcessor::initPresets()
{
    presets = {
        { "INIT",       "01. Clean Line Strip",      0, 0.25f, 0.15f, 1.00f, false, true },
        { "VOCALS",     "02. Rap Lead Forward",      1, 0.55f, 0.20f, 1.00f, false, true },
        { "VOCALS",     "03. R&B Silky Warmth",      0, 0.60f, 0.45f, 1.00f, false, true },
        { "VOCALS",     "04. Crisp Air Adlibs",      2, 0.45f, 0.10f, 1.00f, false, true },
        { "808 & BASS", "05. Heavy 808 Iron",        0, 0.70f, 0.35f, 1.00f, false, true },
        { "808 & BASS", "06. Punchy Sub Bass",       1, 0.65f, 0.25f, 1.00f, false, true },
        { "DRUMS",      "07. Kick & Snare Snap",     1, 0.70f, 0.20f, 1.00f, false, true },
        { "DRUMS",      "08. Smooth Trap Hi-Hats",   0, 0.45f, 0.70f, 1.00f, false, true },
        { "MELODIES",   "09. Vintage Keys & Piano",  0, 0.50f, 0.50f, 1.00f, false, true },
        { "MELODIES",   "10. Wide Synth Sheen",      2, 0.40f, 0.15f, 1.00f, false, true }
    };
}

void KronosonChannelAudioProcessor::loadPreset (int index)
{
    if (index < 0 || index >= (int) presets.size())
        return;

    currentPresetIndex = index;
    const auto& p = presets[index];

    auto setParam = [this](const juce::String& id, float normVal)
    {
        if (auto* param = apvts.getParameter (id))
            param->setValueNotifyingHost (normVal);
    };

    setParam ("TOPOLOGY",  p.topology / 2.0f);
    setParam ("DRIVE",     p.drive);
    setParam ("CABLE",     p.cable);
    setParam ("TRIM",      p.trim / 1.5f);
    setParam ("PHASE",     p.phase ? 1.0f : 0.0f);
    setParam ("AUTO_GAIN", p.autoGain ? 1.0f : 0.0f);
    setParam ("BYPASS",    0.0f);
}

void KronosonChannelAudioProcessor::setCurrentProgram (int index) { loadPreset (index); }
const juce::String KronosonChannelAudioProcessor::getProgramName (int index)
{
    if (index >= 0 && index < (int) presets.size())
        return presets[index].category + " - " + presets[index].name;
    return {};
}

juce::AudioProcessorValueTreeState::ParameterLayout KronosonChannelAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    juce::StringArray topologies { "IRON CLASS-A", "DISCRETE PUNCH", "HYBRID AIR" };
    params.push_back (std::make_unique<juce::AudioParameterChoice> ("TOPOLOGY", "Circuit Topology", topologies, 0));

    params.push_back (std::make_unique<juce::AudioParameterFloat> ("DRIVE", "Drive", 0.0f, 1.0f, 0.25f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("CABLE", "Cable", 0.0f, 1.0f, 0.15f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("TRIM",  "Trim",  0.0f, 1.5f, 1.00f));

    params.push_back (std::make_unique<juce::AudioParameterBool> ("PHASE",     "180 Phase", false));
    params.push_back (std::make_unique<juce::AudioParameterBool> ("AUTO_GAIN", "Auto Gain", true));
    params.push_back (std::make_unique<juce::AudioParameterBool> ("BYPASS",    "Bypass",    false));

    return { params.begin(), params.end() };
}

void KronosonChannelAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = (juce::uint32) juce::jmax (samplesPerBlock, 4096);
    spec.numChannels = 2;

    cableLowPass.prepare (spec);
    cableLowPass.reset();

    topologyToneFilter.prepare (spec);
    topologyToneFilter.reset();
}

bool KronosonChannelAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        || layouts.getMainOutputChannelSet() == juce::AudioChannelSet::mono();
}

void KronosonChannelAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    int numSamples  = buffer.getNumSamples();
    int numChannels = buffer.getNumChannels();

    if (numChannels <= 0 || numSamples <= 0)
        return;

    float inPeak = 0.0f;
    for (int ch = 0; ch < numChannels; ++ch)
        inPeak = std::max (inPeak, buffer.getRMSLevel (ch, 0, numSamples));
    inputDb.store (juce::Decibels::gainToDecibels (inPeak, -60.0f));

    bool isBypassed = apvts.getRawParameterValue ("BYPASS")->load() > 0.5f;
    if (isBypassed)
    {
        outputDb.store (inputDb.load());
        harmonicFlux.store (0.0f);
        return;
    }

    int topologyIdx = static_cast<int> (apvts.getRawParameterValue ("TOPOLOGY")->load());
    float drive     = apvts.getRawParameterValue ("DRIVE")->load();
    float cable     = apvts.getRawParameterValue ("CABLE")->load();
    float trim      = apvts.getRawParameterValue ("TRIM")->load();
    bool isPhase    = apvts.getRawParameterValue ("PHASE")->load() > 0.5f;
    bool isAutoGain = apvts.getRawParameterValue ("AUTO_GAIN")->load() > 0.5f;

    double sr = getSampleRate();
    if (sr <= 0.0) sr = 44100.0;

    // 1. Capacitancia de cableado con tolerancia única de canal
    float cableCutoff = juce::jlimit (4500.0f, 22000.0f, juce::jmap (cable, 22000.0f, 5500.0f) + driftCutoffOffset);
    *cableLowPass.state = *juce::dsp::IIR::Coefficients<float>::makeLowPass (sr, cableCutoff, 0.707f);

    // 2. Curva pasiva de etapa de línea de canal
    if (topologyIdx == 0)
        *topologyToneFilter.state = *juce::dsp::IIR::Coefficients<float>::makeLowShelf (sr, 70.0f, 0.7f, 1.0f + drive * 0.35f);
    else if (topologyIdx == 1)
        *topologyToneFilter.state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter (sr, 2100.0f, 0.75f, 1.0f + drive * 0.32f);
    else
        *topologyToneFilter.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf (sr, 11000.0f, 0.7f, 1.0f + drive * 0.36f);

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);

    cableLowPass.process (context);
    topologyToneFilter.process (context);

    // 3. Saturación armónica de etapa de línea (sin compresión) + Fase + Trim
    float preDriveGain = 1.0f + drive * 4.2f;
    float autoComp     = isAutoGain ? (1.0f / std::pow (preDriveGain, 0.66f)) : 1.0f;
    float phaseSign    = isPhase ? -1.0f : 1.0f;
    float outPeak      = 0.0f;

    for (int ch = 0; ch < numChannels; ++ch)
    {
        auto* data = buffer.getWritePointer (ch);
        float chDrift = (ch == 0) ? driftGainL : driftGainR;
        float totalGain = autoComp * trim * phaseSign * chDrift;

        for (int i = 0; i < numSamples; ++i)
        {
            float x = data[i] * preDriveGain;

            if (topologyIdx == 0)
                x = std::tanh (x + 0.15f * (x * x));
            else if (topologyIdx == 1)
                x = std::tanh (x - 0.14f * (x * x * x) / (1.0f + 0.5f * x * x));
            else
                x = x / std::sqrt (1.0f + 0.50f * x * x);

            data[i] = x * totalGain;
        }
        outPeak = std::max (outPeak, buffer.getRMSLevel (ch, 0, numSamples));
    }

    outputDb.store (juce::Decibels::gainToDecibels (outPeak, -60.0f));
    harmonicFlux.store (juce::jlimit (0.0f, 1.0f, outPeak * (0.35f + drive * 1.4f)));
}

juce::AudioProcessorEditor* KronosonChannelAudioProcessor::createEditor()
{
    return new KronosonChannelAudioProcessorEditor (*this);
}

void KronosonChannelAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void KronosonChannelAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new KronosonChannelAudioProcessor();
}
