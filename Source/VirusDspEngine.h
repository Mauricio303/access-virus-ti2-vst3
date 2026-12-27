#pragma once
#include <juce_dsp/juce_dsp.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>
#include <algorithm>

namespace VirusDsp
{
    inline float polyBlep(float t, float dt) noexcept
    {
        if (dt <= 0.0f) return 0.0f;
        if (t < dt)
        {
            const float x = t / dt;
            return x + x - x * x - 1.0f;
        }
        if (t > 1.0f - dt)
        {
            const float x = (t - 1.0f) / dt;
            return x * x + x + x + 1.0f;
        }
        return 0.0f;
    }

    inline float cutoffNormToHz(float norm) noexcept
    {
        const float clamped = std::clamp(norm, 0.0f, 1.0f);
        return 32.0f * std::pow(580.0f, clamped);
    }

    // Zero-Delay-Feedback State Variable Filter (12dB/oct per stage; cascade two for 24dB/oct!)
    struct ZdfSvf
    {
        float ic1eq = 0.0f;
        float ic2eq = 0.0f;

        void reset() noexcept { ic1eq = 0.0f; ic2eq = 0.0f; }

        float process(float v0, float cutoffHz, float q, float sampleRate, int mode) noexcept
        {
            const float fc = std::clamp(cutoffHz, 24.0f, sampleRate * 0.44f);
            const float g  = std::tan(juce::MathConstants<float>::pi * fc / sampleRate);
            const float k  = 1.0f / std::max(0.5f, q);
            const float a1 = 1.0f / (1.0f + g * (g + k));
            const float a2 = g * a1;
            const float a3 = g * a2;

            const float v3 = v0 - ic2eq;
            const float v1 = a1 * ic1eq + a2 * v3;
            const float v2 = ic2eq + a2 * ic1eq + a3 * v3;

            ic1eq = 2.0f * v1 - ic1eq;
            ic2eq = 2.0f * v2 - ic2eq;

            // Clamp state for numerical safety under extreme FM/Resonance
            ic1eq = std::clamp(ic1eq, -8.0f, 8.0f);
            ic2eq = std::clamp(ic2eq, -8.0f, 8.0f);

            switch (mode)
            {
                case 1:  return v0 - k * v1 - v2;       // HP
                case 2:  return v1;                     // BP
                case 3:  return v0 - k * v1;            // BS (Notch)
                default: return v2;                     // LP & AF
            }
        }
    };

    struct SimpleAdsr
    {
        enum Stage { Idle, Attack, Decay, Sustain, Release };
        Stage stage = Idle;
        float value = 0.0f;

        void noteOn() noexcept { stage = Attack; }
        void noteOff() noexcept { if (stage != Idle) stage = Release; }
        void reset() noexcept { stage = Idle; value = 0.0f; }

        float next(float aSec, float dSec, float sLvl, float rSec, float sr) noexcept
        {
            switch (stage)
            {
                case Idle:
                    return 0.0f;
                case Attack:
                {
                    const float inc = 1.0f / std::max(1.0f, aSec * sr);
                    value += inc;
                    if (value >= 1.0f) { value = 1.0f; stage = Decay; }
                    return value;
                }
                case Decay:
                {
                    const float coeff = std::exp(-4.5f / std::max(1.0f, dSec * sr));
                    value = sLvl + (value - sLvl) * coeff;
                    if (std::abs(value - sLvl) < 0.0005f) { value = sLvl; stage = Sustain; }
                    return value;
                }
                case Sustain:
                    value = sLvl;
                    return value;
                case Release:
                {
                    const float coeff = std::exp(-5.0f / std::max(1.0f, rSec * sr));
                    value *= coeff;
                    if (value < 0.0004f) { value = 0.0f; stage = Idle; }
                    return value;
                }
            }
            return 0.0f;
        }
    };

    struct LiveParams
    {
        float masterVolume = 0.84f;
        int   oscMode = 0;
        float oscShape = 0.14f;
        float oscWavePW = 0.42f;
        int   oscSemitone = 0;
        float oscDetune = 0.56f;
        bool  osc3On = true;
        bool  mono = true;
        bool  sync = false;
        float fmAmount = 0.18f;
        float portamento = 0.08f;

        float oscBalance = 0.52f;
        float subVolume = 0.55f;
        float oscVolume = 0.82f;
        float noiseVolume = 0.14f;

        float cutoff1 = 0.62f;
        float resonance = 0.46f;
        float envAmount = 0.68f;
        float filterBalance = 0.28f;
        float cutoff2 = 0.64f;
        int   filterMode = 0;
        bool  filt1On = true;
        bool  filt2On = true;

        float fEnvA = 0.01f, fEnvD = 0.28f, fEnvS = 0.18f, fEnvR = 0.25f;
        float aEnvA = 0.005f, aEnvD = 0.32f, aEnvS = 0.72f, aEnvR = 0.22f;

        float lfoRate = 0.48f;
        int   lfoWave = 3;
        int   lfo1Dest = 2;
        int   lfo2Dest = 0;

        bool  delayOn = true;
        float delaySend = 0.42f, delayTime = 0.50f, delayFeedback = 0.46f;
        bool  reverbOn = true;
        float reverbSend = 0.34f, reverbTime = 0.58f, reverbDamp = 0.45f;
        float eqLow = 0.58f, eqMid = 0.54f, eqHigh = 0.64f;

        bool  distOn = true;
        float distMix = 0.44f, distIntensity = 0.52f;
        bool  chorusOn = true;
        float chorusMix = 0.42f, chorusIntensity = 0.52f;
        bool  phaserOn = true;
        float phaserMix = 0.36f, phaserIntensity = 0.48f;

        bool  arpOn = true;
        int   arpPattern = 0;
        int   octaveShift = 0;

        float hostBpm = 140.0f;
        float pitchBendSemis = 0.0f;
        float modWheel = 0.0f;
    };

    struct VirusVoice
    {
        static constexpr int kHyperVoices = 7;
        bool  active = false;
        int   midiNote = -1;
        float velocity = 0.0f;
        float currentFreq = 220.0f;
        float targetFreq = 220.0f;
        uint64_t age = 0;

        std::array<float, kHyperVoices> hsPhase{};
        float osc2Phase = 0.0f;
        float osc3Phase = 0.0f;
        float subPhase  = 0.0f;
        float lfoPhase  = 0.0f;
        float lfoShHold = 0.0f;
        uint32_t rng    = 0x13579BDFu;

        SimpleAdsr ampEnv;
        SimpleAdsr filtEnv;
        ZdfSvf f1aL, f1bL, f2L;
        ZdfSvf f1aR, f1bR, f2R;

        float nextNoise() noexcept
        {
            rng ^= rng << 13;
            rng ^= rng >> 17;
            rng ^= rng << 5;
            return (static_cast<float>(rng & 0xFFFFu) / 32768.0f) - 1.0f;
        }

        void startNote(int note, float vel, float startFreqHz, uint64_t stamp, bool resetPhases) noexcept
        {
            active = true;
            midiNote = note;
            velocity = vel;
            targetFreq = 440.0f * std::pow(2.0f, (static_cast<float>(note) - 69.0f) / 12.0f);
            currentFreq = (startFreqHz > 10.0f) ? startFreqHz : targetFreq;
            age = stamp;

            if (resetPhases)
            {
                // Spread initial HyperSaw phases so transients stay thick and punchy without harsh spike
                for (int i = 0; i < kHyperVoices; ++i)
                    hsPhase[static_cast<size_t>(i)] = static_cast<float>(i) / static_cast<float>(kHyperVoices);
                osc2Phase = 0.17f;
                osc3Phase = 0.53f;
                subPhase  = 0.0f;
                lfoPhase  = 0.0f;
                f1aL.reset(); f1bL.reset(); f2L.reset();
                f1aR.reset(); f1bR.reset(); f2R.reset();
            }
            ampEnv.noteOn();
            filtEnv.noteOn();
        }

        void stopNote() noexcept
        {
            ampEnv.noteOff();
            filtEnv.noteOff();
        }

        void renderSample(const LiveParams& p, float sr, float& outL, float& outR) noexcept
        {
            if (!active) { outL = 0.0f; outR = 0.0f; return; }

            // Smooth portamento glide
            const float glideSec = p.mono ? (0.004f + p.portamento * 0.22f) : 0.002f;
            const float glideCoeff = std::exp(-1.0f / std::max(1.0f, glideSec * sr));
            const float bentTarget = targetFreq * std::pow(2.0f, p.pitchBendSemis / 12.0f);
            currentFreq = bentTarget + (currentFreq - bentTarget) * glideCoeff;

            // Envelopes
            const float aA = 0.002f + p.aEnvA * p.aEnvA * 1.8f;
            const float aD = 0.020f + p.aEnvD * p.aEnvD * 2.2f;
            const float aR = 0.022f + p.aEnvR * p.aEnvR * 2.4f;
            const float ampVal = ampEnv.next(aA, aD, p.aEnvS, aR, sr);
            if (ampEnv.stage == SimpleAdsr::Idle)
            {
                active = false;
                outL = 0.0f; outR = 0.0f;
                return;
            }

            const float fA = 0.002f + p.fEnvA * p.fEnvA * 1.8f;
            const float fD = 0.020f + p.fEnvD * p.fEnvD * 2.2f;
            const float fR = 0.022f + p.fEnvR * p.fEnvR * 2.2f;
            const float filtEnvVal = filtEnv.next(fA, fD, p.fEnvS, fR, sr);

            // Per-voice LFO
            const float lfoHz = 0.25f + p.lfoRate * p.lfoRate * 14.0f;
            const float prevLfoP = lfoPhase;
            lfoPhase += lfoHz / sr;
            if (lfoPhase >= 1.0f)
            {
                lfoPhase -= 1.0f;
                lfoShHold = nextNoise();
            }
            float lfoVal = 0.0f;
            switch (p.lfoWave)
            {
                case 0: lfoVal = std::sin(lfoPhase * juce::MathConstants<float>::twoPi); break;
                case 1: lfoVal = 1.0f - 4.0f * std::abs(lfoPhase - 0.5f); break;
                case 2: lfoVal = 2.0f * lfoPhase - 1.0f; break;
                case 3: lfoVal = lfoPhase < 0.5f ? 1.0f : -1.0f; break;
                default: lfoVal = (prevLfoP > lfoPhase) ? lfoShHold : lfoShHold; break;
            }

            // Osc 2 (with Semitone, Detune, Sync & FM source)
            const float semiRatio = std::pow(2.0f, static_cast<float>(p.oscSemitone) / 12.0f);
            const float detuneSemi = p.oscDetune * 0.45f;
            const float osc2Freq = currentFreq * semiRatio * std::pow(2.0f, detuneSemi / 12.0f) * (p.sync ? 1.5f : 1.0f);
            const float dt2 = std::clamp(osc2Freq / sr, 0.00001f, 0.45f);
            osc2Phase += dt2;
            if (osc2Phase >= 1.0f) osc2Phase -= 1.0f;

            float osc2Sample = (2.0f * osc2Phase - 1.0f) - polyBlep(osc2Phase, dt2);
            if (p.oscWavePW > 0.55f)
            {
                const float pw = std::clamp(0.12f + p.oscWavePW * 0.72f + (p.lfo1Dest == 2 ? lfoVal * 0.15f : 0.0f), 0.08f, 0.92f);
                float sq = osc2Phase < pw ? 1.0f : -1.0f;
                sq += polyBlep(osc2Phase, dt2);
                sq -= polyBlep(std::fmod(osc2Phase + 1.0f - pw, 1.0f), dt2);
                osc2Sample = sq;
            }

            // FM modulation into Osc 1
            const float fmModDepth = p.fmAmount * (1.0f + (p.lfo2Dest == 3 ? lfoVal * 0.4f : 0.0f));
            const float fmFreqOffset = osc2Sample * currentFreq * fmModDepth * 1.85f;

            // Osc 1: 7-voice stereo HyperSaw OR Classic VA (Saw -> Pulse -> Triangle morph)
            static constexpr std::array<float, kHyperVoices> kSpread = { -1.0f, -0.66f, -0.33f, 0.0f, 0.33f, 0.66f, 1.0f };
            static constexpr std::array<float, kHyperVoices> kPan    = { -0.88f, 0.72f, -0.45f, 0.0f, 0.45f, -0.72f, 0.88f };

            float o1L = 0.0f, o1R = 0.0f;
            const float maxDetuneSemis = p.oscDetune * 0.52f; // lush Virus HyperSaw spread!

            if (p.oscMode == 0)
            {
                for (int i = 0; i < kHyperVoices; ++i)
                {
                    const float detRatio = std::pow(2.0f, (kSpread[static_cast<size_t>(i)] * maxDetuneSemis) / 12.0f);
                    const float f = std::max(16.0f, currentFreq * detRatio + fmFreqOffset);
                    const float dt = std::clamp(f / sr, 0.00001f, 0.45f);
                    float& ph = hsPhase[static_cast<size_t>(i)];
                    ph += dt;
                    if (ph >= 1.0f) ph -= 1.0f;

                    float saw = (2.0f * ph - 1.0f) - polyBlep(ph, dt);
                    if (i == 3 && p.oscShape > 0.35f)
                    {
                        const float pw = std::clamp(0.15f + p.oscWavePW * 0.7f, 0.1f, 0.9f);
                        float sq = (ph < pw ? 1.0f : -1.0f) + polyBlep(ph, dt) - polyBlep(std::fmod(ph + 1.0f - pw, 1.0f), dt);
                        const float blend = std::clamp((p.oscShape - 0.35f) * 2.0f, 0.0f, 1.0f);
                        saw = saw * (1.0f - blend) + sq * blend;
                    }
                    const float gain = (i == 3) ? 0.34f : 0.22f;
                    const float pan  = kPan[static_cast<size_t>(i)];
                    o1L += saw * gain * (0.5f - pan * 0.45f);
                    o1R += saw * gain * (0.5f + pan * 0.45f);
                }
            }
            else
            {
                const float f = std::max(16.0f, currentFreq + fmFreqOffset);
                const float dt = std::clamp(f / sr, 0.00001f, 0.45f);
                float& ph = hsPhase[3];
                ph += dt;
                if (ph >= 1.0f) ph -= 1.0f;

                float saw = (2.0f * ph - 1.0f) - polyBlep(ph, dt);
                const float pw = std::clamp(0.15f + p.oscWavePW * 0.7f + (p.lfo1Dest == 2 ? lfoVal * 0.12f : 0.0f), 0.1f, 0.9f);
                float sq = (ph < pw ? 1.0f : -1.0f) + polyBlep(ph, dt) - polyBlep(std::fmod(ph + 1.0f - pw, 1.0f), dt);
                float tri = 1.0f - 4.0f * std::abs(ph - 0.5f);

                float s = saw;
                if (p.oscShape < 0.5f)
                {
                    const float b = p.oscShape * 2.0f;
                    s = saw * (1.0f - b) + sq * b;
                }
                else
                {
                    const float b = (p.oscShape - 0.5f) * 2.0f;
                    s = sq * (1.0f - b) + tri * b;
                }
                o1L = s * 0.65f;
                o1R = s * 0.65f;
            }

            // Osc 3 thickening saw
            float o3 = 0.0f;
            if (p.osc3On)
            {
                const float f3 = std::max(16.0f, currentFreq * std::pow(2.0f, (-maxDetuneSemis * 0.65f) / 12.0f));
                const float dt3 = std::clamp(f3 / sr, 0.00001f, 0.45f);
                osc3Phase += dt3;
                if (osc3Phase >= 1.0f) osc3Phase -= 1.0f;
                o3 = ((2.0f * osc3Phase - 1.0f) - polyBlep(osc3Phase, dt3)) * 0.30f;
            }

            // Sub Osc (-1 Octave)
            const float dtSub = std::clamp((currentFreq * 0.5f) / sr, 0.00001f, 0.45f);
            subPhase += dtSub;
            if (subPhase >= 1.0f) subPhase -= 1.0f;
            const float subRaw = (p.oscShape > 0.45f)
                ? (1.0f - 4.0f * std::abs(subPhase - 0.5f))
                : ((subPhase < 0.5f ? 1.0f : -1.0f) + polyBlep(subPhase, dtSub) - polyBlep(std::fmod(subPhase + 0.5f, 1.0f), dtSub));
            const float sub = subRaw * p.subVolume * 0.55f;

            // Noise
            const float nz = nextNoise() * p.noiseVolume * 0.28f;

            // Mixer Bus
            const float bal1 = 1.0f - p.oscBalance * 0.60f;
            const float bal2 = 0.35f + p.oscBalance * 0.65f;
            const float busGain = 0.32f + p.oscVolume * 0.72f;

            float sigL = (o1L * bal1 + osc2Sample * 0.42f * bal2 + o3 + sub + nz) * busGain;
            float sigR = (o1R * bal1 + osc2Sample * 0.42f * bal2 - o3 * 0.85f + sub + nz) * busGain;

            // Analog pre-filter saturation drive
            const float drive = (p.filterMode == 4) ? 2.15f : 1.18f;
            sigL = std::tanh(sigL * drive) / std::tanh(drive);
            sigR = std::tanh(sigR * drive) / std::tanh(drive);

            // Dual Multimode 24dB/oct Filters
            const float lfoCutMod = (p.lfo2Dest == 0) ? (lfoVal * (0.045f + p.modWheel * 0.25f)) : 0.0f;
            const float cut1Norm  = std::clamp(p.cutoff1 + p.modWheel * 0.28f + filtEnvVal * p.envAmount * 0.72f + lfoCutMod, 0.01f, 0.99f);
            const float cut1Hz    = cutoffNormToHz(cut1Norm);
            const float q1        = 0.65f + std::pow(p.resonance, 1.7f) * 11.5f;

            float f1OutL = sigL, f1OutR = sigR;
            if (p.filt1On)
            {
                const float midL = f1aL.process(sigL, cut1Hz, q1, sr, p.filterMode);
                const float midR = f1aR.process(sigR, cut1Hz, q1, sr, p.filterMode);
                f1OutL = f1bL.process(midL, cut1Hz, std::max(0.7f, q1 * 0.38f), sr, p.filterMode);
                f1OutR = f1bR.process(midR, cut1Hz, std::max(0.7f, q1 * 0.38f), sr, p.filterMode);
            }

            float f2OutL = 0.0f, f2OutR = 0.0f;
            if (p.filt2On)
            {
                const float f2Off = (p.cutoff2 - 0.5f) * 0.72f + (p.lfo2Dest == 1 ? lfoVal * 0.12f : 0.0f);
                const float cut2Hz = cutoffNormToHz(std::clamp(cut1Norm + f2Off, 0.02f, 0.98f));
                const int f2Mode = (p.filterMode == 2) ? 0 : p.filterMode;
                f2OutL = f2L.process(sigL, cut2Hz, std::max(0.7f, q1 * 0.55f), sr, f2Mode);
                f2OutR = f2R.process(sigR, cut2Hz, std::max(0.7f, q1 * 0.55f), sr, f2Mode);
            }

            const float fBal = p.filt2On ? p.filterBalance : 0.0f;
            float mixedL = f1OutL * (1.0f - fBal * 0.58f) + f2OutL * (fBal * 0.82f);
            float mixedR = f1OutR * (1.0f - fBal * 0.58f) + f2OutR * (fBal * 0.82f);

            // Auto-Pan LFO2
            if (p.lfo2Dest == 4)
            {
                const float panL = 0.75f - lfoVal * 0.35f;
                const float panR = 0.75f + lfoVal * 0.35f;
                mixedL *= panL;
                mixedR *= panR;
            }

            const float finalGain = ampVal * velocity * 0.42f;
            outL = mixedL * finalGain;
            outR = mixedR * finalGain;
        }
    };

    // Simple 1st-order Allpass filter for 4-stage Virus Phaser
    struct AllpassStage
    {
        float zm1 = 0.0f;
        void reset() noexcept { zm1 = 0.0f; }
        float process(float x, float a) noexcept
        {
            const float y = -a * x + zm1;
            zm1 = x + a * y;
            return y;
        }
    };

    // Complete Polyphonic Virus TI2 Engine + Arpeggiator + Master Stereo FX Rack
    class VirusEngine
    {
    public:
        static constexpr int kMaxVoices = 12;

        void prepare(double sampleRate, int maxBlockSize)
        {
            sr = static_cast<float>(sampleRate);
            for (auto& v : voices) v.active = false;
            heldNotes.clear();
            arpActiveNote = -1;

            // Pre-allocate Delay & Chorus buffers (up to 2.2s delay)
            const size_t delayCap = static_cast<size_t>(sr * 2.2f) + 64;
            delayBufL.assign(delayCap, 0.0f);
            delayBufR.assign(delayCap, 0.0f);
            delayWritePos = 0;
            delayLpL = 0.0f;
            delayLpR = 0.0f;

            const size_t chCap = static_cast<size_t>(sr * 0.08f) + 64;
            chorusBufL.assign(chCap, 0.0f);
            chorusBufR.assign(chCap, 0.0f);
            chorusWritePos = 0;
            chorusLfoPhase = 0.0f;

            for (auto& ap : phaserL) ap.reset();
            for (auto& ap : phaserR) ap.reset();
            phaserFbL = 0.0f;
            phaserFbR = 0.0f;
            phaserLfoPhase = 0.0f;

            juce::dsp::ProcessSpec spec{ sampleRate, static_cast<juce::uint32>(maxBlockSize), 1 };
            eqLowL.prepare(spec);  eqLowR.prepare(spec);
            eqMidL.prepare(spec);  eqMidR.prepare(spec);
            eqHighL.prepare(spec); eqHighR.prepare(spec);

            reverb.setSampleRate(sampleRate);
            reverb.reset();

            arpSampleCounter = 0.0;
            arpStepIndex = 0;
        }

        void panic() noexcept
        {
            for (auto& v : voices)
            {
                v.active = false;
                v.ampEnv.reset();
                v.filtEnv.reset();
            }
            heldNotes.clear();
            arpActiveNote = -1;
            auditionRemainingSamples = 0;
        }

        void triggerAuditionChord() noexcept
        {
            // Trigger F minor uplifting trance triad for 0.55s
            const int chord[3] = { 53, 56, 60 };
            for (int n : chord)
                triggerVoiceInternal(n, 0.88f, lastParams);
            auditionRemainingSamples = static_cast<int>(sr * 0.52f);
        }

        void handleMidiMessage(const juce::MidiMessage& msg, const LiveParams& p) noexcept
        {
            if (msg.isNoteOn())
            {
                const int note = msg.getNoteNumber();
                const float vel = msg.getFloatVelocity();
                if (std::find(heldNotes.begin(), heldNotes.end(), note) == heldNotes.end())
                    heldNotes.push_back(note);

                if (!p.arpOn)
                    triggerVoiceInternal(note, vel, p);
            }
            else if (msg.isNoteOff())
            {
                const int note = msg.getNoteNumber();
                heldNotes.erase(std::remove(heldNotes.begin(), heldNotes.end(), note), heldNotes.end());

                if (!p.arpOn)
                {
                    releaseVoiceInternal(note, p);
                    if (p.mono && !heldNotes.empty())
                        triggerVoiceInternal(heldNotes.back(), 0.85f, p);
                }
                else if (heldNotes.empty() && arpActiveNote >= 0)
                {
                    releaseVoiceInternal(arpActiveNote, p);
                    arpActiveNote = -1;
                }
            }
            else if (msg.isAllNotesOff() || msg.isAllSoundOff())
            {
                panic();
            }
            else if (msg.isPitchWheel())
            {
                const float norm = (static_cast<float>(msg.getPitchWheelValue()) - 8192.0f) / 8192.0f;
                midiPitchBendSemis = norm * 2.0f;
            }
            else if (msg.isController() && msg.getControllerNumber() == 1)
            {
                midiModWheel = static_cast<float>(msg.getControllerValue()) / 127.0f;
            }
        }

        int getActiveVoiceCount() const noexcept
        {
            int c = 0;
            for (const auto& v : voices) if (v.active) ++c;
            return c;
        }

        void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi, LiveParams p)
        {
            p.pitchBendSemis = midiPitchBendSemis;
            p.modWheel = midiModWheel;
            lastParams = p;

            const int numSamples = buffer.getNumSamples();
            const int numCh = buffer.getNumChannels();
            buffer.clear();

            // Update 3-Band Virus EQ coefficients once per block
            updateEqCoeffs(p);

            // Update Reverb parameters once per block
            juce::Reverb::Parameters rp;
            rp.roomSize = 0.55f + p.reverbTime * 0.42f;
            rp.damping  = 0.15f + p.reverbDamp * 0.72f;
            rp.width    = 0.96f;
            rp.wetLevel = p.reverbOn ? (p.reverbSend * 0.58f) : 0.0f;
            rp.dryLevel = 1.0f;
            rp.freezeMode = 0.0f;
            reverb.setParameters(rp);

            auto midiIt = midi.cbegin();
            const double samplesPer16th = (60.0 / std::max(60.0, static_cast<double>(p.hostBpm)) / 4.0) * static_cast<double>(sr);

            // Delay setup (tempo-synced dotted 8th / 8th ping pong)
            static constexpr float kDelayDivs[5] = { 0.25f, 0.375f, 0.50f, 0.75f, 1.0f };
            const int dIdx = std::clamp(static_cast<int>(p.delayTime * 5.0f), 0, 4);
            const float beatSec = 60.0f / std::max(60.0f, p.hostBpm);
            const size_t delaySamplesL = std::clamp(static_cast<size_t>(beatSec * kDelayDivs[dIdx] * sr), static_cast<size_t>(64), delayBufL.size() - 2);
            const size_t delaySamplesR = std::clamp(static_cast<size_t>(static_cast<float>(delaySamplesL) * 0.75f), static_cast<size_t>(64), delayBufR.size() - 2);
            const float delayFb = p.delayOn ? std::clamp(p.delayFeedback * 0.76f, 0.0f, 0.80f) : 0.0f;
            const float delaySendAmt = p.delayOn ? (p.delaySend * 0.56f) : 0.0f;
            const float delayDampAlpha = 0.14f + (1.0f - p.reverbDamp) * 0.42f;

            // Distortion drive
            const float distMix = p.distOn ? p.distMix : 0.0f;
            const float distDrive = 1.0f + p.distIntensity * 14.0f;
            const float distNorm = 1.0f / std::tanh(distDrive);

            // Chorus params
            const float chMix = p.chorusOn ? p.chorusMix * 0.65f : 0.0f;
            const float chRate = 0.25f + p.chorusIntensity * 2.0f;
            const float chDepthSamples = (0.002f + p.chorusIntensity * 0.0055f) * sr;

            // Phaser params
            const float phMix = p.phaserOn ? p.phaserMix * 0.62f : 0.0f;
            const float phRate = 0.16f + p.phaserIntensity * 2.2f;
            const float phFb = 0.18f + p.phaserIntensity * 0.48f;

            float* outL = buffer.getWritePointer(0);
            float* outR = (numCh > 1) ? buffer.getWritePointer(1) : nullptr;

            for (int i = 0; i < numSamples; ++i)
            {
                // Sample-accurate MIDI dispatch
                while (midiIt != midi.cend() && (*midiIt).samplePosition <= i)
                {
                    handleMidiMessage((*midiIt).getMessage(), p);
                    ++midiIt;
                }

                // Audition chord release timer
                if (auditionRemainingSamples > 0)
                {
                    if (--auditionRemainingSamples == 0)
                    {
                        releaseVoiceInternal(53, p);
                        releaseVoiceInternal(56, p);
                        releaseVoiceInternal(60, p);
                    }
                }

                // Host-Synced Arpeggiator
                if (p.arpOn && !heldNotes.empty())
                {
                    if (arpSampleCounter <= 0.0)
                    {
                        stepArpeggiator(p);
                        arpSampleCounter += samplesPer16th;
                    }
                    else if (arpSampleCounter < samplesPer16th * 0.18 && arpActiveNote >= 0)
                    {
                        releaseVoiceInternal(arpActiveNote, p);
                        arpActiveNote = -1;
                    }
                    arpSampleCounter -= 1.0;
                }
                else
                {
                    arpSampleCounter = 0.0;
                }

                // Sum Voices
                float sumL = 0.0f, sumR = 0.0f;
                for (auto& v : voices)
                {
                    if (v.active)
                    {
                        float vl = 0.0f, vr = 0.0f;
                        v.renderSample(p, sr, vl, vr);
                        sumL += vl;
                        sumR += vr;
                    }
                }

                // 1. Distortion Stage
                if (distMix > 0.001f)
                {
                    const float dL = std::tanh(sumL * distDrive) * distNorm;
                    const float dR = std::tanh(sumR * distDrive) * distNorm;
                    sumL = sumL * (1.0f - distMix * 0.55f) + dL * (distMix * 0.85f);
                    sumR = sumR * (1.0f - distMix * 0.55f) + dR * (distMix * 0.85f);
                }

                // 2. Stereo Hyper-Chorus
                {
                    chorusBufL[chorusWritePos] = sumL;
                    chorusBufR[chorusWritePos] = sumR;
                    chorusLfoPhase += chRate / sr;
                    if (chorusLfoPhase >= 1.0f) chorusLfoPhase -= 1.0f;
                    const float lfoL = std::sin(chorusLfoPhase * juce::MathConstants<float>::twoPi);
                    const float lfoR = std::cos(chorusLfoPhase * juce::MathConstants<float>::twoPi);

                    if (chMix > 0.001f)
                    {
                        const float tapL = readFracDelay(chorusBufL, chorusWritePos, 0.015f * sr + lfoL * chDepthSamples);
                        const float tapR = readFracDelay(chorusBufR, chorusWritePos, 0.020f * sr + lfoR * chDepthSamples);
                        sumL = sumL * (1.0f - chMix * 0.35f) + tapL * chMix;
                        sumR = sumR * (1.0f - chMix * 0.35f) + tapR * chMix;
                    }
                    chorusWritePos = (chorusWritePos + 1) % chorusBufL.size();
                }

                // 3. 4-Stage Stereo Phaser
                if (phMix > 0.001f)
                {
                    phaserLfoPhase += phRate / sr;
                    if (phaserLfoPhase >= 1.0f) phaserLfoPhase -= 1.0f;
                    const float sweep = 0.5f + 0.5f * std::sin(phaserLfoPhase * juce::MathConstants<float>::twoPi);
                    const float freqHz = 280.0f + sweep * 2600.0f;
                    const float w = std::tan(juce::MathConstants<float>::pi * std::min(freqHz, sr * 0.4f) / sr);
                    const float a = (1.0f - w) / (1.0f + w);

                    float pL = sumL + phaserFbL * phFb;
                    float pR = sumR + phaserFbR * phFb;
                    for (int s = 0; s < 4; ++s)
                    {
                        pL = phaserL[static_cast<size_t>(s)].process(pL, a);
                        pR = phaserR[static_cast<size_t>(s)].process(pR, a);
                    }
                    phaserFbL = std::clamp(pL, -2.0f, 2.0f);
                    phaserFbR = std::clamp(pR, -2.0f, 2.0f);
                    sumL = sumL * (1.0f - phMix * 0.4f) + pL * phMix;
                    sumR = sumR * (1.0f - phMix * 0.4f) + pR * phMix;
                }

                // 4. 3-Band EQ
                sumL = eqHighL.processSample(eqMidL.processSample(eqLowL.processSample(sumL)));
                sumR = eqHighR.processSample(eqMidR.processSample(eqLowR.processSample(sumR)));

                // 5. Tempo-Synced Stereo Ping-Pong Delay
                {
                    const size_t readL = (delayWritePos + delayBufL.size() - delaySamplesL) % delayBufL.size();
                    const size_t readR = (delayWritePos + delayBufR.size() - delaySamplesR) % delayBufR.size();
                    const float dOutL = delayBufL[readL];
                    const float dOutR = delayBufR[readR];

                    delayLpL += delayDampAlpha * (dOutL - delayLpL);
                    delayLpR += delayDampAlpha * (dOutR - delayLpR);

                    delayBufL[delayWritePos] = std::clamp(sumL * delaySendAmt + delayLpR * delayFb, -3.0f, 3.0f);
                    delayBufR[delayWritePos] = std::clamp(sumR * delaySendAmt + delayLpL * delayFb, -3.0f, 3.0f);
                    delayWritePos = (delayWritePos + 1) % delayBufL.size();

                    sumL += dOutL;
                    sumR += dOutR;
                }

                // Master volume + soft-knee club ceiling
                const float gain = p.masterVolume * 0.92f;
                outL[i] = std::tanh(sumL * gain);
                if (outR != nullptr)
                    outR[i] = std::tanh(sumR * gain);
            }

            // 6. Lush Stereo Trance Cathedral Reverb (block-based)
            if (p.reverbOn && p.reverbSend > 0.002f)
            {
                if (outR != nullptr)
                    reverb.processStereo(outL, outR, numSamples);
                else
                    reverb.processMono(outL, numSamples);
            }
        }

    private:
        float sr = 44100.0f;
        uint64_t voiceStamp = 0;
        float lastNoteFreq = 220.0f;
        float midiPitchBendSemis = 0.0f;
        float midiModWheel = 0.0f;
        LiveParams lastParams;

        std::array<VirusVoice, kMaxVoices> voices;
        std::vector<int> heldNotes;
        int arpActiveNote = -1;
        double arpSampleCounter = 0.0;
        int arpStepIndex = 0;
        int auditionRemainingSamples = 0;

        // FX state
        std::vector<float> delayBufL, delayBufR;
        size_t delayWritePos = 0;
        float delayLpL = 0.0f, delayLpR = 0.0f;

        std::vector<float> chorusBufL, chorusBufR;
        size_t chorusWritePos = 0;
        float chorusLfoPhase = 0.0f;

        std::array<AllpassStage, 4> phaserL, phaserR;
        float phaserFbL = 0.0f, phaserFbR = 0.0f;
        float phaserLfoPhase = 0.0f;

        juce::dsp::IIR::Filter<float> eqLowL, eqLowR, eqMidL, eqMidR, eqHighL, eqHighR;
        juce::Reverb reverb;

        static float readFracDelay(const std::vector<float>& buf, size_t writePos, float delaySamples) noexcept
        {
            const size_t n = buf.size();
            const float clamped = std::clamp(delaySamples, 1.0f, static_cast<float>(n - 2));
            const float readPos = static_cast<float>(writePos) - clamped;
            const float wrapped = (readPos < 0.0f) ? (readPos + static_cast<float>(n)) : readPos;
            const size_t i0 = static_cast<size_t>(wrapped) % n;
            const size_t i1 = (i0 + 1) % n;
            const float frac = wrapped - std::floor(wrapped);
            return buf[i0] * (1.0f - frac) + buf[i1] * frac;
        }

        void updateEqCoeffs(const LiveParams& p)
        {
            const float lowDb  = (p.eqLow  - 0.5f) * 18.0f;
            const float midDb  = (p.eqMid  - 0.5f) * 16.0f;
            const float highDb = (p.eqHigh - 0.5f) * 18.0f;

            auto cLow  = juce::dsp::IIR::Coefficients<float>::makeLowShelf(sr, 140.0f, 0.707f, juce::Decibels::decibelsToGain(lowDb));
            auto cMid  = juce::dsp::IIR::Coefficients<float>::makePeakFilter(sr, 1450.0f, 1.1f, juce::Decibels::decibelsToGain(midDb));
            auto cHigh = juce::dsp::IIR::Coefficients<float>::makeHighShelf(sr, 5200.0f, 0.707f, juce::Decibels::decibelsToGain(highDb));

            *eqLowL.coefficients  = *cLow;  *eqLowR.coefficients  = *cLow;
            *eqMidL.coefficients  = *cMid;  *eqMidR.coefficients  = *cMid;
            *eqHighL.coefficients = *cHigh; *eqHighR.coefficients = *cHigh;
        }

        void triggerVoiceInternal(int rawMidi, float vel, const LiveParams& p) noexcept
        {
            const int note = std::clamp(rawMidi + p.octaveShift * 12, 24, 108);
            ++voiceStamp;

            if (p.mono)
            {
                const bool wasActive = voices[0].active;
                voices[0].startNote(note, vel, wasActive ? voices[0].currentFreq : 0.0f, voiceStamp, !wasActive);
                lastNoteFreq = voices[0].targetFreq;
                for (size_t i = 1; i < static_cast<size_t>(kMaxVoices); ++i)
                    if (voices[i].active) voices[i].stopNote();
                return;
            }

            // Re-use same note voice, or free voice, or steal oldest voice
            VirusVoice* chosen = nullptr;
            for (auto& v : voices)
            {
                if (v.active && v.midiNote == note) { chosen = &v; break; }
            }
            if (!chosen)
            {
                for (auto& v : voices)
                {
                    if (!v.active) { chosen = &v; break; }
                }
            }
            if (!chosen)
            {
                chosen = &voices[0];
                for (auto& v : voices)
                    if (v.age < chosen->age) chosen = &v;
            }

            chosen->startNote(note, vel, 0.0f, voiceStamp, true);
            lastNoteFreq = chosen->targetFreq;
        }

        void releaseVoiceInternal(int rawMidi, const LiveParams& p) noexcept
        {
            const int note = std::clamp(rawMidi + p.octaveShift * 12, 24, 108);
            for (auto& v : voices)
            {
                if (v.active && v.midiNote == note)
                    v.stopNote();
            }
        }

        void stepArpeggiator(const LiveParams& p) noexcept
        {
            if (heldNotes.empty()) return;
            if (arpActiveNote >= 0)
            {
                releaseVoiceInternal(arpActiveNote, p);
                arpActiveNote = -1;
            }

            std::vector<int> sorted = heldNotes;
            std::sort(sorted.begin(), sorted.end());

            static constexpr int kPats[4][8] = {
                {   0, 12,  0, 12,  7, 12,  0, 12 }, // TRANCE 16
                {   0,  0, 12,  0,  3,  0, 10, 12 }, // TECH ACID
                { -12,  0,  0,  0,-12,  0,  0,  0 }, // ROLL BASS
                {   0,-99,  0,  0,-99,  0,  0,-99 }  // TRANCE GATE
            };

            int noteToPlay = -1;
            const int pat = std::clamp(p.arpPattern, 0, 6);
            if (pat < 4)
            {
                const int off = kPats[pat][arpStepIndex % 8];
                if (off != -99)
                {
                    const int root = sorted[static_cast<size_t>((arpStepIndex / 2) % static_cast<int>(sorted.size()))];
                    noteToPlay = root + off;
                }
            }
            else if (pat == 4) // UP
            {
                noteToPlay = sorted[static_cast<size_t>(arpStepIndex % static_cast<int>(sorted.size()))];
            }
            else if (pat == 5) // DOWN
            {
                const int n = static_cast<int>(sorted.size());
                noteToPlay = sorted[static_cast<size_t>((n - 1) - (arpStepIndex % n))];
            }
            else // UP/DOWN
            {
                const int n = static_cast<int>(sorted.size());
                if (n == 1) noteToPlay = sorted[0];
                else
                {
                    const int span = 2 * n - 2;
                    const int pos = arpStepIndex % span;
                    noteToPlay = sorted[static_cast<size_t>(pos < n ? pos : (span - pos))];
                }
            }

            if (noteToPlay >= 0)
            {
                triggerVoiceInternal(noteToPlay, 0.88f, p);
                arpActiveNote = noteToPlay;
            }
            ++arpStepIndex;
        }
    };
}
