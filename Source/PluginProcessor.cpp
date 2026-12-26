#include "PluginProcessor.h"

namespace
{
    using APVTS  = juce::AudioProcessorValueTreeState;
    using Layout = APVTS::ParameterLayout;
    using Group  = juce::AudioProcessorParameterGroup;
    using Range  = juce::NormalisableRange<float>;

    juce::ParameterID pid (const char* id)  { return { id, toto::id::versionHint }; }

    /** Rango con el punto medio del control en 'centre' (frecuencias, tiempos). */
    Range skewed (float lo, float hi, float step, float centre)
    {
        Range r (lo, hi, step);
        r.setSkewForCentre (centre);
        return r;
    }

    void addFloat (Group& g, const char* id, const juce::String& name,
                   Range range, float def, const juce::String& unit, int decimals = 1)
    {
        auto toText = [decimals] (float v, int)
        {
            return decimals > 0 ? juce::String (v, decimals) : juce::String (juce::roundToInt (v));
        };

        g.addChild (std::make_unique<juce::AudioParameterFloat> (
            pid (id), name, range, def,
            juce::AudioParameterFloatAttributes().withLabel (unit)
                                                 .withStringFromValueFunction (toText)));
    }

    void addBool (Group& g, const char* id, const juce::String& name, bool def)
    {
        g.addChild (std::make_unique<juce::AudioParameterBool> (pid (id), name, def));
    }

    void addChoice (Group& g, const char* id, const juce::String& name,
                    const juce::StringArray& choices, int def)
    {
        g.addChild (std::make_unique<juce::AudioParameterChoice> (pid (id), name, choices, def));
    }

    std::unique_ptr<Group> makeGroup (const char* id, const juce::String& name)
    {
        return std::make_unique<Group> (id, name, " | ");
    }
}

//==============================================================================
Layout TotoTuneAudioProcessor::createParameterLayout()
{
    namespace id = toto::id;
    Layout layout;

    const Range percent { 0.0f, 100.0f, 0.1f };

    {
        auto g = makeGroup ("global", "Global");
        addFloat (*g, id::in_gain,  "In",  { -24.0f, 24.0f, 0.1f }, 0.0f, "dB");
        addFloat (*g, id::out_gain, "Out", { -24.0f, 12.0f, 0.1f }, 0.0f, "dB");
        addBool  (*g, id::low_latency, "Low Latency", false);
        addBool  (*g, id::bypass,      "Bypass",      false);
        layout.add (std::move (g));
    }
    {   // 2. Gate
        auto g = makeGroup ("gate", "Gate");
        addBool  (*g, id::gate_on, "Gate On", true);
        addFloat (*g, id::gate_threshold,  "Gate Threshold",  { -80.0f, 0.0f, 0.1f }, -50.0f, "dB");
        addFloat (*g, id::gate_attack,     "Gate Attack",     skewed (0.1f, 50.0f, 0.1f, 5.0f), 0.5f, "ms");
        addFloat (*g, id::gate_hold,       "Gate Hold",       skewed (0.0f, 500.0f, 1.0f, 60.0f), 20.0f, "ms", 0);
        addFloat (*g, id::gate_release,    "Gate Release",    { 50.0f, 300.0f, 1.0f }, 150.0f, "ms", 0);
        addFloat (*g, id::gate_hysteresis, "Gate Hysteresis", { 0.0f, 12.0f, 0.1f }, 4.0f, "dB");
        layout.add (std::move (g));
    }
    {   // 3. Tune
        auto g = makeGroup ("tune", "Tune");
        addBool   (*g, id::tune_on, "Tune On", true);
        addChoice (*g, id::tune_key,   "Key",   toto::keyNames,   0);
        addChoice (*g, id::tune_scale, "Scale", toto::scaleNames, 0);
        addFloat  (*g, id::tune_retune,   "Retune Speed", skewed (0.0f, 100.0f, 0.1f, 30.0f), 20.0f, "ms");
        addFloat  (*g, id::tune_humanize, "Humanize",     percent, 20.0f, "%", 0);
        layout.add (std::move (g));
    }
    {   // 4. EQ
        auto g = makeGroup ("eq", "EQ");
        addBool  (*g, id::eq_on, "EQ On", true);
        addFloat (*g, id::eq_hpf_freq,  "HPF Freq",      skewed (20.0f, 250.0f, 1.0f, 90.0f), 80.0f, "Hz", 0);
        addFloat (*g, id::eq_mud_freq,  "Mud Freq",      { 250.0f, 350.0f, 1.0f }, 300.0f, "Hz", 0);
        addFloat (*g, id::eq_mud_gain,  "Mud Cut",       { -12.0f, 0.0f, 0.1f }, -3.0f, "dB");
        addFloat (*g, id::eq_pres_freq, "Presence Freq", { 2500.0f, 4500.0f, 10.0f }, 3500.0f, "Hz", 0);
        addFloat (*g, id::eq_pres_gain, "Presence Gain", { -6.0f, 9.0f, 0.1f }, 2.0f, "dB");
        addFloat (*g, id::eq_air_freq,  "Air Freq",      { 10000.0f, 14000.0f, 10.0f }, 12000.0f, "Hz", 0);
        addFloat (*g, id::eq_air_gain,  "Air Gain",      { 0.0f, 12.0f, 0.1f }, 3.0f, "dB");
        layout.add (std::move (g));
    }
    {   // 5. Comp
        auto g = makeGroup ("comp", "Comp");
        addBool  (*g, id::comp_on, "Comp On", true);
        addFloat (*g, id::comp_amount,  "Comp Amount",  percent, 40.0f, "%", 0);
        addFloat (*g, id::comp_ratio,   "Comp Ratio",   { 4.0f, 12.0f, 0.1f }, 4.0f, ":1");
        addFloat (*g, id::comp_attack,  "Comp Attack",  skewed (1.0f, 30.0f, 0.1f, 8.0f), 5.0f, "ms");
        addFloat (*g, id::comp_release, "Comp Release", skewed (50.0f, 400.0f, 1.0f, 150.0f), 120.0f, "ms", 0);
        layout.add (std::move (g));
    }
    {   // 6. De-ess
        auto g = makeGroup ("deess", "De-ess");
        addBool  (*g, id::deess_on, "De-ess On", true);
        addFloat (*g, id::deess_freq,      "De-ess Freq",      { 5000.0f, 9000.0f, 10.0f }, 6500.0f, "Hz", 0);
        addFloat (*g, id::deess_threshold, "De-ess Threshold", { -60.0f, 0.0f, 0.1f }, -28.0f, "dB");
        addFloat (*g, id::deess_range,     "De-ess Range",     { 0.0f, 18.0f, 0.1f }, 6.0f, "dB");
        layout.add (std::move (g));
    }
    {   // 7. Drive
        auto g = makeGroup ("drive", "Drive");
        addBool  (*g, id::drive_on, "Drive On", true);
        addFloat (*g, id::drive_amount, "Drive Amount", percent, 20.0f, "%", 0);
        addFloat (*g, id::drive_tone,   "Drive Tone",   skewed (2000.0f, 18000.0f, 10.0f, 7000.0f), 9000.0f, "Hz", 0);
        addFloat (*g, id::drive_mix,    "Drive Mix",    percent, 30.0f, "%", 0);
        layout.add (std::move (g));
    }
    {   // 8. Double
        auto g = makeGroup ("double", "Double");
        addBool  (*g, id::double_on, "Double On", false);
        addFloat (*g, id::double_detune, "Double Detune", { 0.0f, 12.0f, 0.1f }, 7.0f, "cents");
        addFloat (*g, id::double_delay,  "Double Delay",  { 12.0f, 25.0f, 0.1f }, 18.0f, "ms");
        addFloat (*g, id::double_mix,    "Double Mix",    percent, 25.0f, "%", 0);
        layout.add (std::move (g));
    }
    {   // 9. Chorus
        auto g = makeGroup ("chorus", "Chorus");
        addBool  (*g, id::chorus_on, "Chorus On", false);
        addFloat (*g, id::chorus_rate,  "Chorus Rate",  skewed (0.05f, 5.0f, 0.01f, 0.8f), 0.6f, "Hz", 2);
        addFloat (*g, id::chorus_depth, "Chorus Depth", percent, 35.0f, "%", 0);
        addFloat (*g, id::chorus_mix,   "Chorus Mix",   percent, 20.0f, "%", 0);
        layout.add (std::move (g));
    }
    {   // 10. Delay
        auto g = makeGroup ("delay", "Delay");
        addBool   (*g, id::delay_on, "Delay On", true);
        addChoice (*g, id::delay_division, "Delay Time", toto::delayDivisionNames, 1);
        addFloat  (*g, id::delay_feedback, "Delay Feedback", { 0.0f, 90.0f, 0.1f }, 30.0f, "%", 0);
        addFloat  (*g, id::delay_mix,      "Delay Mix",      percent, 15.0f, "%", 0);
        addFloat  (*g, id::delay_duck,     "Delay Duck",     percent, 60.0f, "%", 0);
        layout.add (std::move (g));
    }
    {   // 11. Verb
        auto g = makeGroup ("verb", "Verb");
        addBool   (*g, id::verb_on, "Verb On", true);
        addChoice (*g, id::verb_type, "Verb Type", toto::verbTypeNames, 0);
        addFloat  (*g, id::verb_predelay, "Verb Pre-Delay", { 20.0f, 60.0f, 0.1f }, 30.0f, "ms");
        addFloat  (*g, id::verb_decay,    "Verb Decay",     skewed (0.8f, 3.5f, 0.01f, 1.8f), 1.8f, "s", 2);
        addFloat  (*g, id::verb_mix,      "Verb Mix",       percent, 15.0f, "%", 0);
        addFloat  (*g, id::verb_duck,     "Verb Duck",      percent, 40.0f, "%", 0);
        layout.add (std::move (g));
    }
    {   // 12. Limit
        auto g = makeGroup ("limit", "Limit");
        addBool  (*g, id::limit_on, "Limit On", true);
        addFloat (*g, id::limit_release, "Limit Release", skewed (10.0f, 500.0f, 1.0f, 80.0f), 60.0f, "ms", 0);
        layout.add (std::move (g));
    }

    return layout;
}

//==============================================================================
TotoTuneAudioProcessor::TotoTuneAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "TotoTuneState", createParameterLayout())
{
    inGainDb  = apvts.getRawParameterValue (toto::id::in_gain);
    outGainDb = apvts.getRawParameterValue (toto::id::out_gain);
    bypassed  = apvts.getRawParameterValue (toto::id::bypass);
}

void TotoTuneAudioProcessor::prepareToPlay (double sampleRate, int)
{
    inGain.reset (sampleRate, 0.02);
    outGain.reset (sampleRate, 0.02);
    inGain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (inGainDb->load()));
    outGain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (outGainDb->load()));

    setLatencySamples (0); // Fase 2: oversampling, lookahead y afinador
}

bool TotoTuneAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto in  = layouts.getMainInputChannelSet();
    const auto out = layouts.getMainOutputChannelSet();

    // Mono->Mono, Mono->Stereo (voz típica) y Stereo->Stereo
    if (in == juce::AudioChannelSet::mono())
        return out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo();

    return in == juce::AudioChannelSet::stereo() && out == juce::AudioChannelSet::stereo();
}

void TotoTuneAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numIn      = getTotalNumInputChannels();
    const int numOut     = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();

    if (numSamples == 0 || numIn == 0)
        return;

    for (int ch = numIn; ch < numOut; ++ch)
    {
        if (numIn == 1)
            buffer.copyFrom (ch, 0, buffer, 0, 0, numSamples);
        else
            buffer.clear (ch, 0, numSamples);
    }

    const bool isBypassed = bypassed->load() > 0.5f;

    // 1. INPUT GAIN + medidor pre-cadena
    inGain.setTargetValue (juce::Decibels::decibelsToGain (inGainDb->load()));

    if (! isBypassed)
        inGain.applyGain (buffer, numSamples);

    float peak = 0.0f, rms = 0.0f;

    for (int ch = 0; ch < numOut; ++ch)
    {
        peak = juce::jmax (peak, buffer.getMagnitude (ch, 0, numSamples));
        rms  = juce::jmax (rms,  buffer.getRMSLevel  (ch, 0, numSamples));
    }

    inputPeak.store (peak);
    inputRms.store (rms);

    if (isBypassed)
        return;

    // 2-12. Fase 2: Gate -> Tune -> EQ -> Comp -> De-ess -> Drive -> Double
    //       -> Chorus -> Delay -> Verb -> Limit

    // OUT
    outGain.setTargetValue (juce::Decibels::decibelsToGain (outGainDb->load()));
    outGain.applyGain (buffer, numSamples);
}

juce::AudioProcessorParameter* TotoTuneAudioProcessor::getBypassParameter() const
{
    return apvts.getParameter (toto::id::bypass);
}

juce::AudioProcessorEditor* TotoTuneAudioProcessor::createEditor()
{
    // Editor genérico hasta la Fase 4: muestra todos los parámetros.
    return new juce::GenericAudioProcessorEditor (*this);
}

//==============================================================================
void TotoTuneAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void TotoTuneAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TotoTuneAudioProcessor();
}
