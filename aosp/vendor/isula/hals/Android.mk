LOCAL_PATH := $(call my-dir)

define install-hals-shared-libs
include $$(CLEAR_VARS)
LOCAL_MODULE := $1
LOCAL_VENDOR_MODULE := true
LOCAL_SRC_FILES_arm64 := $2
ifneq ($3,)
LOCAL_SRC_FILES_arm := $3
endif
LOCAL_MODULE_CLASS := SHARED_LIBRARIES
ifneq ($4,)
LOCAL_MODULE_RELATIVE_PATH := $4
endif
LOCAL_MODULE_SUFFIX := .so
LOCAL_CHECK_ELF_FILES := false
ifneq ($5,)
LOCAL_MULTILIB := both
endif
include $$(BUILD_PREBUILT)
endef


hals_hw_libs := \
audio.primary.default \
gps.default \
sensors.default \

$(foreach lib, $(hals_hw_libs), \
    $(eval $(call install-hals-shared-libs, \
        $(lib), \
        vendor/lib64/hw/$(lib).so, \
        vendor/lib/hw/$(lib).so, \
        hw, \
        1)))

include $(CLEAR_VARS)
LOCAL_MODULE := vinput
LOCAL_SRC_FILES_arm64 := vendor/bin/vinput
LOCAL_MODULE_CLASS := EXECUTABLES
LOCAL_CHECK_ELF_FILES := false
LOCAL_VENDOR_MODULE := true
LOCAL_INIT_RC := vendor/etc/init/vinput.rc
include $(BUILD_PREBUILT)
