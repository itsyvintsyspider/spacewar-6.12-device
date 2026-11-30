#include "RichtapConfig.h"

#include <android-base/file.h>
#include <log/log.h>
#include <string.h>


namespace phone1::vibrator {

namespace {

constexpr size_t kShaLen = 20;
constexpr uint32_t kDelta = 0x9F377EF9;
constexpr uint32_t kLibVersion = 0x01421e81;
constexpr uint8_t kKey[16] = {0xf7, 0xee, 0x64, 0x2f, 0xfe, 0xee, 0x8f, 0x51,
                              0xf2, 0xfd, 0x66, 0x7c, 0xd1, 0x7e, 0xfd, 0x11};

uint32_t rd32(const uint8_t* p) {
    uint32_t v;
    memcpy(&v, p, sizeof(v));
    return v;
}

void decrypt(std::string& buf) {
    uint32_t k[4];
    memcpy(k, kKey, sizeof(k));
    for (size_t i = 0; i + 8 <= buf.size(); i += 8) {
        uint32_t v0, v1, s = kDelta * 16;
        memcpy(&v0, &buf[i], 4);
        memcpy(&v1, &buf[i + 4], 4);
        for (int r = 0; r < 16; r++) {
            v1 -= (((v0 << 4) + k[2]) ^ (v0 + s) ^ ((v0 >> 5) + k[3]));
            v0 -= (((v1 << 4) + k[0]) ^ (v1 + s) ^ ((v1 >> 5) + k[1]));
            s -= kDelta;
        }
        memcpy(&buf[i], &v0, 4);
        memcpy(&buf[i + 4], &v1, 4);
    }
}

}  // namespace

bool RichtapConfig::load(const std::string& path) {
    std::string raw;
    if (!android::base::ReadFileToString(path, &raw) || raw.size() <= kShaLen) {
        ALOGE("cannot read %s", path.c_str());
        return false;
    }
    std::string d = raw.substr(kShaLen);
    decrypt(d);
    const uint8_t* b = reinterpret_cast<const uint8_t*>(d.data());

    struct Lib {
        std::map<std::pair<int, int>, std::vector<int8_t>> waves;
    };
    std::vector<Lib> libs;
    for (size_t o = 0; o + 12 <= d.size(); o++) {  // libraries are not 4-byte aligned
        if (rd32(b + o) != kLibVersion) continue;
        uint32_t count = rd32(b + o + 4);
        if (count == 0 || count > 64) continue;
        size_t p = o + 12;
        Lib lib;
        bool ok = true;
        for (uint32_t i = 0; i < count && ok; i++) {
            if (p + 16 > d.size()) { ok = false; break; }
            uint32_t type = rd32(b + p), id = rd32(b + p + 4), len = rd32(b + p + 8);
            if (type < 1 || type > 16 || len == 0 || len > 4096 || rd32(b + p + 12) != 0 ||
                p + 16 + len > d.size()) {
                ok = false;
                break;
            }
            lib.waves[{type, id}].assign(reinterpret_cast<const int8_t*>(b + p + 16),
                                         reinterpret_cast<const int8_t*>(b + p + 16 + len));
            p += 16 + len;
        }
        if (ok) libs.push_back(std::move(lib));
    }
    if (libs.size() < 2) {
        ALOGE("%s: found %zu waveform libraries", path.c_str(), libs.size());
        return false;
    }
    // The band library has the most entries
    size_t big = 0;
    for (size_t i = 1; i < libs.size(); i++)
        if (libs[i].waves.size() > libs[big].waves.size()) big = i;
    size_t other = big == 0 ? 1 : 0;
    for (auto& [k, w] : libs[big].waves) mWaves[{0, k}] = std::move(w);
    for (auto& [k, w] : libs[other].waves) mWaves[{1, k}] = std::move(w);
    ALOGI("loaded %zu waveforms from %s", mWaves.size(), path.c_str());
    return true;
}

const std::vector<int8_t>* RichtapConfig::find(int lib, int type, int id) const {
    auto it = mWaves.find({lib, {type, id}});
    return it == mWaves.end() ? nullptr : &it->second;
}

}  // namespace phone1::vibrator
