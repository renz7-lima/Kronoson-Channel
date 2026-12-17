#include "PluginEditor.h"

// ==============================================================================
// ESTILO VISUAL QUIRÚRGICO BLANCO PLATEADO (WEISS / KRONOSON CHANNEL)
// ==============================================================================
void ChannelSilverLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                                 float sliderPos, const float rotaryStartAngle,
                                                 const float rotaryEndAngle, juce::Slider&)
{
    auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height).reduced (width * 0.11f);
    auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) / 2.0f;
    auto centre = bounds.getCentre();
    auto angle  = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    // 1. Escala radial fina grabada
    g.setColour (juce::Colour (0xff3c4045));
    for (int i = 0; i <= 10; ++i)
    {
        float tickAngle = rotaryStartAngle + (i / 10.0f) * (rotaryEndAngle - rotaryStartAngle);
        auto p1 = centre.getPointOnCircumference (radius * 1.10f, tickAngle);
        auto p2 = centre.getPointOnCircumference (radius * (i % 5 == 0 ? 1.22f : 1.16f), tickAngle);
        g.drawLine (p1.x, p1.y, p2.x, p2.y, (i % 5 == 0) ? 1.4f : 0.9f);
    }

    // 2. Sombra suave proyectada
    juce::ColourGradient shadowGrad (juce::Colours::black.withAlpha (0.48f), centre.x + radius * 0.08f, centre.y + radius * 0.16f,
                                     juce::Colours::transparentBlack, centre.x + radius * 1.28f, centre.y + radius * 1.28f, true);
    g.setGradientFill (shadowGrad);
    g.fillEllipse (centre.x - radius * 1.16f, centre.y - radius * 1.10f, radius * 2.38f, radius * 2.38f);

    // 3. Anillo exterior moleteado (36 micro-estrías)
    g.setColour (juce::Colour (0xff16181a));
    g.fillEllipse (centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f);

    g.setColour (juce::Colour (0xff484d54));
    for (int i = 0; i < 36; ++i)
    {
        float fluteAngle = angle + (i * juce::MathConstants<float>::twoPi / 36.0f);
        auto p1 = centre.getPointOnCircumference (radius * 0.88f, fluteAngle);
        auto p2 = centre.getPointOnCircumference (radius * 0.99f, fluteAngle);
        g.drawLine (p1.x, p1.y, p2.x, p2.y, 1.0f);
    }

    g.setColour (juce::Colours::white.withAlpha (0.35f));
    g.drawEllipse (centre.x - radius + 0.8f, centre.y - radius + 0.8f, (radius - 0.8f) * 2.0f, (radius - 0.8f) * 2.0f, 1.1f);

    // 4. Cara frontal negra satinada
    float innerR = radius * 0.84f;
    juce::ColourGradient faceGrad (juce::Colour (0xff2c3035), centre.x - innerR * 0.6f, centre.y - innerR * 0.6f,
                                   juce::Colour (0xff101214), centre.x + innerR * 0.8f, centre.y + innerR * 0.8f, false);
    g.setGradientFill (faceGrad);
    g.fillEllipse (centre.x - innerR, centre.y - innerR, innerR * 2.0f, innerR * 2.0f);

    // 5. Reflejo curvo tipo cristal en la mitad superior
    {
        juce::Graphics::ScopedSaveState clipState (g);
        juce::Path circleClip;
        circleClip.addEllipse (centre.x - innerR, centre.y - innerR, innerR * 2.0f, innerR * 2.0f);
        g.reduceClipRegion (circleClip);

        juce::Path glassArc;
        glassArc.addEllipse (centre.x - innerR * 1.1f, centre.y - innerR * 1.35f, innerR * 2.2f, innerR * 1.55f);

        juce::ColourGradient glassGrad (juce::Colours::white.withAlpha (0.16f), centre.x, centre.y - innerR,
                                        juce::Colours::white.withAlpha (0.01f), centre.x, centre.y + innerR * 0.1f, false);
        g.setGradientFill (glassGrad);
        g.fillPath (glassArc);
    }

    g.setColour (juce::Colour (0xff090a0b));
    g.drawEllipse (centre.x - innerR, centre.y - innerR, innerR * 2.0f, innerR * 2.0f, 1.0f);

    // 6. Línea indicadora blanca
    auto pStart = centre.getPointOnCircumference (innerR * 0.28f, angle);
    auto pEnd   = centre.getPointOnCircumference (innerR * 0.92f, angle);
    g.setColour (juce::Colour (0xfff8fafc));
    g.drawLine (pStart.x, pStart.y, pEnd.x, pEnd.y, juce::jmax (1.8f, radius * 0.08f));
}

void ChannelSilverLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                                                 bool, bool)
{
    auto bounds = button.getLocalBounds().toFloat().reduced (1.5f);
    bool isOn   = button.getToggleState();
    int ledColorType = button.getProperties().getWithDefault ("ledColor", 0);

    juce::Colour activeColor = juce::Colour (0xffff9d00); // Ámbar
    if (ledColorType == 1) activeColor = juce::Colour (0xffff4522); // Rojo API
    else if (ledColorType == 2) activeColor = juce::Colour (0xff00b4ff); // Cian SSL
    else if (ledColorType == 3) activeColor = juce::Colour (0xff10b981); // Verde Auto/Phase
    else if (ledColorType == 4) activeColor = juce::Colour (0xffef4444); // Rojo Bypass

    g.setColour (juce::Colour (0xff6e757c).withAlpha (0.55f));
    g.fillRoundedRectangle (bounds.expanded (1.0f), 4.0f);
    g.setColour (juce::Colours::white.withAlpha (0.65f));
    g.drawLine (bounds.getX(), bounds.getBottom() + 1.0f, bounds.getRight(), bounds.getBottom() + 1.0f, 1.0f);

    if (isOn)
    {
        g.setColour (activeColor.withAlpha (0.22f));
        g.fillRoundedRectangle (bounds.expanded (3.0f), 5.0f);
    }

    juce::ColourGradient btnGrad (isOn ? juce::Colour (0xff232629) : juce::Colour (0xfff7f9fa),
                                  bounds.getX(), bounds.getY(),
                                  isOn ? juce::Colour (0xff141618) : juce::Colour (0xffdce1e5),
                                  bounds.getX(), bounds.getBottom(), false);
    g.setGradientFill (btnGrad);
    g.fillRoundedRectangle (bounds, 3.5f);

    g.setColour (isOn ? activeColor.withAlpha (0.90f) : juce::Colour (0xff8c939a));
    g.drawRoundedRectangle (bounds, 3.5f, 1.1f);

    auto ledRect = juce::Rectangle<float> (bounds.getX() + 5.0f, bounds.getCentreY() - 5.0f, 3.0f, 10.0f);
    if (isOn)
    {
        g.setColour (activeColor.withAlpha (0.45f));
        g.fillRoundedRectangle (ledRect.expanded (2.2f), 2.0f);
        g.setColour (activeColor);
        g.fillRoundedRectangle (ledRect, 1.5f);
    }
    else
    {
        g.setColour (juce::Colour (0xffa6acb2));
        g.fillRoundedRectangle (ledRect, 1.5f);
    }

    juce::Font font (juce::FontOptions ("Bahnschrift", bounds.getHeight() * 0.44f, juce::Font::bold));
    font.setExtraKerningFactor (0.04f);
    g.setFont (font);

    g.setColour (isOn ? juce::Colour (0xfff4f6f8) : juce::Colour (0xff202428));
    g.drawText (button.getButtonText(), (int) (bounds.getX() + 12.0f), (int) bounds.getY(),
                (int) (bounds.getWidth() - 14.0f), (int) bounds.getHeight(), juce::Justification::centredLeft, false);
}

// ==============================================================================
// EDITOR VERTICAL: KRONOSON CHANNEL (CHANNEL STRIP BLANCO PLATEADO)
// ==============================================================================
KronosonChannelAudioProcessorEditor::KronosonChannelAudioProcessorEditor (KronosonChannelAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&silverLookAndFeel);

    auto setupTopoBtn = [this](juce::ToggleButton& btn, int idx, int colorCode)
    {
        btn.setRadioGroupId (101);
        btn.getProperties().set ("ledColor", colorCode);
        btn.onClick = [this, idx]
        {
            if (auto* param = audioProcessor.apvts.getParameter ("TOPOLOGY"))
                param->setValueNotifyingHost (idx / 2.0f);
        };
        addAndMakeVisible (btn);
    };

    setupTopoBtn (ironBtn,     0, 0);
    setupTopoBtn (discreteBtn, 1, 1);
    setupTopoBtn (hybridBtn,   2, 2);

    int initialTopo = static_cast<int> (*audioProcessor.apvts.getRawParameterValue ("TOPOLOGY"));
    ironBtn.setToggleState     (initialTopo == 0, juce::dontSendNotification);
    discreteBtn.setToggleState (initialTopo == 1, juce::dontSendNotification);
    hybridBtn.setToggleState   (initialTopo == 2, juce::dontSendNotification);

    auto initKnob = [this](juce::Slider& s)
    {
        s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        addAndMakeVisible (s);
    };

    initKnob (driveSlider);
    initKnob (cableSlider);
    initKnob (trimSlider);

    phaseBtn.getProperties().set ("ledColor", 3);
    autoGainBtn.getProperties().set ("ledColor", 3);
    bypassBtn.getProperties().set ("ledColor", 4);

    addAndMakeVisible (phaseBtn);
    addAndMakeVisible (autoGainBtn);
    addAndMakeVisible (bypassBtn);

    auto styleTopBtn = [this](juce::TextButton& b)
    {
        b.setColour (juce::TextButton::buttonColourId, juce::Colour (0xffe6e9ec));
        b.setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xffcfd4d9));
        b.setColour (juce::TextButton::textColourOffId, juce::Colour (0xff1c2024));
        addAndMakeVisible (b);
    };

    styleTopBtn (prevPresetBtn);
    styleTopBtn (nextPresetBtn);
    styleTopBtn (presetMenuBtn);

    presetMenuBtn.setButtonText (audioProcessor.getPresets()[audioProcessor.getCurrentProgram()].name);
    presetMenuBtn.onClick = [this] { showPresetMenu(); };

    prevPresetBtn.onClick = [this]
    {
        int total = audioProcessor.getNumPrograms();
        int next  = (audioProcessor.getCurrentProgram() - 1 + total) % total;
        audioProcessor.loadPreset (next);
        presetMenuBtn.setButtonText (audioProcessor.getPresets()[next].name);
    };

    nextPresetBtn.onClick = [this]
    {
        int total = audioProcessor.getNumPrograms();
        int next  = (audioProcessor.getCurrentProgram() + 1) % total;
        audioProcessor.loadPreset (next);
        presetMenuBtn.setButtonText (audioProcessor.getPresets()[next].name);
    };

    driveAtt    = std::make_unique<SliderAttachment> (audioProcessor.apvts, "DRIVE", driveSlider);
    cableAtt    = std::make_unique<SliderAttachment> (audioProcessor.apvts, "CABLE", cableSlider);
    trimAtt     = std::make_unique<SliderAttachment> (audioProcessor.apvts, "TRIM", trimSlider);

    phaseAtt    = std::make_unique<ButtonAttachment> (audioProcessor.apvts, "PHASE", phaseBtn);
    autoGainAtt = std::make_unique<ButtonAttachment> (audioProcessor.apvts, "AUTO_GAIN", autoGainBtn);
    bypassAtt   = std::make_unique<ButtonAttachment> (audioProcessor.apvts, "BYPASS", bypassBtn);

    // Tira de canal vertical redimensionable proporcional (260 x 580)
    setResizable (true, true);
    setResizeLimits (220, 490, 520, 1160);
    getConstrainer()->setFixedAspectRatio (260.0 / 580.0);

    setSize (260, 580);
    startTimerHz (60);
}

KronosonChannelAudioProcessorEditor::~KronosonChannelAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void KronosonChannelAudioProcessorEditor::showPresetMenu()
{
    juce::PopupMenu mainMenu;
    const auto& allPresets = audioProcessor.getPresets();

    juce::StringArray categories;
    for (const auto& p : allPresets)
        categories.addIfNotAlreadyThere (p.category);

    for (const auto& cat : categories)
    {
        juce::PopupMenu subMenu;
        for (int i = 0; i < (int) allPresets.size(); ++i)
        {
            if (allPresets[i].category == cat)
            {
                bool isCurrent = (i == audioProcessor.getCurrentProgram());
                subMenu.addItem (i + 1, allPresets[i].name, true, isCurrent);
            }
        }
        mainMenu.addSubMenu (cat, subMenu);
    }

    mainMenu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&presetMenuBtn),
                            [this, &allPresets](int result)
                            {
                                if (result > 0)
                                {
                                    int idx = result - 1;
                                    audioProcessor.loadPreset (idx);
                                    presetMenuBtn.setButtonText (allPresets[idx].name);
                                }
                            });
}

void KronosonChannelAudioProcessorEditor::timerCallback()
{
    int currentTopo = static_cast<int> (*audioProcessor.apvts.getRawParameterValue ("TOPOLOGY"));
    if (currentTopo == 0 && !ironBtn.getToggleState())     ironBtn.setToggleState (true, juce::dontSendNotification);
    if (currentTopo == 1 && !discreteBtn.getToggleState()) discreteBtn.setToggleState (true, juce::dontSendNotification);
    if (currentTopo == 2 && !hybridBtn.getToggleState())   hybridBtn.setToggleState (true, juce::dontSendNotification);

    auto smoothMeter = [](float current, float target)
    {
        float coeff = (target > current) ? 0.45f : 0.16f;
        return current + (target - current) * coeff;
    };

    smoothIn   = smoothMeter (smoothIn,   audioProcessor.inputDb.load());
    smoothOut  = smoothMeter (smoothOut,  audioProcessor.outputDb.load());
    smoothFlux = smoothMeter (smoothFlux, audioProcessor.harmonicFlux.load());

    repaint();
}

void KronosonChannelAudioProcessorEditor::generateSilverTexture (int w, int h)
{
    if (w <= 0 || h <= 0) return;

    cachedSilverPanel = juce::Image (juce::Image::RGB, w, h, true);
    juce::Graphics g (cachedSilverPanel);
    juce::Random rng (202602);

    float scale = w / 260.0f;

    // 1. Chasis Blanco Plateado Anodizado Satinado
    juce::ColourGradient silverGrad (juce::Colour (0xfff4f6f7), 0.0f, 0.0f,
                                     juce::Colour (0xffd6dce0), (float) w, (float) h, false);
    g.setGradientFill (silverGrad);
    g.fillAll();

    for (int y = 0; y < h; ++y)
    {
        float alpha = rng.nextFloat() * 0.030f;
        g.setColour ((rng.nextBool() ? juce::Colours::white : juce::Colour (0xff8a929a)).withAlpha (alpha));
        g.drawHorizontalLine (y, 0.0f, (float) w);
    }

    g.setColour (juce::Colour (0xff7c838a));
    g.drawRect (0, 0, w, h, (int) juce::jmax (1.0f, 1.5f * scale));

    // Tornillos Allen avellanados en las 4 esquinas
    auto drawAllenScrew = [&](float cx, float cy)
    {
        float r = 4.4f * scale;
        g.setColour (juce::Colour (0xff525860));
        g.fillEllipse (cx - r, cy - r, r * 2.0f, r * 2.0f);
        juce::ColourGradient screwGrad (juce::Colour (0xffe8ecef), cx - r * 0.5f, cy - r * 0.5f,
                                        juce::Colour (0xff8c949c), cx + r * 0.6f, cy + r * 0.6f, false);
        g.setGradientFill (screwGrad);
        g.fillEllipse (cx - r * 0.85f, cy - r * 0.85f, r * 1.7f, r * 1.7f);
        g.setColour (juce::Colour (0xff2c3035));
        g.fillEllipse (cx - r * 0.38f, cy - r * 0.38f, r * 0.76f, r * 0.76f);
    };

    drawAllenScrew (14.0f * scale, 14.0f * scale);
    drawAllenScrew ((float) w - 14.0f * scale, 14.0f * scale);
    drawAllenScrew (14.0f * scale, (float) h - 14.0f * scale);
    drawAllenScrew ((float) w - 14.0f * scale, (float) h - 14.0f * scale);

    auto drawEngravedHLine = [&](float x1, float x2, float y)
    {
        g.setColour (juce::Colour (0xff969ea6));
        g.drawLine (x1, y, x2, y, 1.0f * scale);
        g.setColour (juce::Colours::white.withAlpha (0.70f));
        g.drawLine (x1, y + 1.0f * scale, x2, y + 1.0f * scale, 1.0f * scale);
    };

    // 2. Cabecera con Firma Caligráfica "Kronoson" + Número Automático de Canal (CH 01)
    juce::Font sigFont (juce::FontOptions ("Segoe Script", 20.0f * scale, juce::Font::bold));
    sigFont.setExtraKerningFactor (-0.02f);
    g.setFont (sigFont);

    g.setColour (juce::Colours::white.withAlpha (0.80f));
    g.drawText ("Kronoson", (int) (26.0f * scale), (int) (10.0f * scale) + 1, (int) (130.0f * scale), (int) (28.0f * scale), juce::Justification::left);
    g.setColour (juce::Colour (0xff15181b));
    g.drawText ("Kronoson", (int) (26.0f * scale), (int) (10.0f * scale), (int) (130.0f * scale), (int) (28.0f * scale), juce::Justification::left);

    // Plaquita oscura con el número automático de canal
    int chNum = audioProcessor.getChannelNumber();
    juce::String chStr = "CH " + juce::String (chNum).paddedLeft ('0', 2);
    auto badgeRect = juce::Rectangle<float> (174.0f * scale, 14.0f * scale, 58.0f * scale, 20.0f * scale);
    g.setColour (juce::Colour (0xff1e2226));
    g.fillRoundedRectangle (badgeRect, 3.0f * scale);
    g.setColour (juce::Colour (0xff0ea5e9));
    g.setFont (juce::FontOptions ("Bahnschrift", 10.5f * scale, juce::Font::bold));
    g.drawText (chStr, badgeRect.toNearestInt(), juce::Justification::centred, false);

    drawEngravedHLine (16.0f * scale, (float) w - 16.0f * scale, 76.0f * scale);
    drawEngravedHLine (16.0f * scale, (float) w - 16.0f * scale, 214.0f * scale);
    drawEngravedHLine (16.0f * scale, (float) w - 16.0f * scale, 514.0f * scale);

    // Títulos de sección
    juce::Font secFont (juce::FontOptions ("Bahnschrift", 9.5f * scale, juce::Font::bold));
    secFont.setExtraKerningFactor (0.12f);
    g.setFont (secFont);
    g.setColour (juce::Colour (0xff5c636b));
    g.drawText ("LINE TOPOLOGY", (int) (16.0f * scale), (int) (82.0f * scale),  (int) (228.0f * scale), (int) (14.0f * scale), juce::Justification::centred);
    g.drawText ("CHANNEL STAGE", (int) (16.0f * scale), (int) (220.0f * scale), (int) (228.0f * scale), (int) (14.0f * scale), juce::Justification::centred);
}

void KronosonChannelAudioProcessorEditor::paint (juce::Graphics& g)
{
    if (cachedSilverPanel.isNull() || cachedSilverPanel.getWidth() != getWidth() || cachedSilverPanel.getHeight() != getHeight())
        generateSilverTexture (getWidth(), getHeight());

    g.drawImageAt (cachedSilverPanel, 0, 0);

    float scale = getWidth() / 260.0f;

    // 1. VISOR VERTICAL DE MEDIDORES IN / OUT A LA IZQUIERDA DE LAS PERILLAS
    auto meterBox = juce::Rectangle<float> (24.0f * scale, 246.0f * scale, 64.0f * scale, 248.0f * scale);
    g.setColour (juce::Colour (0xff16191c));
    g.fillRoundedRectangle (meterBox, 4.0f * scale);
    g.setColour (juce::Colour (0xff7e868e));
    g.drawRoundedRectangle (meterBox, 4.0f * scale, 1.2f * scale);

    g.setColour (juce::Colour (0xffd0d6dc));
    g.setFont (juce::FontOptions ("Bahnschrift", 9.0f * scale, juce::Font::bold));
    g.drawText ("IN",  (int) (28.0f * scale), (int) (250.0f * scale), (int) (24.0f * scale), (int) (12.0f * scale), juce::Justification::centred, false);
    g.drawText ("OUT", (int) (60.0f * scale), (int) (250.0f * scale), (int) (24.0f * scale), (int) (12.0f * scale), juce::Justification::centred, false);

    auto drawBar = [&](float x, float y, float w, float h, float dbVal)
    {
        g.setColour (juce::Colour (0xff0b0d0f));
        g.fillRoundedRectangle (x, y, w, h, 1.5f);

        float norm = juce::jlimit (0.0f, 1.0f, juce::jmap (dbVal, -48.0f, 0.0f, 0.0f, 1.0f));
        float fillH = h * norm;
        if (fillH > 1.0f)
        {
            juce::Colour barColor = (dbVal > -3.0f)  ? juce::Colour (0xffef4444)
                                  : (dbVal > -12.0f) ? juce::Colour (0xfff59e0b)
                                                     : juce::Colour (0xff0ea5e9);
            g.setColour (barColor);
            g.fillRoundedRectangle (x + 1.0f, y + h - fillH, w - 2.0f, fillH, 1.0f);
        }
    };

    drawBar (35.0f * scale, 266.0f * scale, 10.0f * scale, 190.0f * scale, smoothIn);
    drawBar (67.0f * scale, 266.0f * scale, 10.0f * scale, 190.0f * scale, smoothOut);

    // LED de saturación armónica (THD) abajo dentro del visor
    g.setColour (juce::Colour (0xff8c949c));
    g.setFont (juce::FontOptions ("Bahnschrift", 8.0f * scale, juce::Font::bold));
    g.drawText ("FLUX", (int) (26.0f * scale), (int) (462.0f * scale), (int) (60.0f * scale), (int) (11.0f * scale), juce::Justification::centred, false);

    float ledR = 3.5f * scale;
    float ledCx = 56.0f * scale;
    float ledCy = 480.0f * scale;
    juce::Colour fluxCol = (smoothFlux > 0.75f) ? juce::Colour (0xffef4444)
                         : (smoothFlux > 0.35f) ? juce::Colour (0xfff59e0b)
                                                : juce::Colour (0xff10b981);

    g.setColour (fluxCol.withAlpha (0.2f + smoothFlux * 0.8f));
    g.fillEllipse (ledCx - ledR, ledCy - ledR, ledR * 2.0f, ledR * 2.0f);

    // 2. ETIQUETAS DINÁMICAS DE LAS 3 PERILLAS A LA DERECHA
    auto drawKnobLabel = [&](juce::Slider& s, const juce::String& title, const juce::String& activeVal, int cy)
    {
        bool isDragging = s.isMouseOverOrDragging();
        juce::Font lblFont (juce::FontOptions ("Bahnschrift", 10.0f * scale, juce::Font::bold));
        lblFont.setExtraKerningFactor (0.08f);
        g.setFont (lblFont);

        g.setColour (isDragging ? juce::Colour (0xff0284c7) : juce::Colour (0xff202428));
        g.drawText (isDragging ? activeVal : title,
                    (int) (118.0f * scale), cy, (int) (106.0f * scale), (int) (15.0f * scale),
                    juce::Justification::centred, false);
    };

    float driveVal = (float) driveSlider.getValue();
    float cableVal = (float) cableSlider.getValue();
    float trimVal  = (float) trimSlider.getValue();

    juce::String driveStr = "+" + juce::String (driveVal * 12.0f, 1) + " dB";
    juce::String cableStr = (cableVal < 0.33f) ? "SHORT" : (cableVal < 0.66f) ? "LOOM" : "VINTAGE";
    float trimDb          = juce::Decibels::gainToDecibels (trimVal, -60.0f);
    juce::String trimStr  = (trimVal <= 0.001f) ? "-INF dB" : ((trimDb >= 0.0f ? "+" : "") + juce::String (trimDb, 1) + " dB");

    drawKnobLabel (driveSlider, "DRIVE", driveStr, (int) (308.0f * scale));
    drawKnobLabel (cableSlider, "CABLE", cableStr, (int) (396.0f * scale));
    drawKnobLabel (trimSlider,  "TRIM",  trimStr,  (int) (484.0f * scale));
}

void KronosonChannelAudioProcessorEditor::resized()
{
    float scale = getWidth() / 260.0f;

    // 1. Selector de Presets debajo del logo
    int topY = (int) (44.0f * scale);
    int topH = (int) (22.0f * scale);
    prevPresetBtn.setBounds ((int) (24.0f * scale),  topY, (int) (22.0f * scale),  topH);
    presetMenuBtn.setBounds ((int) (48.0f * scale),  topY, (int) (164.0f * scale), topH);
    nextPresetBtn.setBounds ((int) (214.0f * scale), topY, (int) (22.0f * scale),  topH);

    // 2. 3 Botones de Topología apilados verticalmente
    int topoX = (int) (24.0f * scale);
    int topoW = (int) (212.0f * scale);
    int topoH = (int) (32.0f * scale);
    ironBtn.setBounds     (topoX, (int) (100.0f * scale), topoW, topoH);
    discreteBtn.setBounds (topoX, (int) (136.0f * scale), topoW, topoH);
    hybridBtn.setBounds   (topoX, (int) (172.0f * scale), topoW, topoH);

    // 3. 3 Perillas apiladas verticalmente a la derecha del visor de medidores
    int knobSize = (int) (68.0f * scale);
    int knobX    = (int) (137.0f * scale);
    driveSlider.setBounds (knobX, (int) (240.0f * scale), knobSize, knobSize);
    cableSlider.setBounds (knobX, (int) (328.0f * scale), knobSize, knobSize);
    trimSlider.setBounds  (knobX, (int) (416.0f * scale), knobSize, knobSize);

    // 4. Fila inferior de utilidad (180° | AUTO | BYPASS)
    int utilY = (int) (526.0f * scale);
    int utilH = (int) (28.0f * scale);
    phaseBtn.setBounds    ((int) (24.0f * scale),  utilY, (int) (64.0f * scale), utilH);
    autoGainBtn.setBounds ((int) (94.0f * scale),  utilY, (int) (68.0f * scale), utilH);
    bypassBtn.setBounds   ((int) (168.0f * scale), utilY, (int) (68.0f * scale), utilH);
}
