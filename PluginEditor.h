#pragma once
#include "PluginProcessor.h"

class ChannelSilverLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, const float rotaryStartAngle,
                           const float rotaryEndAngle, juce::Slider& slider) override;

    void drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                           bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;
};

class KronosonChannelAudioProcessorEditor : public juce::AudioProcessorEditor,
                                            private juce::Timer
{
public:
    KronosonChannelAudioProcessorEditor (KronosonChannelAudioProcessor&);
    ~KronosonChannelAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void generateSilverTexture (int width, int height);
    void showPresetMenu();

    KronosonChannelAudioProcessor& audioProcessor;
    ChannelSilverLookAndFeel silverLookAndFeel;
    juce::Image cachedSilverPanel;

    float smoothIn   = -60.0f;
    float smoothOut  = -60.0f;
    float smoothFlux = 0.0f;

    // Navegador de Presets por Instrumento
    juce::TextButton prevPresetBtn { "<" };
    juce::TextButton nextPresetBtn { ">" };
    juce::TextButton presetMenuBtn { "01. Clean Line Strip" };

    // 3 Botones de Topología de Circuito
    juce::ToggleButton ironBtn     { "IRON CLASS-A" };
    juce::ToggleButton discreteBtn { "DISCRETE PUNCH" };
    juce::ToggleButton hybridBtn   { "HYBRID AIR" };

    // 3 Perillas estilo Weiss con reflejo de cristal
    juce::Slider driveSlider;
    juce::Slider cableSlider;
    juce::Slider trimSlider;

    // Botones inferiores de utilidad
    juce::ToggleButton phaseBtn    { "180°" };
    juce::ToggleButton autoGainBtn { "AUTO" };
    juce::ToggleButton bypassBtn   { "BYPASS" };

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<SliderAttachment> driveAtt, cableAtt, trimAtt;
    std::unique_ptr<ButtonAttachment> phaseAtt, autoGainAtt, bypassAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KronosonChannelAudioProcessorEditor)
};
