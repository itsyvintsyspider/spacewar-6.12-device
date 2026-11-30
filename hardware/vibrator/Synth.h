#pragma once

#include <stdint.h>

#include <string>
#include <vector>

#include "RichtapConfig.h"

namespace phone1::vibrator {

enum class Level { WEAK, REGULAR, STRONG };

// Shape applied to one band waveform at a given level
struct LevelShape {
    double gain;
    double lengthFrac;  // fraction of the source waveform kept
    bool hardSquare;     // clip to +-127 above squareThreshold
};

// Live-tunable defaults, user-approved 2026-11-28 (see memory: vibrator-hal-tuned-values)
struct SynthTunables {
    LevelShape weak{0.536, 0.6, false};
    LevelShape regular{1.161, 1.0, false};
    LevelShape strong{1.78, 1.0, true};
    double fadeFrac = 0.2;
    int squareThreshold = 8;
    double clickStretch = 1.75;  // >1 slows the click waveform (deeper), keeps its shape
    int clickStyle = 0;  // 0 stock square band; 1-6 generated, see Synth.cpp
    int clickBand = 3;  // stock band type for CLICK/DOUBLE_CLICK: 1 deepest .. 4 highest
};

// Known predefined effects (matches android.hardware.vibrator.Effect, subset we support)
enum class SynthEffect { CLICK, DOUBLE_CLICK, TICK, THUD, POP, HEAVY_CLICK, TEXTURE_TICK };

class Synth {
  public:
    explicit Synth(const RichtapConfig& config) : mConfig(config) {}

    // Builds the final 24 kHz int8 waveform for a predefined effect at the given level.
    // Returns empty if the effect/band isn't available.
    std::vector<int8_t> effectWaveform(SynthEffect effect, Level level, const SynthTunables& t) const;

  private:
    std::vector<int8_t> shapeBand(const std::vector<int8_t>& band, const LevelShape& shape,
                                   const SynthTunables& t) const;

    const RichtapConfig& mConfig;
};

}  // namespace phone1::vibrator
