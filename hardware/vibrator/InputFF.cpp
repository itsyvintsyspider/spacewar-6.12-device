#include "InputFF.h"

#include <fcntl.h>
#include <linux/input.h>
#include <log/log.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>


namespace phone1::vibrator {

namespace {

constexpr const char* kDeviceName = "qcom-hv-haptics";

struct CustomFifo {
    uint32_t idx;
    uint32_t length;
    uint32_t playRateHz;
    uint8_t* data;
};

}  // namespace

bool InputFF::open() {
    char path[64], name[64];
    for (int i = 0; i < 32; i++) {
        snprintf(path, sizeof(path), "/dev/input/event%d", i);
        int fd = ::open(path, O_RDWR);
        if (fd < 0) continue;
        memset(name, 0, sizeof(name));
        ioctl(fd, EVIOCGNAME(sizeof(name) - 1), name);
        if (!strcmp(name, kDeviceName)) {
            mFd = fd;
            return true;
        }
        ::close(fd);
    }
    ALOGE("haptics input node not found");
    return false;
}

bool InputFF::play(int16_t effectId) {
    struct input_event ev = {};
    ev.type = EV_FF;
    ev.code = effectId;
    ev.value = 1;
    return write(mFd, &ev, sizeof(ev)) == sizeof(ev);
}

bool InputFF::erase(int16_t effectId) {
    if (effectId < 0) return true;
    return ioctl(mFd, EVIOCRMFF, effectId) >= 0;
}

bool InputFF::uploadCustomFifo(const std::vector<int8_t>& samples, uint32_t rateHz,
                                int32_t gain) {
    erase(mCustomId);
    mCustomId = -1;

    CustomFifo cf{0, static_cast<uint32_t>(samples.size()), rateHz,
                  reinterpret_cast<uint8_t*>(const_cast<int8_t*>(samples.data()))};
    struct ff_effect e = {};
    e.type = FF_PERIODIC;
    e.id = -1;
    e.u.periodic.waveform = FF_CUSTOM;
    e.u.periodic.magnitude = gain;
    e.u.periodic.custom_len = sizeof(cf);
    e.u.periodic.custom_data = reinterpret_cast<int16_t*>(&cf);
    if (ioctl(mFd, EVIOCSFF, &e) < 0) {
        ALOGE("EVIOCSFF (custom fifo) failed: %s", strerror(errno));
        return false;
    }
    mCustomId = e.id;
    return true;
}

uint64_t InputFF::startWaveform(const std::vector<int8_t>& samples, uint32_t rateHz,
                                int32_t gain) {
    std::lock_guard<std::mutex> lock(mMutex);
    if (!present() || samples.empty()) return 0;

    struct input_event g = {};
    g.type = EV_FF;
    g.code = FF_GAIN;
    g.value = 0x7fff;  // waveform amplitude is baked in; play at full FF_GAIN
    write(mFd, &g, sizeof(g));

    if (!uploadCustomFifo(samples, rateHz, gain)) return 0;
    if (!play(mCustomId)) {
        ALOGE("play (custom fifo) failed: %s", strerror(errno));
        return 0;
    }
    return ++mGeneration;
}

void InputFF::finishWaveform(uint64_t generation) {
    std::lock_guard<std::mutex> lock(mMutex);
    if (generation != mGeneration) return;
    erase(mCustomId);
    mCustomId = -1;
}

bool InputFF::on(uint32_t timeoutMs, int32_t gain) {
    std::lock_guard<std::mutex> lock(mMutex);
    if (!present()) return false;
    // A still-uploaded FIFO effect must be erased before direct play, or the driver
    // keeps its FIFO marked busy and rejects every later upload.
    erase(mCustomId);
    mCustomId = -1;
    ++mGeneration;
    erase(mConstantId);

    struct ff_effect e = {};
    e.type = FF_CONSTANT;
    e.id = -1;
    e.u.constant.level = gain;
    e.replay.length = timeoutMs;
    if (ioctl(mFd, EVIOCSFF, &e) < 0) {
        ALOGE("EVIOCSFF (constant) failed: %s", strerror(errno));
        return false;
    }
    mConstantId = e.id;
    return play(mConstantId);
}

bool InputFF::setGain(int32_t gain) {
    std::lock_guard<std::mutex> lock(mMutex);
    if (!present()) return false;
    struct input_event g = {};
    g.type = EV_FF;
    g.code = FF_GAIN;
    g.value = gain;
    return write(mFd, &g, sizeof(g)) == sizeof(g);
}

bool InputFF::off() {
    std::lock_guard<std::mutex> lock(mMutex);
    if (!present()) return false;
    bool ok = erase(mConstantId);
    mConstantId = -1;
    return ok;
}

}  // namespace phone1::vibrator
