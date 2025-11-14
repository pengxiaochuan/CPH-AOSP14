###############################################################################
# expansion
LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := Expansion
LOCAL_MODULE_CLASS := APPS
LOCAL_MODULE_TAGS := optional
# 安装到系统特权应用目录
LOCAL_PRIVILEGED_MODULE := true  # 安装到 /system/priv-app/

# 使用系统签名（替换原有签名）
# 使用系统签名（移除原有签名）
LOCAL_CERTIFICATE := platform

# 安装到特权目录
LOCAL_PRIVILEGED_MODULE := true

LOCAL_BUILT_MODULE_STEM := $(LOCAL_MODULE)
LOCAL_MODULE_SUFFIX := $(COMMON_ANDROID_PACKAGE_SUFFIX)
#LOCAL_PRIVILEGED_MODULE :=
# 移除预签名设置
#LOCAL_CERTIFICATE := PRESIGNED  # 注释掉原有预签名设置
#LOCAL_OVERRIDES_PACKAGES := 
LOCAL_SRC_FILES := $(LOCAL_MODULE).apk
#LOCAL_REQUIRED_MODULES :=
#LOCAL_PREBUILT_JNI_LIBS :=
include $(BUILD_PREBUILT)
