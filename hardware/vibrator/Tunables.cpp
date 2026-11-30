#include "Tunables.h"

#include <android-base/properties.h>

#include <stdlib.h>

namespace phone1::vibrator {

namespace {

constexpr char kPrefix[] = "persist.vendor.haptics.tune.";

double prop(const char* name, double def) {
    std::string v = android::base::GetProperty(std::string(kPrefix) + name, "");
    if (v.empty()) return def;
    char* end = nullptr;
    double d = strtod(v.c_str(), &end);
    return (end && *end == '\0') ? d : def;
}

}  // namespace

SynthTunables Tunables::synth() {
    SynthTunables t;
    t.weak.gain = prop("weak_gain", t.weak.gain);
    t.weak.lengthFrac = prop("weak_length", t.weak.lengthFrac);
    t.regular.gain = prop("regular_gain", t.regular.gain);
    t.strong.gain = prop("strong_gain", t.strong.gain);
    t.fadeFrac = prop("fade", t.fadeFrac);
    t.clickStretch = prop("click_stretch", t.clickStretch);
    t.clickStyle = static_cast<int>(prop("click_style", t.clickStyle));
    t.clickBand = static_cast<int>(prop("click_band", t.clickBand));
    return t;
}

}  // namespace phone1::vibrator
