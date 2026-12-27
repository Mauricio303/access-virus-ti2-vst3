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
        { "RAM-A 20", "ASOT Anthem Saw", "Trance Lead", "Supersaw", "Warmth", "Epic",
          0.86f, 0, 0.05f, 0.20f, 0, 0.86f, true, false, false, 0.03f, 0.05f,
          0.50f, 0.40f, 0.88f, 0.20f,
          0.88f, 0.18f, 0.38f, 0.22f, 0.82f, 0, true, true,
          0.008f, 0.44f, 0.68f, 0.42f, 0.008f, 0.40f, 0.90f, 0.46f,
          0.34f, 0, 1, 4,
          true, 0.48f, 0.50f, 0.54f, true, 0.62f, 0.82f, 0.30f, 0.50f, 0.54f, 0.78f,
          true, 0.24f, 0.32f, true, 0.68f, 0.62f, false, 0.0f, 0.20f,
          false, 0 }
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
