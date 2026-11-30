#include "Synth.h"

#include <cmath>

#include <algorithm>

namespace phone1::vibrator {

namespace {

// User-approved per-effect band picks (type,id into RichtapConfig lib 0), tested live
// against the actual hardware 2026-11-28. See memory: vibrator-hal-tuned-values.
struct Band { int type, id; };
constexpr Band kTick{4, 3};
constexpr Band kPop{2, 3};
constexpr Band kThud{1, 3};

int levelToId(Level level) {
    switch (level) {
        case Level::WEAK: return 1;
        case Level::REGULAR: return 2;
        case Level::STRONG: return 3;
    }
}

// Resamples a waveform by linear interpolation: >1 slows (deeper), <1 speeds up (shorter).
std::vector<int8_t> stretch(const std::vector<int8_t>& in, double factor) {
    if (factor == 1.0 || factor < 0.2 || in.size() < 2) return in;
    size_t n = std::max<size_t>(8, static_cast<size_t>(in.size() * factor));
    std::vector<int8_t> out(n);
    for (size_t i = 0; i < n; i++) {
        double pos = i / factor;
        size_t a = static_cast<size_t>(pos);
        size_t b = std::min(a + 1, in.size() - 1);
        double f = pos - a;
        out[i] = static_cast<int8_t>(in[a] * (1.0 - f) + in[b] * f);
    }
    return out;
}

// Generated click characters (24 kHz int8). amp is the level's peak fraction.
std::vector<int8_t> styledClick(int style, double amp) {
    constexpr double kRate = 24000.0, kPi = 3.14159265358979;
    auto sine = [&](double hz, double ms, double decayMs, double drive) {
        size_t n = static_cast<size_t>(ms * kRate / 1000.0);
        std::vector<int8_t> w(n);
        for (size_t i = 0; i < n; i++) {
            double tms = i * 1000.0 / kRate;
            double v = std::sin(2 * kPi * hz * tms / 1000.0) * std::exp(-tms / decayMs) * drive;
            w[i] = static_cast<int8_t>(std::clamp(v * 127.0 * amp, -127.0, 127.0));
        }
        return w;
    };
    std::vector<int8_t> w;
    switch (style) {
        case 1: w = sine(171, 45, 12, 1.0); break;           // resonant thump at LRA f0
        case 2: w = sine(110, 60, 18, 1.4); break;           // deep rounded boom, lightly clipped
        case 3: w = sine(85, 80, 25, 1.8); break;            // very deep, heavier clipped slab
        case 4: {                                            // sharp knock: short pulse + brake
            size_t p = 3 * 24, b = 4 * 24;
            w.assign(p + b + 24, 0);
            for (size_t i = 0; i < p; i++) w[i] = static_cast<int8_t>(127 * amp);
            for (size_t i = 0; i < b; i++) w[p + i] = static_cast<int8_t>(-127 * amp);
            break;
        }
        case 5: {                                            // sharp edge into deep tail
            auto a = sine(250, 12, 4, 1.0), b = sine(95, 70, 22, 1.6);
            w = b;
            for (size_t i = 0; i < a.size() && i < w.size(); i++)
                w[i] = static_cast<int8_t>(std::clamp(w[i] + a[i], -127, 127));
            break;
        }
        case 6: w = sine(60, 100, 40, 2.0); break;           // sub-bass slab
        default: return {};
    }
    while (w.size() % 4) w.push_back(0);
    return w;
}

}  // namespace

std::vector<int8_t> Synth::shapeBand(const std::vector<int8_t>& band, const LevelShape& shape,
                                      const SynthTunables& t) const {
    size_t n = std::max<size_t>(8, static_cast<size_t>(band.size() * shape.lengthFrac));
    n = std::min(n, band.size());
    int8_t peak = 0;
    for (size_t i = 0; i < n; i++) peak = std::max(peak, static_cast<int8_t>(std::abs(band[i])));
    if (peak == 0) return {};

    std::vector<int8_t> out(n);
    double fadeLen = n * t.fadeFrac;
    for (size_t i = 0; i < n; i++) {
        double fade = std::min(1.0, (n - i) / std::max(1.0, fadeLen));
        double v = 127.0 * band[i] / peak;
        if (shape.hardSquare && std::abs(v) > t.squareThreshold) v = v > 0 ? 127 : -127;
        v = v * shape.gain * fade;
        out[i] = static_cast<int8_t>(std::clamp(v, -127.0, 127.0));
    }
    while (out.size() % 4) out.push_back(0);
    return out;
}

std::vector<int8_t> Synth::effectWaveform(SynthEffect effect, Level level,
                                           const SynthTunables& t) const {
    const LevelShape* shape;
    switch (level) {
        case Level::WEAK: shape = &t.weak; break;
        case Level::REGULAR: shape = &t.regular; break;
        case Level::STRONG: shape = &t.strong; break;
    }
    int id = levelToId(level);
    auto get = [&](Band b) -> const std::vector<int8_t>* { return mConfig.find(0, b.type, id); };
    const Band click{t.clickBand, 2};

    switch (effect) {
        case SynthEffect::CLICK: {
            if (t.clickStyle > 0) {
                double amp = level == Level::WEAK ? 0.4 : level == Level::REGULAR ? 0.7 : 1.0;
                return styledClick(t.clickStyle, amp);
            }
            auto* w = get(click);
            return w ? shapeBand(stretch(*w, t.clickStretch), *shape, t) : std::vector<int8_t>{};
        }
        case SynthEffect::TICK: {
            auto* w = get(kTick);
            return w ? shapeBand(*w, *shape, t) : std::vector<int8_t>{};
        }
        case SynthEffect::POP: {
            auto* w = get(kPop);
            return w ? shapeBand(*w, *shape, t) : std::vector<int8_t>{};
        }
        case SynthEffect::THUD: {
            auto* w = get(kThud);
            return w ? shapeBand(*w, *shape, t) : std::vector<int8_t>{};
        }
        case SynthEffect::HEAVY_CLICK: {
            auto* a = get(kThud);
            auto* b = get(kPop);
            if (!a || !b) return {};
            auto sa = shapeBand(*a, *shape, t);
            auto sb = shapeBand(*b, *shape, t);
            constexpr size_t kGapSamples = 3 * 24;  // 3 ms at 24 kHz
            std::vector<int8_t> out(std::max(sa.size(), kGapSamples + sb.size()), 0);
            for (size_t i = 0; i < sa.size(); i++) out[i] = sa[i];
            for (size_t i = 0; i < sb.size(); i++) {
                int v = out[kGapSamples + i] + sb[i];
                out[kGapSamples + i] = static_cast<int8_t>(std::clamp(v, -127, 127));
            }
            while (out.size() % 4) out.push_back(0);
            return out;
        }
        case SynthEffect::DOUBLE_CLICK: {
            auto* w = get(click);
            if (!w) return {};
            auto s = shapeBand(stretch(*w, t.clickStretch), *shape, t);
            constexpr size_t kGapSamples = 70 * 24;  // 70 ms at 24 kHz
            std::vector<int8_t> out(kGapSamples + s.size(), 0);
            for (size_t i = 0; i < s.size(); i++) out[i] = s[i];
            for (size_t i = 0; i < s.size(); i++) out[kGapSamples + i] = s[i];
            while (out.size() % 4) out.push_back(0);
            return out;
        }
        case SynthEffect::TEXTURE_TICK: {
            // Not live-tuned yet; falls back to the tick band until measured on device.
            auto* w = get(kTick);
            return w ? shapeBand(*w, *shape, t) : std::vector<int8_t>{};
        }
    }
    return {};
}

}  // namespace phone1::vibrator
