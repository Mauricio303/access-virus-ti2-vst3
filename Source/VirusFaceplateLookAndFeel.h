#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <cmath>

class VirusHardwareLookAndFeel : public juce::LookAndFeel_V4
{
public:
    VirusHardwareLookAndFeel() = default;

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPosProportional, float rotaryStartAngle,
                          float rotaryEndAngle, juce::Slider& slider) override
    {
        const float cx = static_cast<float>(x) + static_cast<float>(width) * 0.5f;
        const float cy = static_cast<float>(y) + static_cast<float>(height) * 0.5f - 2.0f;

        const bool isLarge    = slider.getProperties().getWithDefault("large", false);
        const bool isSmall    = slider.getProperties().getWithDefault("small", false);
        const bool bipolar    = slider.getProperties().getWithDefault("bipolar", false);
        const bool hideMinMax = slider.getProperties().getWithDefault("hideMinMax", false);
        const juce::String minTxt = slider.getProperties().getWithDefault("minTxt", "0").toString();
        const juce::String maxTxt = slider.getProperties().getWithDefault("maxTxt", "12").toString();

        const float knobR = isLarge ? 23.0f : (isSmall ? 15.5f : 18.2f);

        // 1. 13 crisp radial tick marks around 270° arc
        const float tickInner = knobR + 3.2f;
        const float tickOuter = knobR + 6.8f;
        constexpr int tickCount = 13;
        for (int i = 0; i < tickCount; ++i)
        {
            const float frac = static_cast<float>(i) / static_cast<float>(tickCount - 1);
            const float angle = rotaryStartAngle + frac * (rotaryEndAngle - rotaryStartAngle);
            const float s = std::sin(angle);
            const float c = -std::cos(angle);
            const bool major = (i == 0 || i == 6 || i == 12);
            g.setColour(major ? juce::Colour(0xffe2e6ea) : juce::Colour(0xff9ca2a8));
            g.drawLine(cx + s * tickInner, cy + c * tickInner,
                       cx + s * tickOuter, cy + c * tickOuter,
                       major ? 1.35f : 0.9f);
        }

        // Bipolar center triangle ▽ at 12 o'clock
        if (bipolar)
        {
            juce::Path tri;
            const float ty = cy - tickOuter - 4.5f;
            tri.addTriangle(cx - 3.0f, ty, cx + 3.0f, ty, cx, ty + 4.0f);
            g.setColour(juce::Colour(0xffcfd4da));
            g.fillPath(tri);
        }

        // Min / Max silkscreen labels cleanly inside component bounds (never clipped)
        if (!hideMinMax)
        {
            g.setColour(juce::Colour(0xffc6cbd0));
            g.setFont(juce::FontOptions(7.4f, juce::Font::bold));
            const int lblY = static_cast<int>(cy + knobR + 2.0f);
            g.drawText(minTxt, x + 2, lblY, width / 2 - 2, 10, juce::Justification::centredLeft, false);
            g.drawText(maxTxt, x + width / 2, lblY, width / 2 - 2, 10, juce::Justification::centredRight, false);
        }

        // 2. Realistic downward drop shadow under skirted knob
        g.setColour(juce::Colour(0xc8000000));
        g.fillEllipse(cx - knobR - 1.5f, cy - knobR + 3.8f, (knobR + 1.5f) * 2.0f, (knobR + 1.5f) * 2.0f);

        // 3. Outer dark rubber skirt
        g.setColour(juce::Colour(0xff141618));
        g.fillEllipse(cx - knobR - 2.0f, cy - knobR - 2.0f, (knobR + 2.0f) * 2.0f, (knobR + 2.0f) * 2.0f);

        // 4. Matte charcoal main body with subtle directional lighting
        juce::ColourGradient bodyGrad(juce::Colour(0xff3d4046), cx - knobR * 0.45f, cy - knobR * 0.45f,
                                      juce::Colour(0xff101113), cx + knobR * 0.55f, cy + knobR * 0.55f, true);
        g.setGradientFill(bodyGrad);
        g.fillEllipse(cx - knobR, cy - knobR, knobR * 2.0f, knobR * 2.0f);

        // Highlight bevel ring
        g.setColour(slider.isMouseOverOrDragging() ? juce::Colour(0x88ff5858) : juce::Colour(0x38ffffff));
        g.drawEllipse(cx - knobR + 0.5f, cy - knobR + 0.5f, (knobR - 0.5f) * 2.0f, (knobR - 0.5f) * 2.0f, 1.0f);

        // 5. Inner recessed cap
        const float capR = knobR * 0.78f;
        juce::ColourGradient capGrad(juce::Colour(0xff2c2f34), cx - capR * 0.35f, cy - capR * 0.35f,
                                     juce::Colour(0xff15171a), cx + capR * 0.5f, cy + capR * 0.5f, true);
        g.setGradientFill(capGrad);
        g.fillEllipse(cx - capR, cy - capR, capR * 2.0f, capR * 2.0f);
        g.setColour(juce::Colour(0x1affffff));
        g.drawEllipse(cx - capR, cy - capR, capR * 2.0f, capR * 2.0f, 0.8f);

        // 6. Crisp white radial pointer line
        const float curAngle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);
        const float ps = std::sin(curAngle);
        const float pc = -std::cos(curAngle);
        const float pIn  = knobR * 0.16f;
        const float pOut = knobR * 0.86f;
        g.setColour(juce::Colour(0xfff4f6f8));
        g.drawLine(cx + ps * pIn, cy + pc * pIn, cx + ps * pOut, cy + pc * pOut, isLarge ? 3.0f : 2.4f);
    }

    void drawButtonBackground(juce::Graphics& g, juce::Button& button,
                              const juce::Colour&, bool shouldDrawButtonAsHighlighted,
                              bool shouldDrawButtonAsDown) override
    {
        const auto bounds = button.getLocalBounds().toFloat();

        // Recessed dark pocket bezel
        g.setColour(juce::Colour(0xff111214));
        g.fillRoundedRectangle(bounds, 3.5f);

        // Rubberized hardware keycap
        auto cap = bounds.reduced(1.5f);
        if (shouldDrawButtonAsDown || button.getToggleState())
            cap.translate(0.0f, 0.8f);

        const juce::Colour topCol = shouldDrawButtonAsDown
            ? juce::Colour(0xff1a1c20)
            : (shouldDrawButtonAsHighlighted ? juce::Colour(0xff383b41) : juce::Colour(0xff2c2f34));
        const juce::Colour botCol = shouldDrawButtonAsDown
            ? juce::Colour(0xff24272c)
            : juce::Colour(0xff181a1d);

        juce::ColourGradient grad(topCol, cap.getX(), cap.getY(), botCol, cap.getX(), cap.getBottom(), false);
        g.setGradientFill(grad);
        g.fillRoundedRectangle(cap, 2.5f);

        // Top subtle light specular edge
        g.setColour(juce::Colour(0x28ffffff));
        g.drawLine(cap.getX() + 2.0f, cap.getY() + 0.8f, cap.getRight() - 2.0f, cap.getY() + 0.8f, 1.0f);

        g.setColour(juce::Colour(0xff34383e));
        g.drawRoundedRectangle(cap, 2.5f, 0.9f);
    }

    void drawButtonText(juce::Graphics&, juce::TextButton&, bool, bool) override {}
};

namespace VirusDraw
{
    inline void drawRedLed(juce::Graphics& g, float cx, float cy, bool isOn, float radius = 3.5f)
    {
        if (isOn)
        {
            // Outer warm crimson bloom halo
            juce::ColourGradient halo(juce::Colour(0xb0ff2424), cx, cy,
                                      juce::Colour(0x00ff0000), cx + radius * 3.4f, cy, true);
            g.setGradientFill(halo);
            g.fillEllipse(cx - radius * 3.4f, cy - radius * 3.4f, radius * 6.8f, radius * 6.8f);

            // Bright hot white-pink LED core
            juce::ColourGradient core(juce::Colour(0xfffff2f2), cx - radius * 0.25f, cy - radius * 0.25f,
                                      juce::Colour(0xffb80a0a), cx + radius, cy + radius, true);
            g.setGradientFill(core);
            g.fillEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
        }
        else
        {
            juce::ColourGradient offGrad(juce::Colour(0xff4c2929), cx - radius * 0.3f, cy - radius * 0.3f,
                                         juce::Colour(0xff1b0c0c), cx + radius, cy + radius, true);
            g.setGradientFill(offGrad);
            g.fillEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
            g.setColour(juce::Colour(0xff141517));
            g.drawEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 0.8f);
        }
    }

    inline void drawPanelBox(juce::Graphics& g, float x, float y, float w, float h, const juce::String& tabTitle)
    {
        g.setColour(juce::Colour(0x24121416));
        g.fillRoundedRectangle(x, y, w, h, 9.0f);

        g.setColour(juce::Colour(0xb8ced4da));
        g.drawRoundedRectangle(x, y, w, h, 9.0f, 1.5f);

        // Solid light-grey Virus header tab pill
        juce::Font tabFont(juce::FontOptions(8.8f, juce::Font::bold));
        g.setFont(tabFont);
        const float tw = juce::jmax(34.0f, static_cast<float>(tabTitle.length()) * 6.4f + 12.0f);
        const juce::Rectangle<float> tabRect(x + 10.0f, y - 9.0f, tw, 15.0f);
        g.setColour(juce::Colour(0xffd2d6da));
        g.fillRoundedRectangle(tabRect, 3.0f);
        g.setColour(juce::Colour(0xff1c1e21));
        g.drawText(tabTitle, tabRect.toNearestInt(), juce::Justification::centred, false);
    }

    inline void drawIoPill(juce::Graphics& g, float x, float y, float w, const juce::String& label,
                           const juce::String& leftSide = {}, const juce::String& rightSide = {})
    {
        const float h = 15.0f;
        const juce::Rectangle<float> r(x, y, w, h);
        g.setColour(juce::Colour(0xff8e9297));
        g.fillRoundedRectangle(r, 2.0f);

        g.setFont(juce::FontOptions(8.2f, juce::Font::bold));
        if (leftSide.isNotEmpty() && rightSide.isNotEmpty())
        {
            const float sw = 13.0f;
            g.setColour(juce::Colour(0xff777b80));
            g.fillRoundedRectangle(x, y, sw, h, 2.0f);
            g.fillRoundedRectangle(x + w - sw, y, sw, h, 2.0f);

            g.setColour(juce::Colour(0xff232528));
            g.drawVerticalLine(static_cast<int>(x + sw), y, y + h);
            g.drawVerticalLine(static_cast<int>(x + w - sw), y, y + h);

            g.drawText(leftSide,  juce::Rectangle<float>(x, y, sw, h).toNearestInt(), juce::Justification::centred, false);
            g.drawText(rightSide, juce::Rectangle<float>(x + w - sw, y, sw, h).toNearestInt(), juce::Justification::centred, false);
            g.drawText(label,     juce::Rectangle<float>(x + sw, y, w - sw * 2.0f, h).toNearestInt(), juce::Justification::centred, false);
        }
        else
        {
            g.setColour(juce::Colour(0xff222427));
            g.drawText(label, r.toNearestInt(), juce::Justification::centred, false);
        }
    }

    inline void drawSilkLabel(juce::Graphics& g, float cx, float y, const juce::String& mainText,
                              const juce::String& subText = {}, bool pillStyle = false)
    {
        if (pillStyle)
        {
            g.setFont(juce::FontOptions(7.6f, juce::Font::bold));
            const float pw = static_cast<float>(mainText.length()) * 5.0f + 10.0f;
            const juce::Rectangle<float> pill(cx - pw * 0.5f, y, pw, 12.0f);
            g.setColour(juce::Colour(0xb8bac0c6));
            g.fillRoundedRectangle(pill, 2.0f);
            g.setColour(juce::Colour(0xff1c1e21));
            g.drawText(mainText, pill.toNearestInt(), juce::Justification::centred, false);
        }
        else
        {
            g.setFont(juce::FontOptions(8.0f, juce::Font::bold));
            g.setColour(juce::Colour(0xffdde1e5));
            g.drawText(mainText, static_cast<int>(cx - 48.0f), static_cast<int>(y), 96, 11, juce::Justification::centred, false);
        }

        if (subText.isNotEmpty())
        {
            g.setFont(juce::FontOptions(6.7f, juce::Font::bold));
            g.setColour(juce::Colour(0xff9ca2a8));
            g.drawText(subText, static_cast<int>(cx - 48.0f), static_cast<int>(y + 12.0f), 96, 10, juce::Justification::centred, false);
        }
    }
}
