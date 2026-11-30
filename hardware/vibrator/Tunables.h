#pragma once

#include "Synth.h"

namespace phone1::vibrator {

// Reads persist.vendor.haptics.tune.* on every call; defaults are the
// 2026-11-28 user-approved values (memory: vibrator-hal-tuned-values).
class Tunables {
  public:
    static SynthTunables synth();
};

}  // namespace phone1::vibrator
