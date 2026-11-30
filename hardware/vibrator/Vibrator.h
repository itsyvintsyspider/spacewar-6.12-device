#pragma once

#include <aidl/android/hardware/vibrator/BnVibrator.h>

#include "InputFF.h"
#include "RichtapConfig.h"

namespace phone1::vibrator {

using aidl::android::hardware::vibrator::CompositeEffect;
using aidl::android::hardware::vibrator::CompositePrimitive;
using aidl::android::hardware::vibrator::CompositePwleV2;
using aidl::android::hardware::vibrator::Effect;
using aidl::android::hardware::vibrator::EffectStrength;
using aidl::android::hardware::vibrator::FrequencyAccelerationMapEntry;
using aidl::android::hardware::vibrator::IVibratorCallback;
using aidl::android::hardware::vibrator::PrimitivePwle;
using aidl::android::hardware::vibrator::VendorEffect;
using ndk::ScopedAStatus;

class Vibrator : public aidl::android::hardware::vibrator::BnVibrator {
  public:
    Vibrator();

    ScopedAStatus getCapabilities(int32_t* _aidl_return) override;
    ScopedAStatus off() override;
    ScopedAStatus on(int32_t timeoutMs, const std::shared_ptr<IVibratorCallback>& cb) override;
    ScopedAStatus perform(Effect effect, EffectStrength strength,
                          const std::shared_ptr<IVibratorCallback>& cb,
                          int32_t* _aidl_return) override;
    ScopedAStatus getSupportedEffects(std::vector<Effect>* _aidl_return) override;
    ScopedAStatus setAmplitude(float amplitude) override;
    ScopedAStatus setExternalControl(bool) override;
    ScopedAStatus getCompositionDelayMax(int32_t*) override;
    ScopedAStatus getCompositionSizeMax(int32_t*) override;
    ScopedAStatus getSupportedPrimitives(std::vector<CompositePrimitive>*) override;
    ScopedAStatus getPrimitiveDuration(CompositePrimitive, int32_t*) override;
    ScopedAStatus compose(const std::vector<CompositeEffect>&,
                          const std::shared_ptr<IVibratorCallback>&) override;
    ScopedAStatus getSupportedAlwaysOnEffects(std::vector<Effect>*) override;
    ScopedAStatus alwaysOnEnable(int32_t, Effect, EffectStrength) override;
    ScopedAStatus alwaysOnDisable(int32_t) override;
    ScopedAStatus getResonantFrequency(float*) override;
    ScopedAStatus getQFactor(float*) override;
    ScopedAStatus getFrequencyResolution(float*) override;
    ScopedAStatus getFrequencyMinimum(float*) override;
    ScopedAStatus getBandwidthAmplitudeMap(std::vector<float>*) override;
    ScopedAStatus getPwlePrimitiveDurationMax(int32_t*) override;
    ScopedAStatus getPwleCompositionSizeMax(int32_t*) override;
    ScopedAStatus getSupportedBraking(std::vector<aidl::android::hardware::vibrator::Braking>*) override;
    ScopedAStatus composePwle(const std::vector<PrimitivePwle>&,
                              const std::shared_ptr<IVibratorCallback>&) override;
    ScopedAStatus performVendorEffect(const VendorEffect&,
                                      const std::shared_ptr<IVibratorCallback>&) override;
    ScopedAStatus getFrequencyToOutputAccelerationMap(
            std::vector<FrequencyAccelerationMapEntry>*) override;
    ScopedAStatus getPwleV2PrimitiveDurationMaxMillis(int32_t*) override;
    ScopedAStatus getPwleV2CompositionSizeMax(int32_t*) override;
    ScopedAStatus getPwleV2PrimitiveDurationMinMillis(int32_t*) override;
    ScopedAStatus composePwleV2(const CompositePwleV2&,
                                const std::shared_ptr<IVibratorCallback>&) override;

  private:
    RichtapConfig mConfig;
    InputFF mFf;
};

}  // namespace phone1::vibrator
