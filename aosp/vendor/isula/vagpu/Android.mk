LOCAL_PATH := $(call my-dir)

define install-va-shared-libs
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

define install-va-video-libs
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
LOCAL_CHECK_ELF_FILES := false
ifneq ($5,)
LOCAL_MULTILIB := both
endif
include $$(BUILD_PREBUILT)
endef 

define install-va-configs
include $$(CLEAR_VARS)
LOCAL_MODULE := $1
LOCAL_VENDOR_MODULE := true
LOCAL_SRC_FILES_arm64 := $2
ifneq ($3,)
LOCAL_SRC_FILES_arm := $3
endif
ifneq ($4,)
LOCAL_MODULE_PATH := $4
endif
LOCAL_MODULE_CLASS := ETC
LOCAL_CHECK_ELF_FILES := false
include $$(BUILD_PREBUILT)
endef 

define install-va-bins
include $$(CLEAR_VARS)
LOCAL_MODULE := $1
LOCAL_SRC_FILES_arm64 := $2
ifneq ($3,)
LOCAL_SRC_FILES_arm := $3
endif
ifneq ($4,)
LOCAL_MODULE_RELATIVE_PATH := $4
endif
LOCAL_MODULE_CLASS := EXECUTABLES
LOCAL_CHECK_ELF_FILES := false
LOCAL_PROPRIETARY_MODULE = true
include $$(BUILD_PREBUILT)
endef 

define override-va-syslibs
include $$(CLEAR_VARS)
LOCAL_MODULE := $1
LOCAL_SRC_FILES_arm64 := $2
ifneq ($3,)
LOCAL_SRC_FILES_arm := $3
endif
LOCAL_MODULE_PATH := $(TARGET_OUT_SYSTEM_LIB64)
LOCAL_MODULE_CLASS := SHARED_LIBRARIES
LOCAL_CHECK_ELF_FILES := false
LOCAL_MODULE_TAGS := optional
LOCAL_MODULE_SUFFIX := .so
LOCAL_OVERRIDES_PACKAGES := $1
include $$(BUILD_PREBUILT)
endef 

# GFX

egl_libs := \
libEGL_default \
libGLESv2_default \
libGLESv1_CM_default \

$(foreach lib, $(egl_libs), \
    $(eval $(call install-va-shared-libs, \
        $(lib), \
        vendor/lib64/egl/$(lib).so, \
        vendor/lib/egl/$(lib).so, \
        egl, \
        1)))

hw_libs := \
gralloc.default \
vulkan.default \
hwcomposer.default \

$(foreach lib, $(hw_libs), \
    $(eval $(call install-va-shared-libs, \
        $(lib), \
        vendor/lib64/hw/$(lib).so, \
        vendor/lib/hw/$(lib).so, \
        hw, \
        1)))

gpu_bins := \
gpu_config.sh \

$(foreach bin, $(gpu_bins), \
   $(eval $(call install-va-bins, \
       $(bin), \
       vendor/bin/$(bin), \
       , \
       ,)))

um_libs := \
libVAegl \
libVAOCL \
libsrv_um \
libusc \
libufwriter \
libsutu_display \
libcreatesurface \
libvaANDROID_WSEGL \
libvalloc \

$(foreach lib, $(um_libs), \
    $(eval $(call install-va-shared-libs, \
        $(lib), \
        vendor/lib64/$(lib).so, \
        vendor/lib/$(lib).so, \
        , \
        1)))

va_config := \
va_gfx.ini \

$(foreach config, $(va_config), \
    $(eval $(call install-va-configs, \
        $(config), \
        vendor/etc/$(config), \
        , \
        $(TARGET_OUT_VENDOR_ETC))))

# va libs 

va_libs := \
libvaccrt \
libvmpp-enc \
libvmpp-dec \

$(foreach lib, $(va_libs), \
    $(eval $(call install-va-shared-libs, \
        $(lib), \
        vendor/lib64/$(lib).so, \
        vendor/lib/$(lib).so, \
        , \
        1)))

# C2

codec2_libs := \
    libcodec2_default_common \
    libcodec2_default_store \
    libcodec2_default_video_dec \
    libcodec2_default_component \
    libcodec2_default_video_enc \
    libc++_shared \

$(foreach lib, $(codec2_libs), \
    $(eval $(call install-va-shared-libs, \
        $(lib), \
        vendor/lib64/$(lib).so, \
        , \
        , \
        )))

codec2_service := \
    android.hardware.media.c2@1.0-service-default \

$(foreach srv, $(codec2_service), \
    $(eval $(call install-va-bins, \
        $(srv), \
        vendor/bin/hw/android.hardware.media.c2@1.0-service-default, \
        , \
        hw)))

codec2_enc_config := \
    default_enc_params.json \

$(foreach config, $(codec2_enc_config), \
    $(eval $(call install-va-configs, \
        $(config), \
        vendor/etc/default_enc_params.json, \
        , \
        $(TARGET_OUT_VENDOR_ETC))))

codec2_dec_config := \
   media_codecs_c2.xml \

$(foreach config, $(codec2_dec_config), \
    $(eval $(call install-va-configs, \
        $(config), \
        vendor/etc/media_codecs_c2.xml, \
        , \
        $(TARGET_OUT_VENDOR_ETC))))

codec2_init := \
    android.hardware.media.c2@1.0-service-default.rc \

$(foreach srv, $(codec2_init), \
    $(eval $(call install-va-configs, \
        $(srv), \
        vendor/etc/init/android.hardware.media.c2@1.0-service-default.rc, \
        , \
        $(TARGET_OUT_VENDOR_ETC)/init)))

codec2_xml := \
    android.hardware.media.c2@1.0-service-default.xml \

$(foreach srv, $(codec2_xml), \
    $(eval $(call install-va-configs, \
        $(srv), \
        vendor/etc/vintf/manifest/android.hardware.media.c2@1.0-service-default.xml, \
        , \
        $(TARGET_OUT_VENDOR_ETC)/vintf/manifest)))
