#
# Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
# Description: packages config
#

# hals
PRODUCT_PACKAGES += \
    android.hardware.atrace@1.0-service \
    android.hardware.audio.effect@7.0-impl \
    android.hardware.audio.service \
    android.hardware.audio@7.1-impl.ranchu \
    android.hardware.camera.provider@2.4-impl \
    android.hardware.camera.provider@2.4-service_64 \
    android.hardware.contexthub-service.example \
    android.hardware.drm@1.4-service-lazy.clearkey \
    android.hardware.drm-service-lazy.clearkey \
    android.hardware.dumpstate-service.example \
    android.hardware.gatekeeper@1.0-service.software \
    android.hardware.gnss@1.0 \
    android.hardware.gnss@1.0-impl \
    android.hardware.gnss@1.0-service \
    android.hardware.graphics.allocator@2.0-impl \
    android.hardware.graphics.allocator@2.0-service \
    android.hardware.graphics.composer@2.1-impl \
    android.hardware.graphics.composer@2.1-service \
    android.hardware.graphics.mapper@2.0-impl-2.1 \
    android.hardware.health.storage-service.default \
    android.hardware.health-service.example \
    android.hardware.lights-service.example \
    android.hardware.power.stats-service.example \
    android.hardware.power-service.example \
    android.hardware.security.keymint-service \
    android.hardware.sensors@1.0 \
    android.hardware.sensors@1.0-impl \
    android.hardware.sensors@1.0-service \
    android.hardware.thermal@2.0-service.mock \
    android.hardware.usb-service.example \
    android.hardware.vibrator-service.example \
    android.hardware.wifi@1.0-service \
    android.hardware.wifi-service \


# apks
PRODUCT_PACKAGES += \
    Launcher3 \


# migrate from goldfish
PRODUCT_PACKAGES += \
    audio.r_submix.default \
    com.android.vndk.v34 \
    dlkm_loader \
    libOpenglCodecCommon \
    libOpenglSystemCommon \
    libril \
    libVideoDecoder \
    local_time.default \
    rild \
    sh_vendor \
    stagefright \
    toybox_vendor \


# WiFi: vendor side
PRODUCT_PACKAGES += \
    mac80211_create_radios \
    dhcpclient \
    hostapd \
    wpa_supplicant \


# kbox(to be deleted)
PRODUCT_PACKAGES += \
    vinput \
    gps.kbox \
    sensors.kbox \
    audio.primary.kbox \


# vagpu
PRODUCT_PACKAGES +=           \
    libEGL_default            \
    libGLESv1_CM_default      \
    libGLESv2_default         \
    gralloc.default           \
    hwcomposer.default        \
    vulkan.default            \
    libVAegl                  \
    libVAOCL                  \
    libsrv_um                 \
    libusc                    \
    libufwriter               \
    libsutu_display           \
    libcreatesurface          \
    libvaANDROID_WSEGL        \
    libvalloc                 \
    libvaccrt                 \
    libvmpp-enc               \
    libvmpp-dec               \
    gpu_config.sh             \
    va_gfx.ini                \
    libdrm.vendor                           \
    libdumpstateutil.vendor                 \
    libutilscallstack.vendor                \
    android.hardware.atrace@1.0.vendor      \
    android.hardware.dumpstate@1.1.vendor   \
    libcodec2.vendor                        \
    android.hardware.media.c2@1.0.vendor    \
    android.hardware.media.c2@1.1.vendor    \
    android.hardware.media.c2@1.2.vendor    \
    libcodec2.vendor                        \
    libcodec2_hal_common.vendor             \
    libcodec2_hidl@1.0.vendor               \
    libcodec2_hidl@1.1.vendor               \
    libcodec2_hidl@1.2.vendor               \
    libcodec2_vndk.vendor                   \
    liblog.vendor                           \
    libsfplugin_ccodec_utils.vendor         \
    libstagefright_foundation.vendor        \
    libjsoncpp.vendor                       \
    libcodec2_default_common                          \
    libcodec2_default_store                           \
    libcodec2_default_component                       \
    libcodec2_default_video_dec                       \
    libcodec2_default_video_enc                       \
    libc++_shared                                     \
    android.hardware.media.c2@1.0-service-default     \
    android.hardware.media.c2@1.0-service-default.rc  \
    android.hardware.media.c2@1.0-service-default.xml \
    default_enc_params.json                           \
    media_codecs_c2.xml                               \

