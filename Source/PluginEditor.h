#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "VirusFaceplateLookAndFeel.h"
#include <memory>
#include <vector>

class VirusTI2AudioProcessorEditor : public juce::AudioProcessorEditor,
                                     private juce::Timer
{
public:
    explicit VirusTI2AudioProcessorEditor(VirusTI2AudioProcessor&);
    ~VirusTI2AudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    static constexpr int kBaseW = 1356;
    static constexpr int kBaseH = 506;

    class FaceplateCanvas : public juce::Component
    {
    public:
        explicit FaceplateCanvas(VirusTI2AudioProcessorEditor& ownerRef);
        void paint(juce::Graphics& g) override;
        void mouseDown(const juce::MouseEvent& e) override;

    private:
        VirusTI2AudioProcessorEditor& owner;
        void drawRackEars(juce::Graphics& g);
        void drawTopHeader(juce::Graphics& g);
        void drawPanelsAndLabels(juce::Graphics& g);
        void drawAllLeds(juce::Graphics& g);
        void drawLcdScreen(juce::Graphics& g);
        void drawVirusMixerEmblem(juce::Graphics& g, float cx, float cy);
    };

    VirusTI2AudioProcessor& proc;
    VirusHardwareLookAndFeel lnf;
    std::unique_ptr<FaceplateCanvas> canvas;

    // Owned APVTS-attached knobs
    using SliderAttach = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::vector<std::unique_ptr<juce::Slider>> attachedSliders;
    std::vector<std::unique_ptr<SliderAttach>> sliderAttachments;

    // Dynamic FX & Soft Value knobs (re-routed based on active FX row / preset)
    std::unique_ptr<juce::Slider> fxSendKnob, fxTimeKnob, fxFeedbackKnob;
    std::unique_ptr<juce::Slider> fxTypeMixKnob, fxIntensityKnob;
    std::unique_ptr<juce::Slider> val1Knob, val2Knob, val3Knob;

    // Hardware buttons
    std::vector<std::unique_ptr<juce::TextButton>> hwButtons;

    // UI local selectors (matching hardware front-panel state)
    int selectedLfo   = 0;
    int selectedOsc   = 0;
    int selectedSlot  = 0;
    int selectedFx1   = 0; // 0:Delay, 1:Reverb, 2:LowEQ, 3:MidEQ, 4:HighEQ
    int selectedFx2   = 0; // 0:Dist, 1:Char, 2:Chorus, 3:Phaser, 4:Others
    bool shiftHeld    = false;
    bool multiView    = false;
    std::vector<double> tapTimesMs;

    // LCD temporary readout overlay
    juce::String lcdTempLabel;
    juce::String lcdTempValue;
    float lcdTempNorm = 0.0f;
    int lcdTempTicksRemaining = 0;

    juce::Rectangle<int> lcdClickRect { 526, 260, 236, 98 };

    juce::Slider* addAttachedKnob(const char* paramId, int cx, int cy, int size,
                                  const juce::String& lcdLabel,
                                  bool isLarge = false, bool isSmall = false,
                                  bool bipolar = false, bool hideMinMax = false,
                                  const juce::String& minTxt = "0", const juce::String& maxTxt = "12");

    std::unique_ptr<juce::Slider> makeDynamicKnob(int cx, int cy, int size, bool isSmall,
                                                  bool hideMinMax,
                                                  std::function<void(float)> onChange);

    void addHwButton(int x, int y, int w, int h, const juce::String& tooltip, std::function<void()> onClick);

    void syncDynamicKnobsFromParams();
    void showLcdTemp(const juce::String& label, float norm01, const juce::String& formatted);
    void openPresetMenu();

    float getParamFloat(const char* id) const noexcept;
    int   getParamInt(const char* id) const noexcept;
    bool  getParamBool(const char* id) const noexcept;
    void  setParamPlain(const char* id, float plainVal);

    void timerCallback() override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VirusTI2AudioProcessorEditor)
};
