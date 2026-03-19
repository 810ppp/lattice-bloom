#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

class NeumorphLookAndFeel : public juce::LookAndFeel_V4 {
public:
    static const juce::Colour BG;
    static const juce::Colour SHADOW_D;
    static const juce::Colour SHADOW_L;
    static const juce::Colour ACCENT;
    static const juce::Colour TEXT_PRI;
    static const juce::Colour TEXT_MUT;
    static const juce::Colour TRACK;

    NeumorphLookAndFeel();

    void drawRotarySlider(juce::Graphics&, int x, int y, int w, int h,
                          float sliderPos, float startAngle, float endAngle,
                          juce::Slider&) override;

    void drawButtonBackground(juce::Graphics&, juce::Button&,
                              const juce::Colour&, bool highlighted, bool down) override;

    void drawButtonText(juce::Graphics&, juce::TextButton&,
                        bool isMouseOver, bool isButtonDown) override;

    void drawComboBox(juce::Graphics&, int w, int h, bool isDown,
                      int bx, int by, int bw, int bh, juce::ComboBox&) override;

    void drawPopupMenuItem(juce::Graphics&, const juce::Rectangle<int>&,
                           bool isSeparator, bool isActive, bool isHighlighted,
                           bool isTicked, bool hasSubMenu, const juce::String& text,
                           const juce::String& shortcutKey, const juce::Drawable* icon,
                           const juce::Colour* textColour) override;

    void drawLabel(juce::Graphics&, juce::Label&) override;
    juce::Font getLabelFont(juce::Label&) override;
    juce::Font getTextButtonFont(juce::TextButton&, int height) override;
    juce::Font getComboBoxFont(juce::ComboBox&) override;

    juce::Slider::SliderLayout getSliderLayout(juce::Slider&) override;

    // Public helpers used by other components
    static void drawRaisedRect(juce::Graphics&, juce::Rectangle<float> bounds,
                                float cornerRadius = 12.0f, bool pressed = false);
    static void drawRaisedCircle(juce::Graphics&, float cx, float cy, float r,
                                  bool pressed = false);

private:
    static void drawGlowPath(juce::Graphics& g, const juce::Path& path,
                              float baseWidth);
    static void drawGlowEllipse(juce::Graphics& g, float cx, float cy, float r);
};
