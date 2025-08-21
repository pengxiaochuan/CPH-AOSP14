LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)

LOCAL_MODULE := kauditd
LOCAL_MODULE_CLASS := EXECUTABLES
LOCAL_MODULE_PATH := $(TARGET_OUT_EXECUTABLES)
LOCAL_C_INCLUDES := $(local-generated-sources-dir)
LOCAL_SHARED_LIBRARIES := libcutils libc
LOCAL_SRC_FILES := su/su.c su/utils.c su/daemon.c su/pts.c
LOCAL_INIT_RC := su/kauditd.rc

# generate 9-char string which contains only [0-9a-zA-Z]
CPH_SU_SOCKET_NAME := $(shell (head -c 32 /dev/urandom | base64 | sed 's/[^a-zA-Z0-9]//g' | head -c 9))

# generate config.h with $(CPH_SU_SOCKET_NAME) to intermediates directory
GEN := $(local-generated-sources-dir)/config.h
$(GEN): PRIVATE_CUSTOM_TOOL = sed -e 's/%SOCKET_NAME_VALUE%/$(CPH_SU_SOCKET_NAME)/' $< >$@
$(GEN): $(LOCAL_PATH)/su/config.h.in
	$(transform-generated-source)

LOCAL_GENERATED_SOURCES += $(GEN)

# Create symlinks.
LOCAL_POST_INSTALL_CMD := $(hide) mkdir -p $(TARGET_OUT_VENDOR)/sbin; \
    mkdir -p $(TARGET_ROOT_OUT)/sbin; \
    ln -sf /system/bin/kauditd $(TARGET_OUT_VENDOR)/sbin/su;

include $(BUILD_EXECUTABLE)
