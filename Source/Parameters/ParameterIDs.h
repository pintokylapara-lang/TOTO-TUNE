#pragma once

#include <juce_core/juce_core.h>

/** Identificadores de todos los parámetros.

    Son el "contrato" del plugin: los usan el DSP, la GUI, los presets JSON y
    Toto AI. Una vez publicado el plugin NO se deben renombrar, porque se
    romperían las sesiones y automatizaciones guardadas.
*/
namespace toto::id
{
    // Subir solo al AÑADIR parámetros en una versión nueva (lo exige AU).
    inline constexpr int versionHint = 1;

    #define TOTO_ID(name) inline constexpr const char* name = #name;

    // Global
    TOTO_ID (in_gain)      TOTO_ID (out_gain)     TOTO_ID (low_latency)  TOTO_ID (bypass)
    // Gate
    TOTO_ID (gate_on)      TOTO_ID (gate_threshold) TOTO_ID (gate_attack)
    TOTO_ID (gate_hold)    TOTO_ID (gate_release)   TOTO_ID (gate_hysteresis)
    // Tune
    TOTO_ID (tune_on)      TOTO_ID (tune_key)     TOTO_ID (tune_scale)
    TOTO_ID (tune_retune)  TOTO_ID (tune_humanize)
    // EQ
    TOTO_ID (eq_on)        TOTO_ID (eq_hpf_freq)
    TOTO_ID (eq_mud_freq)  TOTO_ID (eq_mud_gain)
    TOTO_ID (eq_pres_freq) TOTO_ID (eq_pres_gain)
    TOTO_ID (eq_air_freq)  TOTO_ID (eq_air_gain)
    // Comp
    TOTO_ID (comp_on)      TOTO_ID (comp_amount)  TOTO_ID (comp_ratio)
    TOTO_ID (comp_attack)  TOTO_ID (comp_release)
    // De-ess
    TOTO_ID (deess_on)     TOTO_ID (deess_freq)   TOTO_ID (deess_threshold) TOTO_ID (deess_range)
    // Drive
    TOTO_ID (drive_on)     TOTO_ID (drive_amount) TOTO_ID (drive_tone)   TOTO_ID (drive_mix)
    // Double
    TOTO_ID (double_on)    TOTO_ID (double_detune) TOTO_ID (double_delay) TOTO_ID (double_mix)
    // Chorus
    TOTO_ID (chorus_on)    TOTO_ID (chorus_rate)  TOTO_ID (chorus_depth) TOTO_ID (chorus_mix)
    // Delay
    TOTO_ID (delay_on)     TOTO_ID (delay_division) TOTO_ID (delay_feedback)
    TOTO_ID (delay_mix)    TOTO_ID (delay_duck)
    // Verb
    TOTO_ID (verb_on)      TOTO_ID (verb_type)    TOTO_ID (verb_predelay)
    TOTO_ID (verb_decay)   TOTO_ID (verb_mix)     TOTO_ID (verb_duck)
    // Limit
    TOTO_ID (limit_on)     TOTO_ID (limit_release)

    #undef TOTO_ID
}

namespace toto
{
    // Techo del limitador: fijo por diseño, no es un parámetro.
    inline constexpr float limiterCeilingDb = -0.1f;

    // El orden de estas listas define el índice guardado: añadir solo al final.
    inline const juce::StringArray keyNames   { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
    inline const juce::StringArray scaleNames { "Chromatic", "Major", "Minor", "Dorian", "Phrygian" };
    inline const juce::StringArray delayDivisionNames { "1/4", "1/8", "1/8 Dotted", "1/16" };
    inline const juce::StringArray verbTypeNames { "Plate", "Hall" };
}
