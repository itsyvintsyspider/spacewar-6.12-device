#pragma once

#include <stdint.h>

#include <mutex>
#include <vector>

namespace phone1::vibrator {

// Drives the qcom-hv-haptics input device: custom FIFO waveform playback
// (predefined effects) and FF_CONSTANT direct play (on()/setAmplitude()).
class InputFF {
  public:
    bool open();
    bool present() const { return mFd >= 0; }

    // Uploads and starts an int8 waveform at rateHz without blocking; a new one replaces any
    // still playing. Returns a generation token (0 on failure) for finishWaveform().
    uint64_t startWaveform(const std::vector<int8_t>& samples, uint32_t rateHz, int32_t gain);
    // Erases the waveform once it has played, unless a newer one has started since.
    void finishWaveform(uint64_t generation);

    // FF_CONSTANT direct play for on()/setAmplitude(), non-blocking; off() erases it.
    bool on(uint32_t timeoutMs, int32_t gain);
    bool setGain(int32_t gain);
    bool off();

  private:
    bool uploadCustomFifo(const std::vector<int8_t>& samples, uint32_t rateHz, int32_t gain);
    bool play(int16_t effectId);
    bool erase(int16_t effectId);

    std::mutex mMutex;
    int mFd = -1;
    int16_t mCustomId = -1;
    int16_t mConstantId = -1;
    uint64_t mGeneration = 0;
};

}  // namespace phone1::vibrator
