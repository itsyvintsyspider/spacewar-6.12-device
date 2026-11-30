#pragma once

#include <stdint.h>

#include <map>
#include <string>
#include <utility>
#include <vector>

namespace phone1::vibrator {

// Waveform libraries of the stock RichTap config (24 kHz int8)
class RichtapConfig {
  public:
    bool load(const std::string& path);
    // Library 0 is the band library with the most entries, library 1 the default effects
    const std::vector<int8_t>* find(int lib, int type, int id) const;

  private:
    using Key = std::pair<int, std::pair<int, int>>;
    std::map<Key, std::vector<int8_t>> mWaves;
};

}  // namespace phone1::vibrator
