DEVICE_PATH := device/nothing/phone1

# A/B
$(call inherit-product, $(SRC_TARGET_DIR)/product/virtual_ab_ota/launch_with_vendor_ramdisk.mk)

PRODUCT_PACKAGES += \
    android.hardware.boot-service.qti \
    android.hardware.boot-service.qti.recovery \
    checkpoint_gc \
    otapreopt_script \
    update_engine \
    update_engine_client \
    update_engine_sideload \
    update_verifier

AB_OTA_POSTINSTALL_CONFIG += \
    RUN_POSTINSTALL_system=true \
    POSTINSTALL_PATH_system=system/bin/otapreopt_script \
    FILESYSTEM_TYPE_system=erofs \
    POSTINSTALL_OPTIONAL_system=true

AB_OTA_POSTINSTALL_CONFIG += \
    RUN_POSTINSTALL_vendor=true \
    POSTINSTALL_PATH_vendor=bin/checkpoint_gc \
    FILESYSTEM_TYPE_vendor=erofs \
    POSTINSTALL_OPTIONAL_vendor=true

# API
BOARD_SHIPPING_API_LEVEL := 31
PRODUCT_SHIPPING_API_LEVEL := 31

# Audio
PRODUCT_PACKAGES += \
    libaudiopreprocessing \
    libbundlewrapper \
    libdownmix \
    libdynproc \
    libeffectproxy \
    libldnhncr \
    libreverbwrapper \
    libvisualizer

PRODUCT_COPY_FILES += \
    $(DEVICE_PATH)/configs/audio/audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio/audio_policy_configuration.xml \
    $(DEVICE_PATH)/configs/audio/audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio/sku_yupik/audio_policy_configuration.xml \
    $(DEVICE_PATH)/configs/audio/audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio/sku_yupik_qssi/audio_policy_configuration.xml \
    $(DEVICE_PATH)/configs/audio/audio_policy_configuration_a2dp_offload_disabled.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio_policy_configuration_a2dp_offload_disabled.xml \
    $(DEVICE_PATH)/configs/audio/mixer_paths_yupikqrd.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio/sku_yupik/mixer_paths_yupikqrd.xml \
    $(DEVICE_PATH)/configs/audio/audio_effects.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio/sku_yupik/audio_effects.xml \
    $(DEVICE_PATH)/configs/audio/audio_effects.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio_effects.xml \
    $(DEVICE_PATH)/configs/audio/audio_platform_info_yupikqrd.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio/sku_yupik/audio_platform_info_yupikqrd.xml \
    $(DEVICE_PATH)/configs/audio/audio_platform_info_qrd.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio_platform_info_qrd.xml

PRODUCT_COPY_FILES += \
    frameworks/av/services/audiopolicy/config/audio_policy_volumes.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio/audio_policy_volumes.xml \
    frameworks/av/services/audiopolicy/config/audio_policy_volumes.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio_policy_volumes.xml \
    frameworks/av/services/audiopolicy/config/default_volume_tables.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio/default_volume_tables.xml \
    frameworks/av/services/audiopolicy/config/default_volume_tables.xml:$(TARGET_COPY_OUT_VENDOR)/etc/default_volume_tables.xml \
    frameworks/av/services/audiopolicy/config/r_submix_audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio/r_submix_audio_policy_configuration.xml \
    frameworks/av/services/audiopolicy/config/r_submix_audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/r_submix_audio_policy_configuration.xml

PRODUCT_COPY_FILES += \
    $(call find-copy-subdir-files,*.ogg,$(DEVICE_PATH)/prebuilt/media/audio/alarms,$(TARGET_COPY_OUT_PRODUCT)/media/audio/alarms) \
    $(call find-copy-subdir-files,*.ogg,$(DEVICE_PATH)/prebuilt/media/audio/notifications,$(TARGET_COPY_OUT_PRODUCT)/media/audio/notifications) \
    $(call find-copy-subdir-files,*.ogg,$(DEVICE_PATH)/prebuilt/media/audio/ringtones,$(TARGET_COPY_OUT_PRODUCT)/media/audio/ringtones) \
    $(call find-copy-subdir-files,*.ogg,$(DEVICE_PATH)/prebuilt/media/audio/ui,$(TARGET_COPY_OUT_PRODUCT)/media/audio/ui)

# Authsecret
PRODUCT_PACKAGES += \
    android.hardware.authsecret@1.0.vendor

# AVB
BOARD_AVB_ENABLE := true

# Camera
PRODUCT_COPY_FILES += \
    $(DEVICE_PATH)/configs/public.libraries.system_ext.txt:$(TARGET_COPY_OUT_SYSTEM_EXT)/etc/public.libraries.txt \
    frameworks/native/data/etc/android.hardware.camera.flash-autofocus.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.camera.flash-autofocus.xml \
    frameworks/native/data/etc/android.hardware.camera.front.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.camera.front.xml \
    frameworks/native/data/etc/android.hardware.camera.full.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.camera.full.xml \
    frameworks/native/data/etc/android.hardware.camera.raw.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.camera.raw.xml

PRODUCT_PACKAGES += \
    android.hardware.camera.provider@2.4-impl \
    android.hardware.camera.provider@2.4-service_64 \
    libcamera2ndk_vendor \
    libui-v34 \
    vendor.qti.hardware.camera.postproc@1.0.vendor

# Dalvik
$(call inherit-product, frameworks/native/build/phone-xhdpi-6144-dalvik-heap.mk)

# Debug
PRODUCT_PACKAGES += \
    init.spacewar.debug.rc \
    spacewar-debuglog.sh

# Display
# qti-display.mk forces TARGET_DISP_DIR to the kernel version, so pull the 5.4 display blobs in directly.
$(call inherit-product, vendor/qcom/common/vendor/display/5.4/display-vendor.mk)

PRODUCT_COPY_FILES += \
    device/qcom/common/vendor/display/5.4/advanced_sf_offsets.xml:$(TARGET_COPY_OUT_VENDOR)/etc/display/advanced_sf_offsets.xml \
    $(DEVICE_PATH)/configs/displayconfig/display_id_4630946480328692354.xml:$(TARGET_COPY_OUT_VENDOR)/etc/displayconfig/display_id_4630946480328692354.xml

# DRM
PRODUCT_PACKAGES += \
    android.hardware.drm@1.4.vendor \
    android.hardware.drm@1.4-service.clearkey \
    libcrypto_shim

# Emulated Storage
$(call inherit-product, $(SRC_TARGET_DIR)/product/emulated_storage.mk)

# Filesystem
PRODUCT_PACKAGES += \
    fs_config_files

# Fingerprint
PRODUCT_COPY_FILES += \
    frameworks/native/data/etc/android.hardware.fingerprint.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.fingerprint.xml

PRODUCT_PACKAGES += \
    android.hardware.biometrics.fingerprint@2.3-service.phone1 \
    android.hardware.biometrics.fingerprint@2.3.vendor

$(call soong_config_set,surfaceflinger,udfps_lib,//$(DEVICE_PATH):libudfps_extension.phone1)

TARGET_USES_FOD_ZPOS := true

# FM
BOARD_HAVE_QCOM_FM := false

# FUSE Passthrough
PRODUCT_VENDOR_PROPERTIES += \
    persist.sys.fuse.passthrough.enable=true

# Graphics: Skia on GL for apps (Vulkan HWUI aborts MACL Connect), Vulkan for RenderEngine
PRODUCT_SYSTEM_PROPERTIES += \
    debug.hwui.renderer=skiagl \
    debug.renderengine.backend=skiavkthreaded

# Gatekeeper
PRODUCT_PACKAGES += \
    android.hardware.gatekeeper@1.0 \
    android.hardware.gatekeeper@1.0.vendor

# GNSS
PRODUCT_PACKAGES += \
    android.hardware.gnss@1.0.vendor \
    android.hardware.gnss@1.1.vendor \
    android.hardware.gnss@2.0.vendor \
    android.hardware.gnss@2.1.vendor

# Missing from the vendor blob set; loc_launcher aborts without libgps.utils
PRODUCT_COPY_FILES += \
    $(DEVICE_PATH)/prebuilt/blobs/libgps.utils.so:$(TARGET_COPY_OUT_VENDOR)/lib64/libgps.utils.so

# GNSS HAL: hardware/qcom/gps isn't in the tree, so ship the stock service and the libs it, xtra and slim load
PRODUCT_COPY_FILES += \
    $(DEVICE_PATH)/prebuilt/blobs/gnss/android.hardware.gnss@2.1-service-qti:$(TARGET_COPY_OUT_VENDOR)/bin/hw/android.hardware.gnss@2.1-service-qti \
    $(DEVICE_PATH)/prebuilt/blobs/gnss/android.hardware.gnss@2.1-service-qti.rc:$(TARGET_COPY_OUT_VENDOR)/etc/init/android.hardware.gnss@2.1-service-qti.rc \
    $(DEVICE_PATH)/prebuilt/blobs/gnss/libgnss.so:$(TARGET_COPY_OUT_VENDOR)/lib64/libgnss.so \
    $(DEVICE_PATH)/prebuilt/blobs/gnss/libloc_core.so:$(TARGET_COPY_OUT_VENDOR)/lib64/libloc_core.so \
    $(DEVICE_PATH)/prebuilt/blobs/gnss/liblocation_api.so:$(TARGET_COPY_OUT_VENDOR)/lib64/liblocation_api.so \
    $(DEVICE_PATH)/prebuilt/blobs/gnss/android.hardware.gnss@2.1-impl-qti.so:$(TARGET_COPY_OUT_VENDOR)/lib64/hw/android.hardware.gnss@2.1-impl-qti.so \
    $(DEVICE_PATH)/prebuilt/blobs/gnss/libbatching.so:$(TARGET_COPY_OUT_VENDOR)/lib64/libbatching.so \
    $(DEVICE_PATH)/prebuilt/blobs/gnss/libgeofencing.so:$(TARGET_COPY_OUT_VENDOR)/lib64/libgeofencing.so \
    $(DEVICE_PATH)/prebuilt/blobs/gnss/gps.conf:$(TARGET_COPY_OUT_VENDOR)/etc/gps.conf \
    $(DEVICE_PATH)/prebuilt/blobs/gnss/flp.conf:$(TARGET_COPY_OUT_VENDOR)/etc/flp.conf \
    $(DEVICE_PATH)/prebuilt/blobs/gnss/gnss_antenna_info.conf:$(TARGET_COPY_OUT_VENDOR)/etc/gnss_antenna_info.conf \
    $(DEVICE_PATH)/prebuilt/blobs/gnss/seccomp/gnss@2.0-base.policy:$(TARGET_COPY_OUT_VENDOR)/etc/seccomp_policy/gnss@2.0-base.policy \
    $(DEVICE_PATH)/prebuilt/blobs/gnss/seccomp/gnss@2.0-xtra-daemon.policy:$(TARGET_COPY_OUT_VENDOR)/etc/seccomp_policy/gnss@2.0-xtra-daemon.policy \
    $(DEVICE_PATH)/prebuilt/blobs/gnss/seccomp/gnss@2.0-xtwifi-client.policy:$(TARGET_COPY_OUT_VENDOR)/etc/seccomp_policy/gnss@2.0-xtwifi-client.policy

# GPU
# The Adreno 837.0.9 driver carries its own libgsl; without it use the stock
# adreno-r libgsl with NEEDED libion.so repointed to libion_dmabuf.so.
# Listed first so these win over the adreno-r copies of the same destination.
include $(DEVICE_PATH)/prebuilt/adreno837/adreno837.mk
ifeq ($(ADRENO837_LIBS),)
PRODUCT_COPY_FILES += \
    $(DEVICE_PATH)/prebuilt/gsl/lib/libgsl.so:$(TARGET_COPY_OUT_VENDOR)/lib/libgsl.so \
    $(DEVICE_PATH)/prebuilt/gsl/lib64/libgsl.so:$(TARGET_COPY_OUT_VENDOR)/lib64/libgsl.so
endif

# HIDL
PRODUCT_PACKAGES += \
    android.hidl.memory.block@1.0.vendor

# Init
PRODUCT_PACKAGES += \
    charger_fw_fstab.qti \
    fstab.default \
    init.phone1.display.rc \
    init.qti.media.rc \
    init.qti.media.sh \
    init.phone1.sh \
    init.target.rc \
    ueventd.nothing.rc

# ION
# No /dev/ion on 6.12; vendor libion maps the legacy API onto dma-buf heaps.
PRODUCT_PACKAGES += libion_dmabuf

# Kernel
TARGET_KERNEL_VERSION := 6.12
TARGET_HAS_GENERIC_KERNEL_HEADERS := true

# GKI rfkill must stay signed to export its protected symbols; the module install strips it
PRODUCT_COPY_FILES += \
    device/qcom/lahaina-kernel/signed/rfkill.ko:$(TARGET_COPY_OUT_VENDOR_DLKM)/lib/modules/rfkill.ko \
    device/qcom/lahaina-kernel/signed/tipc.ko:$(TARGET_COPY_OUT_VENDOR_DLKM)/lib/modules/tipc.ko

# Keymaster
PRODUCT_PACKAGES += \
    android.hardware.keymaster@4.1 \
    android.hardware.keymaster@4.1.vendor

# Manifests
DEVICE_MANIFEST_FILE += \
    $(DEVICE_PATH)/configs/vintf/manifest_yupik.xml \
    $(DEVICE_PATH)/configs/vintf/manifest_phone1.xml \
    $(DEVICE_PATH)/configs/vintf/manifest_gnss.xml

DEVICE_FRAMEWORK_COMPATIBILITY_MATRIX_FILE += \
    $(DEVICE_PATH)/configs/vintf/phone1_vendor_framework_compatibility_matrix.xml

# Media
# No 6.12 bucket in vendor/media; our blobs are 5.4-generation, so pin TARGET_MEDIA_DIR.
TARGET_MEDIA_DIR := 5.4

# Memtrack
PRODUCT_PACKAGES += \
    vendor.qti.hardware.memtrack-service

# Namespaces
PRODUCT_SOONG_NAMESPACES += \
    $(DEVICE_PATH)

# Neural Networks
PRODUCT_PACKAGES += \
    android.hardware.neuralnetworks@1.3.vendor

# NFC
PRODUCT_PACKAGES += \
    android.hardware.nfc@1.2.vendor \
    android.hardware.nfc@1.0-impl:64 \
    NfcNci \
    Tag

PRODUCT_COPY_FILES += \
    frameworks/native/data/etc/com.nxp.mifare.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/com.nxp.mifare.xml \
    frameworks/native/data/etc/android.hardware.nfc.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.nfc.xml \
    frameworks/native/data/etc/android.hardware.nfc.hce.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.nfc.hce.xml \
    frameworks/native/data/etc/android.hardware.nfc.hcef.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.nfc.hcef.xml \
    frameworks/native/data/etc/android.hardware.nfc.ese.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.nfc.ese.xml \
    frameworks/native/data/etc/android.hardware.nfc.uicc.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.nfc.uicc.xml

# Nothing Framework
PRODUCT_PACKAGES += \
    nothing-fwk

PRODUCT_BOOT_JARS += \
    nothing-fwk

# Overlays
PRODUCT_PACKAGE_OVERLAYS += device/nothing/phone1/framework/overlay-launcher
PRODUCT_ENFORCE_RRO_EXCLUDED_OVERLAYS += device/nothing/phone1/framework/overlay-launcher
PRODUCT_PACKAGE_OVERLAYS += device/nothing/phone1/framework/overlay-fonts
PRODUCT_ENFORCE_RRO_EXCLUDED_OVERLAYS += device/nothing/phone1/framework/overlay-fonts

PRODUCT_PACKAGES += \
    Phone1CarrierConfig \
    Phone1Frameworks \
    Phone1FrameworksAOSPA \
    Phone1Nfc \
    Phone1Settings \
    Phone1SystemUI \
    Phone1SystemUIAOSPA

# Paranoid Glyph
PRODUCT_PACKAGES += \
    ParanoidGlyphPhone1

# Partitions
PRODUCT_BUILD_ODM_IMAGE := true
PRODUCT_USE_DYNAMIC_PARTITIONS := true

PRODUCT_PACKAGES += \
    android.hardware.fastboot-service.example_recovery \
    fastbootd

PRODUCT_COPY_FILES += $(DEVICE_PATH)/rootdir/init/fstab.default:$(TARGET_COPY_OUT_VENDOR_RAMDISK)/first_stage_ramdisk/fstab.default

# Platform
TARGET_BOARD_PLATFORM := lahaina
QCOM_HARDWARE_VARIANT := sm8350
TARGET_BOOTLOADER_BOARD_NAME := lahaina

TARGET_COMMON_QTI_COMPONENTS := \
    adreno \
    alarm \
    audio \
    av \
    bt \
    charging \
    display \
    gps \
    init \
    media \
    overlay \
    perf \
    telephony \
    usb \
    wfd \
    wlan

# Powershare
PRODUCT_PACKAGES += \
    vendor.aospa.powershare-service

# Sensors
PRODUCT_COPY_FILES += \
    frameworks/native/data/etc/android.hardware.sensor.accelerometer.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.sensor.accelerometer.xml \
    frameworks/native/data/etc/android.hardware.sensor.barometer.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.sensor.barometer.xml \
    frameworks/native/data/etc/android.hardware.sensor.compass.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.sensor.compass.xml \
    frameworks/native/data/etc/android.hardware.sensor.gyroscope.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.sensor.gyroscope.xml \
    frameworks/native/data/etc/android.hardware.sensor.light.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.sensor.light.xml \
    frameworks/native/data/etc/android.hardware.sensor.proximity.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.sensor.proximity.xml \
    frameworks/native/data/etc/android.hardware.sensor.stepcounter.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.sensor.stepcounter.xml \
    frameworks/native/data/etc/android.hardware.sensor.stepdetector.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.sensor.stepdetector.xml \
    $(DEVICE_PATH)/configs/sensors/hals.conf:$(TARGET_COPY_OUT_VENDOR)/etc/sensors/hals.conf

PRODUCT_PACKAGES += \
    android.hardware.sensors@2.1-service.phone1-multihal \
    android.hardware.sensors@2.0-ScopedWakelock \
    libsensorndkbridge \
    sensors.nothing

# Storage
PRODUCT_CHARACTERISTICS := nosdcard

# System Helper
PRODUCT_PACKAGES += \
    vendor.qti.hardware.systemhelper@1.0.vendor

# Telephony
# qti-telephony.mk only enables librmnetctl's legacy API (adpl needs it) for kernel <= 5.10.
SOONG_CONFIG_rmnetctl_old_rmnet_data := true

# Pong B4.1 telephony set (HIDL IMS), see Android.bp
PRODUCT_PACKAGES += \
    imsPong \
    QtiTelephonyPong \
    QtiTelephonyServicePong

# Starts qcrild; the QCOM common makefile skips it for TARGET_KERNEL_VERSION 6.12
PRODUCT_PACKAGES += \
    init.qcom.legacy_qcrild.rc

# Thermal
PRODUCT_PACKAGES += \
    android.hardware.thermal-service.qti

# Treble
PRODUCT_FULL_TREBLE_OVERRIDE := true
PRODUCT_COMPATIBLE_PROPERTY_OVERRIDE := true

# Vendor
$(call inherit-product, vendor/nothing/phone1/phone1-vendor.mk)
$(call inherit-product, vendor/nothing/camera/nothing-camera.mk)

# OMX service (64-bit build for the surface-encoder input surface)
PRODUCT_PACKAGES += \
    android.hardware.media.omx@1.0-service.phone1

# Vibrator
PRODUCT_PACKAGES += \
    android.hardware.vibrator-service.phone1

PRODUCT_COPY_FILES += \
    vendor/qcom/opensource/vibrator/excluded-input-devices.xml:$(TARGET_COPY_OUT_VENDOR)/etc/excluded-input-devices.xml

# WLAN
# lahaina defaults to the legacy wlan variant regardless of kernel version; force non-legacy to match 6.12.
TARGET_WLAN_COMPONENT_VARIANT := wlan

PRODUCT_PACKAGES += \
    firmware_wlanmdsp.otaupdate_symlink \
    firmware_wlan_mac.bin_symlink \
    firmware_WCNSS_qcom_cfg.ini_symlink

PRODUCT_COPY_FILES += \
    $(DEVICE_PATH)/configs/WCNSS_qcom_cfg.ini:$(TARGET_COPY_OUT_VENDOR)/etc/wifi/WCNSS_qcom_cfg.ini

# Shell temperature estimator (needs simulated_ntc.ko)
PRODUCT_PACKAGES += \
    sltntc \
    sltntc.conf \
    sltntc_SM7325.conf

PRODUCT_SYSTEM_EXT_PROPERTIES += persist.sys.sltntc.enable=1
