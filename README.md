# Toto Tune

Plugin vocal VST3 / AU / Standalone con JUCE 9.0.7 y C++20.

## Compilar

Requisitos: CMake 3.22+, Git y un compilador (Visual Studio 2022 en Windows, Xcode en macOS).
La primera configuración descarga JUCE.

Windows:

    cmake -B build -G "Visual Studio 17 2022" -A x64
    cmake --build build --config Release

macOS:

    cmake -B build -G Xcode
    cmake --build build --config Release

Los binarios quedan en `build/TotoTune_artefacts/Release/`.
Con `-DTOTOTUNE_COPY_AFTER_BUILD=ON` se copian a las carpetas de plugins del sistema.
AU solo se genera en macOS.

## Estructura

    TotoTune/
      CMakeLists.txt
      Source/
        PluginProcessor.h / .cpp   parámetros, estado, audio
        Parameters/ParameterIDs.h  identificadores y listas
        DSP/                       (Fase 2)
        AI/                        (Fase 3)
        UI/                        (Fase 4)
      Resources/Presets/           (Fase 3)

## Estado de la Fase 1

- Suenan `In`, `Out` y `Bypass`. El resto de parámetros existe, se automatiza y se
  guarda, pero todavía no procesa audio.
- La interfaz es el editor genérico de JUCE.

## Licencia de JUCE

JUCE se usa bajo AGPLv3 (tu código debe publicarse bajo la misma licencia) o bajo la
licencia comercial de JUCE. Antes de distribuir el plugin, revisa
https://juce.com/legal/juce-9-licence/
