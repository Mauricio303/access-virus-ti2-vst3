#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <array>
#include <vector>

namespace VirusParams
{
    inline constexpr const char* masterVolume  = "masterVolume";

    // Oscillators
    inline constexpr const char* oscMode       = "oscMode";       // 0: HyperSaw, 1: Classic
    inline constexpr const char* oscShape      = "oscShape";      // 0..1
    inline constexpr const char* oscWavePW     = "oscWavePW";     // 0..1
    inline constexpr const char* oscSemitone   = "oscSemitone";   // -24..+24
    inline constexpr const char* oscDetune     = "oscDetune";     // 0..1
    inline constexpr const char* osc3On        = "osc3On";        // bool
    inline constexpr const char* mono          = "mono";          // bool
    inline constexpr const char* sync          = "sync";          // bool
    inline constexpr const char* fmAmount      = "fmAmount";      // 0..1
    inline constexpr const char* portamento    = "portamento";    // 0..1

    // Mixer
    inline constexpr const char* oscBalance    = "oscBalance";    // 0..1
    inline constexpr const char* subVolume     = "subVolume";     // 0..1
    inline constexpr const char* oscVolume     = "oscVolume";     // 0..1
    inline constexpr const char* noiseVolume   = "noiseVolume";   // 0..1

    // Filters
    inline constexpr const char* cutoff1       = "cutoff1";       // 0..1
    inline constexpr const char* resonance     = "resonance";     // 0..1
    inline constexpr const char* envAmount     = "envAmount";     // 0..1
    inline constexpr const char* filterBalance = "filterBalance"; // 0..1
    inline constexpr const char* cutoff2       = "cutoff2";       // 0..1
    inline constexpr const char* filterMode    = "filterMode";    // 0:LP, 1:HP, 2:BP, 3:BS, 4:AF
    inline constexpr const char* filt1On       = "filt1On";       // bool
    inline constexpr const char* filt2On       = "filt2On";       // bool

    // Envelopes
    inline constexpr const char* fEnvA         = "fEnvA";
    inline constexpr const char* fEnvD         = "fEnvD";
    inline constexpr const char* fEnvS         = "fEnvS";
    inline constexpr const char* fEnvR         = "fEnvR";
    inline constexpr const char* aEnvA         = "aEnvA";
    inline constexpr const char* aEnvD         = "aEnvD";
    inline constexpr const char* aEnvS         = "aEnvS";
    inline constexpr const char* aEnvR         = "aEnvR";

    // Modulators
    inline constexpr const char* lfoRate       = "lfoRate";
    inline constexpr const char* lfoWave       = "lfoWave";       // 0:Sin, 1:Tri, 2:Saw, 3:Sqr, 4:S&H
    inline constexpr const char* lfo1Dest      = "lfo1Dest";      // 0..4
    inline constexpr const char* lfo2Dest      = "lfo2Dest";      // 0..4

    // Effects
    inline constexpr const char* delayOn       = "delayOn";
    inline constexpr const char* delaySend     = "delaySend";
    inline constexpr const char* delayTime     = "delayTime";
    inline constexpr const char* delayFeedback = "delayFeedback";
    inline constexpr const char* reverbOn      = "reverbOn";
    inline constexpr const char* reverbSend    = "reverbSend";
    inline constexpr const char* reverbTime    = "reverbTime";
    inline constexpr const char* reverbDamp    = "reverbDamp";
    inline constexpr const char* eqLow         = "eqLow";
    inline constexpr const char* eqMid         = "eqMid";
    inline constexpr const char* eqHigh        = "eqHigh";
    inline constexpr const char* distOn        = "distOn";
    inline constexpr const char* distMix       = "distMix";
    inline constexpr const char* distIntensity = "distIntensity";
    inline constexpr const char* chorusOn      = "chorusOn";
    inline constexpr const char* chorusMix     = "chorusMix";
    inline constexpr const char* chorusIntensity = "chorusIntensity";
    inline constexpr const char* phaserOn      = "phaserOn";
    inline constexpr const char* phaserMix     = "phaserMix";
    inline constexpr const char* phaserIntensity = "phaserIntensity";

    // Arp & Transpose
    inline constexpr const char* arpOn         = "arpOn";
    inline constexpr const char* arpPattern    = "arpPattern";    // 0..6
    inline constexpr const char* octaveShift   = "octaveShift";   // -2..+2
}

struct VirusPresetData
{
    const char* bank;
    const char* name;
    const char* category;
    const char* soft1;
    const char* soft2;
    const char* soft3;

    float masterVolume;
    int   oscMode;       // 0=HyperSaw, 1=Classic
    float oscShape;
    float oscWavePW;
    int   oscSemitone;
    float oscDetune;
    bool  osc3On;
    bool  mono;
    bool  sync;
    float fmAmount;
    float portamento;

    float oscBalance;
    float subVolume;
    float oscVolume;
    float noiseVolume;

    float cutoff1;
    float resonance;
    float envAmount;
    float filterBalance;
    float cutoff2;
    int   filterMode;    // 0=LP, 1=HP, 2=BP, 3=BS, 4=AF
    bool  filt1On;
    bool  filt2On;

    float fEnvA, fEnvD, fEnvS, fEnvR;
    float aEnvA, aEnvD, aEnvS, aEnvR;

    float lfoRate;
    int   lfoWave;
    int   lfo1Dest;
    int   lfo2Dest;

    bool  delayOn;
    float delaySend, delayTime, delayFeedback;
    bool  reverbOn;
    float reverbSend, reverbTime, reverbDamp;
    float eqLow, eqMid, eqHigh;
    bool  distOn;
    float distMix, distIntensity;
    bool  chorusOn;
    float chorusMix, chorusIntensity;
    bool  phaserOn;
    float phaserMix, phaserIntensity;

    bool  arpOn;
    int   arpPattern;
};

inline const std::vector<VirusPresetData>& getVirusPresets()
{
    static const std::vector<VirusPresetData> presets = {
        // 0: Exact hardware photo LCD match — driving Tech Trance Arp
        { "RAM-A 57", "HardwearBC", "Arpeggiator", "Elevate", "Hype", "Phaser",
          0.84f, 0, 0.14f, 0.42f, 0, 0.56f, true, true, false, 0.18f, 0.08f,
          0.52f, 0.55f, 0.82f, 0.14f,
          0.62f, 0.46f, 0.68f, 0.28f, 0.64f, 0, true, true,
          0.01f, 0.28f, 0.18f, 0.25f, 0.005f, 0.32f, 0.72f, 0.22f,
          0.48f, 3, 2, 0,
          true, 0.42f, 0.50f, 0.46f, true, 0.34f, 0.58f, 0.45f, 0.58f, 0.54f, 0.64f,
          true, 0.44f, 0.52f, true, 0.42f, 0.52f, true, 0.36f, 0.48f,
          true, 0 },

        // 1: Massive Uplifting Trance HyperSaw Lead
        { "RAM-A 01", "HyperSaw Anthem", "Trance Lead", "HyperSaw", "Air", "Cathedral",
          0.86f, 0, 0.08f, 0.25f, 0, 0.78f, true, false, false, 0.04f, 0.05f,
          0.50f, 0.32f, 0.86f, 0.16f,
          0.82f, 0.22f, 0.45f, 0.22f, 0.78f, 0, true, true,
          0.01f, 0.48f, 0.55f, 0.45f, 0.01f, 0.42f, 0.88f, 0.48f,
          0.32f, 0, 1, 4,
          true, 0.46f, 0.50f, 0.52f, true, 0.56f, 0.78f, 0.35f, 0.46f, 0.56f, 0.74f,
          true, 0.22f, 0.30f, true, 0.58f, 0.55f, false, 0.0f, 0.20f,
          false, 0 },

        // 2: Peak-Time Tech Acid 303
        { "RAM-A 02", "Tech Acid 303", "Tech Acid", "Squelch", "Drive", "Glide",
          0.86f, 1, 0.26f, 0.52f, 0, 0.16f, false, true, false, 0.14f, 0.36f,
          0.35f, 0.42f, 0.88f, 0.05f,
          0.34f, 0.82f, 0.88f, 0.15f, 0.55f, 4, true, false,
          0.004f, 0.24f, 0.12f, 0.18f, 0.004f, 0.30f, 0.68f, 0.14f,
          0.55f, 2, 3, 0,
          true, 0.38f, 0.50f, 0.48f, true, 0.24f, 0.46f, 0.55f, 0.62f, 0.68f, 0.62f,
          true, 0.76f, 0.82f, false, 0.0f, 0.20f, true, 0.22f, 0.40f,
          false, 1 },

        // 3: Tight Rolling Trance Sub Bass 140
        { "RAM-A 03", "Rolling Sub 140", "Trance Bass", "Punch", "SubWt", "Snap",
          0.88f, 1, 0.06f, 0.15f, -12, 0.12f, false, true, false, 0.06f, 0.03f,
          0.40f, 0.86f, 0.90f, 0.04f,
          0.24f, 0.26f, 0.74f, 0.0f, 0.50f, 0, true, false,
          0.002f, 0.15f, 0.06f, 0.08f, 0.002f, 0.18f, 0.58f, 0.07f,
          0.25f, 0, 2, 0,
          false, 0.0f, 0.35f, 0.20f, false, 0.0f, 0.20f, 0.70f, 0.76f, 0.44f, 0.54f,
          true, 0.32f, 0.38f, false, 0.0f, 0.15f, false, 0.0f, 0.15f,
          true, 2 },

        // 4: Euphoric Trance Pluck
        { "RAM-A 04", "Euphoric Pluck", "Trance Pluck", "Attack", "Sparkle", "PingPng",
          0.84f, 0, 0.10f, 0.32f, 0, 0.64f, true, false, false, 0.05f, 0.02f,
          0.52f, 0.20f, 0.84f, 0.22f,
          0.26f, 0.28f, 0.82f, 0.25f, 0.68f, 0, true, true,
          0.002f, 0.21f, 0.04f, 0.26f, 0.002f, 0.28f, 0.05f, 0.34f,
          0.38f, 0, 1, 4,
          true, 0.56f, 0.50f, 0.58f, true, 0.58f, 0.76f, 0.32f, 0.42f, 0.54f, 0.74f,
          false, 0.12f, 0.20f, true, 0.52f, 0.48f, false, 0.0f, 0.20f,
          false, 3 },

        // 5: Dark Tech Trance Rave Hoover
        { "RAM-A 05", "Rave Hoover TI", "Tech Trance", "Hoover", "Detune", "Fury",
          0.84f, 0, 0.68f, 0.66f, -12, 0.90f, true, true, true, 0.34f, 0.44f,
          0.55f, 0.65f, 0.88f, 0.12f,
          0.72f, 0.44f, 0.56f, 0.35f, 0.58f, 0, true, true,
          0.02f, 0.45f, 0.62f, 0.32f, 0.008f, 0.40f, 0.86f, 0.28f,
          0.64f, 1, 2, 0,
          true, 0.36f, 0.50f, 0.42f, true, 0.44f, 0.66f, 0.48f, 0.62f, 0.66f, 0.64f,
          true, 0.64f, 0.72f, true, 0.66f, 0.70f, false, 0.0f, 0.30f,
          false, 1 },

        // 6: Kearnage Tech Trance FM Screech
        { "RAM-A 06", "Kearnage Screech", "Tech Trance", "FM Bite", "Sync", "Laser",
          0.82f, 1, 0.38f, 0.72f, 12, 0.68f, true, true, true, 0.74f, 0.38f,
          0.62f, 0.25f, 0.86f, 0.18f,
          0.66f, 0.72f, 0.78f, 0.42f, 0.74f, 2, true, true,
          0.006f, 0.32f, 0.38f, 0.25f, 0.005f, 0.34f, 0.78f, 0.22f,
          0.72f, 2, 1, 3,
          true, 0.48f, 0.50f, 0.55f, true, 0.48f, 0.72f, 0.38f, 0.38f, 0.72f, 0.76f,
          true, 0.82f, 0.88f, true, 0.35f, 0.44f, true, 0.48f, 0.62f,
          false, 1 },

        // 7: Heavenly Uplifting Trance Pad
        { "RAM-A 07", "Uplifting Pad TI", "Trance Pad", "Lush", "Chorus", "Heaven",
          0.82f, 0, 0.22f, 0.48f, 0, 0.72f, true, false, false, 0.02f, 0.10f,
          0.50f, 0.30f, 0.78f, 0.12f,
          0.46f, 0.24f, 0.42f, 0.30f, 0.62f, 0, true, true,
          0.55f, 0.68f, 0.65f, 0.76f, 0.48f, 0.62f, 0.88f, 0.78f,
          0.18f, 0, 2, 0,
          true, 0.38f, 0.62f, 0.46f, true, 0.76f, 0.90f, 0.28f, 0.44f, 0.50f, 0.68f,
          false, 0.0f, 0.10f, true, 0.78f, 0.68f, true, 0.28f, 0.35f,
          false, 0 },

        // 8: Psy-Tech Metallic FM Zap
        { "RAM-A 08", "Psy-Tech FM Zap", "Psy-Tech", "FM Depth", "Reso", "Sweep",
          0.84f, 1, 0.45f, 0.30f, 7, 0.34f, false, true, true, 0.88f, 0.18f,
          0.58f, 0.34f, 0.86f, 0.10f,
          0.42f, 0.78f, 0.90f, 0.20f, 0.66f, 2, true, true,
          0.002f, 0.17f, 0.08f, 0.15f, 0.002f, 0.20f, 0.32f, 0.16f,
          0.82f, 4, 1, 0,
          true, 0.52f, 0.36f, 0.62f, true, 0.32f, 0.52f, 0.42f, 0.46f, 0.70f, 0.72f,
          true, 0.62f, 0.70f, false, 0.0f, 0.20f, true, 0.56f, 0.66f,
          true, 1 },

        // 9: Dark Acid Tech Bass
        { "RAM-A 09", "Dark Acid Bass", "Tech Bass", "Growl", "Overdrv", "Sub",
          0.86f, 1, 0.18f, 0.62f, -12, 0.28f, true, true, false, 0.24f, 0.12f,
          0.48f, 0.78f, 0.90f, 0.06f,
          0.28f, 0.64f, 0.78f, 0.10f, 0.44f, 4, true, false,
          0.003f, 0.22f, 0.16f, 0.12f, 0.003f, 0.26f, 0.72f, 0.10f,
          0.45f, 2, 2, 0,
          false, 0.12f, 0.50f, 0.25f, false, 0.08f, 0.30f, 0.65f, 0.74f, 0.64f, 0.58f,
          true, 0.68f, 0.74f, false, 0.0f, 0.20f, false, 0.0f, 0.20f,
          true, 2 },

        // 10: Gated 16th Trance Supersaw
        { "RAM-A 10", "Gated Supersaw", "Arpeggiator", "Gate 16", "Width", "Hall",
          0.84f, 0, 0.06f, 0.36f, 0, 0.82f, true, false, false, 0.04f, 0.02f,
          0.50f, 0.28f, 0.86f, 0.18f,
          0.74f, 0.28f, 0.52f, 0.25f, 0.76f, 0, true, true,
          0.004f, 0.16f, 0.30f, 0.20f, 0.004f, 0.18f, 0.65f, 0.18f,
          0.60f, 3, 4, 4,
          true, 0.46f, 0.50f, 0.52f, true, 0.56f, 0.76f, 0.34f, 0.44f, 0.56f, 0.74f,
          true, 0.20f, 0.26f, true, 0.64f, 0.58f, false, 0.0f, 0.20f,
          true, 3 },

        // 11: Mainstage Trance Brass
        { "RAM-A 11", "Mainstage Brass", "Trance Lead", "BigRoom", "Bite", "Space",
          0.85f, 0, 0.12f, 0.20f, 0, 0.68f, true, false, false, 0.08f, 0.08f,
          0.50f, 0.56f, 0.88f, 0.10f,
          0.52f, 0.32f, 0.72f, 0.20f, 0.64f, 0, true, true,
          0.055f, 0.46f, 0.60f, 0.38f, 0.032f, 0.42f, 0.88f, 0.36f,
          0.28f, 0, 1, 0,
          true, 0.34f, 0.50f, 0.42f, true, 0.52f, 0.74f, 0.40f, 0.62f, 0.58f, 0.66f,
          true, 0.38f, 0.44f, true, 0.50f, 0.48f, false, 0.0f, 0.20f,
          false, 0 },

        // 12: Dreamstate Octave Arp
        { "RAM-A 12", "Dreamstate Arp", "Arpeggiator", "Octave", "Shimmer", "Delay",
          0.84f, 0, 0.24f, 0.48f, 12, 0.58f, true, false, false, 0.10f, 0.02f,
          0.52f, 0.14f, 0.82f, 0.20f,
          0.38f, 0.38f, 0.76f, 0.30f, 0.72f, 0, true, true,
          0.002f, 0.22f, 0.10f, 0.28f, 0.002f, 0.26f, 0.18f, 0.36f,
          0.42f, 1, 2, 4,
          true, 0.62f, 0.50f, 0.64f, true, 0.64f, 0.82f, 0.28f, 0.38f, 0.54f, 0.78f,
          false, 0.10f, 0.20f, true, 0.58f, 0.52f, false, 0.0f, 0.20f,
          true, 0 },

        // 13: Subculture Fifth Rave Stab
        { "RAM-A 13", "Subculture Stab", "Tech Stab", "Minor5", "Punch", "Club",
          0.86f, 0, 0.28f, 0.40f, 7, 0.48f, true, false, false, 0.22f, 0.04f,
          0.54f, 0.44f, 0.88f, 0.16f,
          0.32f, 0.52f, 0.86f, 0.28f, 0.62f, 0, true, true,
          0.002f, 0.19f, 0.06f, 0.20f, 0.002f, 0.24f, 0.08f, 0.24f,
          0.36f, 0, 1, 0,
          true, 0.46f, 0.50f, 0.50f, true, 0.48f, 0.68f, 0.44f, 0.56f, 0.66f, 0.68f,
          true, 0.52f, 0.58f, true, 0.44f, 0.42f, false, 0.0f, 0.20f,
          false, 1 },

        // 14: Industrial Reese Bass
        { "RAM-A 14", "Industrial Reez", "Tech Bass", "Reese", "Phaser", "Dark",
          0.85f, 0, 0.14f, 0.54f, -12, 0.84f, true, true, false, 0.16f, 0.32f,
          0.52f, 0.72f, 0.88f, 0.08f,
          0.44f, 0.42f, 0.38f, 0.26f, 0.52f, 0, true, true,
          0.14f, 0.55f, 0.54f, 0.42f, 0.06f, 0.50f, 0.90f, 0.38f,
          0.22f, 0, 2, 0,
          false, 0.15f, 0.50f, 0.30f, true, 0.26f, 0.58f, 0.56f, 0.74f, 0.62f, 0.52f,
          true, 0.58f, 0.64f, true, 0.46f, 0.48f, true, 0.58f, 0.64f,
          false, 2 },

        // 15: Cryo Crystal Bell Pluck
        { "RAM-A 15", "Cryo Bell Pluck", "Trance Pluck", "Crystal", "FM Bell", "Tail",
          0.82f, 1, 0.82f, 0.34f, 19, 0.30f, false, false, false, 0.64f, 0.02f,
          0.54f, 0.08f, 0.80f, 0.12f,
          0.56f, 0.30f, 0.64f, 0.32f, 0.78f, 1, true, true,
          0.002f, 0.36f, 0.14f, 0.55f, 0.002f, 0.42f, 0.08f, 0.64f,
          0.30f, 0, 1, 4,
          true, 0.58f, 0.50f, 0.60f, true, 0.72f, 0.88f, 0.22f, 0.32f, 0.52f, 0.82f,
          false, 0.0f, 0.10f, true, 0.54f, 0.46f, false, 0.0f, 0.20f,
          false, 0 },

        // 16: Peaktime Laser Tech Lead
        { "RAM-A 16", "Peaktime Laser", "Tech Trance", "Laser", "Reso", "Drive",
          0.84f, 1, 0.48f, 0.58f, 12, 0.42f, true, true, true, 0.58f, 0.28f,
          0.58f, 0.36f, 0.86f, 0.16f,
          0.54f, 0.78f, 0.88f, 0.34f, 0.70f, 4, true, true,
          0.002f, 0.24f, 0.22f, 0.22f, 0.003f, 0.28f, 0.68f, 0.20f,
          0.68f, 2, 0, 0,
          true, 0.48f, 0.50f, 0.54f, true, 0.44f, 0.68f, 0.40f, 0.46f, 0.70f, 0.74f,
          true, 0.74f, 0.80f, true, 0.30f, 0.36f, true, 0.38f, 0.52f,
          false, 1 },

        // 17: Solaris Formant Choir Pad
        { "RAM-A 17", "Solaris Choir", "Trance Pad", "Formant", "Wide", "Ether",
          0.82f, 0, 0.56f, 0.62f, 0, 0.66f, true, false, false, 0.08f, 0.14f,
          0.52f, 0.24f, 0.78f, 0.24f,
          0.48f, 0.56f, 0.34f, 0.48f, 0.68f, 2, true, true,
          0.62f, 0.72f, 0.68f, 0.80f, 0.56f, 0.68f, 0.90f, 0.82f,
          0.20f, 0, 2, 1,
          true, 0.44f, 0.62f, 0.52f, true, 0.82f, 0.92f, 0.26f, 0.40f, 0.62f, 0.70f,
          false, 0.0f, 0.12f, true, 0.80f, 0.72f, true, 0.32f, 0.40f,
          false, 0 },

        // 18: Acid Squelch 16th Arp
        { "RAM-A 18", "Acid Squelch Arp", "Tech Acid", "Acid16", "Reso", "Drive",
          0.85f, 1, 0.20f, 0.58f, 0, 0.22f, false, true, false, 0.18f, 0.24f,
          0.42f, 0.52f, 0.88f, 0.06f,
          0.30f, 0.84f, 0.88f, 0.16f, 0.58f, 4, true, false,
          0.002f, 0.18f, 0.10f, 0.14f, 0.002f, 0.22f, 0.56f, 0.12f,
          0.52f, 1, 3, 0,
          true, 0.44f, 0.50f, 0.54f, true, 0.28f, 0.50f, 0.52f, 0.62f, 0.70f, 0.66f,
          true, 0.78f, 0.84f, false, 0.0f, 0.20f, true, 0.26f, 0.44f,
          true, 1 },

        // 19: Berlin 142 BPM Rave Lead
        { "RAM-A 19", "Berlin Rave 142", "Tech Trance", "5thLead", "Rave", "Huge",
          0.85f, 0, 0.14f, 0.38f, 7, 0.78f, true, true, false, 0.26f, 0.20f,
          0.54f, 0.50f, 0.88f, 0.14f,
          0.70f, 0.40f, 0.64f, 0.28f, 0.68f, 0, true, true,
          0.006f, 0.32f, 0.44f, 0.30f, 0.005f, 0.34f, 0.82f, 0.28f,
          0.44f, 0, 1, 0,
          true, 0.46f, 0.50f, 0.50f, true, 0.54f, 0.76f, 0.38f, 0.56f, 0.64f, 0.72f,
          true, 0.56f, 0.62f, true, 0.56f, 0.56f, false, 0.0f, 0.20f,
          false, 1 },

        // 20: ASOT Anthem Supersaw
        { "RAM-A 20", "ASOT Anthem Saw", "Uplifting Lead", "Supersaw", "Warmth", "Epic",
          0.86f, 0, 0.05f, 0.20f, 0, 0.86f, true, false, false, 0.03f, 0.05f,
          0.50f, 0.40f, 0.88f, 0.20f,
          0.88f, 0.18f, 0.38f, 0.22f, 0.82f, 0, true, true,
          0.008f, 0.44f, 0.68f, 0.42f, 0.008f, 0.40f, 0.90f, 0.46f,
          0.34f, 0, 1, 4,
          true, 0.48f, 0.50f, 0.54f, true, 0.62f, 0.82f, 0.30f, 0.50f, 0.54f, 0.78f,
          true, 0.24f, 0.32f, true, 0.68f, 0.62f, false, 0.0f, 0.20f,
          false, 0 },

        // ================= 15 NEW MODERN TECH TRANCE PRESETS (RAM-A 21..35) =================

        // 21: Maddix Techno-Trance Warehouse Saw
        { "RAM-A 21", "Maddix Techno Saw", "Tech Trance", "RaveSaw", "Bite", "Club",
          0.86f, 0, 0.10f, 0.35f, 0, 0.74f, true, true, false, 0.22f, 0.18f,
          0.52f, 0.58f, 0.90f, 0.12f,
          0.68f, 0.48f, 0.72f, 0.24f, 0.66f, 4, true, true,
          0.004f, 0.26f, 0.34f, 0.22f, 0.004f, 0.28f, 0.76f, 0.20f,
          0.46f, 2, 1, 0,
          true, 0.44f, 0.50f, 0.48f, true, 0.44f, 0.68f, 0.44f, 0.58f, 0.68f, 0.74f,
          true, 0.66f, 0.74f, true, 0.48f, 0.50f, false, 0.0f, 0.20f,
          false, 1 },

        // 22: Atkinson Screaming Acid 142
        { "RAM-A 22", "Atkinson Acid 142", "Tech Acid", "Acid303", "Scream", "Drive",
          0.85f, 1, 0.22f, 0.60f, 0, 0.18f, false, true, false, 0.20f, 0.40f,
          0.38f, 0.46f, 0.90f, 0.05f,
          0.28f, 0.88f, 0.92f, 0.14f, 0.56f, 4, true, false,
          0.003f, 0.22f, 0.10f, 0.16f, 0.003f, 0.28f, 0.66f, 0.14f,
          0.58f, 2, 3, 0,
          true, 0.42f, 0.50f, 0.52f, true, 0.28f, 0.52f, 0.50f, 0.60f, 0.74f, 0.68f,
          true, 0.84f, 0.90f, false, 0.0f, 0.20f, true, 0.28f, 0.48f,
          false, 1 },

        // 23: Kearney Rolling Sub Drive
        { "RAM-A 23", "Kearney Sub Drive", "Tech Bass", "Sub140", "Drive", "Tight",
          0.88f, 1, 0.08f, 0.22f, -12, 0.16f, false, true, false, 0.10f, 0.03f,
          0.42f, 0.90f, 0.92f, 0.04f,
          0.22f, 0.36f, 0.80f, 0.0f, 0.48f, 4, true, false,
          0.002f, 0.14f, 0.05f, 0.07f, 0.002f, 0.17f, 0.56f, 0.06f,
          0.30f, 0, 2, 0,
          false, 0.0f, 0.35f, 0.20f, false, 0.0f, 0.20f, 0.72f, 0.80f, 0.52f, 0.58f,
          true, 0.48f, 0.56f, false, 0.0f, 0.15f, false, 0.0f, 0.15f,
          true, 2 },

        // 24: HardTech Warehouse Rave Stab
        { "RAM-A 24", "HardTech Stab", "Tech Stab", "5thStab", "Dirt", "Room",
          0.86f, 0, 0.32f, 0.48f, 7, 0.56f, true, false, false, 0.28f, 0.04f,
          0.56f, 0.42f, 0.90f, 0.18f,
          0.34f, 0.56f, 0.88f, 0.30f, 0.64f, 4, true, true,
          0.002f, 0.18f, 0.08f, 0.18f, 0.002f, 0.22f, 0.10f, 0.22f,
          0.40f, 0, 1, 0,
          true, 0.42f, 0.50f, 0.48f, true, 0.46f, 0.64f, 0.48f, 0.58f, 0.70f, 0.72f,
          true, 0.68f, 0.74f, true, 0.46f, 0.46f, false, 0.0f, 0.20f,
          false, 1 },

        // 25: Indecent Noise FM Screech
        { "RAM-A 25", "Indecent Screech", "Tech Trance", "SyncFM", "Scream", "Laser",
          0.83f, 1, 0.42f, 0.74f, 12, 0.62f, true, true, true, 0.82f, 0.42f,
          0.64f, 0.22f, 0.88f, 0.20f,
          0.62f, 0.76f, 0.82f, 0.44f, 0.76f, 2, true, true,
          0.005f, 0.30f, 0.36f, 0.24f, 0.004f, 0.32f, 0.76f, 0.20f,
          0.76f, 2, 1, 3,
          true, 0.50f, 0.50f, 0.56f, true, 0.50f, 0.74f, 0.36f, 0.36f, 0.74f, 0.78f,
          true, 0.86f, 0.92f, true, 0.36f, 0.44f, true, 0.52f, 0.64f,
          false, 1 },

        // 26: CyberPsy Metallic FM Lead
        { "RAM-A 26", "CyberPsy Lead 140", "Psy-Tech", "PsyFM", "S&H", "PingPng",
          0.84f, 1, 0.50f, 0.34f, 7, 0.38f, false, true, true, 0.90f, 0.16f,
          0.60f, 0.30f, 0.86f, 0.12f,
          0.44f, 0.80f, 0.88f, 0.24f, 0.68f, 2, true, true,
          0.002f, 0.19f, 0.12f, 0.16f, 0.002f, 0.22f, 0.44f, 0.16f,
          0.86f, 4, 1, 0,
          true, 0.54f, 0.36f, 0.64f, true, 0.34f, 0.54f, 0.40f, 0.44f, 0.72f, 0.74f,
          true, 0.68f, 0.76f, false, 0.0f, 0.20f, true, 0.58f, 0.68f,
          true, 1 },

        // 27: Bunker 16th Acid Arp
        { "RAM-A 27", "Bunker Acid Arp", "Tech Acid", "Arp16", "Reso", "Tube",
          0.85f, 1, 0.16f, 0.64f, 0, 0.24f, false, true, false, 0.22f, 0.20f,
          0.44f, 0.56f, 0.88f, 0.06f,
          0.26f, 0.86f, 0.90f, 0.16f, 0.56f, 4, true, false,
          0.002f, 0.16f, 0.08f, 0.13f, 0.002f, 0.20f, 0.52f, 0.11f,
          0.54f, 1, 3, 0,
          true, 0.46f, 0.50f, 0.56f, true, 0.30f, 0.52f, 0.50f, 0.64f, 0.72f, 0.68f,
          true, 0.80f, 0.86f, false, 0.0f, 0.20f, true, 0.30f, 0.46f,
          true, 1 },

        // 28: Distorted Hoover X (Dark Peak-Time)
        { "RAM-A 28", "Distorted Hoover", "Tech Trance", "Hoover", "Glide", "Crush",
          0.84f, 0, 0.72f, 0.70f, -12, 0.94f, true, true, true, 0.38f, 0.52f,
          0.56f, 0.68f, 0.90f, 0.14f,
          0.74f, 0.48f, 0.58f, 0.38f, 0.60f, 4, true, true,
          0.018f, 0.44f, 0.64f, 0.30f, 0.006f, 0.38f, 0.86f, 0.26f,
          0.68f, 1, 2, 0,
          true, 0.38f, 0.50f, 0.44f, true, 0.46f, 0.68f, 0.46f, 0.64f, 0.68f, 0.66f,
          true, 0.74f, 0.82f, true, 0.72f, 0.74f, false, 0.0f, 0.30f,
          false, 1 },

        // 29: Warehouse Alarm Siren Synth
        { "RAM-A 29", "Warehouse Alarm", "Tech Trance", "Siren", "Phaser", "Sync",
          0.82f, 1, 0.46f, 0.62f, 19, 0.54f, true, true, true, 0.78f, 0.64f,
          0.62f, 0.18f, 0.86f, 0.22f,
          0.60f, 0.72f, 0.68f, 0.46f, 0.72f, 2, true, true,
          0.08f, 0.52f, 0.58f, 0.40f, 0.02f, 0.46f, 0.84f, 0.38f,
          0.74f, 0, 0, 3,
          true, 0.56f, 0.50f, 0.64f, true, 0.62f, 0.80f, 0.36f, 0.36f, 0.72f, 0.76f,
          true, 0.76f, 0.84f, true, 0.42f, 0.54f, true, 0.68f, 0.76f,
          false, 1 },

        // 30: Offbeat Hard/Tech Bass
        { "RAM-A 30", "Offbeat Tech Bass", "Tech Bass", "Reverse", "Sub", "Punch",
          0.88f, 0, 0.12f, 0.28f, -12, 0.34f, true, true, false, 0.12f, 0.04f,
          0.46f, 0.88f, 0.92f, 0.06f,
          0.32f, 0.42f, 0.74f, 0.12f, 0.52f, 4, true, false,
          0.038f, 0.20f, 0.18f, 0.10f, 0.028f, 0.22f, 0.72f, 0.08f,
          0.34f, 0, 2, 0,
          false, 0.0f, 0.35f, 0.20f, false, 0.0f, 0.20f, 0.70f, 0.82f, 0.58f, 0.62f,
          true, 0.54f, 0.62f, false, 0.0f, 0.15f, false, 0.0f, 0.15f,
          false, 2 },

        // 31: Dark Acid Tech Pluck
        { "RAM-A 31", "Dark Acid Pluck", "Tech Pluck", "Snap", "Acid", "Echo",
          0.85f, 0, 0.24f, 0.50f, 0, 0.52f, true, false, false, 0.24f, 0.03f,
          0.52f, 0.30f, 0.86f, 0.18f,
          0.22f, 0.64f, 0.88f, 0.26f, 0.64f, 4, true, true,
          0.002f, 0.17f, 0.04f, 0.20f, 0.002f, 0.24f, 0.06f, 0.26f,
          0.44f, 1, 3, 0,
          true, 0.52f, 0.50f, 0.56f, true, 0.44f, 0.68f, 0.42f, 0.50f, 0.66f, 0.72f,
          true, 0.58f, 0.66f, true, 0.38f, 0.42f, true, 0.24f, 0.42f,
          false, 1 },

        // 32: Rave Chord 16th Gate
        { "RAM-A 32", "Rave Chord Gate", "Tech Arp", "Gate16", "Overdrv", "Wide",
          0.85f, 0, 0.14f, 0.42f, 7, 0.80f, true, false, false, 0.16f, 0.02f,
          0.54f, 0.34f, 0.88f, 0.16f,
          0.66f, 0.42f, 0.60f, 0.28f, 0.72f, 4, true, true,
          0.003f, 0.15f, 0.26f, 0.18f, 0.003f, 0.17f, 0.62f, 0.16f,
          0.62f, 3, 4, 4,
          true, 0.46f, 0.50f, 0.50f, true, 0.52f, 0.72f, 0.38f, 0.48f, 0.64f, 0.74f,
          true, 0.54f, 0.62f, true, 0.62f, 0.58f, false, 0.0f, 0.20f,
          true, 3 },

        // 33: Acid Reese Breakdown Bass
        { "RAM-A 33", "Acid Reese Break", "Tech Bass", "Reese", "Swell", "Phaser",
          0.85f, 0, 0.18f, 0.58f, -12, 0.88f, true, true, false, 0.20f, 0.38f,
          0.54f, 0.76f, 0.88f, 0.08f,
          0.38f, 0.58f, 0.46f, 0.28f, 0.54f, 4, true, true,
          0.18f, 0.58f, 0.56f, 0.46f, 0.08f, 0.52f, 0.90f, 0.42f,
          0.26f, 0, 2, 0,
          false, 0.14f, 0.50f, 0.32f, true, 0.30f, 0.62f, 0.54f, 0.76f, 0.64f, 0.54f,
          true, 0.66f, 0.72f, true, 0.50f, 0.52f, true, 0.64f, 0.70f,
          false, 2 },

        // 34: Laser Zap Peak-Time Lead
        { "RAM-A 34", "Laser Zap Lead", "Tech Trance", "ZapFM", "Cut", "Delay",
          0.84f, 1, 0.40f, 0.54f, 12, 0.46f, true, true, true, 0.66f, 0.24f,
          0.58f, 0.32f, 0.88f, 0.16f,
          0.50f, 0.74f, 0.90f, 0.32f, 0.72f, 4, true, true,
          0.002f, 0.20f, 0.18f, 0.20f, 0.002f, 0.26f, 0.64f, 0.18f,
          0.70f, 2, 0, 0,
          true, 0.50f, 0.50f, 0.56f, true, 0.42f, 0.66f, 0.40f, 0.44f, 0.72f, 0.76f,
          true, 0.74f, 0.80f, true, 0.34f, 0.38f, true, 0.42f, 0.54f,
          false, 1 },

        // 35: Nocturnal Tech Tension Pad
        { "RAM-A 35", "Nocturnal TechPad", "Tech Pad", "DarkBP", "Motion", "Abyss",
          0.82f, 0, 0.44f, 0.64f, 0, 0.78f, true, false, false, 0.18f, 0.16f,
          0.54f, 0.34f, 0.80f, 0.24f,
          0.36f, 0.62f, 0.42f, 0.46f, 0.58f, 2, true, true,
          0.66f, 0.76f, 0.66f, 0.82f, 0.58f, 0.70f, 0.90f, 0.84f,
          0.16f, 0, 2, 0,
          true, 0.48f, 0.62f, 0.58f, true, 0.80f, 0.92f, 0.36f, 0.52f, 0.58f, 0.62f,
          true, 0.36f, 0.44f, true, 0.72f, 0.66f, true, 0.62f, 0.68f,
          false, 0 },

        // ================= 15 NEW MODERN UPLIFTING TRANCE PRESETS (RAM-A 36..50) =================

        // 36: Aly & Fila Shimmering HyperSaw
        { "RAM-A 36", "Aly & Fila Saw", "Uplifting Lead", "Hyper7", "AirTop", "Cathedr",
          0.86f, 0, 0.04f, 0.22f, 0, 0.88f, true, false, false, 0.03f, 0.05f,
          0.50f, 0.34f, 0.88f, 0.22f,
          0.90f, 0.16f, 0.36f, 0.24f, 0.84f, 0, true, true,
          0.008f, 0.46f, 0.66f, 0.46f, 0.008f, 0.42f, 0.90f, 0.50f,
          0.32f, 0, 1, 4,
          true, 0.50f, 0.50f, 0.56f, true, 0.68f, 0.86f, 0.26f, 0.46f, 0.56f, 0.82f,
          true, 0.20f, 0.28f, true, 0.72f, 0.64f, false, 0.0f, 0.20f,
          false, 0 },

        // 37: FSOE Euphoric Supersaw Pluck
        { "RAM-A 37", "FSOE Euphoric Plk", "Uplifting Pluck", "AirSnap", "Detune", "Hall",
          0.84f, 0, 0.08f, 0.30f, 0, 0.72f, true, false, false, 0.04f, 0.02f,
          0.52f, 0.18f, 0.84f, 0.26f,
          0.24f, 0.26f, 0.84f, 0.26f, 0.72f, 0, true, true,
          0.002f, 0.20f, 0.04f, 0.28f, 0.002f, 0.26f, 0.04f, 0.36f,
          0.36f, 0, 1, 4,
          true, 0.58f, 0.50f, 0.62f, true, 0.66f, 0.82f, 0.28f, 0.40f, 0.54f, 0.78f,
          false, 0.10f, 0.18f, true, 0.58f, 0.52f, false, 0.0f, 0.20f,
          false, 0 },

        // 38: Coldharbour Rolling Bass 138
        { "RAM-A 38", "Coldharbour Bass", "Trance Bass", "WarmSub", "Roll16", "Clean",
          0.88f, 1, 0.05f, 0.16f, -12, 0.10f, false, true, false, 0.04f, 0.03f,
          0.38f, 0.88f, 0.90f, 0.03f,
          0.26f, 0.24f, 0.72f, 0.0f, 0.50f, 0, true, false,
          0.002f, 0.16f, 0.08f, 0.09f, 0.002f, 0.19f, 0.60f, 0.08f,
          0.22f, 0, 2, 0,
          false, 0.0f, 0.35f, 0.20f, false, 0.0f, 0.20f, 0.70f, 0.78f, 0.46f, 0.56f,
          true, 0.26f, 0.32f, false, 0.0f, 0.15f, false, 0.0f, 0.15f,
          true, 2 },

        // 39: Angelica Emotional Uplifting Strings
        { "RAM-A 39", "Angelica Strings", "Uplifting Pad", "Strings", "Chorus", "Heaven",
          0.82f, 0, 0.16f, 0.44f, 0, 0.76f, true, false, false, 0.02f, 0.10f,
          0.50f, 0.26f, 0.78f, 0.14f,
          0.54f, 0.20f, 0.38f, 0.30f, 0.68f, 0, true, true,
          0.52f, 0.66f, 0.70f, 0.78f, 0.46f, 0.60f, 0.90f, 0.80f,
          0.18f, 0, 2, 4,
          true, 0.42f, 0.62f, 0.50f, true, 0.80f, 0.92f, 0.24f, 0.42f, 0.52f, 0.74f,
          false, 0.0f, 0.10f, true, 0.82f, 0.72f, false, 0.0f, 0.20f,
          false, 0 },

        // 40: Euphoria 138 Octave Arp
        { "RAM-A 40", "Euphoria Arp 138", "Uplifting Arp", "OctArp", "Sparkle", "PingPng",
          0.84f, 0, 0.18f, 0.42f, 12, 0.64f, true, false, false, 0.06f, 0.02f,
          0.52f, 0.12f, 0.84f, 0.22f,
          0.34f, 0.34f, 0.80f, 0.28f, 0.74f, 0, true, true,
          0.002f, 0.20f, 0.08f, 0.28f, 0.002f, 0.24f, 0.14f, 0.36f,
          0.40f, 1, 2, 4,
          true, 0.64f, 0.50f, 0.66f, true, 0.68f, 0.84f, 0.26f, 0.38f, 0.54f, 0.80f,
          false, 0.08f, 0.16f, true, 0.60f, 0.54f, false, 0.0f, 0.20f,
          true, 0 },

        // 41: Ben Gold Festival Supersaw
        { "RAM-A 41", "Ben Gold Supersaw", "Uplifting Lead", "FestSaw", "Punch", "Wide",
          0.86f, 0, 0.08f, 0.28f, 0, 0.80f, true, false, false, 0.06f, 0.06f,
          0.52f, 0.44f, 0.88f, 0.18f,
          0.84f, 0.24f, 0.48f, 0.24f, 0.80f, 0, true, true,
          0.006f, 0.42f, 0.62f, 0.40f, 0.006f, 0.38f, 0.88f, 0.44f,
          0.34f, 0, 1, 4,
          true, 0.48f, 0.50f, 0.52f, true, 0.60f, 0.80f, 0.32f, 0.52f, 0.58f, 0.76f,
          true, 0.30f, 0.38f, true, 0.64f, 0.58f, false, 0.0f, 0.20f,
          false, 0 },

        // 42: Sublime Piano-Bell Trance Pluck
        { "RAM-A 42", "Sublime Piano Plk", "Uplifting Pluck", "Bright", "FM Bell", "Shimmer",
          0.84f, 1, 0.68f, 0.38f, 12, 0.36f, true, false, false, 0.42f, 0.02f,
          0.54f, 0.14f, 0.82f, 0.16f,
          0.42f, 0.26f, 0.76f, 0.30f, 0.76f, 0, true, true,
          0.002f, 0.28f, 0.08f, 0.44f, 0.002f, 0.34f, 0.06f, 0.52f,
          0.28f, 0, 1, 4,
          true, 0.56f, 0.50f, 0.58f, true, 0.70f, 0.86f, 0.24f, 0.38f, 0.54f, 0.80f,
          false, 0.0f, 0.12f, true, 0.56f, 0.48f, false, 0.0f, 0.20f,
          false, 0 },

        // 43: Skyline Formant Choir Pad
        { "RAM-A 43", "Skyline Choir Pad", "Uplifting Pad", "Choir", "Ether", "Cathedr",
          0.82f, 0, 0.52f, 0.60f, 0, 0.70f, true, false, false, 0.06f, 0.12f,
          0.52f, 0.20f, 0.78f, 0.26f,
          0.50f, 0.52f, 0.32f, 0.50f, 0.70f, 2, true, true,
          0.60f, 0.72f, 0.70f, 0.82f, 0.54f, 0.68f, 0.90f, 0.84f,
          0.18f, 0, 2, 1,
          true, 0.46f, 0.62f, 0.54f, true, 0.84f, 0.94f, 0.24f, 0.38f, 0.62f, 0.74f,
          false, 0.0f, 0.10f, true, 0.82f, 0.74f, true, 0.30f, 0.38f,
          false, 0 },

        // 44: Gated Anthem Trance Pad
        { "RAM-A 44", "Gated Anthem Pad", "Uplifting Arp", "Gate16", "Lush", "Hall",
          0.84f, 0, 0.08f, 0.34f, 0, 0.84f, true, false, false, 0.04f, 0.02f,
          0.50f, 0.26f, 0.86f, 0.20f,
          0.76f, 0.26f, 0.50f, 0.26f, 0.78f, 0, true, true,
          0.004f, 0.16f, 0.32f, 0.22f, 0.004f, 0.18f, 0.66f, 0.20f,
          0.58f, 3, 4, 4,
          true, 0.50f, 0.50f, 0.56f, true, 0.66f, 0.82f, 0.28f, 0.42f, 0.56f, 0.78f,
          true, 0.18f, 0.24f, true, 0.70f, 0.62f, false, 0.0f, 0.20f,
          true, 3 },

        // 45: Sunburst Melodic Uplifting Acid
        { "RAM-A 45", "Sunburst Acid Top", "Uplifting Acid", "Clean303", "Reso", "PingPng",
          0.84f, 1, 0.24f, 0.50f, 12, 0.16f, false, true, false, 0.10f, 0.28f,
          0.40f, 0.22f, 0.84f, 0.06f,
          0.38f, 0.76f, 0.84f, 0.20f, 0.66f, 0, true, false,
          0.003f, 0.22f, 0.14f, 0.18f, 0.003f, 0.26f, 0.64f, 0.16f,
          0.48f, 1, 3, 0,
          true, 0.52f, 0.50f, 0.58f, true, 0.48f, 0.72f, 0.36f, 0.38f, 0.64f, 0.74f,
          true, 0.44f, 0.52f, true, 0.28f, 0.36f, false, 0.0f, 0.20f,
          true, 1 },

        // 46: Luminosity Soaring Mono Lead
        { "RAM-A 46", "Luminosity Lead", "Uplifting Lead", "Legato", "Glide", "Stadium",
          0.85f, 0, 0.10f, 0.30f, 0, 0.74f, true, true, false, 0.06f, 0.30f,
          0.50f, 0.38f, 0.88f, 0.16f,
          0.80f, 0.26f, 0.46f, 0.24f, 0.78f, 0, true, true,
          0.010f, 0.42f, 0.64f, 0.42f, 0.008f, 0.40f, 0.88f, 0.44f,
          0.40f, 0, 0, 4,
          true, 0.52f, 0.50f, 0.56f, true, 0.64f, 0.84f, 0.28f, 0.48f, 0.58f, 0.78f,
          true, 0.28f, 0.36f, true, 0.62f, 0.56f, false, 0.0f, 0.20f,
          false, 0 },

        // 47: Gritty Stereo Mid-Bass Saw 138
        { "RAM-A 47", "Mid-Bass Saw 138", "Trance Bass", "MidLayer", "Wide", "Drive",
          0.86f, 0, 0.10f, 0.26f, -12, 0.62f, true, true, false, 0.10f, 0.04f,
          0.52f, 0.36f, 0.88f, 0.08f,
          0.36f, 0.34f, 0.78f, 0.20f, 0.58f, 0, true, true,
          0.002f, 0.16f, 0.10f, 0.10f, 0.002f, 0.20f, 0.62f, 0.09f,
          0.28f, 0, 2, 0,
          false, 0.0f, 0.35f, 0.20f, false, 0.06f, 0.24f, 0.68f, 0.34f, 0.68f, 0.68f,
          true, 0.48f, 0.54f, true, 0.46f, 0.46f, false, 0.0f, 0.15f,
          true, 2 },

        // 48: Celestial FM Glass Bell Arp
        { "RAM-A 48", "Celestial BellArp", "Uplifting Arp", "FMGlass", "Dream", "Echo",
          0.82f, 1, 0.84f, 0.32f, 19, 0.32f, false, false, false, 0.62f, 0.02f,
          0.54f, 0.06f, 0.80f, 0.14f,
          0.54f, 0.28f, 0.66f, 0.34f, 0.80f, 1, true, true,
          0.002f, 0.34f, 0.12f, 0.56f, 0.002f, 0.40f, 0.08f, 0.66f,
          0.28f, 0, 1, 4,
          true, 0.62f, 0.50f, 0.64f, true, 0.76f, 0.90f, 0.20f, 0.30f, 0.52f, 0.84f,
          false, 0.0f, 0.10f, true, 0.58f, 0.48f, false, 0.0f, 0.20f,
          true, 0 },

        // 49: Horizon Warm Analog Pad
        { "RAM-A 49", "Horizon Warm Pad", "Uplifting Pad", "Analog", "Warmth", "Lush",
          0.82f, 0, 0.26f, 0.50f, 0, 0.68f, true, false, false, 0.02f, 0.12f,
          0.50f, 0.36f, 0.78f, 0.08f,
          0.40f, 0.24f, 0.36f, 0.26f, 0.56f, 0, true, true,
          0.58f, 0.70f, 0.68f, 0.80f, 0.52f, 0.66f, 0.90f, 0.82f,
          0.16f, 0, 2, 0,
          true, 0.40f, 0.62f, 0.48f, true, 0.78f, 0.90f, 0.32f, 0.56f, 0.50f, 0.62f,
          false, 0.0f, 0.10f, true, 0.80f, 0.70f, true, 0.26f, 0.34f,
          false, 0 },

        // 50: Pure Trance Octave Anthem Stack
        { "RAM-A 50", "Pure Trance Stack", "Uplifting Lead", "OctSaw", "Huge", "Epic",
          0.86f, 0, 0.06f, 0.24f, 12, 0.86f, true, false, false, 0.05f, 0.05f,
          0.54f, 0.46f, 0.90f, 0.22f,
          0.88f, 0.20f, 0.42f, 0.26f, 0.84f, 0, true, true,
          0.008f, 0.44f, 0.66f, 0.46f, 0.008f, 0.40f, 0.90f, 0.48f,
          0.34f, 0, 1, 4,
          true, 0.50f, 0.50f, 0.56f, true, 0.66f, 0.86f, 0.28f, 0.52f, 0.56f, 0.82f,
          true, 0.26f, 0.34f, true, 0.70f, 0.64f, false, 0.0f, 0.20f,
          false, 0 },

        // ================= BANK RAM-B: 50 SIGNATURE PRESETS (KEARNEY / ALY & FILA / DAVID FORBES) =================

        // RAM-B 01: Kearnage Acid 142 (Kearney Tech)
        { "RAM-B 01", "Kearnage Acid 142", "Kearney Tech", "Acid303", "Drive", "PingPng",
          0.86f, 1, 0.22f, 0.62f, 0, 0.20f, false, true, false, 0.22f, 0.38f,
          0.38f, 0.48f, 0.90f, 0.06f,
          0.26f, 0.88f, 0.92f, 0.14f, 0.56f, 4, true, false,
          0.002f, 0.20f, 0.10f, 0.15f, 0.002f, 0.26f, 0.64f, 0.12f,
          0.56f, 2, 3, 0,
          true, 0.44f, 0.50f, 0.54f, true, 0.28f, 0.52f, 0.48f, 0.62f, 0.76f, 0.70f,
          true, 0.86f, 0.92f, false, 0.00f, 0.20f, true, 0.28f, 0.48f,
          false, 1 },

        // RAM-B 02: Karney Rave Saw (Kearney Tech)
        { "RAM-B 02", "Karney Rave Saw", "Kearney Tech", "RaveSaw", "Glide", "Bite",
          0.86f, 0, 0.12f, 0.36f, 0, 0.78f, true, true, false, 0.26f, 0.22f,
          0.54f, 0.56f, 0.90f, 0.14f,
          0.70f, 0.48f, 0.72f, 0.26f, 0.68f, 4, true, true,
          0.004f, 0.26f, 0.38f, 0.22f, 0.004f, 0.28f, 0.78f, 0.20f,
          0.48f, 2, 1, 0,
          true, 0.46f, 0.50f, 0.50f, true, 0.46f, 0.70f, 0.42f, 0.56f, 0.70f, 0.76f,
          true, 0.70f, 0.78f, true, 0.50f, 0.52f, false, 0.00f, 0.20f,
          false, 1 },

        // RAM-B 03: Dublin Tech Bass (Kearney Bass)
        { "RAM-B 03", "Dublin Tech Bass", "Kearney Bass", "Roll140", "SubWt", "Snap",
          0.88f, 1, 0.06f, 0.18f, -12, 0.14f, false, true, false, 0.08f, 0.02f,
          0.40f, 0.92f, 0.92f, 0.04f,
          0.20f, 0.34f, 0.82f, 0.00f, 0.48f, 4, true, false,
          0.002f, 0.13f, 0.04f, 0.06f, 0.002f, 0.16f, 0.54f, 0.06f,
          0.28f, 0, 2, 0,
          false, 0.00f, 0.35f, 0.20f, false, 0.00f, 0.20f, 0.74f, 0.82f, 0.50f, 0.56f,
          true, 0.44f, 0.52f, false, 0.00f, 0.15f, false, 0.00f, 0.15f,
          true, 2 },

        // RAM-B 04: Kearney FM Ripper (Kearney Tech)
        { "RAM-B 04", "Kearney FM Ripper", "Kearney Tech", "SyncFM", "Ripper", "Phaser",
          0.83f, 1, 0.44f, 0.76f, 12, 0.64f, true, true, true, 0.86f, 0.40f,
          0.64f, 0.24f, 0.88f, 0.20f,
          0.60f, 0.78f, 0.84f, 0.44f, 0.76f, 2, true, true,
          0.004f, 0.28f, 0.34f, 0.22f, 0.004f, 0.30f, 0.76f, 0.20f,
          0.78f, 2, 1, 3,
          true, 0.52f, 0.50f, 0.58f, true, 0.48f, 0.74f, 0.36f, 0.36f, 0.76f, 0.78f,
          true, 0.88f, 0.94f, true, 0.34f, 0.44f, true, 0.54f, 0.66f,
          false, 1 },

        // RAM-B 05: Subculture Acid (Kearney Tech)
        { "RAM-B 05", "Subculture Acid", "Kearney Tech", "Acid16", "Squelch", "Tube",
          0.85f, 1, 0.18f, 0.66f, 0, 0.22f, false, true, false, 0.20f, 0.22f,
          0.42f, 0.54f, 0.88f, 0.06f,
          0.24f, 0.88f, 0.92f, 0.16f, 0.58f, 4, true, false,
          0.002f, 0.16f, 0.08f, 0.12f, 0.002f, 0.20f, 0.52f, 0.10f,
          0.54f, 1, 3, 0,
          true, 0.46f, 0.50f, 0.56f, true, 0.28f, 0.50f, 0.50f, 0.64f, 0.74f, 0.68f,
          true, 0.82f, 0.88f, false, 0.00f, 0.20f, true, 0.32f, 0.48f,
          true, 1 },

        // RAM-B 06: Kearney MidGrowl (Kearney Bass)
        { "RAM-B 06", "Kearney MidGrowl", "Kearney Bass", "MidGrwl", "Drive", "Wide",
          0.86f, 0, 0.14f, 0.34f, -12, 0.64f, true, true, false, 0.18f, 0.04f,
          0.54f, 0.42f, 0.90f, 0.08f,
          0.34f, 0.48f, 0.80f, 0.22f, 0.58f, 4, true, true,
          0.002f, 0.16f, 0.12f, 0.10f, 0.002f, 0.20f, 0.62f, 0.09f,
          0.32f, 2, 2, 0,
          false, 0.00f, 0.35f, 0.20f, false, 0.06f, 0.24f, 0.68f, 0.36f, 0.72f, 0.70f,
          true, 0.66f, 0.74f, true, 0.42f, 0.44f, false, 0.00f, 0.15f,
          true, 2 },

        // RAM-B 07: Warehouse 5thStab (Kearney Tech)
        { "RAM-B 07", "Warehouse 5thStab", "Kearney Tech", "5thStab", "Punch", "DarkRm",
          0.86f, 0, 0.30f, 0.46f, 7, 0.54f, true, false, false, 0.26f, 0.04f,
          0.56f, 0.44f, 0.90f, 0.18f,
          0.30f, 0.58f, 0.88f, 0.30f, 0.64f, 4, true, true,
          0.002f, 0.17f, 0.06f, 0.18f, 0.002f, 0.21f, 0.08f, 0.22f,
          0.38f, 0, 1, 0,
          true, 0.44f, 0.50f, 0.50f, true, 0.46f, 0.64f, 0.48f, 0.58f, 0.70f, 0.72f,
          true, 0.70f, 0.76f, true, 0.46f, 0.46f, false, 0.00f, 0.20f,
          false, 1 },

        // RAM-B 08: Kearnage PsyZap (Kearney Tech)
        { "RAM-B 08", "Kearnage PsyZap", "Kearney Tech", "PsyFM", "S&H", "Delay",
          0.84f, 1, 0.52f, 0.32f, 7, 0.36f, false, true, true, 0.92f, 0.16f,
          0.60f, 0.28f, 0.86f, 0.12f,
          0.40f, 0.82f, 0.90f, 0.24f, 0.68f, 2, true, true,
          0.002f, 0.16f, 0.08f, 0.14f, 0.002f, 0.19f, 0.36f, 0.14f,
          0.88f, 4, 1, 0,
          true, 0.54f, 0.36f, 0.64f, true, 0.34f, 0.54f, 0.40f, 0.44f, 0.74f, 0.76f,
          true, 0.70f, 0.78f, false, 0.00f, 0.20f, true, 0.58f, 0.68f,
          true, 1 },

        // RAM-B 09: Dark Hoover 142 (Kearney Tech)
        { "RAM-B 09", "Dark Hoover 142", "Kearney Tech", "Hoover", "Glide", "Fury",
          0.84f, 0, 0.74f, 0.72f, -12, 0.96f, true, true, true, 0.40f, 0.54f,
          0.56f, 0.68f, 0.90f, 0.14f,
          0.72f, 0.50f, 0.60f, 0.38f, 0.60f, 4, true, true,
          0.016f, 0.42f, 0.64f, 0.30f, 0.006f, 0.36f, 0.86f, 0.26f,
          0.70f, 1, 2, 0,
          true, 0.38f, 0.50f, 0.44f, true, 0.46f, 0.68f, 0.46f, 0.64f, 0.68f, 0.68f,
          true, 0.76f, 0.84f, true, 0.74f, 0.76f, false, 0.00f, 0.30f,
          false, 1 },

        // RAM-B 10: Karney Gate Chrd (Kearney Tech)
        { "RAM-B 10", "Karney Gate Chrd", "Kearney Tech", "Gate16", "Drive", "Wide",
          0.85f, 0, 0.14f, 0.40f, 7, 0.82f, true, false, false, 0.18f, 0.02f,
          0.54f, 0.34f, 0.88f, 0.16f,
          0.68f, 0.44f, 0.62f, 0.28f, 0.72f, 4, true, true,
          0.003f, 0.15f, 0.26f, 0.18f, 0.003f, 0.17f, 0.62f, 0.16f,
          0.64f, 3, 4, 4,
          true, 0.48f, 0.50f, 0.52f, true, 0.52f, 0.72f, 0.38f, 0.48f, 0.66f, 0.74f,
          true, 0.58f, 0.66f, true, 0.62f, 0.58f, false, 0.00f, 0.20f,
          true, 3 },

        // RAM-B 11: Tech BreakdownRz (Kearney Bass)
        { "RAM-B 11", "Tech BreakdownRz", "Kearney Bass", "Reese", "Phaser", "Deep",
          0.85f, 0, 0.16f, 0.56f, -12, 0.90f, true, true, false, 0.18f, 0.40f,
          0.54f, 0.78f, 0.88f, 0.08f,
          0.36f, 0.56f, 0.44f, 0.28f, 0.54f, 4, true, true,
          0.200f, 0.60f, 0.56f, 0.48f, 0.080f, 0.52f, 0.90f, 0.44f,
          0.24f, 0, 2, 0,
          false, 0.14f, 0.50f, 0.32f, true, 0.32f, 0.64f, 0.54f, 0.78f, 0.64f, 0.54f,
          true, 0.68f, 0.74f, true, 0.52f, 0.54f, true, 0.66f, 0.72f,
          false, 2 },

        // RAM-B 12: Kearney LaserCut (Kearney Tech)
        { "RAM-B 12", "Kearney LaserCut", "Kearney Tech", "Laser", "FM Cut", "Delay",
          0.84f, 1, 0.42f, 0.56f, 12, 0.44f, true, true, true, 0.70f, 0.26f,
          0.58f, 0.30f, 0.88f, 0.16f,
          0.52f, 0.76f, 0.90f, 0.34f, 0.74f, 4, true, true,
          0.002f, 0.20f, 0.18f, 0.20f, 0.002f, 0.26f, 0.66f, 0.18f,
          0.72f, 2, 0, 0,
          true, 0.52f, 0.50f, 0.58f, true, 0.44f, 0.68f, 0.40f, 0.44f, 0.74f, 0.78f,
          true, 0.78f, 0.84f, true, 0.34f, 0.38f, true, 0.44f, 0.56f,
          false, 1 },

        // RAM-B 13: Acid Tension Pad (Kearney Tech)
        { "RAM-B 13", "Acid Tension Pad", "Kearney Tech", "DarkBP", "Swell", "Phaser",
          0.82f, 0, 0.46f, 0.66f, 0, 0.80f, true, false, false, 0.22f, 0.16f,
          0.54f, 0.36f, 0.80f, 0.24f,
          0.34f, 0.66f, 0.44f, 0.48f, 0.58f, 2, true, true,
          0.680f, 0.76f, 0.68f, 0.84f, 0.600f, 0.70f, 0.90f, 0.86f,
          0.18f, 0, 2, 0,
          true, 0.50f, 0.62f, 0.60f, true, 0.82f, 0.92f, 0.36f, 0.52f, 0.60f, 0.62f,
          true, 0.40f, 0.48f, true, 0.72f, 0.66f, true, 0.66f, 0.72f,
          false, 0 },

        // RAM-B 14: Kearney Pluck140 (Kearney Tech)
        { "RAM-B 14", "Kearney Pluck140", "Kearney Tech", "TechPlk", "Drive", "Echo",
          0.85f, 0, 0.22f, 0.48f, 0, 0.56f, true, false, false, 0.26f, 0.03f,
          0.54f, 0.28f, 0.88f, 0.18f,
          0.20f, 0.66f, 0.90f, 0.26f, 0.66f, 4, true, true,
          0.002f, 0.16f, 0.04f, 0.18f, 0.002f, 0.22f, 0.05f, 0.24f,
          0.46f, 1, 3, 0,
          true, 0.54f, 0.50f, 0.58f, true, 0.46f, 0.68f, 0.42f, 0.50f, 0.68f, 0.74f,
          true, 0.62f, 0.70f, true, 0.40f, 0.44f, true, 0.26f, 0.42f,
          false, 1 },

        // RAM-B 15: Karney Siren FX (Kearney Tech)
        { "RAM-B 15", "Karney Siren FX", "Kearney Tech", "Siren", "Sync", "Phaser",
          0.82f, 1, 0.48f, 0.64f, 19, 0.56f, true, true, true, 0.82f, 0.68f,
          0.62f, 0.16f, 0.86f, 0.24f,
          0.58f, 0.74f, 0.70f, 0.46f, 0.74f, 2, true, true,
          0.090f, 0.54f, 0.60f, 0.42f, 0.020f, 0.46f, 0.84f, 0.40f,
          0.76f, 0, 0, 3,
          true, 0.58f, 0.50f, 0.66f, true, 0.64f, 0.82f, 0.36f, 0.36f, 0.74f, 0.78f,
          true, 0.80f, 0.86f, true, 0.44f, 0.56f, true, 0.72f, 0.78f,
          false, 1 },

        // RAM-B 16: Kearnage Anthem (Kearney Tech)
        { "RAM-B 16", "Kearnage Anthem", "Kearney Tech", "TechSaw", "Huge", "Hall",
          0.86f, 0, 0.08f, 0.30f, 0, 0.84f, true, false, false, 0.14f, 0.06f,
          0.52f, 0.46f, 0.90f, 0.18f,
          0.82f, 0.32f, 0.56f, 0.26f, 0.78f, 4, true, true,
          0.005f, 0.36f, 0.56f, 0.36f, 0.005f, 0.36f, 0.86f, 0.40f,
          0.38f, 0, 1, 4,
          true, 0.50f, 0.50f, 0.54f, true, 0.58f, 0.80f, 0.34f, 0.54f, 0.64f, 0.78f,
          true, 0.52f, 0.60f, true, 0.62f, 0.58f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 17: FSOE Sunlight Saw (Aly & Fila Lead)
        { "RAM-B 17", "FSOE Sunlight Saw", "Aly & Fila Lead", "Hyper7", "Silky", "Cathedr",
          0.86f, 0, 0.04f, 0.20f, 0, 0.90f, true, false, false, 0.02f, 0.05f,
          0.50f, 0.32f, 0.88f, 0.22f,
          0.92f, 0.15f, 0.34f, 0.24f, 0.86f, 0, true, true,
          0.008f, 0.48f, 0.68f, 0.48f, 0.008f, 0.42f, 0.90f, 0.52f,
          0.30f, 0, 1, 4,
          true, 0.52f, 0.50f, 0.58f, true, 0.70f, 0.88f, 0.24f, 0.44f, 0.54f, 0.84f,
          true, 0.18f, 0.26f, true, 0.74f, 0.66f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 18: Nubia Air Pluck (Aly & Fila Pluck)
        { "RAM-B 18", "Nubia Air Pluck", "Aly & Fila Pluck", "AirSnap", "Shimmer", "PingPng",
          0.84f, 0, 0.08f, 0.28f, 0, 0.74f, true, false, false, 0.04f, 0.02f,
          0.52f, 0.16f, 0.84f, 0.28f,
          0.22f, 0.26f, 0.86f, 0.26f, 0.74f, 0, true, true,
          0.002f, 0.19f, 0.04f, 0.28f, 0.002f, 0.25f, 0.04f, 0.38f,
          0.36f, 0, 1, 4,
          true, 0.60f, 0.50f, 0.64f, true, 0.68f, 0.84f, 0.26f, 0.38f, 0.54f, 0.80f,
          false, 0.08f, 0.16f, true, 0.60f, 0.54f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 19: Pyramid Anthem (Aly & Fila Lead)
        { "RAM-B 19", "Pyramid Anthem", "Aly & Fila Lead", "OctSaw", "Epic", "Hall",
          0.86f, 0, 0.06f, 0.24f, 12, 0.86f, true, false, false, 0.04f, 0.05f,
          0.54f, 0.42f, 0.90f, 0.20f,
          0.88f, 0.18f, 0.40f, 0.26f, 0.84f, 0, true, true,
          0.008f, 0.44f, 0.66f, 0.46f, 0.008f, 0.40f, 0.90f, 0.48f,
          0.34f, 0, 1, 4,
          true, 0.50f, 0.50f, 0.56f, true, 0.68f, 0.86f, 0.26f, 0.50f, 0.56f, 0.82f,
          true, 0.24f, 0.32f, true, 0.70f, 0.64f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 20: FSOE Crystal Plk (Aly & Fila Pluck)
        { "RAM-B 20", "FSOE Crystal Plk", "Aly & Fila Pluck", "Crystal", "FM Bell", "Dream",
          0.83f, 1, 0.72f, 0.36f, 12, 0.34f, true, false, false, 0.48f, 0.02f,
          0.54f, 0.10f, 0.82f, 0.18f,
          0.44f, 0.26f, 0.74f, 0.32f, 0.78f, 0, true, true,
          0.002f, 0.28f, 0.08f, 0.46f, 0.002f, 0.34f, 0.06f, 0.56f,
          0.28f, 0, 1, 4,
          true, 0.58f, 0.50f, 0.62f, true, 0.74f, 0.88f, 0.22f, 0.34f, 0.52f, 0.84f,
          false, 0.00f, 0.10f, true, 0.58f, 0.50f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 21: Cairo Mono Lead (Aly & Fila Lead)
        { "RAM-B 21", "Cairo Mono Lead", "Aly & Fila Lead", "Legato", "Glide", "Soar",
          0.85f, 0, 0.10f, 0.30f, 0, 0.76f, true, true, false, 0.05f, 0.32f,
          0.50f, 0.36f, 0.88f, 0.16f,
          0.82f, 0.24f, 0.46f, 0.24f, 0.80f, 0, true, true,
          0.010f, 0.44f, 0.64f, 0.44f, 0.008f, 0.40f, 0.88f, 0.46f,
          0.42f, 0, 0, 4,
          true, 0.54f, 0.50f, 0.58f, true, 0.66f, 0.84f, 0.26f, 0.46f, 0.58f, 0.80f,
          true, 0.26f, 0.34f, true, 0.64f, 0.58f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 22: Sahara Warm Plk (Aly & Fila Pluck)
        { "RAM-B 22", "Sahara Warm Plk", "Aly & Fila Pluck", "WarmLP", "Chorus", "Lush",
          0.84f, 0, 0.14f, 0.38f, 0, 0.66f, true, false, false, 0.03f, 0.02f,
          0.50f, 0.24f, 0.84f, 0.14f,
          0.20f, 0.22f, 0.74f, 0.24f, 0.62f, 0, true, true,
          0.003f, 0.24f, 0.06f, 0.32f, 0.003f, 0.30f, 0.08f, 0.42f,
          0.32f, 0, 2, 4,
          true, 0.54f, 0.50f, 0.58f, true, 0.70f, 0.86f, 0.32f, 0.52f, 0.50f, 0.68f,
          false, 0.06f, 0.12f, true, 0.68f, 0.58f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 23: FSOE FestivalSaw (Aly & Fila Lead)
        { "RAM-B 23", "FSOE FestivalSaw", "Aly & Fila Lead", "MainStg", "Drive", "Wide",
          0.86f, 0, 0.08f, 0.26f, 0, 0.82f, true, false, false, 0.06f, 0.05f,
          0.52f, 0.44f, 0.90f, 0.18f,
          0.86f, 0.22f, 0.48f, 0.24f, 0.82f, 0, true, true,
          0.006f, 0.42f, 0.62f, 0.42f, 0.006f, 0.38f, 0.88f, 0.46f,
          0.34f, 0, 1, 4,
          true, 0.48f, 0.50f, 0.54f, true, 0.62f, 0.82f, 0.30f, 0.52f, 0.58f, 0.78f,
          true, 0.30f, 0.38f, true, 0.66f, 0.60f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 24: EuphoriaBell Plk (Aly & Fila Pluck)
        { "RAM-B 24", "EuphoriaBell Plk", "Aly & Fila Pluck", "BellHP", "Sparkle", "Tail",
          0.82f, 1, 0.84f, 0.32f, 19, 0.30f, false, false, false, 0.64f, 0.02f,
          0.54f, 0.06f, 0.80f, 0.14f,
          0.56f, 0.28f, 0.64f, 0.34f, 0.80f, 1, true, true,
          0.002f, 0.34f, 0.12f, 0.58f, 0.002f, 0.40f, 0.08f, 0.68f,
          0.28f, 0, 1, 4,
          true, 0.60f, 0.50f, 0.62f, true, 0.76f, 0.90f, 0.20f, 0.30f, 0.52f, 0.84f,
          false, 0.00f, 0.10f, true, 0.58f, 0.48f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 25: Pharaoh Big Lead (Aly & Fila Lead)
        { "RAM-B 25", "Pharaoh Big Lead", "Aly & Fila Lead", "SubSaw", "Thick", "Epic",
          0.86f, 0, 0.08f, 0.22f, 0, 0.78f, true, false, false, 0.06f, 0.06f,
          0.50f, 0.56f, 0.90f, 0.16f,
          0.80f, 0.24f, 0.52f, 0.22f, 0.76f, 0, true, true,
          0.012f, 0.44f, 0.64f, 0.42f, 0.010f, 0.40f, 0.90f, 0.44f,
          0.32f, 0, 1, 4,
          true, 0.46f, 0.50f, 0.52f, true, 0.60f, 0.80f, 0.32f, 0.60f, 0.56f, 0.76f,
          true, 0.32f, 0.40f, true, 0.60f, 0.56f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 26: FSOE Snappy Plk (Aly & Fila Pluck)
        { "RAM-B 26", "FSOE Snappy Plk", "Aly & Fila Pluck", "Snap16", "Crisp", "Echo",
          0.85f, 0, 0.10f, 0.32f, 0, 0.68f, true, false, false, 0.06f, 0.02f,
          0.52f, 0.22f, 0.86f, 0.24f,
          0.22f, 0.34f, 0.88f, 0.26f, 0.72f, 0, true, true,
          0.002f, 0.15f, 0.03f, 0.22f, 0.002f, 0.20f, 0.04f, 0.28f,
          0.38f, 0, 1, 4,
          true, 0.60f, 0.50f, 0.62f, true, 0.62f, 0.80f, 0.28f, 0.42f, 0.56f, 0.80f,
          true, 0.14f, 0.22f, true, 0.54f, 0.48f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 27: Celestial Saw TI (Aly & Fila Lead)
        { "RAM-B 27", "Celestial Saw TI", "Aly & Fila Lead", "Bloom", "Chorus", "Heaven",
          0.84f, 0, 0.06f, 0.28f, 0, 0.86f, true, false, false, 0.02f, 0.08f,
          0.50f, 0.28f, 0.84f, 0.18f,
          0.66f, 0.20f, 0.54f, 0.28f, 0.78f, 0, true, true,
          0.120f, 0.56f, 0.68f, 0.56f, 0.060f, 0.48f, 0.90f, 0.62f,
          0.26f, 0, 2, 4,
          true, 0.52f, 0.50f, 0.58f, true, 0.76f, 0.90f, 0.24f, 0.44f, 0.52f, 0.78f,
          false, 0.10f, 0.16f, true, 0.78f, 0.68f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 28: Oasis Glass Plk (Aly & Fila Pluck)
        { "RAM-B 28", "Oasis Glass Plk", "Aly & Fila Pluck", "Glass", "TriFM", "Lush",
          0.83f, 1, 0.78f, 0.40f, 12, 0.28f, false, false, false, 0.36f, 0.02f,
          0.52f, 0.12f, 0.82f, 0.12f,
          0.46f, 0.24f, 0.68f, 0.30f, 0.76f, 0, true, true,
          0.002f, 0.30f, 0.10f, 0.48f, 0.002f, 0.36f, 0.08f, 0.58f,
          0.26f, 0, 1, 4,
          true, 0.56f, 0.50f, 0.60f, true, 0.74f, 0.88f, 0.24f, 0.38f, 0.50f, 0.78f,
          false, 0.00f, 0.10f, true, 0.62f, 0.52f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 29: FSOE Peak Stack (Aly & Fila Lead)
        { "RAM-B 29", "FSOE Peak Stack", "Aly & Fila Lead", "3-Osc", "AirEQ", "Giant",
          0.86f, 0, 0.06f, 0.22f, 0, 0.90f, true, false, false, 0.04f, 0.05f,
          0.52f, 0.44f, 0.90f, 0.22f,
          0.90f, 0.18f, 0.42f, 0.26f, 0.86f, 0, true, true,
          0.006f, 0.44f, 0.68f, 0.46f, 0.006f, 0.40f, 0.90f, 0.50f,
          0.34f, 0, 1, 4,
          true, 0.50f, 0.50f, 0.56f, true, 0.68f, 0.86f, 0.26f, 0.50f, 0.56f, 0.84f,
          true, 0.26f, 0.34f, true, 0.72f, 0.64f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 30: FSOE Arpy Pluck (Aly & Fila Pluck)
        { "RAM-B 30", "FSOE Arpy Pluck", "Aly & Fila Pluck", "OctArp", "Sparkle", "Delay",
          0.84f, 0, 0.12f, 0.34f, 12, 0.68f, true, false, false, 0.06f, 0.02f,
          0.52f, 0.14f, 0.84f, 0.24f,
          0.30f, 0.32f, 0.84f, 0.28f, 0.74f, 0, true, true,
          0.002f, 0.18f, 0.06f, 0.26f, 0.002f, 0.22f, 0.10f, 0.34f,
          0.40f, 1, 2, 4,
          true, 0.64f, 0.50f, 0.66f, true, 0.68f, 0.84f, 0.26f, 0.38f, 0.54f, 0.82f,
          false, 0.08f, 0.16f, true, 0.60f, 0.54f, false, 0.00f, 0.20f,
          true, 0 },

        // RAM-B 31: Forbes Grit Lead (Forbes Lead)
        { "RAM-B 31", "Forbes Grit Lead", "Forbes Lead", "GritSaw", "Drive", "Punch",
          0.86f, 0, 0.10f, 0.34f, 0, 0.78f, true, true, false, 0.20f, 0.16f,
          0.52f, 0.52f, 0.90f, 0.16f,
          0.76f, 0.42f, 0.64f, 0.26f, 0.72f, 4, true, true,
          0.004f, 0.30f, 0.46f, 0.28f, 0.004f, 0.32f, 0.82f, 0.26f,
          0.42f, 0, 1, 0,
          true, 0.48f, 0.50f, 0.52f, true, 0.52f, 0.74f, 0.38f, 0.56f, 0.66f, 0.76f,
          true, 0.60f, 0.68f, true, 0.54f, 0.54f, false, 0.00f, 0.20f,
          false, 1 },

        // RAM-B 32: Questions Lead (Forbes Lead)
        { "RAM-B 32", "Questions Lead", "Forbes Lead", "Anthem", "Chorus", "Echo",
          0.86f, 0, 0.06f, 0.26f, 0, 0.84f, true, false, false, 0.08f, 0.06f,
          0.52f, 0.42f, 0.88f, 0.18f,
          0.84f, 0.26f, 0.50f, 0.24f, 0.80f, 0, true, true,
          0.006f, 0.40f, 0.60f, 0.40f, 0.006f, 0.38f, 0.88f, 0.42f,
          0.36f, 0, 1, 4,
          true, 0.50f, 0.50f, 0.56f, true, 0.62f, 0.82f, 0.30f, 0.52f, 0.60f, 0.78f,
          true, 0.38f, 0.46f, true, 0.66f, 0.60f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 33: Forbes Acid Lead (Forbes Lead)
        { "RAM-B 33", "Forbes Acid Lead", "Forbes Lead", "Acid140", "Glide", "Scream",
          0.85f, 1, 0.24f, 0.58f, 0, 0.20f, false, true, false, 0.18f, 0.34f,
          0.40f, 0.44f, 0.88f, 0.06f,
          0.32f, 0.84f, 0.90f, 0.16f, 0.58f, 4, true, false,
          0.003f, 0.22f, 0.14f, 0.16f, 0.003f, 0.28f, 0.68f, 0.14f,
          0.54f, 2, 3, 0,
          true, 0.44f, 0.50f, 0.54f, true, 0.34f, 0.58f, 0.46f, 0.58f, 0.72f, 0.70f,
          true, 0.78f, 0.84f, false, 0.00f, 0.20f, true, 0.26f, 0.44f,
          false, 1 },

        // RAM-B 34: Glasgow RaveSaw (Forbes Lead)
        { "RAM-B 34", "Glasgow RaveSaw", "Forbes Lead", "5thRave", "FM Grit", "Arena",
          0.86f, 0, 0.14f, 0.40f, 7, 0.80f, true, true, false, 0.28f, 0.20f,
          0.56f, 0.52f, 0.90f, 0.16f,
          0.72f, 0.44f, 0.66f, 0.28f, 0.70f, 4, true, true,
          0.005f, 0.30f, 0.46f, 0.28f, 0.005f, 0.32f, 0.84f, 0.26f,
          0.46f, 0, 1, 0,
          true, 0.48f, 0.50f, 0.52f, true, 0.56f, 0.78f, 0.38f, 0.58f, 0.68f, 0.74f,
          true, 0.64f, 0.70f, true, 0.58f, 0.56f, false, 0.00f, 0.20f,
          false, 1 },

        // RAM-B 35: Forbes Punch Plk (Forbes Pluck)
        { "RAM-B 35", "Forbes Punch Plk", "Forbes Pluck", "CutMix", "Drive", "PingPng",
          0.85f, 0, 0.12f, 0.36f, 0, 0.66f, true, false, false, 0.12f, 0.02f,
          0.52f, 0.26f, 0.88f, 0.22f,
          0.24f, 0.40f, 0.88f, 0.26f, 0.70f, 4, true, true,
          0.002f, 0.18f, 0.04f, 0.22f, 0.002f, 0.24f, 0.05f, 0.28f,
          0.40f, 0, 1, 4,
          true, 0.56f, 0.50f, 0.58f, true, 0.54f, 0.74f, 0.34f, 0.46f, 0.62f, 0.76f,
          true, 0.42f, 0.50f, true, 0.52f, 0.48f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 36: Forbes Dark Plk (Forbes Pluck)
        { "RAM-B 36", "Forbes Dark Plk", "Forbes Pluck", "Moody", "Phaser", "Echo",
          0.84f, 0, 0.26f, 0.52f, 0, 0.54f, true, false, false, 0.22f, 0.03f,
          0.54f, 0.30f, 0.86f, 0.16f,
          0.20f, 0.60f, 0.86f, 0.28f, 0.62f, 4, true, true,
          0.002f, 0.19f, 0.05f, 0.24f, 0.002f, 0.25f, 0.06f, 0.30f,
          0.42f, 1, 3, 0,
          true, 0.54f, 0.50f, 0.58f, true, 0.50f, 0.72f, 0.42f, 0.52f, 0.64f, 0.70f,
          true, 0.54f, 0.62f, true, 0.42f, 0.46f, true, 0.36f, 0.48f,
          false, 1 },

        // RAM-B 37: Forbes Glass Plk (Forbes Pluck)
        { "RAM-B 37", "Forbes Glass Plk", "Forbes Pluck", "FMPlk", "Bright", "Hall",
          0.84f, 1, 0.66f, 0.36f, 12, 0.38f, true, false, false, 0.44f, 0.02f,
          0.54f, 0.14f, 0.84f, 0.18f,
          0.40f, 0.28f, 0.78f, 0.30f, 0.76f, 0, true, true,
          0.002f, 0.26f, 0.08f, 0.42f, 0.002f, 0.32f, 0.06f, 0.50f,
          0.30f, 0, 1, 4,
          true, 0.58f, 0.50f, 0.60f, true, 0.68f, 0.84f, 0.26f, 0.38f, 0.56f, 0.80f,
          false, 0.08f, 0.14f, true, 0.56f, 0.48f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 38: Forbes Acid Plk (Forbes Pluck)
        { "RAM-B 38", "Forbes Acid Plk", "Forbes Pluck", "AcidPlk", "Reso", "Snap",
          0.85f, 1, 0.20f, 0.58f, 0, 0.26f, false, true, false, 0.20f, 0.10f,
          0.44f, 0.36f, 0.88f, 0.08f,
          0.22f, 0.80f, 0.92f, 0.18f, 0.60f, 4, true, false,
          0.002f, 0.15f, 0.04f, 0.16f, 0.002f, 0.20f, 0.05f, 0.18f,
          0.50f, 2, 3, 0,
          true, 0.50f, 0.50f, 0.56f, true, 0.36f, 0.60f, 0.46f, 0.56f, 0.70f, 0.72f,
          true, 0.72f, 0.78f, false, 0.00f, 0.20f, true, 0.28f, 0.44f,
          false, 1 },

        // RAM-B 39: Forbes Lush Pad (Forbes Pad)
        { "RAM-B 39", "Forbes Lush Pad", "Forbes Pad", "Euphor", "Chorus", "Heaven",
          0.82f, 0, 0.18f, 0.46f, 0, 0.78f, true, false, false, 0.02f, 0.10f,
          0.50f, 0.28f, 0.80f, 0.14f,
          0.50f, 0.22f, 0.42f, 0.30f, 0.66f, 0, true, true,
          0.540f, 0.68f, 0.68f, 0.78f, 0.480f, 0.62f, 0.90f, 0.82f,
          0.18f, 0, 2, 4,
          true, 0.44f, 0.62f, 0.52f, true, 0.80f, 0.92f, 0.26f, 0.44f, 0.52f, 0.72f,
          false, 0.00f, 0.10f, true, 0.82f, 0.72f, true, 0.24f, 0.32f,
          false, 0 },

        // RAM-B 40: Forbes Dark Pad (Forbes Pad)
        { "RAM-B 40", "Forbes Dark Pad", "Forbes Pad", "DarkBP", "Phaser", "Deep",
          0.82f, 0, 0.42f, 0.62f, 0, 0.78f, true, false, false, 0.16f, 0.14f,
          0.54f, 0.34f, 0.80f, 0.22f,
          0.38f, 0.58f, 0.40f, 0.46f, 0.58f, 2, true, true,
          0.640f, 0.74f, 0.66f, 0.82f, 0.560f, 0.68f, 0.90f, 0.84f,
          0.16f, 0, 2, 0,
          true, 0.48f, 0.62f, 0.56f, true, 0.80f, 0.92f, 0.36f, 0.52f, 0.58f, 0.62f,
          true, 0.32f, 0.40f, true, 0.74f, 0.66f, true, 0.60f, 0.66f,
          false, 0 },

        // RAM-B 41: Forbes Choir Pad (Forbes Pad)
        { "RAM-B 41", "Forbes Choir Pad", "Forbes Pad", "Formnt", "Wide", "Cathedr",
          0.82f, 0, 0.54f, 0.60f, 0, 0.68f, true, false, false, 0.06f, 0.12f,
          0.52f, 0.22f, 0.78f, 0.26f,
          0.48f, 0.54f, 0.34f, 0.50f, 0.70f, 2, true, true,
          0.600f, 0.72f, 0.70f, 0.82f, 0.540f, 0.68f, 0.90f, 0.84f,
          0.18f, 0, 2, 1,
          true, 0.46f, 0.62f, 0.54f, true, 0.84f, 0.94f, 0.24f, 0.40f, 0.62f, 0.72f,
          false, 0.00f, 0.10f, true, 0.82f, 0.74f, true, 0.30f, 0.38f,
          false, 0 },

        // RAM-B 42: Forbes Warm Str (Forbes Pad)
        { "RAM-B 42", "Forbes Warm Str", "Forbes Pad", "Strings", "Analog", "Warmth",
          0.82f, 0, 0.22f, 0.48f, 0, 0.72f, true, false, false, 0.04f, 0.10f,
          0.50f, 0.36f, 0.80f, 0.10f,
          0.46f, 0.24f, 0.40f, 0.26f, 0.60f, 4, true, true,
          0.500f, 0.66f, 0.70f, 0.76f, 0.440f, 0.60f, 0.90f, 0.78f,
          0.18f, 0, 2, 0,
          true, 0.40f, 0.62f, 0.48f, true, 0.76f, 0.90f, 0.32f, 0.58f, 0.52f, 0.64f,
          true, 0.18f, 0.24f, true, 0.80f, 0.70f, false, 0.00f, 0.20f,
          false, 0 },

        // RAM-B 43: Forbes Roll Bass (Forbes Bass)
        { "RAM-B 43", "Forbes Roll Bass", "Forbes Bass", "Roll140", "SubWt", "Punch",
          0.88f, 1, 0.06f, 0.18f, -12, 0.14f, false, true, false, 0.08f, 0.02f,
          0.40f, 0.90f, 0.92f, 0.04f,
          0.24f, 0.32f, 0.80f, 0.00f, 0.50f, 4, true, false,
          0.002f, 0.14f, 0.06f, 0.07f, 0.002f, 0.17f, 0.58f, 0.06f,
          0.26f, 0, 2, 0,
          false, 0.00f, 0.35f, 0.20f, false, 0.00f, 0.20f, 0.72f, 0.80f, 0.50f, 0.58f,
          true, 0.42f, 0.50f, false, 0.00f, 0.15f, false, 0.00f, 0.15f,
          true, 2 },

        // RAM-B 44: Forbes OffbeatBs (Forbes Bass)
        { "RAM-B 44", "Forbes OffbeatBs", "Forbes Bass", "Offbeat", "Drive", "Thick",
          0.88f, 0, 0.10f, 0.26f, -12, 0.32f, true, true, false, 0.12f, 0.04f,
          0.46f, 0.88f, 0.92f, 0.06f,
          0.30f, 0.40f, 0.76f, 0.12f, 0.52f, 4, true, false,
          0.036f, 0.20f, 0.18f, 0.10f, 0.026f, 0.22f, 0.72f, 0.08f,
          0.32f, 0, 2, 0,
          false, 0.00f, 0.35f, 0.20f, false, 0.00f, 0.20f, 0.70f, 0.82f, 0.58f, 0.62f,
          true, 0.52f, 0.60f, false, 0.00f, 0.15f, false, 0.00f, 0.15f,
          false, 2 },

        // RAM-B 45: Forbes Acid Bass (Forbes Bass)
        { "RAM-B 45", "Forbes Acid Bass", "Forbes Bass", "Acid303", "Growl", "Sub",
          0.86f, 1, 0.18f, 0.62f, -12, 0.26f, true, true, false, 0.22f, 0.12f,
          0.48f, 0.80f, 0.90f, 0.06f,
          0.26f, 0.68f, 0.82f, 0.12f, 0.46f, 4, true, false,
          0.003f, 0.20f, 0.14f, 0.12f, 0.003f, 0.24f, 0.70f, 0.10f,
          0.46f, 2, 2, 0,
          false, 0.10f, 0.50f, 0.24f, false, 0.06f, 0.28f, 0.66f, 0.76f, 0.66f, 0.60f,
          true, 0.70f, 0.76f, false, 0.00f, 0.20f, false, 0.00f, 0.20f,
          true, 2 },

        // RAM-B 46: Forbes Reese Bs (Forbes Bass)
        { "RAM-B 46", "Forbes Reese Bs", "Forbes Bass", "Reese", "Stereo", "Phaser",
          0.85f, 0, 0.16f, 0.54f, -12, 0.86f, true, true, false, 0.16f, 0.34f,
          0.52f, 0.74f, 0.88f, 0.08f,
          0.42f, 0.46f, 0.40f, 0.26f, 0.54f, 0, true, true,
          0.160f, 0.56f, 0.54f, 0.44f, 0.060f, 0.50f, 0.90f, 0.40f,
          0.22f, 0, 2, 0,
          false, 0.14f, 0.50f, 0.30f, true, 0.28f, 0.60f, 0.56f, 0.76f, 0.62f, 0.54f,
          true, 0.58f, 0.64f, true, 0.48f, 0.50f, true, 0.60f, 0.66f,
          false, 2 },

        // RAM-B 47: Forbes 16th Arp (Forbes Arp)
        { "RAM-B 47", "Forbes 16th Arp", "Forbes Arp", "Tech16", "Snap", "PingPng",
          0.85f, 0, 0.16f, 0.40f, 12, 0.60f, true, false, false, 0.14f, 0.02f,
          0.52f, 0.22f, 0.86f, 0.20f,
          0.32f, 0.42f, 0.84f, 0.28f, 0.72f, 4, true, true,
          0.002f, 0.18f, 0.08f, 0.24f, 0.002f, 0.22f, 0.14f, 0.30f,
          0.44f, 1, 2, 4,
          true, 0.58f, 0.50f, 0.60f, true, 0.56f, 0.76f, 0.32f, 0.44f, 0.60f, 0.78f,
          true, 0.38f, 0.46f, true, 0.54f, 0.50f, false, 0.00f, 0.20f,
          true, 0 },

        // RAM-B 48: Forbes Acid Arp (Forbes Arp)
        { "RAM-B 48", "Forbes Acid Arp", "Forbes Arp", "Acid16", "Squelch", "Drive",
          0.85f, 1, 0.20f, 0.60f, 0, 0.22f, false, true, false, 0.18f, 0.20f,
          0.42f, 0.50f, 0.88f, 0.06f,
          0.28f, 0.86f, 0.90f, 0.16f, 0.58f, 4, true, false,
          0.002f, 0.17f, 0.10f, 0.14f, 0.002f, 0.21f, 0.56f, 0.12f,
          0.52f, 1, 3, 0,
          true, 0.48f, 0.50f, 0.56f, true, 0.32f, 0.54f, 0.48f, 0.60f, 0.72f, 0.68f,
          true, 0.76f, 0.82f, false, 0.00f, 0.20f, true, 0.28f, 0.46f,
          true, 1 },

        // RAM-B 49: Forbes Gate Arp (Forbes Arp)
        { "RAM-B 49", "Forbes Gate Arp", "Forbes Arp", "Gate16", "Supersw", "Hall",
          0.85f, 0, 0.08f, 0.36f, 0, 0.82f, true, false, false, 0.08f, 0.02f,
          0.52f, 0.30f, 0.88f, 0.18f,
          0.72f, 0.32f, 0.56f, 0.26f, 0.76f, 0, true, true,
          0.003f, 0.16f, 0.30f, 0.20f, 0.003f, 0.18f, 0.64f, 0.18f,
          0.60f, 3, 4, 4,
          true, 0.48f, 0.50f, 0.54f, true, 0.60f, 0.78f, 0.32f, 0.46f, 0.58f, 0.76f,
          true, 0.34f, 0.42f, true, 0.66f, 0.60f, false, 0.00f, 0.20f,
          true, 3 },

        // RAM-B 50: Forbes ShimmerArp (Forbes Arp)
        { "RAM-B 50", "Forbes ShimmerArp", "Forbes Arp", "Shimmer", "FMGlass", "Cathedr",
          0.83f, 1, 0.78f, 0.34f, 19, 0.34f, true, false, false, 0.56f, 0.02f,
          0.54f, 0.08f, 0.82f, 0.16f,
          0.52f, 0.30f, 0.70f, 0.34f, 0.80f, 1, true, true,
          0.002f, 0.30f, 0.12f, 0.52f, 0.002f, 0.36f, 0.08f, 0.62f,
          0.30f, 0, 1, 4,
          true, 0.62f, 0.50f, 0.64f, true, 0.76f, 0.90f, 0.22f, 0.32f, 0.54f, 0.84f,
          false, 0.00f, 0.12f, true, 0.60f, 0.50f, false, 0.00f, 0.20f,
          true, 0 }
    };
    return presets;
}

inline juce::AudioProcessorValueTreeState::ParameterLayout createVirusParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
    const auto& d = getVirusPresets()[0];

    auto addNorm = [&](const char* id, const char* name, float def)
    {
        p.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{ id, 1 }, name,
            juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), def));
    };
    auto addBool = [&](const char* id, const char* name, bool def)
    {
        p.push_back(std::make_unique<juce::AudioParameterBool>(
            juce::ParameterID{ id, 1 }, name, def));
    };
    auto addChoice = [&](const char* id, const char* name, juce::StringArray choices, int def)
    {
        p.push_back(std::make_unique<juce::AudioParameterChoice>(
            juce::ParameterID{ id, 1 }, name, choices, def));
    };

    addNorm(VirusParams::masterVolume,  "Master Volume",   d.masterVolume);
    addChoice(VirusParams::oscMode,     "Osc Mode",        { "HyperSaw", "Classic" }, d.oscMode);
    addNorm(VirusParams::oscShape,      "Osc Shape",       d.oscShape);
    addNorm(VirusParams::oscWavePW,     "Wave Select/PW",  d.oscWavePW);
    p.push_back(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID{ VirusParams::oscSemitone, 1 }, "Semitone", -24, 24, d.oscSemitone));
    addNorm(VirusParams::oscDetune,     "Detune 2/3",      d.oscDetune);
    addBool(VirusParams::osc3On,        "Osc 3 On",        d.osc3On);
    addBool(VirusParams::mono,          "Mono Mode",       d.mono);
    addBool(VirusParams::sync,          "Osc Sync",        d.sync);
    addNorm(VirusParams::fmAmount,      "FM Amount",       d.fmAmount);
    addNorm(VirusParams::portamento,    "Portamento",      d.portamento);

    addNorm(VirusParams::oscBalance,    "Osc Balance",     d.oscBalance);
    addNorm(VirusParams::subVolume,     "Sub Osc Volume",  d.subVolume);
    addNorm(VirusParams::oscVolume,     "Osc Volume",      d.oscVolume);
    addNorm(VirusParams::noiseVolume,   "Noise Volume",    d.noiseVolume);

    addNorm(VirusParams::cutoff1,       "Filter 1 Cutoff", d.cutoff1);
    addNorm(VirusParams::resonance,     "Resonance",       d.resonance);
    addNorm(VirusParams::envAmount,     "Filter Env Amt",  d.envAmount);
    addNorm(VirusParams::filterBalance, "Filter Balance",  d.filterBalance);
    addNorm(VirusParams::cutoff2,       "Filter 2 Cutoff", d.cutoff2);
    addChoice(VirusParams::filterMode,  "Filter Mode",     { "LP", "HP", "BP", "BS", "AF" }, d.filterMode);
    addBool(VirusParams::filt1On,       "Filter 1 On",     d.filt1On);
    addBool(VirusParams::filt2On,       "Filter 2 On",     d.filt2On);

    addNorm(VirusParams::fEnvA,         "Filt Env Attack",  d.fEnvA);
    addNorm(VirusParams::fEnvD,         "Filt Env Decay",   d.fEnvD);
    addNorm(VirusParams::fEnvS,         "Filt Env Sustain", d.fEnvS);
    addNorm(VirusParams::fEnvR,         "Filt Env Release", d.fEnvR);
    addNorm(VirusParams::aEnvA,         "Amp Env Attack",   d.aEnvA);
    addNorm(VirusParams::aEnvD,         "Amp Env Decay",    d.aEnvD);
    addNorm(VirusParams::aEnvS,         "Amp Env Sustain",  d.aEnvS);
    addNorm(VirusParams::aEnvR,         "Amp Env Release",  d.aEnvR);

    addNorm(VirusParams::lfoRate,       "LFO Rate",         d.lfoRate);
    addChoice(VirusParams::lfoWave,     "LFO Wave",         { "Sine", "Tri", "Saw", "Square", "S&H" }, d.lfoWave);
    addChoice(VirusParams::lfo1Dest,    "LFO 1 Dest",       { "OSC 1", "OSC 2/3", "PW", "RESO", "FILT GAIN" }, d.lfo1Dest);
    addChoice(VirusParams::lfo2Dest,    "LFO 2 Dest",       { "CUTOFF 1", "CUTOFF 2", "SHAPE", "FM AMT", "PAN" }, d.lfo2Dest);

    addBool(VirusParams::delayOn,       "Delay On",         d.delayOn);
    addNorm(VirusParams::delaySend,     "Delay Send",       d.delaySend);
    addNorm(VirusParams::delayTime,     "Delay Time",       d.delayTime);
    addNorm(VirusParams::delayFeedback, "Delay Feedback",   d.delayFeedback);
    addBool(VirusParams::reverbOn,      "Reverb On",        d.reverbOn);
    addNorm(VirusParams::reverbSend,    "Reverb Send",      d.reverbSend);
    addNorm(VirusParams::reverbTime,    "Reverb Time",      d.reverbTime);
    addNorm(VirusParams::reverbDamp,    "Reverb Damp",      d.reverbDamp);
    addNorm(VirusParams::eqLow,         "Low EQ",           d.eqLow);
    addNorm(VirusParams::eqMid,         "Mid EQ",           d.eqMid);
    addNorm(VirusParams::eqHigh,        "High EQ",          d.eqHigh);

    addBool(VirusParams::distOn,        "Distortion On",    d.distOn);
    addNorm(VirusParams::distMix,       "Distortion Mix",   d.distMix);
    addNorm(VirusParams::distIntensity, "Distortion Drive", d.distIntensity);
    addBool(VirusParams::chorusOn,      "Chorus On",        d.chorusOn);
    addNorm(VirusParams::chorusMix,     "Chorus Mix",       d.chorusMix);
    addNorm(VirusParams::chorusIntensity,"Chorus Depth",    d.chorusIntensity);
    addBool(VirusParams::phaserOn,      "Phaser On",        d.phaserOn);
    addNorm(VirusParams::phaserMix,     "Phaser Mix",       d.phaserMix);
    addNorm(VirusParams::phaserIntensity,"Phaser Depth",    d.phaserIntensity);

    addBool(VirusParams::arpOn,         "Arpeggiator On",   d.arpOn);
    addChoice(VirusParams::arpPattern,  "Arp Pattern",
        { "TRANCE 16", "TECH ACID", "ROLL BASS", "TRANCE GATE", "UP", "DOWN", "UP/DOWN" }, d.arpPattern);
    p.push_back(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID{ VirusParams::octaveShift, 1 }, "Transpose Octave", -2, 2, 0));

    return { p.begin(), p.end() };
}
