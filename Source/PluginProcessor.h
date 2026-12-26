#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

#include "Parameters/ParameterIDs.h"

class TotoTuneAudioProcessor final : public juce::AudioProcessor
{
public:
    TotoTuneAudioProcessor();
    ~TotoTuneAudioProcessor() override = default;

    //== Audio ================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using juce::AudioProcessor::processBlock;
    juce::AudioProcessorParameter* getBypassParameter() const override;

    //== Editor ===============================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override                        { return true; }

    //== Información ==========================================================
    const juce::String getName() const override            { return JucePlugin_Name; }
    bool acceptsMidi() const override                      { return false; }
    bool producesMidi() const override                     { return false; }
    bool isMidiEffect() const override                     { return false; }
    double getTailLengthSeconds() const override           { return 0.0; } // Fase 2: delay + verb

    //== Programas (los presets propios llegan en la Fase 3) ==================
    int getNumPrograms() override                          { return 1; }
    int getCurrentProgram() override                       { return 0; }
    void setCurrentProgram (int) override                  {}
    const juce::String getProgramName (int) override       { return "Default"; }
    void changeProgramName (int, const juce::String&) override {}

    //== Estado ===============================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    juce::AudioProcessorValueTreeState apvts;

    // Medidores de entrada (ganancia lineal). Los escribe el hilo de audio y
    // los leerá la GUI con un Timer.
    std::atomic<float> inputPeak { 0.0f };
    std::atomic<float> inputRms  { 0.0f };

private:
    // Punteros cacheados: en el hilo de audio no se buscan parámetros por texto.
    std::atomic<float>* inGainDb  = nullptr;
    std::atomic<float>* outGainDb = nullptr;
    std::atomic<float>* bypassed  = nullptr;

    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Multiplicative> inGain, outGain;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TotoTuneAudioProcessor)
};
