#
# Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
# Description: product prebuilts config
#

PRODUCT_PACKAGES += \
    vinput \
    libstagefrighthw \
    libmedia_omxcore \
    libmedia_omxvdec \
    libLLVM70 \
    libva \
    libva-android \
    libva-drm \
    libglapi \
    libzstd \
    libEGL_mesa \
    libGLESv1_CM_mesa \
    libGLESv2_mesa \
    libEGL_emulation \
    gralloc.kbox \
    gps.kbox \
    hwcomposer.kbox \
    hwcomposer.awmgpu \
    sensors.kbox \
    vulkan.radeon \
    audio.primary.kbox \

PRODUCT_COPY_FILES += \
    vendor/common/android/prebuilts/system/vendor/etc/init/vinput.rc:system/vendor/etc/init/vinput.rc \
    vendor/common/android/prebuilts/system/vendor/etc/media_codecs_kbox_video.xml:system/vendor/etc/media_codecs_kbox_video.xml