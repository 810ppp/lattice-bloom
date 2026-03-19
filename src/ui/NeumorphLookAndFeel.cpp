#include "NeumorphLookAndFeel.h"
#include <cmath>

const juce::Colour NeumorphLookAndFeel::BG       { 0xffe8eaef };
const juce::Colour NeumorphLookAndFeel::SHADOW_D { 0xffa3b1c6 };
const juce::Colour NeumorphLookAndFeel::SHADOW_L { 0xffffffff };
const juce::Colour NeumorphLookAndFeel::ACCENT   { 0xffff7b2e };
const juce::Colour NeumorphLookAndFeel::TEXT_PRI { 0xff2d3a4a };
const juce::Colour NeumorphLookAndFeel::TEXT_MUT { 0xff8095a8 };
const juce::Colour NeumorphLookAndFeel::TRACK    { 0xffd1d9e6 };

NeumorphLookAndFeel::NeumorphLookAndFeel()
{
    setColour(juce::Slider::textBoxTextColourId,         TEXT_MUT);
    setColour(juce::Slider::textBoxOutlineColourId,      juce::Colours::transparentBlack);
    setColour(juce::Slider::textBoxBackgroundColourId,   juce::Colours::transparentBlack);
    setColour(juce::Label::textColourId,                 TEXT_MUT);
    setColour(juce::TextButton::buttonColourId,          BG);
    setColour(juce::TextButton::buttonOnColourId,        BG);
    setColour(juce::TextButton::textColourOffId,         TEXT_MUT);
    setColour(juce::TextButton::textColourOnId,          ACCENT);
    setColour(juce::ComboBox::backgroundColourId,        BG);
    setColour(juce::ComboBox::textColourId,              TEXT_PRI);
    setColour(juce::ComboBox::outlineColourId,           juce::Colours::transparentBlack);
    setColour(juce::ComboBox::arrowColourId,             TEXT_MUT);
    setColour(juce::PopupMenu::backgroundColourId,       BG);
    setColour(juce::PopupMenu::textColourId,             TEXT_PRI);
    setColour(juce::PopupMenu::highlightedBackgroundColourId, ACCENT.withAlpha(0.15f));
    setColour(juce::PopupMenu::highlightedTextColourId,  ACCENT);
}

// ============================================================
// Blurred shadow helpers (multi-layer approximation, ~20% max alpha)
// ============================================================

void NeumorphLookAndFeel::drawRaisedRect(juce::Graphics& g,
                                          juce::Rectangle<float> b,
                                          float cr, bool pressed)
{
    if (pressed)
    {
        g.setColour(BG.darker(0.06f));
        g.fillRoundedRectangle(b, cr);
        g.setColour(SHADOW_D.withAlpha(0.18f));
        g.fillRoundedRectangle(b.reduced(0.0f, 1.0f).translated(1.0f, 1.0f), cr);
        return;
    }

    // Blurred dark shadow (bottom-right) — 8 layers, max alpha 0.20
    const int   kLayers  = 8;
    const float maxAlpha = 0.20f;
    for (int i = kLayers; i >= 1; --i)
    {
        float t      = static_cast<float>(i) / static_cast<float>(kLayers);
        float alpha  = maxAlpha * t * t;           // quadratic falloff → soft edge
        float offset = static_cast<float>(i) * 0.7f;
        float expand = static_cast<float>(kLayers - i) * 0.4f;
        g.setColour(SHADOW_D.withAlpha(alpha));
        g.fillRoundedRectangle(b.translated(offset, offset).expanded(expand),
                                cr + expand * 0.3f);
    }

    // Blurred light shadow (top-left)
    for (int i = kLayers; i >= 1; --i)
    {
        float t      = static_cast<float>(i) / static_cast<float>(kLayers);
        float alpha  = maxAlpha * 1.3f * t * t;   // white needs slightly more
        float offset = static_cast<float>(i) * 0.7f;
        float expand = static_cast<float>(kLayers - i) * 0.4f;
        g.setColour(SHADOW_L.withAlpha(alpha));
        g.fillRoundedRectangle(b.translated(-offset, -offset).expanded(expand),
                                cr + expand * 0.3f);
    }

    // Surface (subtle gradient)
    juce::ColourGradient grad(BG.brighter(0.04f), b.getX(),      b.getY(),
                               BG.darker(0.03f),   b.getRight(), b.getBottom(), false);
    g.setGradientFill(grad);
    g.fillRoundedRectangle(b, cr);
}

void NeumorphLookAndFeel::drawRaisedCircle(juce::Graphics& g,
                                            float cx, float cy, float r, bool pressed)
{
    if (pressed)
    {
        g.setColour(BG.darker(0.07f));
        g.fillEllipse(cx - r, cy - r, r * 2.0f, r * 2.0f);
        return;
    }

    const int   kLayers  = 8;
    const float maxAlpha = 0.20f;

    // Dark shadow (bottom-right)
    for (int i = kLayers; i >= 1; --i)
    {
        float t      = static_cast<float>(i) / static_cast<float>(kLayers);
        float alpha  = maxAlpha * t * t;
        float offset = static_cast<float>(i) * 0.6f;
        float expand = static_cast<float>(kLayers - i) * 0.35f;
        g.setColour(SHADOW_D.withAlpha(alpha));
        g.fillEllipse(cx - r - expand + offset,
                       cy - r - expand + offset,
                       (r + expand) * 2.0f, (r + expand) * 2.0f);
    }

    // Light shadow (top-left)
    for (int i = kLayers; i >= 1; --i)
    {
        float t      = static_cast<float>(i) / static_cast<float>(kLayers);
        float alpha  = maxAlpha * 1.4f * t * t;
        float offset = static_cast<float>(i) * 0.6f;
        float expand = static_cast<float>(kLayers - i) * 0.35f;
        g.setColour(SHADOW_L.withAlpha(alpha));
        g.fillEllipse(cx - r - expand - offset,
                       cy - r - expand - offset,
                       (r + expand) * 2.0f, (r + expand) * 2.0f);
    }

    // Surface gradient
    juce::ColourGradient grad(BG.brighter(0.05f), cx - r * 0.35f, cy - r * 0.35f,
                               BG.darker(0.04f),   cx + r * 0.35f, cy + r * 0.35f, false);
    g.setGradientFill(grad);
    g.fillEllipse(cx - r, cy - r, r * 2.0f, r * 2.0f);
}

// ============================================================
// Orange glow helpers
// ============================================================

void NeumorphLookAndFeel::drawGlowPath(juce::Graphics& g,
                                        const juce::Path& path,
                                        float baseWidth)
{
    g.setColour(ACCENT.withAlpha(0.06f));
    g.strokePath(path, juce::PathStrokeType(baseWidth + 9.0f,
                 juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setColour(ACCENT.withAlpha(0.13f));
    g.strokePath(path, juce::PathStrokeType(baseWidth + 5.0f,
                 juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setColour(ACCENT.withAlpha(0.22f));
    g.strokePath(path, juce::PathStrokeType(baseWidth + 2.5f,
                 juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

void NeumorphLookAndFeel::drawGlowEllipse(juce::Graphics& g, float cx, float cy, float r)
{
    g.setColour(ACCENT.withAlpha(0.07f));
    g.fillEllipse(cx - r * 2.8f, cy - r * 2.8f, r * 5.6f, r * 5.6f);
    g.setColour(ACCENT.withAlpha(0.14f));
    g.fillEllipse(cx - r * 2.0f, cy - r * 2.0f, r * 4.0f, r * 4.0f);
    g.setColour(ACCENT.withAlpha(0.25f));
    g.fillEllipse(cx - r * 1.5f, cy - r * 1.5f, r * 3.0f, r * 3.0f);
}

// ============================================================
// Rotary slider
// ============================================================

void NeumorphLookAndFeel::drawRotarySlider(juce::Graphics& g,
                                            int x, int y, int width, int height,
                                            float sliderPos,
                                            float startAngle, float endAngle,
                                            juce::Slider&)
{
    float cx = x + width  * 0.5f;
    float cy = y + height * 0.5f;
    float r  = juce::jmin(width, height) * 0.5f - 7.0f;

    drawRaisedCircle(g, cx, cy, r);

    float trackR       = r - 5.5f;
    float currentAngle = startAngle + sliderPos * (endAngle - startAngle);

    // Track
    {
        juce::Path track;
        track.addArc(cx - trackR, cy - trackR, trackR * 2.0f, trackR * 2.0f,
                     startAngle, endAngle, true);
        g.setColour(TRACK);
        g.strokePath(track, juce::PathStrokeType(3.0f,
                     juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    // Active arc with glow
    if (sliderPos > 0.005f)
    {
        juce::Path arc;
        arc.addArc(cx - trackR, cy - trackR, trackR * 2.0f, trackR * 2.0f,
                   startAngle, currentAngle, true);

        drawGlowPath(g, arc, 3.0f);

        g.setColour(ACCENT);
        g.strokePath(arc, juce::PathStrokeType(3.0f,
                     juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    // Indicator dot with glow
    float dotR    = 3.0f;
    float dotDist = r - 12.0f;
    float dotX    = cx + dotDist * std::sin(currentAngle);
    float dotY    = cy - dotDist * std::cos(currentAngle);
    drawGlowEllipse(g, dotX, dotY, dotR);
    g.setColour(ACCENT);
    g.fillEllipse(dotX - dotR, dotY - dotR, dotR * 2.0f, dotR * 2.0f);

    // Centre dot
    g.setColour(TRACK.darker(0.1f));
    g.fillEllipse(cx - 2.0f, cy - 2.0f, 4.0f, 4.0f);
}

// ============================================================
// Button
// ============================================================

void NeumorphLookAndFeel::drawButtonBackground(juce::Graphics& g,
                                                juce::Button& button,
                                                const juce::Colour&,
                                                bool isHighlighted, bool isDown)
{
    auto bounds  = button.getLocalBounds().toFloat().reduced(2.0f);
    bool isOn    = button.getToggleState();
    bool pressed = isDown || isOn;

    drawRaisedRect(g, bounds, 10.0f, pressed);

    if (isOn)
    {
        g.setColour(ACCENT);
        g.fillRoundedRectangle(bounds.removeFromBottom(2.5f).reduced(10.0f, 0.0f), 1.2f);
    }
    if (isHighlighted && !pressed)
    {
        g.setColour(ACCENT.withAlpha(0.05f));
        g.fillRoundedRectangle(button.getLocalBounds().toFloat().reduced(2.0f), 10.0f);
    }
}

void NeumorphLookAndFeel::drawButtonText(juce::Graphics& g,
                                          juce::TextButton& button,
                                          bool, bool)
{
    bool isOn = button.getToggleState();
    g.setColour(isOn ? ACCENT : TEXT_MUT);
    g.setFont(juce::Font(juce::FontOptions{}.withHeight(10.5f)));
    g.drawText(button.getButtonText(), button.getLocalBounds(),
               juce::Justification::centred, false);
}

// ============================================================
// ComboBox
// ============================================================

void NeumorphLookAndFeel::drawComboBox(juce::Graphics& g, int w, int h, bool isDown,
                                        int, int, int, int, juce::ComboBox&)
{
    auto bounds = juce::Rectangle<float>(0, 0, (float)w, (float)h).reduced(2.0f);
    drawRaisedRect(g, bounds, 8.0f, isDown);

    // Arrow
    float ax = w - 14.0f, ay = h * 0.5f;
    juce::Path arrow;
    arrow.addTriangle(ax - 4.0f, ay - 2.5f, ax + 4.0f, ay - 2.5f, ax, ay + 3.0f);
    g.setColour(TEXT_MUT.withAlpha(0.7f));
    g.fillPath(arrow);
}

void NeumorphLookAndFeel::drawPopupMenuItem(juce::Graphics& g,
                                             const juce::Rectangle<int>& area,
                                             bool, bool, bool isHighlighted,
                                             bool isTicked, bool,
                                             const juce::String& text,
                                             const juce::String&,
                                             const juce::Drawable*,
                                             const juce::Colour*)
{
    if (isHighlighted)
    {
        g.setColour(ACCENT.withAlpha(0.12f));
        g.fillRoundedRectangle(area.toFloat().reduced(4.0f, 1.0f), 6.0f);
    }
    g.setColour(isTicked ? ACCENT : TEXT_PRI);
    g.setFont(juce::Font(juce::FontOptions{}.withHeight(11.0f)));
    g.drawText(text, area.reduced(12, 0), juce::Justification::centredLeft, true);
}

// ============================================================
// Label / Font
// ============================================================

void NeumorphLookAndFeel::drawLabel(juce::Graphics& g, juce::Label& label)
{
    g.setColour(TEXT_MUT);
    g.setFont(getLabelFont(label));
    g.drawText(label.getText(), label.getLocalBounds().reduced(2, 0),
               label.getJustificationType(), true);
}

juce::Font NeumorphLookAndFeel::getLabelFont(juce::Label&)
{
    return juce::Font(juce::FontOptions{}.withHeight(10.0f));
}

juce::Font NeumorphLookAndFeel::getTextButtonFont(juce::TextButton&, int)
{
    return juce::Font(juce::FontOptions{}.withHeight(10.5f));
}

juce::Font NeumorphLookAndFeel::getComboBoxFont(juce::ComboBox&)
{
    return juce::Font(juce::FontOptions{}.withHeight(11.0f));
}

juce::Slider::SliderLayout NeumorphLookAndFeel::getSliderLayout(juce::Slider& slider)
{
    auto b = slider.getLocalBounds();
    juce::Slider::SliderLayout layout;
    layout.textBoxBounds = b.removeFromBottom(16);
    layout.sliderBounds  = b;
    return layout;
}
