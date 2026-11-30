#pragma once

#include <stdint.h>

#include <string>
#include <vector>

namespace phone1::vibrator {

struct CurvePoint {
    int timeMs = 0;
    double intensity = 0;  // 0..1, as stored in the .he file
    int freqOffset = 0;
};

// One HE event, time-based (RelativeTime/AbsoluteTime already folded into startMs)
struct HeEvent {
    bool continuous = false;  // false = transient, true = continuous
    int startMs = 0;
    int intensity = 0;  // 0..100
    int frequency = 0;
    int durationMs = 0;              // continuous only
    std::vector<CurvePoint> curve;  // continuous only
};

// Parses stock RichTap .he JSON (v1 Pattern[] and v2 PatternList[] schemas)
class HeFile {
  public:
    bool load(const std::string& path);
    const std::vector<HeEvent>& events() const { return mEvents; }

  private:
    std::vector<HeEvent> mEvents;
};

}  // namespace phone1::vibrator
