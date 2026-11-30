#include "Vibrator.h"

#include <android-base/properties.h>
#include <log/log.h>

#include <chrono>
#include <thread>

#include "Synth.h"
#include "Tunables.h"


namespace phone1::vibrator {

namespace {

constexpr const char* kConfigPath = "/odm/etc/aac_richtap.config";
constexpr int32_t kFullGain = 0x7fff;

Level strengthToLevel(EffectStrength s) {
    switch (s) {
        case EffectStrength::LIGHT: return Level::WEAK;
        case EffectStrength::STRONG: return Level::STRONG;
        case EffectStrength::MEDIUM:
        default: return Level::REGULAR;
    }
}

bool toSynthEffect(Effect e, SynthEffect* out) {
    switch (e) {
        case Effect::CLICK: *out = SynthEffect::CLICK; return true;
        case Effect::DOUBLE_CLICK: *out = SynthEffect::DOUBLE_CLICK; return true;
        case Effect::TICK: *out = SynthEffect::TICK; return true;
        case Effect::THUD: *out = SynthEffect::THUD; return true;
        case Effect::POP: *out = SynthEffect::POP; return true;
        case Effect::HEAVY_CLICK: *out = SynthEffect::HEAVY_CLICK; return true;
        case Effect::TEXTURE_TICK: *out = SynthEffect::TEXTURE_TICK; return true;
        default: return false;
    }
}

}  // namespace

Vibrator::Vibrator() {
    if (!mConfig.load(kConfigPath)) {
        ALOGE("failed to load %s, predefined effects will be unavailable", kConfigPath);
    }
    if (!mFf.open()) {
        ALOGE("haptics input device not found");
    }
}

ScopedAStatus Vibrator::getCapabilities(int32_t* _aidl_return) {
    *_aidl_return = CAP_ON_CALLBACK | CAP_PERFORM_CALLBACK | CAP_AMPLITUDE_CONTROL;
    return ScopedAStatus::ok();
}

ScopedAStatus Vibrator::off() {
    mFf.off();
    return ScopedAStatus::ok();
}

ScopedAStatus Vibrator::on(int32_t timeoutMs, const std::shared_ptr<IVibratorCallback>& cb) {
    if (timeoutMs <= 0) return ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
    if (!mFf.on(static_cast<uint32_t>(timeoutMs), kFullGain)) {
        return ScopedAStatus::fromExceptionCode(EX_ILLEGAL_STATE);
    }
    if (cb) {
        std::thread([cb, timeoutMs]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(timeoutMs));
            cb->onComplete();
        }).detach();
    }
    return ScopedAStatus::ok();
}

ScopedAStatus Vibrator::perform(Effect effect, EffectStrength strength,
                                 const std::shared_ptr<IVibratorCallback>& cb,
                                 int32_t* _aidl_return) {
    SynthEffect synthEffect;
    if (!toSynthEffect(effect, &synthEffect)) {
        return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
    }
    Synth synth(mConfig);
    auto samples = synth.effectWaveform(synthEffect, strengthToLevel(strength), Tunables::synth());
    if (samples.empty()) {
        return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
    }

    int32_t durationMs = static_cast<int32_t>(samples.size() * 1000 / 24000) + 1;
    *_aidl_return = durationMs;

    uint64_t gen = mFf.startWaveform(samples, 24000, kFullGain);
    if (!gen) return ScopedAStatus::fromExceptionCode(EX_ILLEGAL_STATE);
    InputFF* ff = &mFf;
    std::thread([ff, gen, durationMs, cb]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(durationMs + 15));
        ff->finishWaveform(gen);
        if (cb) cb->onComplete();
    }).detach();
    return ScopedAStatus::ok();
}

ScopedAStatus Vibrator::getSupportedEffects(std::vector<Effect>* _aidl_return) {
    *_aidl_return = {Effect::CLICK,  Effect::DOUBLE_CLICK, Effect::TICK,
                     Effect::THUD,   Effect::POP,          Effect::HEAVY_CLICK,
                     Effect::TEXTURE_TICK};
    return ScopedAStatus::ok();
}

ScopedAStatus Vibrator::setAmplitude(float amplitude) {
    if (amplitude <= 0.0f || amplitude > 1.0f) {
        return ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
    }
    int32_t gain = static_cast<int32_t>(amplitude * kFullGain);
    return mFf.setGain(gain) ? ScopedAStatus::ok()
                              : ScopedAStatus::fromExceptionCode(EX_ILLEGAL_STATE);
}

// Everything below is unsupported in v1 (no CAP_* bit advertised for any of it).

ScopedAStatus Vibrator::setExternalControl(bool) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::getCompositionDelayMax(int32_t*) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::getCompositionSizeMax(int32_t*) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::getSupportedPrimitives(std::vector<CompositePrimitive>*) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::getPrimitiveDuration(CompositePrimitive, int32_t*) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::compose(const std::vector<CompositeEffect>&,
                                 const std::shared_ptr<IVibratorCallback>&) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::getSupportedAlwaysOnEffects(std::vector<Effect>*) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::alwaysOnEnable(int32_t, Effect, EffectStrength) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::alwaysOnDisable(int32_t) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::getResonantFrequency(float*) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::getQFactor(float*) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::getFrequencyResolution(float*) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::getFrequencyMinimum(float*) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::getBandwidthAmplitudeMap(std::vector<float>*) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::getPwlePrimitiveDurationMax(int32_t*) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::getPwleCompositionSizeMax(int32_t*) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::getSupportedBraking(
        std::vector<aidl::android::hardware::vibrator::Braking>*) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::composePwle(const std::vector<PrimitivePwle>&,
                                     const std::shared_ptr<IVibratorCallback>&) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::performVendorEffect(const VendorEffect&,
                                             const std::shared_ptr<IVibratorCallback>&) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::getFrequencyToOutputAccelerationMap(
        std::vector<FrequencyAccelerationMapEntry>*) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::getPwleV2PrimitiveDurationMaxMillis(int32_t*) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::getPwleV2CompositionSizeMax(int32_t*) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::getPwleV2PrimitiveDurationMinMillis(int32_t*) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}
ScopedAStatus Vibrator::composePwleV2(const CompositePwleV2&,
                                       const std::shared_ptr<IVibratorCallback>&) {
    return ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}

}  // namespace phone1::vibrator
