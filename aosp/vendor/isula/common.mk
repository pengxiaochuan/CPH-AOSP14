#
# Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
# Description: common config
#

CONFIG_ENABLE_CME=y
CONFIG_ENABLE_HW_AUDIO=y
CONFIG_ENABLE_HW_SENSOR=y

$(call inherit-product, $(SRC_TARGET_DIR)/product/aosp_base.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/emulated_storage.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/window_extensions.mk)

$(call inherit-product, frameworks/native/build/phone-xhdpi-2048-dalvik-heap.mk)
$(call inherit-product, vendor/isula/config.mk)
$(call inherit-product, vendor/isula/packages.mk)
$(call inherit-product, vendor/isula/properties.mk)
$(call inherit-product, vendor/isula/copyfiles.mk)
$(call inherit-product, vendor/common/prebuild/prebuild.mk)

# product config
PRODUCT_AAPT_CONFIG := normal xhdpi
PRODUCT_AAPT_PREF_CONFIG := xhdpi
PRODUCT_LOCALES := zh_CN en_US
PRODUCT_SHIPPING_API_LEVEL := 34
PRODUCT_FULL_TREBLE_OVERRIDE := true
PRODUCT_ENABLE_UFFD_GC := true
PRODUCT_DEFAULT_DEV_CERTIFICATE := vendor/common/certificates/releasekey
PRODUCT_SOONG_NAMESPACES += device/generic/goldfish
PRODUCT_SOONG_NAMESPACES += hardware/google/camera
PRODUCT_SOONG_NAMESPACES += hardware/google/camera/devices/EmulatedCamera
PRODUCT_PACKAGE_OVERLAYS := vendor/common/overlay
PRODUCT_DEFAULT_PROPERTY_OVERRIDES += ro.zygote=zygote64_32

# target config
TARGET_NO_BOOTLOADER := true
TARGET_NO_KERNEL := true
TARGET_ARCH := arm64
TARGET_ARCH_VARIANT := armv8-a
TARGET_CPU_VARIANT := generic
TARGET_CPU_ABI := arm64-v8a

TARGET_2ND_ARCH := arm
TARGET_2ND_ARCH_VARIANT := armv7-a-neon
TARGET_2ND_CPU_VARIANT := cortex-a15
TARGET_2ND_CPU_ABI := armeabi-v7a
TARGET_2ND_CPU_ABI2 := armeabi

TARGET_USERIMAGES_USE_EXT4 := true
TARGET_USERIMAGES_SPARSE_EXT_DISABLED := true
TARGET_SUPPORTS_64_BIT_APPS := true
TARGET_USES_MKE2FS := true
TARGET_SUPPORTS_32_BIT_APPS := true

# build config
BUILD_QEMU_IMAGES := false
BUILD_BROKEN_USES_BUILD_HOST_EXECUTABLE := true
BUILD_BROKEN_USES_BUILD_HOST_STATIC_LIBRARY := true
BUILD_BROKEN_USES_BUILD_HOST_SHARED_LIBRARY := true

# device config
AUDIOSERVER_MULTILIB := first
USE_CAMERA_STUB := true
USE_OPENGL_RENDERER := true

# debug
SYSTEMUI_OPTIMIZE_JAVA := false

# manifest
DEVICE_MANIFEST_FILE += vendor/isula/manifest.xml

