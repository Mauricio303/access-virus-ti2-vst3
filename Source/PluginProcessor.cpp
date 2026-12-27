#include "PluginProcessor.h"
#include "PluginEditor.h"

VirusTI2AudioProcessor::VirusTI2AudioProcessor()
    : AudioProcessor(BusesProperties()
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "VirusTI2State", createVirusParameterLayout())
{
    loadPreset(0);
}

void VirusTI2AudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    engine.prepare(sampleRate, samplesPerBlock);
    beatAccumulator = 0.0;
}

void VirusTI2AudioProcessor::releaseResources()
{
    engine.panic();
}

bool VirusTI2AudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    return true;
}

VirusDsp::LiveParams VirusTI2AudioProcessor::snapshotParams() const noexcept
{
    auto getF = [&](const char* id) -> float
    {
        if (auto* v = apvts.getRawParameterValue(id)) return v->load();
        return 0.0f;
    };
    auto getI = [&](const char* id) -> int   { return static_cast<int>(std::lround(getF(id))); };
    auto getB = [&](const char* id) -> bool  { return getF(id) >= 0.5f; };

    VirusDsp::LiveParams p;
    p.masterVolume  = getF(VirusParams::masterVolume);
    p.oscMode       = getI(VirusParams::oscMode);
    p.oscShape      = getF(VirusParams::oscShape);
    p.oscWavePW     = getF(VirusParams::oscWavePW);
    p.oscSemitone   = getI(VirusParams::oscSemitone);
    p.oscDetune     = getF(VirusParams::oscDetune);
    p.osc3On        = getB(VirusParams::osc3On);
    p.mono          = getB(VirusParams::mono);
    p.sync          = getB(VirusParams::sync);
    p.fmAmount      = getF(VirusParams::fmAmount);
    p.portamento    = getF(VirusParams::portamento);

    p.oscBalance    = getF(VirusParams::oscBalance);
    p.subVolume     = getF(VirusParams::subVolume);
    p.oscVolume     = getF(VirusParams::oscVolume);
    p.noiseVolume   = getF(VirusParams::noiseVolume);

    p.cutoff1       = getF(VirusParams::cutoff1);
    p.resonance     = getF(VirusParams::resonance);
    p.envAmount     = getF(VirusParams::envAmount);
    p.filterBalance = getF(VirusParams::filterBalance);
    p.cutoff2       = getF(VirusParams::cutoff2);
    p.filterMode    = getI(VirusParams::filterMode);
    p.filt1On       = getB(VirusParams::filt1On);
    p.filt2On       = getB(VirusParams::filt2On);

    p.fEnvA         = getF(VirusParams::fEnvA);
    p.fEnvD         = getF(VirusParams::fEnvD);
    p.fEnvS         = getF(VirusParams::fEnvS);
    p.fEnvR         = getF(VirusParams::fEnvR);
    p.aEnvA         = getF(VirusParams::aEnvA);
    p.aEnvD         = getF(VirusParams::aEnvD);
    p.aEnvS         = getF(VirusParams::aEnvS);
    p.aEnvR         = getF(VirusParams::aEnvR);

    p.lfoRate       = getF(VirusParams::lfoRate);
    p.lfoWave       = getI(VirusParams::lfoWave);
    p.lfo1Dest      = getI(VirusParams::lfo1Dest);
    p.lfo2Dest      = getI(VirusParams::lfo2Dest);

    p.delayOn       = getB(VirusParams::delayOn);
    p.delaySend     = getF(VirusParams::delaySend);
    p.delayTime     = getF(VirusParams::delayTime);
    p.delayFeedback = getF(VirusParams::delayFeedback);
    p.reverbOn      = getB(VirusParams::reverbOn);
    p.reverbSend    = getF(VirusParams::reverbSend);
    p.reverbTime    = getF(VirusParams::reverbTime);
    p.reverbDamp    = getF(VirusParams::reverbDamp);
    p.eqLow         = getF(VirusParams::eqLow);
    p.eqMid         = getF(VirusParams::eqMid);
    p.eqHigh        = getF(VirusParams::eqHigh);

    p.distOn        = getB(VirusParams::distOn);
    p.distMix       = getF(VirusParams::distMix);
    p.distIntensity = getF(VirusParams::distIntensity);
    p.chorusOn      = getB(VirusParams::chorusOn);
    p.chorusMix     = getF(VirusParams::chorusMix);
    p.chorusIntensity = getF(VirusParams::chorusIntensity);
    p.phaserOn      = getB(VirusParams::phaserOn);
    p.phaserMix     = getF(VirusParams::phaserMix);
    p.phaserIntensity = getF(VirusParams::phaserIntensity);

    p.arpOn         = getB(VirusParams::arpOn);
    p.arpPattern    = getI(VirusParams::arpPattern);
    p.octaveShift   = getI(VirusParams::octaveShift);

    p.hostBpm       = lastHostBpm.load();
    return p;
}

void VirusTI2AudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;

    // Sync to Ableton Live 11 / Host BPM if available
    float bpm = manualBpm.load();
    if (auto* ph = getPlayHead())
    {
        if (auto pos = ph->getPosition())
        {
            if (auto hostBpm = pos->getBpm())
            {
                if (*hostBpm >= 40.0 && *hostBpm <= 300.0)
                    bpm = static_cast<float>(*hostBpm);
            }
        }
    }
    lastHostBpm.store(bpm);

    // Update BPM LED pulse phase
    const double sr = getSampleRate() > 0.0 ? getSampleRate() : 44100.0;
    const double beatsPerBlock = (static_cast<double>(buffer.getNumSamples()) / sr) * (static_cast<double>(bpm) / 60.0);
    beatAccumulator = std::fmod(beatAccumulator + beatsPerBlock, 1.0);
    bpmPulseOn.store(beatAccumulator < 0.20);

    if (panicRequested.exchange(false))
        engine.panic();

    auto live = snapshotParams();
    live.hostBpm = bpm;

    if (auditionRequested.exchange(false))
        engine.triggerAuditionChord();

    engine.processBlock(buffer, midiMessages, live);
    activeVoiceCount.store(engine.getActiveVoiceCount());
}

void VirusTI2AudioProcessor::setParamValue(const char* id, float plainValue)
{
    if (auto* param = apvts.getParameter(id))
    {
        const float norm = param->convertTo0to1(plainValue);
        param->setValueNotifyingHost(norm);
    }
}

void VirusTI2AudioProcessor::loadPreset(int index)
{
    const auto& presets = getVirusPresets();
    if (presets.empty()) return;

    currentProgramIndex = ((index % static_cast<int>(presets.size())) + static_cast<int>(presets.size())) % static_cast<int>(presets.size());
    const auto& d = presets[static_cast<size_t>(currentProgramIndex)];

    setParamValue(VirusParams::masterVolume,  d.masterVolume);
    setParamValue(VirusParams::oscMode,       static_cast<float>(d.oscMode));
    setParamValue(VirusParams::oscShape,      d.oscShape);
    setParamValue(VirusParams::oscWavePW,     d.oscWavePW);
    setParamValue(VirusParams::oscSemitone,   static_cast<float>(d.oscSemitone));
    setParamValue(VirusParams::oscDetune,     d.oscDetune);
    setParamValue(VirusParams::osc3On,        d.osc3On ? 1.0f : 0.0f);
    setParamValue(VirusParams::mono,          d.mono ? 1.0f : 0.0f);
    setParamValue(VirusParams::sync,          d.sync ? 1.0f : 0.0f);
    setParamValue(VirusParams::fmAmount,      d.fmAmount);
    setParamValue(VirusParams::portamento,    d.portamento);

    setParamValue(VirusParams::oscBalance,    d.oscBalance);
    setParamValue(VirusParams::subVolume,     d.subVolume);
    setParamValue(VirusParams::oscVolume,     d.oscVolume);
    setParamValue(VirusParams::noiseVolume,   d.noiseVolume);

    setParamValue(VirusParams::cutoff1,       d.cutoff1);
    setParamValue(VirusParams::resonance,     d.resonance);
    setParamValue(VirusParams::envAmount,     d.envAmount);
    setParamValue(VirusParams::filterBalance, d.filterBalance);
    setParamValue(VirusParams::cutoff2,       d.cutoff2);
    setParamValue(VirusParams::filterMode,    static_cast<float>(d.filterMode));
    setParamValue(VirusParams::filt1On,       d.filt1On ? 1.0f : 0.0f);
    setParamValue(VirusParams::filt2On,       d.filt2On ? 1.0f : 0.0f);

    setParamValue(VirusParams::fEnvA,         d.fEnvA);
    setParamValue(VirusParams::fEnvD,         d.fEnvD);
    setParamValue(VirusParams::fEnvS,         d.fEnvS);
    setParamValue(VirusParams::fEnvR,         d.fEnvR);
    setParamValue(VirusParams::aEnvA,         d.aEnvA);
    setParamValue(VirusParams::aEnvD,         d.aEnvD);
    setParamValue(VirusParams::aEnvS,         d.aEnvS);
    setParamValue(VirusParams::aEnvR,         d.aEnvR);

    setParamValue(VirusParams::lfoRate,       d.lfoRate);
    setParamValue(VirusParams::lfoWave,       static_cast<float>(d.lfoWave));
    setParamValue(VirusParams::lfo1Dest,      static_cast<float>(d.lfo1Dest));
    setParamValue(VirusParams::lfo2Dest,      static_cast<float>(d.lfo2Dest));

    setParamValue(VirusParams::delayOn,       d.delayOn ? 1.0f : 0.0f);
    setParamValue(VirusParams::delaySend,     d.delaySend);
    setParamValue(VirusParams::delayTime,     d.delayTime);
    setParamValue(VirusParams::delayFeedback, d.delayFeedback);
    setParamValue(VirusParams::reverbOn,      d.reverbOn ? 1.0f : 0.0f);
    setParamValue(VirusParams::reverbSend,    d.reverbSend);
    setParamValue(VirusParams::reverbTime,    d.reverbTime);
    setParamValue(VirusParams::reverbDamp,    d.reverbDamp);
    setParamValue(VirusParams::eqLow,         d.eqLow);
    setParamValue(VirusParams::eqMid,         d.eqMid);
    setParamValue(VirusParams::eqHigh,        d.eqHigh);

    setParamValue(VirusParams::distOn,        d.distOn ? 1.0f : 0.0f);
    setParamValue(VirusParams::distMix,       d.distMix);
    setParamValue(VirusParams::distIntensity, d.distIntensity);
    setParamValue(VirusParams::chorusOn,      d.chorusOn ? 1.0f : 0.0f);
    setParamValue(VirusParams::chorusMix,     d.chorusMix);
    setParamValue(VirusParams::chorusIntensity, d.chorusIntensity);
    setParamValue(VirusParams::phaserOn,      d.phaserOn ? 1.0f : 0.0f);
    setParamValue(VirusParams::phaserMix,     d.phaserMix);
    setParamValue(VirusParams::phaserIntensity, d.phaserIntensity);

    setParamValue(VirusParams::arpOn,         d.arpOn ? 1.0f : 0.0f);
    setParamValue(VirusParams::arpPattern,    static_cast<float>(d.arpPattern));
}

void VirusTI2AudioProcessor::randomizeTrancePatch()
{
    auto& rng = juce::Random::getSystemRandom();
    setParamValue(VirusParams::oscMode,    rng.nextBool() ? 0.0f : 1.0f);
    setParamValue(VirusParams::oscShape,   rng.nextFloat() * 0.55f);
    setParamValue(VirusParams::oscDetune,  0.35f + rng.nextFloat() * 0.58f);
    setParamValue(VirusParams::fmAmount,   rng.nextFloat() * 0.52f);
    setParamValue(VirusParams::cutoff1,    0.25f + rng.nextFloat() * 0.65f);
    setParamValue(VirusParams::resonance,  0.18f + rng.nextFloat() * 0.65f);
    setParamValue(VirusParams::envAmount,  0.40f + rng.nextFloat() * 0.52f);
    setParamValue(VirusParams::distOn,     1.0f);
    setParamValue(VirusParams::distMix,    0.15f + rng.nextFloat() * 0.60f);
    setParamValue(VirusParams::delayOn,    1.0f);
    setParamValue(VirusParams::reverbOn,   1.0f);
}

int VirusTI2AudioProcessor::getNumPrograms()
{
    return static_cast<int>(getVirusPresets().size());
}

int VirusTI2AudioProcessor::getCurrentProgram()
{
    return currentProgramIndex;
}

void VirusTI2AudioProcessor::setCurrentProgram(int index)
{
    loadPreset(index);
}

const juce::String VirusTI2AudioProcessor::getProgramName(int index)
{
    const auto& presets = getVirusPresets();
    if (index >= 0 && index < static_cast<int>(presets.size()))
        return juce::String(presets[static_cast<size_t>(index)].bank) + " " + presets[static_cast<size_t>(index)].name;
    return {};
}

void VirusTI2AudioProcessor::changeProgramName(int, const juce::String&) {}

void VirusTI2AudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty("currentProgram", currentProgramIndex, nullptr);
    if (auto xml = state.createXml())
        copyXmlToBinary(*xml, destData);
}

void VirusTI2AudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary(data, sizeInBytes))
    {
        if (xml->hasTagName(apvts.state.getType()))
        {
            auto tree = juce::ValueTree::fromXml(*xml);
            currentProgramIndex = static_cast<int>(tree.getProperty("currentProgram", 0));
            apvts.replaceState(tree);
        }
    }
}

juce::AudioProcessorEditor* VirusTI2AudioProcessor::createEditor()
{
    return new VirusTI2AudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new VirusTI2AudioProcessor();
}
