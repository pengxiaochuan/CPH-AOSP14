# config.mk
#
# Product-specific compile-time definitions.
#

# The generic product target doesn't have any hardware-specific pieces.
TARGET_NO_BOOTLOADER := true
TARGET_NO_KERNEL := true

TARGET_ARCH := arm64
TARGET_ARCH_VARIANT := armv8-a
TARGET_CPU_VARIANT := generic
TARGET_CPU_ABI := arm64-v8a

AUDIOSERVER_MULTILIB := first

TARGET_USES_64_BIT_BINDER := true

#include build/make/target/board/BoardConfigMainlineCommon.mk
BOARD_AVB_ENABLE := true
BOARD_AVB_ROLLBACK_INDEX := $(PLATFORM_SECURITY_PATCH_TIMESTAMP)

# Some framework code requires this to enable BT
BOARD_HAVE_BLUETOOTH := true
BOARD_BLUETOOTH_BDROID_BUILDCFG_INCLUDE_DIR := device/generic/common/bluetooth

USE_CAMERA_STUB := true

USE_OPENGL_RENDERER := true

BOARD_USE_LEGACY_UI := true

BOARD_USES_GENERIC_AUDIO := true

BUILDING_VBMETA_IMAGE=true
BUILD_QEMU_IMAGES=false

BUILD_BROKEN_USES_BUILD_HOST_EXECUTABLE := true
BUILD_BROKEN_USES_BUILD_HOST_STATIC_LIBRARY := true
BUILD_BROKEN_USES_BUILD_HOST_SHARED_LIBRARY := true

# Enable dex-preoptimization to speed up the first boot sequence
# of an SDK AVD. Note that this operation only works on Linux for now
ifeq ($(HOST_OS),linux)
WITH_DEXPREOPT ?= false
endif

# PDK does not use ext4 image, but it is added here to prevent build break.
BOARD_USERDATAIMAGE_PARTITION_SIZE := 576716800
BOARD_CACHEIMAGE_PARTITION_SIZE := 69206016
BOARD_CACHEIMAGE_FILE_SYSTEM_TYPE := ext4
TARGET_USERIMAGES_USE_EXT4 := true
BOARD_SYSTEMIMAGE_PARTITION_SIZE := 4294967296 # 4 GB
BOARD_FLASH_BLOCK_SIZE := 512
TARGET_USERIMAGES_SPARSE_EXT_DISABLED := true

BOARD_GPU_DRIVERS ?= radeonsi
BOARD_MESA3D_USES_MESON_BUILD := true
BOARD_MESA3D_GALLIUM_DRIVERS := radeonsi
BOARD_MESA3D_VULKAN_DRIVERS := amd
BOARD_MESA3D_BUILD_LIBGBM := true

# PRODUCT_ENFORCE_VINTF_MANIFEST_OVERRIDE := false
# DEVICE_MANIFEST_FILE += device/generic/goldfish/manifest.xml