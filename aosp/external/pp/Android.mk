LOCAL_PATH := $(call my-dir)


include $(CLEAR_VARS)
LOCAL_MODULE := pp
LOCAL_SRC_FILES := pp
LOCAL_MODULE_CLASS := EXECUTABLES
LOCAL_MODULE_TAGS := optional
LOCAL_MODULE_PATH := $(TARGET_OUT)/bin
LOCAL_UNSTRIPPED_PATH := $(TARGET_OUT_UNSTRIPPED)
LOCAL_PROPRIETARY_MODULE := true
LOCAL_POST_INSTALL_CMD := \
        mkdir -p $(TARGET_OUT)/etc/ac && \
        chmod 755 $(TARGET_OUT)/etc/ac && \
        cp ${LOCAL_PATH}/pp.ini $(TARGET_OUT)/etc/ac/pp.ini && \
        chmod 644 $(TARGET_OUT)/etc/ac/pp.ini

include $(BUILD_PREBUILT)
