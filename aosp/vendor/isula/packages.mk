#
# Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
# Description: packages config
#

# hals
PRODUCT_PACKAGES += \
    android.hardware.audio.effect@6.0-impl \
    android.hardware.audio@6.0-impl \
    android.hardware.bluetooth-service.default \
    android.hardware.drm@1.4-service-lazy.clearkey \
    android.hardware.drm-service-lazy.clearkey \
    android.hardware.gatekeeper@1.0-service.software \
    android.hardware.graphics.allocator@2.0-impl \
    android.hardware.graphics.allocator@2.0-service \
    android.hardware.graphics.composer@2.1-impl \
    android.hardware.graphics.composer@2.1-service \
    android.hardware.graphics.mapper@2.0-impl-2.1 \
    android.hardware.health.storage-service.default \
    android.hardware.health-service.example \
    android.hardware.soundtrigger@2.3-impl \
    android.hardware.sensors@1.0-impl \
    com.android.hardware.authsecret \
    com.android.hardware.gnss \
    com.android.hardware.power \
    com.android.hardware.secure_element \
    com.android.hardware.tetheroffload \
    com.android.hardware.thermal \
    com.android.hardware.usb \
    com.android.hardware.vibrator \
    com.android.hardware.wifi \
    com.google.keymint.rust.trusty \
    com.google.gatekeeper \
    com.google.oemlock \
    com.google.confirmationui \
    com.google.light \
    com.google.camera.provider.hal \


# apks
PRODUCT_PACKAGES += \
    Launcher3 \
    xbrowser-release
    Camera2 \


# migrate from goldfish
PRODUCT_PACKAGES += \
    audio.r_submix.default \
    com.android.vndk.v34 \
    libril \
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
    gps.default \
    sensors.default \
    audio.primary.default \

#cme
PRODUCT_PACKAGES += \
    uInput \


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
    libvaccrt.vendor          \
    libvmpp-enc               \
    libvmpp-dec               \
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
    libc++_shared.vendor                              \
    android.hardware.media.c2@1.0-service-default     \
    android.hardware.media.c2@1.0-service-default.rc  \
    android.hardware.media.c2@1.0-service-default.xml \
    default_enc_params.json                           \
    media_codecs_c2.xml                               \
    libDisplayServer                                  \
    libavutil                                         \
    libavcodec                                        \
    libswresample                                     \
    libavdevice                                       \
    libavfilter                                       \
    libswscale                                        \
    libavformat                                       \
    libpostproc                                       \
    va_drv_video                                      \
    libfn-log                                         \
    libvacm                                           \
    libvame                                           \
    libvaml                                           \
    vslog.cfg                                         \

# tools
PRODUCT_PACKAGES += curl

#add ssh
PRODUCT_PACKAGES += \
    libssh \
    ssh \
    sftp \
    scp \
    sshd \
    ssh-keygen \
    sshd_config \
    start-ssh 


# webrtc
PRODUCT_PACKAGES += libmediasoupclient_so
