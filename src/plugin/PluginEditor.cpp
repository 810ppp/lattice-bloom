#include "PluginEditor.h"
#include "PluginParameters.h"
#include "ui/NeumorphLookAndFeel.h"

using namespace ParamID;

LatticeBloomEditor::LatticeBloomEditor(LatticeBloomProcessor& p)
    : AudioProcessorEditor(&p),
      processor_(p),
      engineSelector_(p.apvts, [this](int idx){ showEnginePanel(idx); }),
      freezeBtn_ (p.apvts),
      outputKnob_(p.apvts, OUTPUT_TRIM, "Output"),
      // Bloom — 0-1 params show as %, Fade in seconds
      bloomVastnessKnob_(p.apvts, BLOOM_VASTNESS, "Vastness", true),
      bloomBloomKnob_   (p.apvts, BLOOM_BLOOM,    "Bloom",    true),
      bloomFadeKnob_    (p.apvts, BLOOM_FADE,      "Fade"),
      bloomToneKnob_    (p.apvts, BLOOM_TONE,      "Tone",    true),
      bloomBlendKnob_   (p.apvts, BLOOM_BLEND,     "Blend",   true),
      // Swarm
      swarmOrbitKnob_   (p.apvts, SWARM_ORBIT,   "Orbit",   true),
      swarmWeaveKnob_   (p.apvts, SWARM_WEAVE,   "Weave",   true),
      swarmClusterKnob_ (p.apvts, SWARM_CLUSTER, "Cluster", true),
      swarmReturnKnob_  (p.apvts, SWARM_RETURN,  "Return",  true),
      swarmDriftKnob_   (p.apvts, SWARM_DRIFT,   "Drift",   true),
      swarmMotionKnob_  (p.apvts, SWARM_MOTION,  "Motion"),
      swarmBlendKnob_   (p.apvts, SWARM_BLEND,   "Blend",   true),
      // Ascend
      ascendLiftKnob_    (p.apvts, ASCEND_LIFT,     "Lift"),
      ascendBloomKnob_   (p.apvts, ASCEND_BLOOM,    "Bloom",    true),
      ascendVastnessKnob_(p.apvts, ASCEND_VASTNESS, "Vastness", true),
      ascendReturnKnob_  (p.apvts, ASCEND_RETURN,   "Return",   true),
      ascendAirKnob_     (p.apvts, ASCEND_AIR,      "Air",      true),
      ascendShadeKnob_   (p.apvts, ASCEND_SHADE,    "Shade",    true),
      ascendBlendKnob_   (p.apvts, ASCEND_BLEND,    "Blend",    true)
{
    setLookAndFeel(&lf_);
    setSize(kWidth, kHeight);

    addAndMakeVisible(engineSelector_);
    addAndMakeVisible(freezeBtn_);
    addAndMakeVisible(outputKnob_);

    for (auto* k : { &bloomVastnessKnob_, &bloomBloomKnob_, &bloomFadeKnob_,
                     &bloomToneKnob_, &bloomBlendKnob_ })
        addChildComponent(k);

    for (auto* k : { &swarmOrbitKnob_, &swarmWeaveKnob_, &swarmClusterKnob_,
                     &swarmReturnKnob_, &swarmDriftKnob_, &swarmMotionKnob_,
                     &swarmBlendKnob_ })
        addChildComponent(k);

    for (auto* k : { &ascendLiftKnob_, &ascendBloomKnob_, &ascendVastnessKnob_,
                     &ascendReturnKnob_, &ascendAirKnob_, &ascendShadeKnob_,
                     &ascendBlendKnob_ })
        addChildComponent(k);

    // Path combobox
    pathCombo_.addItem("Rise",  1);
    pathCombo_.addItem("Fall",  2);
    pathCombo_.addItem("Twin",  3);
    pathCombo_.addItem("Ghost", 4);
    pathCombo_.addItem("Clear", 5);
    addChildComponent(pathCombo_);

    pathLabel_.setText("Path", juce::dontSendNotification);
    pathLabel_.setJustificationType(juce::Justification::centred);
    addChildComponent(pathLabel_);

    pathAttach_ = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        p.apvts, ASCEND_PATH, pathCombo_);

    showEnginePanel(0);
}

void LatticeBloomEditor::paint(juce::Graphics& g)
{
    // Overall background
    g.fillAll(NeumorphLookAndFeel::BG);

    // Header panel (raised card)
    auto headerRect = juce::Rectangle<float>(10, 8, kWidth - 20, 42);
    NeumorphLookAndFeel::drawRaisedRect(g, headerRect, 14.0f, false);

    // Title — wide enough area (24..198) to avoid engine selector overlap
    g.setFont(juce::Font(juce::FontOptions{}.withHeight(14.0f)));
    g.setColour(NeumorphLookAndFeel::TEXT_PRI);
    g.drawText("LATTICE BLOOM", 26, 8, 174, 42, juce::Justification::centredLeft);

    // Orange accent dot before title
    g.setColour(NeumorphLookAndFeel::ACCENT);
    g.fillEllipse(14, 25, 6, 6);
    // Dot glow
    g.setColour(NeumorphLookAndFeel::ACCENT.withAlpha(0.18f));
    g.fillEllipse(10, 21, 14, 14);

    // Version
    g.setFont(juce::Font(juce::FontOptions{}.withHeight(9.0f)));
    g.setColour(NeumorphLookAndFeel::TEXT_MUT);
    g.drawText("v0.1", kWidth - 44, 8, 38, 42, juce::Justification::centredRight);

    // Main content card
    auto cardRect = juce::Rectangle<float>(10, 58, kWidth - 20, kHeight - 68);
    NeumorphLookAndFeel::drawRaisedRect(g, cardRect, 14.0f, false);

    // Engine label above knobs
    g.setFont(juce::Font(juce::FontOptions{}.withHeight(9.0f)));
    g.setColour(NeumorphLookAndFeel::ACCENT.withAlpha(0.7f));
    const char* engineNames[] = { "BLOOM", "SWARM", "ASCEND" };
    g.drawText(engineNames[currentEngine_], 24, 62, 100, 18,
               juce::Justification::centredLeft);
}

void LatticeBloomEditor::resized()
{
    // Header row — title ends at ~200px, then selector, then freeze+output on right
    int headerH   = 42;
    int headerY   = 8;
    int selectorW = 210;
    int freezeW   = 66;
    int outputW   = 80;
    int margin    = 12;

    // Engine selector starts after title (x=204)
    engineSelector_.setBounds(204, headerY + 6, selectorW, headerH - 12);
    // Freeze button
    freezeBtn_.setBounds(kWidth - margin - outputW - freezeW - 6,
                         headerY + 10, freezeW, headerH - 20);
    // Output knob (rightmost)
    outputKnob_.setBounds(kWidth - margin - outputW, headerY - 6, outputW, headerH + 14);

    // Knob grid
    int knobAreaY = 68;
    int knobAreaH = kHeight - knobAreaY - 12;
    int knobW     = 78;
    int knobH     = knobAreaH;
    int startX    = margin + 6;

    // ---- Bloom ----
    bloomVastnessKnob_.setBounds(startX + knobW * 0, knobAreaY, knobW, knobH);
    bloomBloomKnob_   .setBounds(startX + knobW * 1, knobAreaY, knobW, knobH);
    bloomFadeKnob_    .setBounds(startX + knobW * 2, knobAreaY, knobW, knobH);
    bloomToneKnob_    .setBounds(startX + knobW * 3, knobAreaY, knobW, knobH);
    bloomBlendKnob_   .setBounds(startX + knobW * 4, knobAreaY, knobW, knobH);

    // ---- Swarm (two rows) ----
    int rowH = knobAreaH / 2;
    swarmOrbitKnob_   .setBounds(startX + knobW * 0, knobAreaY,        knobW, rowH);
    swarmWeaveKnob_   .setBounds(startX + knobW * 1, knobAreaY,        knobW, rowH);
    swarmClusterKnob_ .setBounds(startX + knobW * 2, knobAreaY,        knobW, rowH);
    swarmReturnKnob_  .setBounds(startX + knobW * 3, knobAreaY,        knobW, rowH);
    swarmDriftKnob_   .setBounds(startX + knobW * 0, knobAreaY + rowH, knobW, rowH);
    swarmMotionKnob_  .setBounds(startX + knobW * 1, knobAreaY + rowH, knobW, rowH);
    swarmBlendKnob_   .setBounds(startX + knobW * 2, knobAreaY + rowH, knobW, rowH);

    // ---- Ascend ----
    ascendLiftKnob_    .setBounds(startX + knobW * 0, knobAreaY,        knobW, rowH);
    // Path: label centred, combobox below, vertically centred in top row
    {
        int pathX = startX + knobW * 1;
        int comboH = 26, comboW = knobW - 10;
        int totalH = 14 + 4 + comboH;
        int blockY = knobAreaY + (rowH - totalH) / 2;
        pathLabel_.setBounds(pathX, blockY,                comboW + 10, 14);
        pathCombo_.setBounds(pathX + 5, blockY + 18,       comboW, comboH);
    }
    ascendBloomKnob_   .setBounds(startX + knobW * 2, knobAreaY,        knobW, rowH);
    ascendVastnessKnob_.setBounds(startX + knobW * 3, knobAreaY,        knobW, rowH);
    ascendReturnKnob_  .setBounds(startX + knobW * 4, knobAreaY,        knobW, rowH);
    ascendAirKnob_     .setBounds(startX + knobW * 0, knobAreaY + rowH, knobW, rowH);
    ascendShadeKnob_   .setBounds(startX + knobW * 1, knobAreaY + rowH, knobW, rowH);
    ascendBlendKnob_   .setBounds(startX + knobW * 2, knobAreaY + rowH, knobW, rowH);
}

void LatticeBloomEditor::showEnginePanel(int index)
{
    if (updatingPanel_) return;
    updatingPanel_ = true;
    currentEngine_ = index;

    for (auto* k : { &bloomVastnessKnob_, &bloomBloomKnob_, &bloomFadeKnob_,
                     &bloomToneKnob_, &bloomBlendKnob_ })
        k->setVisible(false);

    for (auto* k : { &swarmOrbitKnob_, &swarmWeaveKnob_, &swarmClusterKnob_,
                     &swarmReturnKnob_, &swarmDriftKnob_, &swarmMotionKnob_,
                     &swarmBlendKnob_ })
        k->setVisible(false);

    for (auto* k : { &ascendLiftKnob_, &ascendBloomKnob_, &ascendVastnessKnob_,
                     &ascendReturnKnob_, &ascendAirKnob_, &ascendShadeKnob_,
                     &ascendBlendKnob_ })
        k->setVisible(false);

    pathCombo_.setVisible(false);
    pathLabel_.setVisible(false);

    switch (index) {
        case 0:
            for (auto* k : { &bloomVastnessKnob_, &bloomBloomKnob_, &bloomFadeKnob_,
                             &bloomToneKnob_, &bloomBlendKnob_ })
                k->setVisible(true);
            break;
        case 1:
            for (auto* k : { &swarmOrbitKnob_, &swarmWeaveKnob_, &swarmClusterKnob_,
                             &swarmReturnKnob_, &swarmDriftKnob_, &swarmMotionKnob_,
                             &swarmBlendKnob_ })
                k->setVisible(true);
            break;
        case 2:
            for (auto* k : { &ascendLiftKnob_, &ascendBloomKnob_, &ascendVastnessKnob_,
                             &ascendReturnKnob_, &ascendAirKnob_, &ascendShadeKnob_,
                             &ascendBlendKnob_ })
                k->setVisible(true);
            pathCombo_.setVisible(true);
            pathLabel_.setVisible(true);
            break;
        default: break;
    }

    engineSelector_.setSelectedEngine(index);
    repaint();
    updatingPanel_ = false;
}
