# Non-user builds default to the debug ART (libartd); runtime_libart.mk reads this on inherit, before neoteric's art.mk
PRODUCT_ART_TARGET_INCLUDE_DEBUG_BUILD := false

$(call inherit-product, $(SRC_TARGET_DIR)/product/core_64_bit_only.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/full_base_telephony.mk)
$(call inherit-product, device/nothing/phone1/device.mk)
$(call inherit-product, vendor/neoteric/target/product/neoteric-target.mk)


PRODUCT_NAME := neoteric_phone1
PRODUCT_DEVICE := phone1
PRODUCT_BRAND := Nothing
PRODUCT_MODEL := A063
PRODUCT_MANUFACTURER := Nothing

PRODUCT_GMS_CLIENTID_BASE := android-nothing

# Stock Nothing OS fingerprint, needed for Play certification
PRODUCT_BUILD_PROP_OVERRIDES += \
    DeviceName=Spacewar \
    DeviceProduct=Spacewar \
    SystemDevice=Spacewar \
    SystemName=Spacewar \
    BuildFingerprint="Nothing/Spacewar/Spacewar:15/AQ3A.240929.001/2606181045:user/release-keys"

TARGET_BOOT_ANIMATION_RES := 1080

# Pong's JNI libs must pair with Pong's ims.apk; the app's own lib dir avoids the QTI-common copy of libimsmedia_jni
PRODUCT_COPY_FILES += \
    device/nothing/phone1/prebuilt/telephony/libimsmedia_jni.so:$(TARGET_COPY_OUT_SYSTEM_EXT)/priv-app/imsPong/lib/arm64/libimsmedia_jni.so \
    device/nothing/phone1/prebuilt/telephony/libimscamera_jni.so:$(TARGET_COPY_OUT_SYSTEM_EXT)/priv-app/imsPong/lib/arm64/libimscamera_jni.so \
    device/nothing/phone1/prebuilt/telephony/libimscamera_jni.so:$(TARGET_COPY_OUT_SYSTEM_EXT)/lib64/libimscamera_jni.so
