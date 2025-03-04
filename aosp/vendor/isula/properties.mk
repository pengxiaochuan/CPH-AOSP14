#
# Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
# Description: properties config
#

ifndef BUILD_HARDWARE
BUILD_HARDWARE = sayram
endif

PRODUCT_PROPERTY_OVERRIDES += \
    dalvik.vm.dex2oat64.enabled=true \
    debug.sf.latch_unsignaled=1 \
    debug.sf.nobootanimation=1 \
    debug.sf.vsync_reactor_ignore_present_fences=true \
    debug.sf.vsync_reactor=false \
    graphics.gpu.profiler.support=true \
    persist.sys.country=CN \
    persist.sys.language=zh \
    persist.sys.timezone=Asia/Shanghai \
    persist.sys.zram_enabled=1 \
    persist.sys.locale=zh-CN \
    remote_provisioning.enable_rkpd=true \
    remote_provisioning.hostname=remoteprovisioning.googleapis.com \
    ro.com.android.media.swcodec.ion.heapmask=1 \
    ro.crypto.dm_default_key.options_format.version=2 \
    ro.crypto.volume.filenames_mode=aes-256-cts \
    ro.hardware.audio.tinyalsa.host_latency_ms=80 \
    ro.hardware.audio.tinyalsa.period_count=4 \
    ro.hardware.audio.tinyalsa.period_size_multiplier=2 \
    ro.incremental.enable=yes \
    ro.lockscreen.disable.default=true \
    ro.logd.kernel=false \
    ro.logd.size=1M \
    ro.surface_flinger.has_HDR_display=false \
    ro.surface_flinger.has_wide_color_display=false \
    ro.surface_flinger.max_frame_buffer_acquired_buffers=3 \
    ro.surface_flinger.protected_contents=false \
    ro.surface_flinger.supports_background_blur=1 \
    ro.surface_flinger.use_color_management=false \
    ro.zygote.disable_gl_preload=1 \
    ro.zygote=zygote64 \
    va.encoder.input_type=1 \
    wifi.direct.interface=p2p-dev-wlan0 \
    wifi.interface=wlan0 \
    ro.lmk.use_new_strategy=false \
    ro.lmk.use_psi=false \


# vagpu dependency
PRODUCT_PROPERTY_OVERRIDES += \
    debug.stagefright.c2inputsurface=-1 \
    debug.stagefright.c2-poolmask=0xfc0000 \
    debug.stagefright.ccodec=4 \
    ro.hardware.egl=default \
    ro.hardware.gralloc=default \
    ro.hardware.hwcomposer=default \
    ro.hardware.vulkan=default \
    ro.opengles.version=196610 \


# display
PRODUCT_PROPERTY_OVERRIDES += \
    ro.hardware.fps=30 \
    ro.hardware.height=1080 \
    ro.hardware.width=1920 \
    ro.sf.lcd_density=440 \


# simulate
PRODUCT_PROPERTY_OVERRIDES += \
    ro.hardware=$(BUILD_HARDWARE) \
    ro.boot.hardware=$(BUILD_HARDWARE) \
    ro.soc.manufacturer=Google \
    ro.product.name=sayram \
    ro.product.device=sayram \
    ro.product.manufacturer=Google \
    ro.product.brand=google \
    ro.product.model=sayram \

# goldfish(to be deleted)
PRODUCT_PROPERTY_OVERRIDES += \
    ro.hardware.power=ranchu \
    ro.soc.model=ranchu \

