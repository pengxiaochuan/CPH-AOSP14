LOCAL_PATH := $(call my-dir)

define install-system-shared-libs
include $$(CLEAR_VARS)
LOCAL_MODULE := $1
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
LOCAL_MULTILIB := $5
endif
include $$(BUILD_PREBUILT)
endef

define install-vendor-shared-libs
include $$(CLEAR_VARS)
LOCAL_VENDOR_MODULE := true
LOCAL_MODULE := $1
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
LOCAL_MULTILIB := $5
endif
include $$(BUILD_PREBUILT)
endef

ifneq ($(wildcard $(LOCAL_PATH)/system/lib),)
VA_MULTILIB := both
else
VA_MULTILIB := first
endif

ifeq ($(CONFIG_ENABLE_CME),y)
cme_libs = \
libCPHMediaEngine \
libCaptureEngine \
libVmiOperation \
libVmiCJSON \
libVmiMediaCommon \
libEncodeEngine \
libVmiDevice \
libCPHVideoEngine \
libRemoteEncoder \
libCPHHanboVideoEngine \
libCPHMediaServer \
libd310encode \

$(foreach lib, $(cme_libs), \
    $(if $(wildcard $(LOCAL_PATH)/system/lib64/$(lib).so), \
        $(eval $(call install-system-shared-libs, \
            $(lib), \
            system/lib64/$(lib).so, \
            system/lib/$(lib).so, \
            , \
            $(VA_MULTILIB)))))
endif


ifeq ($(CONFIG_ENABLE_HW_AUDIO),y)
hal_libs = \
audio.primary.default
endif

$(foreach lib, $(hal_libs), \
    $(eval $(call install-vendor-shared-libs, \
        $(lib), \
        system/vendor/lib64/hw/$(lib).so, \
        system/vendor/lib/hw/$(lib).so, \
        hw, \
        $(VA_MULTILIB))))

include $(CLEAR_VARS)
LOCAL_MODULE := uInput
LOCAL_SRC_FILES_arm64 := system/bin/uInput
LOCAL_MODULE_RELATIVE_PATH := $4
LOCAL_MODULE_CLASS := EXECUTABLES
LOCAL_CHECK_ELF_FILES := false
LOCAL_INIT_RC := system/etc/init/uinput.rc
include $(BUILD_PREBUILT)

include $(CLEAR_VARS)
LOCAL_MODULE := appctrl
LOCAL_SRC_FILES := system/bin/appctrl
LOCAL_MODULE_CLASS := EXECUTABLES
LOCAL_CHECK_ELF_FILES := false
include $(BUILD_PREBUILT)

ifeq ($(CONFIG_ENABLE_HW_SENSOR),y)
include $(CLEAR_VARS)
LOCAL_MODULE := sensors.default
LOCAL_VENDOR_MODULE := true
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_MODULE_SUFFIX := .so
LOCAL_MODULE_CLASS := SHARED_LIBRARIES
LOCAL_MULTILIB := both
LOCAL_CHECK_ELF_FILES := false
LOCAL_SRC_FILES_arm64 := system/vendor/lib64/hw/$(LOCAL_MODULE).so
LOCAL_SRC_FILES_arm := system/vendor/lib/hw/$(LOCAL_MODULE).so
LOCAL_SHARED_LIBRARIES := libc++ libc libcutils libdl libevent liblog libm libqemud.ranchu libsqlite libbase
include $(BUILD_PREBUILT)
endif