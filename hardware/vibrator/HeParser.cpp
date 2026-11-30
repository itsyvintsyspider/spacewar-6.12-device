#include "HeParser.h"

#include <android-base/file.h>
#include <json/json.h>
#include <log/log.h>


namespace phone1::vibrator {

namespace {

void parseEvent(const Json::Value& ev, int baseMs, std::vector<HeEvent>* out) {
    const std::string type = ev["Type"].asString();
    if (type != "transient" && type != "continuous") return;
    const Json::Value& p = ev["Parameters"];

    HeEvent e;
    e.continuous = (type == "continuous");
    e.startMs = baseMs + ev["RelativeTime"].asInt();
    e.intensity = p["Intensity"].asInt();
    e.frequency = p["Frequency"].asInt();
    if (e.continuous) {
        e.durationMs = p["Duration"].asInt();
        for (const auto& c : p["Curve"]) {
            CurvePoint cp;
            cp.timeMs = c["Time"].asInt();
            cp.intensity = c["Intensity"].asDouble();
            cp.freqOffset = c["Frequency"].asInt();
            e.curve.push_back(cp);
        }
    }
    out->push_back(std::move(e));
}

}  // namespace

bool HeFile::load(const std::string& path) {
    std::string raw;
    if (!android::base::ReadFileToString(path, &raw)) return false;

    Json::Value root;
    Json::CharReaderBuilder rb;
    std::string errs;
    std::unique_ptr<Json::CharReader> reader(rb.newCharReader());
    if (!reader->parse(raw.data(), raw.data() + raw.size(), &root, &errs)) {
        ALOGE("%s: json parse error: %s", path.c_str(), errs.c_str());
        return false;
    }

    mEvents.clear();
    if (root.isMember("Pattern")) {
        // HE v1: flat Pattern[] of {Event}
        for (const auto& item : root["Pattern"]) parseEvent(item["Event"], 0, &mEvents);
    } else if (root.isMember("PatternList")) {
        // HE v2: PatternList[] of {AbsoluteTime, Pattern[] of {Event}}
        for (const auto& pat : root["PatternList"]) {
            int base = pat["AbsoluteTime"].asInt();
            for (const auto& item : pat["Pattern"]) parseEvent(item["Event"], base, &mEvents);
        }
    } else {
        ALOGE("%s: no Pattern or PatternList", path.c_str());
        return false;
    }
    return true;
}

}  // namespace phone1::vibrator
