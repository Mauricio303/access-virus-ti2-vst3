#include "PluginEditor.h"
#include <cmath>

// Helper: convert faceplate-local X (0..1256) to full unit X (offset +50 for left rack ear)
static constexpr int kFpX = 50;

VirusTI2AudioProcessorEditor::FaceplateCanvas::FaceplateCanvas(VirusTI2AudioProcessorEditor& ownerRef)
    : owner(ownerRef)
{
    setSize(kBaseW, kBaseH);
}

void VirusTI2AudioProcessorEditor::FaceplateCanvas::mouseDown(const juce::MouseEvent& e)
{
    if (owner.lcdClickRect.contains(e.getPosition()))
        owner.openPresetMenu();
}

void VirusTI2AudioProcessorEditor::FaceplateCanvas::drawRackEars(juce::Graphics& g)
{
    auto drawEar = [&](float x, bool isLeft)
    {
        const juce::Rectangle<float> ear(x, 3.0f, 50.0f, 500.0f);
        juce::ColourGradient metal(juce::Colour(0xff808387), x, 3.0f,
                                   juce::Colour(0xff6a6d71), x, 503.0f, false);
        metal.addColour(0.45, juce::Colour(0xff7d8084));
        g.setGradientFill(metal);
        g.fillRoundedRectangle(ear, 5.0f);

        g.setColour(juce::Colour(0xff46484c));
        g.drawRoundedRectangle(ear, 5.0f, 1.0f);

        // Edge bevel highlight
        g.setColour(juce::Colour(0x40ffffff));
        g.drawLine(x + 1.5f, 5.0f, x + 48.5f, 5.0f, 1.0f);
        g.setColour(juce::Colour(0xff141517));
        const float seamX = isLeft ? (x + 49.0f) : (x + 1.0f);
        g.drawLine(seamX, 3.0f, seamX, 503.0f, 2.0f);

        // Two elongated stadium rack-mount screw slots
        auto drawSlot = [&](float sy)
        {
            const juce::Rectangle<float> slot(x + 13.0f, sy, 24.0f, 15.0f);
            g.setColour(juce::Colour(0xff1c1916));
            g.fillRoundedRectangle(slot, 7.5f);
            g.setColour(juce::Colour(0x45ffffff));
            g.drawRoundedRectangle(slot.translated(0.0f, 1.0f), 7.5f, 1.0f);
            g.setColour(juce::Colour(0xff383a3e));
            g.drawRoundedRectangle(slot, 7.5f, 1.0f);
        };
        drawSlot(48.0f);
        drawSlot(441.0f);
    };

    drawEar(0.0f, true);
    drawEar(1306.0f, false);
}

void VirusTI2AudioProcessorEditor::FaceplateCanvas::drawTopHeader(juce::Graphics& g)
{
    // 1. Iconic ACCESS swirl logo + bold lowercase wordmark
    const float lx = kFpX + 20.0f;
    const float ly = 14.0f;
    const float cx = lx + 11.0f;
    const float cy = ly + 11.0f;

    g.setColour(juce::Colour(0xfff0f2f4));
    g.drawEllipse(cx - 7.5f, cy - 7.5f, 15.0f, 15.0f, 3.2f);
    g.drawLine(cx, cy - 11.5f, cx, cy - 5.5f, 2.5f);
    g.drawLine(cx, cy + 5.5f, cx, cy + 11.5f, 2.5f);
    g.drawLine(cx - 11.5f, cy, cx - 5.5f, cy, 2.5f);
    g.drawLine(cx + 5.5f, cy, cx + 11.5f, cy, 2.5f);

    g.setColour(juce::Colour(0xfff0f2f4));
    g.setFont(juce::FontOptions(22.5f, juce::Font::bold));
    g.drawText("access", static_cast<int>(lx + 28.0f), static_cast<int>(ly - 2.0f), 110, 26, juce::Justification::centredLeft, false);

    // 2. All 11 Rear-Panel I/O Silkscreen Pills
    float px = kFpX + 412.0f;
    const float py = 18.0f;
    auto addPill = [&](float w, const juce::String& t, const juce::String& l = {}, const juce::String& r = {})
    {
        VirusDraw::drawIoPill(g, px, py, w, t, l, r);
        px += w + 7.0f;
    };

    addPill(34.0f, "USB");
    addPill(48.0f, "MIDI IN");
    addPill(54.0f, "MIDI OUT");
    addPill(58.0f, "MIDI THRU");
    addPill(68.0f, "S/PDIF", "I", "O");
    addPill(68.0f, "INPUT", "L", "R");
    addPill(78.0f, "OUTPUT 1", "L", "R");
    addPill(78.0f, "OUTPUT 2", "L", "R");
    addPill(78.0f, "OUTPUT 3", "L", "R");
    addPill(58.0f, "12V DC IN");
    addPill(68.0f, "HEADPHONES");
}

void VirusTI2AudioProcessorEditor::FaceplateCanvas::drawVirusMixerEmblem(juce::Graphics& g, float cx, float cy)
{
    g.setColour(juce::Colour(0x98c2c8ce));
    g.drawEllipse(cx - 10.0f, cy - 10.0f, 20.0f, 20.0f, 1.6f);
    g.fillEllipse(cx - 3.2f, cy - 3.2f, 6.4f, 6.4f);

    // Three signature radial blades
    for (int i = 0; i < 3; ++i)
    {
        const float a = static_cast<float>(i) * (juce::MathConstants<float>::twoPi / 3.0f) - juce::MathConstants<float>::halfPi;
        const float a1 = a - 0.24f;
        const float a2 = a + 0.24f;
        juce::Path blade;
        blade.addTriangle(cx + std::cos(a) * 16.5f, cy + std::sin(a) * 16.5f,
                          cx + std::cos(a1) * 9.0f, cy + std::sin(a1) * 9.0f,
                          cx + std::cos(a2) * 9.0f, cy + std::sin(a2) * 9.0f);
        g.fillPath(blade);
    }

    // Outer dashed ring
    juce::Path ring;
    ring.addEllipse(cx - 15.0f, cy - 15.0f, 30.0f, 30.0f);
    float dashes[2] = { 4.5f, 3.5f };
    juce::PathStrokeType(1.0f).createDashedStroke(ring, ring, dashes, 2);
    g.strokePath(ring, juce::PathStrokeType(1.0f));
}

void VirusTI2AudioProcessorEditor::FaceplateCanvas::drawPanelsAndLabels(juce::Graphics& g)
{
    // Draw all 9 white-bordered panel boxes with exact header tabs
    VirusDraw::drawPanelBox(g, kFpX + 16,  156,  82,  82, "ARP");
    VirusDraw::drawPanelBox(g, kFpX + 104,  56, 108, 182, "MATRIX");
    VirusDraw::drawPanelBox(g, kFpX + 218,  56, 244, 182, "MODULATORS");
    VirusDraw::drawPanelBox(g, kFpX + 468,  56, 318, 182, "OSCILLATORS");
    VirusDraw::drawPanelBox(g, kFpX + 794,  56,  78, 416, "MIXER");
    VirusDraw::drawPanelBox(g, kFpX + 880,  56, 356, 182, "FILTERS");
    VirusDraw::drawPanelBox(g, kFpX + 16,  256, 376, 216, "EFFECTS");
    VirusDraw::drawPanelBox(g, kFpX + 880, 256, 356,  98, "FILTER ENVELOPE");
    VirusDraw::drawPanelBox(g, kFpX + 880, 374, 356,  98, "AMPLIFIER ENVELOPE");

    auto cap = [&](int x, int y, int w, const juce::String& txt, bool sub = false)
    {
        g.setFont(juce::FontOptions(sub ? 6.6f : 7.5f, juce::Font::bold));
        g.setColour(sub ? juce::Colour(0xff969ca2) : juce::Colour(0xffd8dde2));
        g.drawText(txt, x, y, w, 10, juce::Justification::centred, false);
    };
    auto miniPill = [&](int x, int y, int w, const juce::String& txt)
    {
        g.setColour(juce::Colour(0xff8c9298));
        g.fillRoundedRectangle(static_cast<float>(x), static_cast<float>(y), static_cast<float>(w), 11.0f, 2.0f);
        g.setFont(juce::FontOptions(7.2f, juce::Font::bold));
        g.setColour(juce::Colour(0xff1a1c1f));
        g.drawText(txt, x, y, w, 11, juce::Justification::centred, false);
    };

    // VOLUME label
    VirusDraw::drawSilkLabel(g, kFpX + 54, 128, "VOLUME");

    // ARP labels
    cap(kFpX + 20, 219, 34, "EDIT");
    cap(kFpX + 54, 219, 40, "ARP ON");
    cap(kFpX + 54, 228, 40, "HOLD", true);

    // MATRIX labels
    cap(kFpX + 108, 66, 100, "DEMOSONG");
    cap(kFpX + 108, 75, 100, "PRESS + HOLD", true);
    cap(kFpX + 108, 125, 100, "DESTINATION");
    miniPill(kFpX + 114, 168, 28, "MOD");
    cap(kFpX + 110, 222, 38, "SELECT");

    const char* slotNames[6] = { "SLOT 1", "SLOT 2", "SLOT 3", "SLOT 4", "SLOT 5", "SLOT 6" };
    g.setFont(juce::FontOptions(7.3f, juce::Font::bold));
    g.setColour(juce::Colour(0xffcfd4d9));
    for (int i = 0; i < 6; ++i)
        g.drawText(slotNames[i], kFpX + 165, 152 + i * 13, 42, 11, juce::Justification::centredLeft, false);

    // MODULATORS labels
    g.setFont(juce::FontOptions(7.4f, juce::Font::bold));
    g.setColour(juce::Colour(0xffcfd4d9));
    g.drawText("LFO 1", kFpX + 235, 68, 30, 10, juce::Justification::centredLeft, false);
    g.drawText("LFO 2", kFpX + 275, 68, 30, 10, juce::Justification::centredLeft, false);
    g.drawText("LFO 3", kFpX + 315, 68, 30, 10, juce::Justification::centredLeft, false);

    cap(kFpX + 221, 123, 30, "EDIT");
    cap(kFpX + 250, 123, 44, "ENV MODE");
    cap(kFpX + 296, 123, 34, "SHAPE");

    const char* waveSyms[5] = { "~", "^", "/|", "[]", "S&H" };
    for (int i = 0; i < 5; ++i)
        g.drawText(waveSyms[i], kFpX + 356, 68 + i * 12, 26, 11, juce::Justification::centredLeft, false);
    cap(kFpX + 345, 130, 34, "WAVE", true);

    VirusDraw::drawSilkLabel(g, kFpX + 421, 122, "RATE", "LFO CONTOUR");

    // Divider inside MODULATORS
    g.setColour(juce::Colour(0x48c8ced4));
    g.drawHorizontalLine(148, kFpX + 224.0f, kFpX + 456.0f);

    miniPill(kFpX + 228, 156, 28, "LFO 1");
    cap(kFpX + 224, 219, 36, "SELECT");
    const char* l1Names[5] = { "OSC 1", "OSC 2/3", "PW", "RESO", "FILT GAIN" };
    g.setFont(juce::FontOptions(6.9f, juce::Font::bold));
    g.setColour(juce::Colour(0xffcfd4d9));
    for (int i = 0; i < 5; ++i)
        g.drawText(l1Names[i], kFpX + 275, 162 + i * 13, 46, 10, juce::Justification::centredLeft, false);

    miniPill(kFpX + 324, 156, 28, "LFO 2");
    cap(kFpX + 320, 219, 36, "SELECT");
    const char* l2Names[5] = { "CUTOFF 1", "CUTOFF 2", "SHAPE", "FM AMT", "PAN" };
    for (int i = 0; i < 5; ++i)
        g.drawText(l2Names[i], kFpX + 371, 162 + i * 13, 46, 10, juce::Justification::centredLeft, false);

    miniPill(kFpX + 422, 156, 28, "LFO 3");
    cap(kFpX + 418, 219, 36, "SELECT");

    // OSCILLATORS labels (with light-grey Virus silkscreen bars!)
    VirusDraw::drawSilkLabel(g, kFpX + 510, 122, "SHAPE", {}, true);
    VirusDraw::drawSilkLabel(g, kFpX + 586, 122, "WAVE SELECT/PW", {}, true);
    VirusDraw::drawSilkLabel(g, kFpX + 664, 122, "SEMITONE", "PORTAMENTO", true);
    VirusDraw::drawSilkLabel(g, kFpX + 742, 122, "DETUNE 2/3", "UNISON DETUNE", true);

    g.setFont(juce::FontOptions(7.3f, juce::Font::bold));
    g.setColour(juce::Colour(0xffcfd4d9));
    g.drawText("OSC 1", kFpX + 487, 162, 32, 10, juce::Justification::centredLeft, false);
    g.drawText("OSC 2", kFpX + 523, 162, 32, 10, juce::Justification::centredLeft, false);
    g.drawText("OSC 3", kFpX + 558, 162, 32, 10, juce::Justification::centredLeft, false);

    cap(kFpX + 474, 216, 34, "SELECT");
    cap(kFpX + 506, 216, 30, "EDIT");
    cap(kFpX + 536, 216, 40, "OSC3 ON");
    cap(kFpX + 594, 208, 28, "BPM");
    cap(kFpX + 632, 214, 34, "MONO");
    cap(kFpX + 664, 214, 34, "SYNC");
    cap(kFpX + 644, 224, 42, "PANIC", true);
    VirusDraw::drawSilkLabel(g, kFpX + 742, 212, "FM AMOUNT", "FM MODE", true);

    // MIXER labels + Virus Biohazard Emblem
    VirusDraw::drawSilkLabel(g, kFpX + 833, 122, "OSC BALANCE", "PANORAMA");
    VirusDraw::drawSilkLabel(g, kFpX + 833, 214, "SUB OSC VOL", "OSC3 VOLUME");
    drawVirusMixerEmblem(g, kFpX + 833.0f, 260.0f);
    VirusDraw::drawSilkLabel(g, kFpX + 833, 348, "OSC VOLUME", "SATURATION");
    VirusDraw::drawSilkLabel(g, kFpX + 833, 444, "NOISE VOL", "RING MOD");

    // FILTERS labels (with silkscreen bars)
    VirusDraw::drawSilkLabel(g, kFpX + 926, 122, "CUTOFF", {}, true);
    VirusDraw::drawSilkLabel(g, kFpX + 1012, 122, "RESONANCE", "RESONANCE 2", true);
    VirusDraw::drawSilkLabel(g, kFpX + 1098, 122, "ENV AMOUNT", "KEYFOLLOW", true);
    VirusDraw::drawSilkLabel(g, kFpX + 1186, 122, "FILTER BALANCE", {}, true);
    VirusDraw::drawSilkLabel(g, kFpX + 926, 214, "CUTOFF 2", {}, true);

    cap(kFpX + 972, 217, 32, "EDIT");
    cap(kFpX + 1004, 217, 34, "FILT 1");

    const char* fmNames[5] = { "AF", "LP", "HP", "BP", "BS" };
    g.setFont(juce::FontOptions(7.3f, juce::Font::bold));
    g.setColour(juce::Colour(0xffcfd4d9));
    for (int i = 0; i < 5; ++i)
        g.drawText(fmNames[i], kFpX + 1063, 161 + i * 13, 24, 10, juce::Justification::centredLeft, false);
    cap(kFpX + 1084, 217, 34, "MODE");

    // FILT 1 / FILT 2 top highlight strip
    g.setColour(juce::Colour(0x2cc8ced4));
    g.fillRoundedRectangle(kFpX + 1138.0f, 158.0f, 84.0f, 13.0f, 2.0f);
    g.setFont(juce::FontOptions(7.2f, juce::Font::bold));
    g.setColour(juce::Colour(0xffcfd4d9));
    g.drawText("FILT 1", kFpX + 1152, 160, 28, 10, juce::Justification::centredLeft, false);
    g.drawText("FILT 2", kFpX + 1192, 160, 28, 10, juce::Justification::centredLeft, false);
    cap(kFpX + 1144, 217, 34, "FILT 2");
    cap(kFpX + 1178, 217, 38, "SELECT");

    // EFFECTS top & bottom LED rails
    g.setColour(juce::Colour(0x64bec4ca));
    g.drawHorizontalLine(272, kFpX + 26.0f, kFpX + 382.0f);
    g.drawHorizontalLine(287, kFpX + 26.0f, kFpX + 382.0f);
    g.drawHorizontalLine(372, kFpX + 26.0f, kFpX + 382.0f);
    g.drawHorizontalLine(387, kFpX + 26.0f, kFpX + 382.0f);

    const char* fx1Names[5] = { "DELAY", "REVERB", "LOW EQ", "MID EQ", "HIGH EQ" };
    const int fx1X[5]       = { 38, 106, 178, 246, 314 };
    g.setFont(juce::FontOptions(7.3f, juce::Font::bold));
    g.setColour(juce::Colour(0xffcfd4d9));
    for (int i = 0; i < 5; ++i)
        g.drawText(fx1Names[i], kFpX + fx1X[i], 275, 58, 10, juce::Justification::centredLeft, false);

    cap(kFpX + 26, 344, 34, "SELECT");
    cap(kFpX + 59, 344, 30, "EDIT");
    VirusDraw::drawSilkLabel(g, kFpX + 148, 344, "SEND", "EQ GAIN");
    VirusDraw::drawSilkLabel(g, kFpX + 236, 344, "TIME/COLOR", "EQ FREQ");
    VirusDraw::drawSilkLabel(g, kFpX + 328, 344, "FEEDBACK/DAMP", "EQ Q-FACTOR");

    const char* fx2Names[5] = { "DISTORTION", "CHARACTER", "CHORUS", "PHASER", "OTHERS" };
    const int fx2X[5]       = { 38, 118, 198, 264, 326 };
    g.setFont(juce::FontOptions(7.3f, juce::Font::bold));
    g.setColour(juce::Colour(0xffcfd4d9));
    for (int i = 0; i < 5; ++i)
        g.drawText(fx2Names[i], kFpX + fx2X[i], 375, 68, 10, juce::Justification::centredLeft, false);

    cap(kFpX + 26, 446, 34, "SELECT");
    cap(kFpX + 59, 446, 30, "EDIT");
    VirusDraw::drawSilkLabel(g, kFpX + 150, 446, "TYPE/MIX");
    VirusDraw::drawSilkLabel(g, kFpX + 236, 446, "INTENSITY");

    // Transpose divider + labels
    g.setColour(juce::Colour(0x50c8ced4));
    g.drawVerticalLine(kFpX + 294, 394.0f, 464.0f);
    cap(kFpX + 302, 447, 74, "TRANSPOSE");
    cap(kFpX + 302, 457, 74, "POWER ON/OFF", true);

    // LEFT OF LCD NAV LABELS
    cap(kFpX + 399, 294, 34, "< EXIT");
    cap(kFpX + 433, 294, 34, "TAP");
    cap(kFpX + 399, 350, 34, "EDIT");
    cap(kFpX + 433, 350, 34, "CONFIG");
    cap(kFpX + 399, 406, 34, "STORE");
    cap(kFpX + 433, 406, 34, "UNDO");
    cap(kFpX + 399, 462, 34, "SHIFT");
    cap(kFpX + 433, 462, 36, "SEARCH");

    // RIGHT OF LCD NAV LABELS
    cap(kFpX + 718, 256, 56, "< PART >");
    cap(kFpX + 720, 350, 34, "MULTI");
    cap(kFpX + 754, 350, 34, "SINGLE");
    cap(kFpX + 716, 368, 76, "< PARAMETERS >");
    cap(kFpX + 720, 462, 68, "- VALUE +");

    // VALUE 1 / 2 / 3 KNOBS BELOW LCD
    VirusDraw::drawSilkLabel(g, kFpX + 516, 446, "VALUE 1", "CATEGORY");
    VirusDraw::drawSilkLabel(g, kFpX + 594, 446, "VALUE 2", "BANK");
    VirusDraw::drawSilkLabel(g, kFpX + 672, 446, "VALUE 3", "PROGRAM");

    // FILTER ENVELOPE LABELS
    VirusDraw::drawSilkLabel(g, kFpX + 926, 332, "ATTACK");
    VirusDraw::drawSilkLabel(g, kFpX + 1012, 332, "DECAY");
    VirusDraw::drawSilkLabel(g, kFpX + 1098, 332, "SUSTAIN", "SUSTAIN SLOPE");
    VirusDraw::drawSilkLabel(g, kFpX + 1186, 332, "RELEASE");

    // AMPLIFIER ENVELOPE LABELS
    VirusDraw::drawSilkLabel(g, kFpX + 926, 450, "ATTACK", "PATCH VOLUME");
    VirusDraw::drawSilkLabel(g, kFpX + 1012, 450, "DECAY");
    VirusDraw::drawSilkLabel(g, kFpX + 1098, 450, "SUSTAIN", "SUSTAIN SLOPE");
    VirusDraw::drawSilkLabel(g, kFpX + 1186, 450, "RELEASE", "TEMPO");
}

void VirusTI2AudioProcessorEditor::FaceplateCanvas::drawAllLeds(juce::Graphics& g)
{
    // ARP ON LED
    VirusDraw::drawRedLed(g, kFpX + 73.0f, 174.0f, owner.getParamBool(VirusParams::arpOn));

    // MATRIX SLOT 1..6 LEDs (all lit bright red like the reference photo!)
    for (int i = 0; i < 6; ++i)
        VirusDraw::drawRedLed(g, kFpX + 158.0f, 157.5f + static_cast<float>(i) * 13.0f, true, 3.3f);

    // MODULATORS LFO 1/2/3 LEDs
    VirusDraw::drawRedLed(g, kFpX + 229.0f, 73.0f, owner.selectedLfo == 0);
    VirusDraw::drawRedLed(g, kFpX + 269.0f, 73.0f, owner.selectedLfo == 1);
    VirusDraw::drawRedLed(g, kFpX + 309.0f, 73.0f, owner.selectedLfo == 2);

    // LFO WAVE LEDs
    const int lfoW = owner.getParamInt(VirusParams::lfoWave);
    for (int i = 0; i < 5; ++i)
        VirusDraw::drawRedLed(g, kFpX + 349.0f, 73.0f + static_cast<float>(i) * 12.0f, lfoW == i, 3.1f);

    // LFO 1 & 2 destination LEDs
    const int l1d = owner.getParamInt(VirusParams::lfo1Dest);
    const int l2d = owner.getParamInt(VirusParams::lfo2Dest);
    for (int i = 0; i < 5; ++i)
    {
        VirusDraw::drawRedLed(g, kFpX + 268.0f, 167.0f + static_cast<float>(i) * 13.0f, l1d == i, 3.0f);
        VirusDraw::drawRedLed(g, kFpX + 364.0f, 167.0f + static_cast<float>(i) * 13.0f, l2d == i, 3.0f);
    }

    // OSCILLATORS LEDs
    VirusDraw::drawRedLed(g, kFpX + 481.0f, 167.0f, owner.selectedOsc == 0);
    VirusDraw::drawRedLed(g, kFpX + 517.0f, 167.0f, owner.selectedOsc == 1);
    VirusDraw::drawRedLed(g, kFpX + 552.0f, 167.0f, owner.getParamBool(VirusParams::osc3On));

    // Pulsing BPM LED synced to Ableton Live 11
    VirusDraw::drawRedLed(g, kFpX + 608.0f, 198.0f, owner.proc.isBpmPulseOn(), 3.6f);

    // MONO / SYNC LEDs
    VirusDraw::drawRedLed(g, kFpX + 649.0f, 167.0f, owner.getParamBool(VirusParams::mono));
    VirusDraw::drawRedLed(g, kFpX + 681.0f, 167.0f, owner.getParamBool(VirusParams::sync));

    // FILTERS Mode LEDs (AF=4, LP=0, HP=1, BP=2, BS=3 in visual top-to-bottom order)
    const int fm = owner.getParamInt(VirusParams::filterMode);
    const int visualOrder[5] = { 4, 0, 1, 2, 3 };
    for (int i = 0; i < 5; ++i)
        VirusDraw::drawRedLed(g, kFpX + 1056.0f, 166.0f + static_cast<float>(i) * 13.0f, fm == visualOrder[i], 3.1f);

    // FILT 1 / FILT 2 LEDs
    VirusDraw::drawRedLed(g, kFpX + 1146.0f, 165.0f, owner.getParamBool(VirusParams::filt1On), 3.1f);
    VirusDraw::drawRedLed(g, kFpX + 1186.0f, 165.0f, owner.getParamBool(VirusParams::filt2On), 3.1f);

    // EFFECTS Row 1 LEDs
    const int fx1X[5] = { 31, 99, 171, 239, 307 };
    const bool fx1Lit[5] = {
        owner.getParamBool(VirusParams::delayOn) || owner.selectedFx1 == 0,
        (owner.getParamBool(VirusParams::reverbOn) && owner.selectedFx1 == 1),
        owner.selectedFx1 == 2,
        owner.selectedFx1 == 3,
        owner.selectedFx1 == 4
    };
    for (int i = 0; i < 5; ++i)
        VirusDraw::drawRedLed(g, kFpX + static_cast<float>(fx1X[i]), 280.0f, fx1Lit[i], 3.1f);

    // EFFECTS Row 2 LEDs
    const int fx2X[5] = { 31, 111, 191, 257, 319 };
    const bool fx2Lit[5] = {
        owner.getParamBool(VirusParams::distOn),
        owner.selectedFx2 == 1,
        owner.getParamBool(VirusParams::chorusOn),
        owner.getParamBool(VirusParams::phaserOn),
        owner.selectedFx2 == 4
    };
    for (int i = 0; i < 5; ++i)
        VirusDraw::drawRedLed(g, kFpX + static_cast<float>(fx2X[i]), 380.0f, fx2Lit[i], 3.1f);

    // TRANSPOSE LED + PART LED
    VirusDraw::drawRedLed(g, kFpX + 339.0f, 399.0f, true, 3.4f);
    VirusDraw::drawRedLed(g, kFpX + 778.0f, 261.0f, true, 3.4f);
}

void VirusTI2AudioProcessorEditor::FaceplateCanvas::drawLcdScreen(juce::Graphics& g)
{
    // Recessed glossy-black VIRUS | TI bezel
    const juce::Rectangle<float> bezel(kFpX + 472.0f, 256.0f, 244.0f, 122.0f);
    juce::ColourGradient bzGrad(juce::Colour(0xff17191c), bezel.getX(), bezel.getY(),
                                juce::Colour(0xff0d0e10), bezel.getX(), bezel.getBottom(), false);
    g.setGradientFill(bzGrad);
    g.fillRoundedRectangle(bezel, 7.0f);
    g.setColour(juce::Colour(0xff4c5056));
    g.drawRoundedRectangle(bezel, 7.0f, 1.5f);

    // Ice-blue backlit Virus TI2 pixel LCD glass
    const juce::Rectangle<float> glass(kFpX + 486.0f, 268.0f, 216.0f, 78.0f);
    juce::ColourGradient lcdBg(juce::Colour(0xffedf6ff), glass.getX(), glass.getY(),
                               juce::Colour(0xffcde2fa), glass.getX(), glass.getBottom(), false);
    g.setGradientFill(lcdBg);
    g.fillRoundedRectangle(glass, 3.0f);
    g.setColour(juce::Colour(0xff090a0c));
    g.drawRoundedRectangle(glass, 3.0f, 2.0f);

    // Top inverse blue status bar
    const juce::Rectangle<float> topBar(glass.getX() + 5.0f, glass.getY() + 5.0f, glass.getWidth() - 10.0f, 16.0f);
    g.setColour(juce::Colour(0xff1f4578));
    g.fillRect(topBar);

    const auto& presets = getVirusPresets();
    const auto& curPreset = presets[static_cast<size_t>(std::clamp(owner.proc.getCurrentProgram(), 0, static_cast<int>(presets.size()) - 1))];

    g.setColour(juce::Colour(0xffeef6ff));
    g.setFont(juce::FontOptions(juce::Font::getDefaultMonospacedFontName(), 10.5f, juce::Font::bold));
    g.drawText(owner.multiView ? "MULTI" : "SINGLE", topBar.toNearestInt().reduced(4, 0), juce::Justification::centredLeft, false);
    g.drawText(juce::String("CAT: ") + curPreset.category, topBar.toNearestInt().withTrimmedRight(24), juce::Justification::centred, false);

    // Voice activity bar meter icon on right of top bar
    const int voices = owner.proc.getActiveVoices();
    const float mx = topBar.getRight() - 20.0f;
    const float my = topBar.getY() + 3.0f;
    g.drawRect(mx, my, 16.0f, 10.0f, 1.0f);
    for (int i = 0; i < 4; ++i)
    {
        g.setColour((i < std::max(2, voices)) ? juce::Colour(0xffeef6ff) : juce::Colour(0x44eef6ff));
        g.fillRect(mx + 2.0f + static_cast<float>(i) * 3.2f, my + 2.0f, 2.2f, 6.0f);
    }

    // Center content: either live parameter bar graph OR patch name
    const juce::Rectangle<float> midArea(glass.getX() + 6.0f, topBar.getBottom() + 5.0f, glass.getWidth() - 12.0f, 32.0f);
    if (owner.lcdTempTicksRemaining > 0)
    {
        g.setColour(juce::Colour(0xff102a52));
        g.setFont(juce::FontOptions(juce::Font::getDefaultMonospacedFontName(), 10.5f, juce::Font::bold));
        g.drawText(owner.lcdTempLabel, midArea.withHeight(14.0f).toNearestInt(), juce::Justification::centredLeft, false);
        g.drawText(owner.lcdTempValue, midArea.withHeight(14.0f).toNearestInt(), juce::Justification::centredRight, false);

        const juce::Rectangle<float> barOuter(midArea.getX(), midArea.getY() + 17.0f, midArea.getWidth(), 11.0f);
        g.setColour(juce::Colour(0xff1f4578));
        g.drawRect(barOuter, 1.3f);

        const float fillW = (barOuter.getWidth() - 4.0f) * std::clamp(owner.lcdTempNorm, 0.02f, 1.0f);
        g.fillRect(barOuter.getX() + 2.0f, barOuter.getY() + 2.0f, fillW, barOuter.getHeight() - 4.0f);
    }
    else
    {
        g.setColour(juce::Colour(0xff102a52));
        g.setFont(juce::FontOptions(juce::Font::getDefaultMonospacedFontName(), 14.5f, juce::Font::bold));
        const juce::String patchTitle = juce::String(curPreset.bank) + " " + curPreset.name;
        g.drawText(patchTitle, midArea.toNearestInt(), juce::Justification::centredLeft, true);
    }

    // Bottom 3 soft-knob labels
    const juce::Rectangle<float> botArea(glass.getX() + 6.0f, glass.getBottom() - 18.0f, glass.getWidth() - 12.0f, 14.0f);
    g.setColour(juce::Colour(0x401a3d6e));
    g.drawHorizontalLine(static_cast<int>(botArea.getY()), botArea.getX(), botArea.getRight());

    g.setColour(juce::Colour(0xff1a3d6e));
    g.setFont(juce::FontOptions(juce::Font::getDefaultMonospacedFontName(), 10.0f, juce::Font::bold));
    const float third = botArea.getWidth() / 3.0f;
    g.drawText(curPreset.soft1, juce::Rectangle<float>(botArea.getX(), botArea.getY() + 1.0f, third, 13.0f).toNearestInt(), juce::Justification::centredLeft, false);
    g.drawText(curPreset.soft2, juce::Rectangle<float>(botArea.getX() + third, botArea.getY() + 1.0f, third, 13.0f).toNearestInt(), juce::Justification::centred, false);
    g.drawText(curPreset.soft3, juce::Rectangle<float>(botArea.getX() + third * 2.0f, botArea.getY() + 1.0f, third, 13.0f).toNearestInt(), juce::Justification::centredRight, false);

    // Silver-white "VIRUS | TI" printed on lower black bezel
    g.setColour(juce::Colour(0x88d2d7dc));
    g.drawHorizontalLine(365, bezel.getX() + 16.0f, bezel.getCentreX() - 48.0f);
    g.drawHorizontalLine(365, bezel.getCentreX() + 48.0f, bezel.getRight() - 16.0f);
    g.setColour(juce::Colour(0xffd8dce0));
    g.setFont(juce::FontOptions(11.5f, juce::Font::bold));
    g.drawText("V I R U S  |  T I", static_cast<int>(bezel.getCentreX() - 48.0f), 357, 96, 15, juce::Justification::centred, false);
}

void VirusTI2AudioProcessorEditor::FaceplateCanvas::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff18191b));

    drawRackEars(g);

    // Main dark-anthracite anodized faceplate (1256 x 506)
    const juce::Rectangle<float> fp(static_cast<float>(kFpX), 0.0f, 1256.0f, 506.0f);
    juce::ColourGradient fpGrad(juce::Colour(0xff27292c), fp.getX(), 0.0f,
                                juce::Colour(0xff393c40), fp.getX(), 506.0f, false);
    fpGrad.addColour(0.38, juce::Colour(0xff2c2e32));
    fpGrad.addColour(0.75, juce::Colour(0xff33363a));
    g.setGradientFill(fpGrad);
    g.fillRoundedRectangle(fp, 6.0f);

    // Top subtle directional studio sheen
    juce::ColourGradient sheen(juce::Colour(0x14ffffff), fp.getCentreX(), 20.0f,
                               juce::Colour(0x00ffffff), fp.getCentreX(), 260.0f, true);
    g.setGradientFill(sheen);
    g.fillRoundedRectangle(fp, 6.0f);

    // Faceplate outer edge bevel
    g.setColour(juce::Colour(0xff17181a));
    g.drawRoundedRectangle(fp.reduced(0.5f), 6.0f, 1.5f);
    g.setColour(juce::Colour(0x28ffffff));
    g.drawLine(fp.getX() + 6.0f, 1.5f, fp.getRight() - 6.0f, 1.5f, 1.2f);

    drawTopHeader(g);
    drawPanelsAndLabels(g);
    drawLcdScreen(g);
    drawAllLeds(g);
}

/* =========================================================================
   EDITOR CONSTRUCTION & CONTROL WIRING
   ========================================================================= */
VirusTI2AudioProcessorEditor::VirusTI2AudioProcessorEditor(VirusTI2AudioProcessor& p)
    : AudioProcessorEditor(&p), proc(p)
{
    setLookAndFeel(&lnf);
    canvas = std::make_unique<FaceplateCanvas>(*this);
    addAndMakeVisible(*canvas);

    // === 1. MOUNT ALL APVTS-ATTACHED HARDWARE KNOBS ===
    addAttachedKnob(VirusParams::masterVolume, kFpX + 54, 92, 66, "MASTER VOLUME", true, false, false, true);
    addAttachedKnob(VirusParams::lfoRate,      kFpX + 421, 92, 54, "LFO RATE");

    // Oscillators top row
    addAttachedKnob(VirusParams::oscShape,     kFpX + 510, 92, 54, "OSC SHAPE / WAVE", false, false, false, false, "WAVE", "[]");
    addAttachedKnob(VirusParams::oscWavePW,    kFpX + 586, 92, 54, "WAVE SELECT / PW");
    addAttachedKnob(VirusParams::oscSemitone,  kFpX + 664, 92, 54, "OSC 2 SEMITONE", false, false, true, false, "-48", "+48");
    addAttachedKnob(VirusParams::oscDetune,    kFpX + 742, 92, 54, "HYPERSAW DETUNE");
    addAttachedKnob(VirusParams::fmAmount,     kFpX + 742, 182, 54, "OSC FM AMOUNT");

    // Mixer vertical column
    addAttachedKnob(VirusParams::oscBalance,   kFpX + 833, 92, 54, "OSC 1/2 BALANCE", false, false, true);
    addAttachedKnob(VirusParams::subVolume,    kFpX + 833, 184, 54, "SUB OSC VOLUME");
    addAttachedKnob(VirusParams::oscVolume,    kFpX + 833, 318, 54, "OSC MAIN VOLUME");
    addAttachedKnob(VirusParams::noiseVolume,  kFpX + 833, 414, 54, "WHITE NOISE VOL");

    // Filters
    addAttachedKnob(VirusParams::cutoff1,      kFpX + 926, 92, 54, "FILTER 1 CUTOFF");
    addAttachedKnob(VirusParams::resonance,    kFpX + 1012, 92, 54, "FILTER RESONANCE");
    addAttachedKnob(VirusParams::envAmount,    kFpX + 1098, 92, 54, "FILTER ENV AMT");
    addAttachedKnob(VirusParams::filterBalance,kFpX + 1186, 92, 54, "FILTER BALANCE", false, false, true);
    addAttachedKnob(VirusParams::cutoff2,      kFpX + 926, 184, 54, "FILTER 2 CUTOFF", false, false, true, false, "-6", "+6");

    // Filter Envelope
    addAttachedKnob(VirusParams::fEnvA, kFpX + 926, 300, 54, "FILT ENV ATTACK");
    addAttachedKnob(VirusParams::fEnvD, kFpX + 1012, 300, 54, "FILT ENV DECAY");
    addAttachedKnob(VirusParams::fEnvS, kFpX + 1098, 300, 54, "FILT ENV SUSTAIN");
    addAttachedKnob(VirusParams::fEnvR, kFpX + 1186, 300, 54, "FILT ENV RELEASE");

    // Amplifier Envelope
    addAttachedKnob(VirusParams::aEnvA, kFpX + 926, 418, 54, "AMP ENV ATTACK");
    addAttachedKnob(VirusParams::aEnvD, kFpX + 1012, 418, 54, "AMP ENV DECAY");
    addAttachedKnob(VirusParams::aEnvS, kFpX + 1098, 418, 54, "AMP ENV SUSTAIN");
    addAttachedKnob(VirusParams::aEnvR, kFpX + 1186, 418, 54, "AMP ENV RELEASE");

    // === 2. DYNAMIC EFFECTS KNOBS ===
    fxSendKnob = makeDynamicKnob(kFpX + 148, 314, 54, false, false, [this](float v)
    {
        const char* ids[5] = { VirusParams::delaySend, VirusParams::reverbSend, VirusParams::eqLow, VirusParams::eqMid, VirusParams::eqHigh };
        const char* names[5] = { "DELAY SEND", "REVERB SEND", "LOW EQ GAIN", "MID EQ GAIN", "HIGH EQ GAIN" };
        setParamPlain(ids[selectedFx1], v);
        showLcdTemp(names[selectedFx1], v, juce::String(juce::roundToInt(v * 127.0f)));
    });
    fxTimeKnob = makeDynamicKnob(kFpX + 236, 314, 54, false, false, [this](float v)
    {
        if (selectedFx1 == 1)
        {
            setParamPlain(VirusParams::reverbTime, v);
            showLcdTemp("REVERB ROOM TIME", v, juce::String(juce::roundToInt(v * 127.0f)));
        }
        else
        {
            setParamPlain(VirusParams::delayTime, v);
            static const char* divs[5] = { "1/16", "1/16D", "1/8", "3/16D", "1/4" };
            const int d = std::clamp(static_cast<int>(v * 5.0f), 0, 4);
            showLcdTemp("DELAY SYNC TIME", v, divs[d]);
        }
    });
    fxFeedbackKnob = makeDynamicKnob(kFpX + 328, 314, 54, false, false, [this](float v)
    {
        if (selectedFx1 == 1)
        {
            setParamPlain(VirusParams::reverbDamp, v);
            showLcdTemp("REVERB DAMPING", v, juce::String(juce::roundToInt(v * 127.0f)));
        }
        else
        {
            setParamPlain(VirusParams::delayFeedback, v);
            showLcdTemp("DELAY FEEDBACK", v, juce::String(juce::roundToInt(v * 127.0f)));
        }
    });

    fxTypeMixKnob = makeDynamicKnob(kFpX + 150, 416, 54, false, false, [this](float v)
    {
        if (selectedFx2 == 2)      { setParamPlain(VirusParams::chorusMix, v); showLcdTemp("HYPER CHORUS MIX", v, juce::String(juce::roundToInt(v * 100.0f)) + "%"); }
        else if (selectedFx2 == 3) { setParamPlain(VirusParams::phaserMix, v); showLcdTemp("VIRUS PHASER MIX", v, juce::String(juce::roundToInt(v * 100.0f)) + "%"); }
        else                       { setParamPlain(VirusParams::distMix, v);   showLcdTemp("ANALOG DRIVE MIX", v, juce::String(juce::roundToInt(v * 100.0f)) + "%"); }
    });
    fxIntensityKnob = makeDynamicKnob(kFpX + 236, 416, 54, false, false, [this](float v)
    {
        if (selectedFx2 == 2)      { setParamPlain(VirusParams::chorusIntensity, v); showLcdTemp("CHORUS DEPTH", v, juce::String(juce::roundToInt(v * 127.0f))); }
        else if (selectedFx2 == 3) { setParamPlain(VirusParams::phaserIntensity, v); showLcdTemp("PHASER DEPTH", v, juce::String(juce::roundToInt(v * 127.0f))); }
        else                       { setParamPlain(VirusParams::distIntensity, v);   showLcdTemp("DISTORTION DRIVE", v, juce::String(juce::roundToInt(v * 127.0f))); }
    });

    // === 3. THREE SOFT VALUE KNOBS BELOW LCD ===
    val1Knob = makeDynamicKnob(kFpX + 516, 416, 46, true, true, [this](float v)
    {
        setParamPlain(VirusParams::cutoff1, v);
        showLcdTemp("SOFT 1: ELEVATE", v, juce::String(juce::roundToInt(VirusDsp::cutoffNormToHz(v))) + " Hz");
    });
    val2Knob = makeDynamicKnob(kFpX + 594, 416, 46, true, true, [this](float v)
    {
        setParamPlain(VirusParams::distMix, v);
        setParamPlain(VirusParams::distOn, v > 0.02f ? 1.0f : 0.0f);
        showLcdTemp("SOFT 2: HYPE DRIVE", v, juce::String(juce::roundToInt(v * 100.0f)) + "%");
    });
    val3Knob = makeDynamicKnob(kFpX + 672, 416, 46, true, true, [this](float v)
    {
        const int count = proc.getNumPrograms();
        const int idx = std::clamp(juce::roundToInt(v * static_cast<float>(count - 1)), 0, count - 1);
        if (idx != proc.getCurrentProgram())
        {
            proc.loadPreset(idx);
            syncDynamicKnobsFromParams();
            canvas->repaint();
        }
    });

    // === 4. MOUNT ALL HARDWARE RUBBER BUTTONS ===
    // ARP
    addHwButton(kFpX + 25, 182, 28, 34, "Arp Pattern", [this]
    {
        const int next = (getParamInt(VirusParams::arpPattern) + 1) % 7;
        setParamPlain(VirusParams::arpPattern, static_cast<float>(next));
        setParamPlain(VirusParams::arpOn, 1.0f);
        static const char* names[7] = { "TRANCE 16", "TECH ACID", "ROLL BASS", "TRANCE GATE", "UP", "DOWN", "UP/DOWN" };
        showLcdTemp("ARP PATTERN", static_cast<float>(next) / 6.0f, names[next]);
    });
    addHwButton(kFpX + 57, 182, 28, 34, "Arp On/Off", [this]
    {
        const bool next = !getParamBool(VirusParams::arpOn);
        setParamPlain(VirusParams::arpOn, next ? 1.0f : 0.0f);
        showLcdTemp("ARPEGGIATOR", next ? 1.0f : 0.0f, next ? "ON" : "OFF");
    });

    // MATRIX
    addHwButton(kFpX + 127, 88, 28, 34, "Audition Trance Chord", [this]
    {
        proc.requestAudition();
        showLcdTemp("AUDITION TRANCE", 0.9f, "F MIN");
    });
    addHwButton(kFpX + 159, 88, 28, 34, "Random Trance Patch", [this]
    {
        proc.randomizeTrancePatch();
        syncDynamicKnobsFromParams();
        showLcdTemp("RANDOM TRANCE", 0.85f, "PATCH");
    });
    addHwButton(kFpX + 114, 184, 28, 34, "Mod Matrix Slot", [this]
    {
        selectedSlot = (selectedSlot + 1) % 6;
        showLcdTemp("MOD MATRIX SLOT", static_cast<float>(selectedSlot + 1) / 6.0f, "SLOT " + juce::String(selectedSlot + 1));
    });

    // MODULATORS
    addHwButton(kFpX + 224, 86, 26, 34, "Select LFO 1/2/3", [this]
    {
        selectedLfo = (selectedLfo + 1) % 3;
        showLcdTemp("MODULATOR LFO", static_cast<float>(selectedLfo + 1) / 3.0f, "LFO " + juce::String(selectedLfo + 1));
    });
    addHwButton(kFpX + 254, 86, 26, 34, "LFO Env Mode", [this]
    {
        const float next = getParamFloat(VirusParams::lfoRate) > 0.5f ? 0.25f : 0.72f;
        setParamPlain(VirusParams::lfoRate, next);
        showLcdTemp("LFO SPEED MODE", next, next > 0.5f ? "FAST" : "SYNC");
    });
    addHwButton(kFpX + 298, 86, 26, 34, "LFO Wave Shape", [this]
    {
        const int next = (getParamInt(VirusParams::lfoWave) + 1) % 5;
        setParamPlain(VirusParams::lfoWave, static_cast<float>(next));
        static const char* wNames[5] = { "SINE", "TRI", "SAW", "SQUARE", "S&H" };
        showLcdTemp("LFO WAVEFORM", static_cast<float>(next) / 4.0f, wNames[next]);
    });
    addHwButton(kFpX + 228, 174, 28, 34, "LFO 1 Target", [this]
    {
        const int next = (getParamInt(VirusParams::lfo1Dest) + 1) % 5;
        setParamPlain(VirusParams::lfo1Dest, static_cast<float>(next));
        static const char* dNames[5] = { "OSC 1", "OSC 2/3", "PW", "RESO", "FILT GAIN" };
        showLcdTemp("LFO 1 TARGET", static_cast<float>(next) / 4.0f, dNames[next]);
    });
    addHwButton(kFpX + 324, 174, 28, 34, "LFO 2 Target", [this]
    {
        const int next = (getParamInt(VirusParams::lfo2Dest) + 1) % 5;
        setParamPlain(VirusParams::lfo2Dest, static_cast<float>(next));
        static const char* dNames[5] = { "CUTOFF 1", "CUTOFF 2", "SHAPE", "FM AMT", "PAN" };
        showLcdTemp("LFO 2 TARGET", static_cast<float>(next) / 4.0f, dNames[next]);
    });
    addHwButton(kFpX + 422, 174, 28, 34, "Select LFO 3", [this]
    {
        selectedLfo = 2;
        showLcdTemp("LFO 3 SELECTED", 1.0f, "VIBRATO");
    });

    // OSCILLATORS
    addHwButton(kFpX + 478, 178, 28, 34, "Select Osc", [this]
    {
        selectedOsc = (selectedOsc + 1) % 3;
        showLcdTemp("OSCILLATOR", static_cast<float>(selectedOsc + 1) / 3.0f, "OSC " + juce::String(selectedOsc + 1));
    });
    addHwButton(kFpX + 510, 178, 28, 34, "Toggle HyperSaw / Classic", [this]
    {
        const int next = (getParamInt(VirusParams::oscMode) == 0) ? 1 : 0;
        setParamPlain(VirusParams::oscMode, static_cast<float>(next));
        showLcdTemp("OSC ENGINE", next == 0 ? 1.0f : 0.4f, next == 0 ? "HYPERSAW 7V" : "CLASSIC VA");
    });
    addHwButton(kFpX + 542, 178, 28, 34, "OSC 3 On/Off", [this]
    {
        const bool next = !getParamBool(VirusParams::osc3On);
        setParamPlain(VirusParams::osc3On, next ? 1.0f : 0.0f);
        showLcdTemp("OSCILLATOR 3", next ? 1.0f : 0.0f, next ? "ON" : "OFF");
    });
    addHwButton(kFpX + 634, 178, 28, 34, "Mono / Poly Mode", [this]
    {
        const bool next = !getParamBool(VirusParams::mono);
        setParamPlain(VirusParams::mono, next ? 1.0f : 0.0f);
        showLcdTemp("VOICE MODE", next ? 1.0f : 0.5f, next ? "MONO LEGATO" : "POLY 12-V");
    });
    addHwButton(kFpX + 666, 178, 28, 34, "Hard Sync (Shift: Panic)", [this]
    {
        if (shiftHeld)
        {
            proc.requestPanic();
            showLcdTemp("MIDI PANIC", 0.0f, "ALL OFF");
        }
        else
        {
            const bool next = !getParamBool(VirusParams::sync);
            setParamPlain(VirusParams::sync, next ? 1.0f : 0.0f);
            showLcdTemp("OSC HARD SYNC", next ? 1.0f : 0.0f, next ? "ON" : "OFF");
        }
    });

    // FILTERS
    addHwButton(kFpX + 974, 178, 28, 34, "Analog Saturation Mode", [this]
    {
        const int next = (getParamInt(VirusParams::filterMode) == 4) ? 0 : 4;
        setParamPlain(VirusParams::filterMode, static_cast<float>(next));
        showLcdTemp("FILTER DRIVE", next == 4 ? 1.0f : 0.4f, next == 4 ? "ANALOG AF" : "CLEAN LP");
    });
    addHwButton(kFpX + 1006, 178, 28, 34, "Filter 1 On/Off", [this]
    {
        const bool next = !getParamBool(VirusParams::filt1On);
        setParamPlain(VirusParams::filt1On, next ? 1.0f : 0.0f);
        showLcdTemp("FILTER 1", next ? 1.0f : 0.0f, next ? "ACTIVE" : "BYPASS");
    });
    addHwButton(kFpX + 1087, 178, 28, 34, "Filter Mode LP/HP/BP/BS/AF", [this]
    {
        const int next = (getParamInt(VirusParams::filterMode) + 1) % 5;
        setParamPlain(VirusParams::filterMode, static_cast<float>(next));
        static const char* mNames[5] = { "LOWPASS 24", "HIGHPASS", "BANDPASS", "NOTCH BS", "ANALOG AF" };
        showLcdTemp("FILTER MODE", static_cast<float>(next + 1) / 5.0f, mNames[next]);
    });
    addHwButton(kFpX + 1146, 178, 28, 34, "Filter 2 On/Off", [this]
    {
        const bool next = !getParamBool(VirusParams::filt2On);
        setParamPlain(VirusParams::filt2On, next ? 1.0f : 0.0f);
        showLcdTemp("FILTER 2", next ? 1.0f : 0.0f, next ? "ACTIVE" : "BYPASS");
    });
    addHwButton(kFpX + 1178, 178, 28, 34, "Filter Balance Toggle", [this]
    {
        const float next = getParamFloat(VirusParams::filterBalance) < 0.4f ? 0.5f : 0.2f;
        setParamPlain(VirusParams::filterBalance, next);
        showLcdTemp("FILTER ROUTING", next, next >= 0.4f ? "DUAL SPLIT" : "SERIAL");
    });

    // EFFECTS ROW 1
    addHwButton(kFpX + 28, 304, 28, 34, "Select Delay / Reverb / EQ", [this]
    {
        selectedFx1 = (selectedFx1 + 1) % 5;
        syncDynamicKnobsFromParams();
        static const char* n[5] = { "DELAY", "REVERB", "LOW EQ", "MID EQ", "HIGH EQ" };
        showLcdTemp("FX 1 EDIT", static_cast<float>(selectedFx1 + 1) / 5.0f, n[selectedFx1]);
    });
    addHwButton(kFpX + 60, 304, 28, 34, "Bypass/Enable FX 1", [this]
    {
        if (selectedFx1 == 0)
        {
            const bool next = !getParamBool(VirusParams::delayOn);
            setParamPlain(VirusParams::delayOn, next ? 1.0f : 0.0f);
            showLcdTemp("STEREO DELAY", next ? 1.0f : 0.0f, next ? "ON" : "OFF");
        }
        else if (selectedFx1 == 1)
        {
            const bool next = !getParamBool(VirusParams::reverbOn);
            setParamPlain(VirusParams::reverbOn, next ? 1.0f : 0.0f);
            showLcdTemp("TRANCE REVERB", next ? 1.0f : 0.0f, next ? "ON" : "OFF");
        }
        else
        {
            setParamPlain(VirusParams::eqLow, 0.5f);
            setParamPlain(VirusParams::eqMid, 0.5f);
            setParamPlain(VirusParams::eqHigh, 0.5f);
            syncDynamicKnobsFromParams();
            showLcdTemp("3-BAND EQ", 0.5f, "FLAT");
        }
    });

    // EFFECTS ROW 2
    addHwButton(kFpX + 28, 406, 28, 34, "Select Dist / Chorus / Phaser", [this]
    {
        selectedFx2 = (selectedFx2 + 1) % 5;
        syncDynamicKnobsFromParams();
        static const char* n[5] = { "DISTORTION", "CHARACTER", "CHORUS", "PHASER", "OTHERS" };
        showLcdTemp("FX 2 EDIT", static_cast<float>(selectedFx2 + 1) / 5.0f, n[selectedFx2]);
    });
    addHwButton(kFpX + 60, 406, 28, 34, "Bypass/Enable FX 2", [this]
    {
        if (selectedFx2 == 2)
        {
            const bool next = !getParamBool(VirusParams::chorusOn);
            setParamPlain(VirusParams::chorusOn, next ? 1.0f : 0.0f);
            showLcdTemp("HYPER CHORUS", next ? 1.0f : 0.0f, next ? "ON" : "OFF");
        }
        else if (selectedFx2 == 3)
        {
            const bool next = !getParamBool(VirusParams::phaserOn);
            setParamPlain(VirusParams::phaserOn, next ? 1.0f : 0.0f);
            showLcdTemp("VIRUS PHASER", next ? 1.0f : 0.0f, next ? "ON" : "OFF");
        }
        else
        {
            const bool next = !getParamBool(VirusParams::distOn);
            setParamPlain(VirusParams::distOn, next ? 1.0f : 0.0f);
            showLcdTemp("DISTORTION", next ? 1.0f : 0.0f, next ? "ON" : "OFF");
        }
    });

    // TRANSPOSE OCTAVE - / +
    addHwButton(kFpX + 308, 408, 28, 34, "Octave Down", [this]
    {
        const int next = std::max(-2, getParamInt(VirusParams::octaveShift) - 1);
        setParamPlain(VirusParams::octaveShift, static_cast<float>(next));
        showLcdTemp("TRANSPOSE", static_cast<float>(next + 2) / 4.0f, (next >= 0 ? "+" : "") + juce::String(next) + " OCT");
    });
    addHwButton(kFpX + 340, 408, 28, 34, "Octave Up", [this]
    {
        const int next = std::min(2, getParamInt(VirusParams::octaveShift) + 1);
        setParamPlain(VirusParams::octaveShift, static_cast<float>(next));
        showLcdTemp("TRANSPOSE", static_cast<float>(next + 2) / 4.0f, (next >= 0 ? "+" : "") + juce::String(next) + " OCT");
    });

    // LEFT OF LCD NAVIGATION
    addHwButton(kFpX + 402, 260, 29, 30, "Exit to Patch View", [this] { lcdTempTicksRemaining = 0; canvas->repaint(); });
    addHwButton(kFpX + 434, 260, 29, 30, "Tap Tempo BPM", [this]
    {
        const double now = juce::Time::getMillisecondCounterHiRes();
        tapTimesMs.erase(std::remove_if(tapTimesMs.begin(), tapTimesMs.end(), [now](double t) { return now - t > 2000.0; }), tapTimesMs.end());
        tapTimesMs.push_back(now);
        if (tapTimesMs.size() >= 2)
        {
            double sum = 0.0;
            for (size_t i = 1; i < tapTimesMs.size(); ++i) sum += (tapTimesMs[i] - tapTimesMs[i - 1]);
            const float bpm = std::clamp(static_cast<float>(60000.0 / (sum / static_cast<double>(tapTimesMs.size() - 1))), 100.0f, 175.0f);
            proc.setManualBpm(bpm);
        }
        showLcdTemp("TEMPO SYNC", (proc.getHostBpm() - 100.0f) / 75.0f, juce::String(juce::roundToInt(proc.getHostBpm())) + " BPM");
    });
    addHwButton(kFpX + 402, 316, 29, 30, "Preset Menu", [this] { openPresetMenu(); });
    addHwButton(kFpX + 434, 316, 29, 30, "Engine Info", [this] { showLcdTemp("VIRUS TI2 VST3", 1.0f, "64-BIT DSP"); });
    addHwButton(kFpX + 402, 372, 29, 30, "Random Trance Patch", [this]
    {
        proc.randomizeTrancePatch();
        syncDynamicKnobsFromParams();
        showLcdTemp("RANDOM TRANCE", 0.9f, "GENERATED");
    });
    addHwButton(kFpX + 434, 372, 29, 30, "Reload Current Preset", [this]
    {
        proc.loadPreset(proc.getCurrentProgram());
        syncDynamicKnobsFromParams();
        showLcdTemp("UNDO / RELOAD", 0.5f, "RESTORED");
    });
    addHwButton(kFpX + 402, 428, 29, 30, "Shift", [this]
    {
        shiftHeld = !shiftHeld;
        showLcdTemp("SHIFT MODE", shiftHeld ? 1.0f : 0.0f, shiftHeld ? "ON" : "OFF");
    });
    addHwButton(kFpX + 434, 428, 29, 30, "Audition Chord / Search Presets", [this]
    {
        if (shiftHeld) openPresetMenu();
        else { proc.requestAudition(); showLcdTemp("AUDITION CHORD", 0.9f, "F MIN"); }
    });

    // RIGHT OF LCD NAVIGATION
    addHwButton(kFpX + 722, 270, 29, 28, "Previous Preset", [this] { proc.loadPreset(proc.getCurrentProgram() - 1); syncDynamicKnobsFromParams(); canvas->repaint(); });
    addHwButton(kFpX + 754, 270, 29, 28, "Next Preset",     [this] { proc.loadPreset(proc.getCurrentProgram() + 1); syncDynamicKnobsFromParams(); canvas->repaint(); });
    addHwButton(kFpX + 722, 316, 29, 30, "Multi View",      [this] { multiView = true;  showLcdTemp("MULTI MODE", 1.0f, "TRANCE"); });
    addHwButton(kFpX + 754, 316, 29, 30, "Single View",     [this] { multiView = false; showLcdTemp("SINGLE MODE", 0.5f, "SOLO"); });
    addHwButton(kFpX + 722, 382, 29, 30, "Preset -",        [this] { proc.loadPreset(proc.getCurrentProgram() - 1); syncDynamicKnobsFromParams(); canvas->repaint(); });
    addHwButton(kFpX + 754, 382, 29, 30, "Preset +",        [this] { proc.loadPreset(proc.getCurrentProgram() + 1); syncDynamicKnobsFromParams(); canvas->repaint(); });
    addHwButton(kFpX + 722, 428, 29, 30, "Value - (Prev Preset)", [this] { proc.loadPreset(proc.getCurrentProgram() - 1); syncDynamicKnobsFromParams(); canvas->repaint(); });
    addHwButton(kFpX + 754, 428, 29, 30, "Value + (Next Preset)", [this] { proc.loadPreset(proc.getCurrentProgram() + 1); syncDynamicKnobsFromParams(); canvas->repaint(); });

    syncDynamicKnobsFromParams();

    // Resizable with exact 1356:506 hardware aspect ratio!
    setResizable(true, true);
    getConstrainer()->setFixedAspectRatio(static_cast<double>(kBaseW) / static_cast<double>(kBaseH));
    setResizeLimits(820, 306, 1620, 604);
    setSize(1160, 433);

    startTimerHz(30);
}

VirusTI2AudioProcessorEditor::~VirusTI2AudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel(nullptr);
}

juce::Slider* VirusTI2AudioProcessorEditor::addAttachedKnob(const char* paramId, int cx, int cy, int size,
                                                            const juce::String& lcdLabel,
                                                            bool isLarge, bool isSmall, bool bipolar, bool hideMinMax,
                                                            const juce::String& minTxt, const juce::String& maxTxt)
{
    auto s = std::make_unique<juce::Slider>();
    s->setSliderStyle(juce::Slider::RotaryVerticalDrag);
    s->setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    s->setRotaryParameters(juce::MathConstants<float>::pi * 1.25f, juce::MathConstants<float>::pi * 2.75f, true);
    juce::ignoreUnused(size);
    const int boxW = isLarge ? 74 : (isSmall ? 54 : 66);
    const int boxH = isLarge ? 72 : (isSmall ? 54 : 64);
    s->setBounds(cx - boxW / 2, cy - boxH / 2, boxW, boxH);
    s->getProperties().set("large", isLarge);
    s->getProperties().set("small", isSmall);
    s->getProperties().set("bipolar", bipolar);
    s->getProperties().set("hideMinMax", hideMinMax);
    s->getProperties().set("minTxt", minTxt);
    s->getProperties().set("maxTxt", maxTxt);

    auto* raw = s.get();
    raw->onValueChange = [this, raw, lcdLabel, paramId]()
    {
        if (raw->isMouseButtonDown())
        {
            const float norm = static_cast<float>(raw->valueToProportionOfLength(raw->getValue()));
            juce::String valStr = juce::String(juce::roundToInt(norm * 127.0f));
            if (juce::String(paramId) == VirusParams::cutoff1)
                valStr = juce::String(juce::roundToInt(VirusDsp::cutoffNormToHz(norm))) + " Hz";
            else if (juce::String(paramId) == VirusParams::oscSemitone)
            {
                const int st = juce::roundToInt(raw->getValue());
                valStr = (st > 0 ? "+" : "") + juce::String(st) + " st";
            }
            showLcdTemp(lcdLabel, norm, valStr);
        }
    };

    canvas->addAndMakeVisible(*s);
    auto attach = std::make_unique<SliderAttach>(proc.apvts, paramId, *s);
    attachedSliders.push_back(std::move(s));
    sliderAttachments.push_back(std::move(attach));
    return raw;
}

std::unique_ptr<juce::Slider> VirusTI2AudioProcessorEditor::makeDynamicKnob(int cx, int cy, int size, bool isSmall,
                                                                            bool hideMinMax,
                                                                            std::function<void(float)> onChange)
{
    juce::ignoreUnused(size);
    auto s = std::make_unique<juce::Slider>();
    s->setSliderStyle(juce::Slider::RotaryVerticalDrag);
    s->setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    s->setRange(0.0, 1.0, 0.001);
    s->setRotaryParameters(juce::MathConstants<float>::pi * 1.25f, juce::MathConstants<float>::pi * 2.75f, true);
    const int boxW = isSmall ? 54 : 66;
    const int boxH = isSmall ? 54 : 64;
    s->setBounds(cx - boxW / 2, cy - boxH / 2, boxW, boxH);
    s->getProperties().set("small", isSmall);
    s->getProperties().set("hideMinMax", hideMinMax);

    auto* raw = s.get();
    raw->onValueChange = [raw, onChange]()
    {
        if (raw->isMouseButtonDown())
            onChange(static_cast<float>(raw->getValue()));
    };
    canvas->addAndMakeVisible(*s);
    return s;
}

void VirusTI2AudioProcessorEditor::addHwButton(int x, int y, int w, int h, const juce::String& tooltip, std::function<void()> onClick)
{
    auto b = std::make_unique<juce::TextButton>();
    b->setBounds(x, y, w, h);
    b->setTooltip(tooltip);
    b->onClick = [this, onClick]()
    {
        onClick();
        canvas->repaint();
    };
    canvas->addAndMakeVisible(*b);
    hwButtons.push_back(std::move(b));
}

void VirusTI2AudioProcessorEditor::syncDynamicKnobsFromParams()
{
    const char* fx1Ids[5] = { VirusParams::delaySend, VirusParams::reverbSend, VirusParams::eqLow, VirusParams::eqMid, VirusParams::eqHigh };
    if (fxSendKnob)     fxSendKnob->setValue(getParamFloat(fx1Ids[selectedFx1]), juce::dontSendNotification);
    if (fxTimeKnob)     fxTimeKnob->setValue(getParamFloat(selectedFx1 == 1 ? VirusParams::reverbTime : VirusParams::delayTime), juce::dontSendNotification);
    if (fxFeedbackKnob) fxFeedbackKnob->setValue(getParamFloat(selectedFx1 == 1 ? VirusParams::reverbDamp : VirusParams::delayFeedback), juce::dontSendNotification);

    if (fxTypeMixKnob)
    {
        const char* id = (selectedFx2 == 2) ? VirusParams::chorusMix : ((selectedFx2 == 3) ? VirusParams::phaserMix : VirusParams::distMix);
        fxTypeMixKnob->setValue(getParamFloat(id), juce::dontSendNotification);
    }
    if (fxIntensityKnob)
    {
        const char* id = (selectedFx2 == 2) ? VirusParams::chorusIntensity : ((selectedFx2 == 3) ? VirusParams::phaserIntensity : VirusParams::distIntensity);
        fxIntensityKnob->setValue(getParamFloat(id), juce::dontSendNotification);
    }

    if (val1Knob) val1Knob->setValue(getParamFloat(VirusParams::cutoff1), juce::dontSendNotification);
    if (val2Knob) val2Knob->setValue(getParamFloat(VirusParams::distMix), juce::dontSendNotification);
    if (val3Knob)
    {
        const float frac = static_cast<float>(proc.getCurrentProgram()) / static_cast<float>(std::max(1, proc.getNumPrograms() - 1));
        val3Knob->setValue(frac, juce::dontSendNotification);
    }
}

void VirusTI2AudioProcessorEditor::showLcdTemp(const juce::String& label, float norm01, const juce::String& formatted)
{
    lcdTempLabel = label;
    lcdTempNorm  = std::clamp(norm01, 0.0f, 1.0f);
    lcdTempValue = formatted;
    lcdTempTicksRemaining = 48; // ~1.6s at 30Hz
    canvas->repaint();
}

void VirusTI2AudioProcessorEditor::openPresetMenu()
{
    juce::PopupMenu menu;
    juce::PopupMenu kearneyMenu, alyFilaMenu, forbesMenu;
    juce::PopupMenu techMenu, upliftingMenu, bassMenu, arpPadMenu;

    const auto& presets = getVirusPresets();
    const int cur = proc.getCurrentProgram();

    for (int i = 0; i < static_cast<int>(presets.size()); ++i)
    {
        const auto& pr = presets[static_cast<size_t>(i)];
        const juce::String cat(pr.category);
        const juce::String label = juce::String(pr.bank) + "  " + pr.name + "  [" + cat + "]";

        if (i == 0)
        {
            menu.addItem(i + 1, label, true, i == cur);
            menu.addSeparator();
        }
        else if (cat.containsIgnoreCase("Kearney"))
        {
            kearneyMenu.addItem(i + 1, label, true, i == cur);
        }
        else if (cat.containsIgnoreCase("Aly & Fila"))
        {
            alyFilaMenu.addItem(i + 1, label, true, i == cur);
        }
        else if (cat.containsIgnoreCase("Forbes"))
        {
            forbesMenu.addItem(i + 1, label, true, i == cur);
        }
        else if (cat.containsIgnoreCase("Bass"))
        {
            bassMenu.addItem(i + 1, label, true, i == cur);
        }
        else if (cat.containsIgnoreCase("Tech") || cat.containsIgnoreCase("Psy") || cat.containsIgnoreCase("Stab"))
        {
            techMenu.addItem(i + 1, label, true, i == cur);
        }
        else if (cat.containsIgnoreCase("Arp") || cat.containsIgnoreCase("Pad"))
        {
            arpPadMenu.addItem(i + 1, label, true, i == cur);
        }
        else
        {
            upliftingMenu.addItem(i + 1, label, true, i == cur);
        }
    }

    menu.addSubMenu("RAM-B: Bryan Kearney Tech Trance (" + juce::String(kearneyMenu.getNumItems()) + ")", kearneyMenu);
    menu.addSubMenu("RAM-B: Aly & Fila Plucks & Leads (" + juce::String(alyFilaMenu.getNumItems()) + ")", alyFilaMenu);
    menu.addSubMenu("RAM-B: David Forbes Complete Bank (" + juce::String(forbesMenu.getNumItems()) + ")", forbesMenu);
    menu.addSeparator();
    menu.addSubMenu("RAM-A: Tech Trance & Acid (" + juce::String(techMenu.getNumItems()) + ")", techMenu);
    menu.addSubMenu("RAM-A: Uplifting Leads & Plucks (" + juce::String(upliftingMenu.getNumItems()) + ")", upliftingMenu);
    menu.addSubMenu("RAM-A: Trance & Tech Basslines (" + juce::String(bassMenu.getNumItems()) + ")", bassMenu);
    menu.addSubMenu("RAM-A: Arpeggiators, Gates & Pads (" + juce::String(arpPadMenu.getNumItems()) + ")", arpPadMenu);

    menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(canvas.get()),
        [this](int chosen)
        {
            if (chosen > 0)
            {
                proc.loadPreset(chosen - 1);
                syncDynamicKnobsFromParams();
                canvas->repaint();
            }
        });
}

float VirusTI2AudioProcessorEditor::getParamFloat(const char* id) const noexcept
{
    if (auto* v = proc.apvts.getRawParameterValue(id)) return v->load();
    return 0.0f;
}

int VirusTI2AudioProcessorEditor::getParamInt(const char* id) const noexcept
{
    return static_cast<int>(std::lround(getParamFloat(id)));
}

bool VirusTI2AudioProcessorEditor::getParamBool(const char* id) const noexcept
{
    return getParamFloat(id) >= 0.5f;
}

void VirusTI2AudioProcessorEditor::setParamPlain(const char* id, float plainVal)
{
    if (auto* param = proc.apvts.getParameter(id))
        param->setValueNotifyingHost(param->convertTo0to1(plainVal));
}

void VirusTI2AudioProcessorEditor::timerCallback()
{
    if (lcdTempTicksRemaining > 0)
        --lcdTempTicksRemaining;

    // Keep dynamic FX/Soft knobs synced if Ableton automates parameters
    if (!fxSendKnob->isMouseButtonDown() && !val1Knob->isMouseButtonDown() && !val2Knob->isMouseButtonDown() && !val3Knob->isMouseButtonDown())
        syncDynamicKnobsFromParams();

    canvas->repaint();
}

void VirusTI2AudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff141517));
}

void VirusTI2AudioProcessorEditor::resized()
{
    const float sx = static_cast<float>(getWidth())  / static_cast<float>(kBaseW);
    const float sy = static_cast<float>(getHeight()) / static_cast<float>(kBaseH);
    canvas->setTransform(juce::AffineTransform::scale(sx, sy));
}
