LOCAL_PATH := $(call my-dir)
DEMOCOMMON_DIR := $(LOCAL_PATH)

########################################################################
# CcyAgent
########################################################################
include $(CLEAR_VARS)
LOCAL_MODULE := Agentbin
LOCAL_INIT_RC := CcyAgentAndroidP.rc
LOCAL_SRC_FILES := Agentbin  # Remove the ./

LOCAL_MODULE_CLASS := EXECUTABLES
LOCAL_MODULE_TAGS := optional
LOCAL_MODULE_PATH := $(TARGET_OUT_EXECUTABLES)

LOCAL_SHARED_LIBRARIES := libbinder libc++ libcrypto libcurl \
	           libcutils libgui libhwui libjsoncpp liblog \
		   libpng libssl libui libutils libyuv

# For prebuilt executables, we don't need to specify shared libraries
# as they should already be linked in the binary

ifeq ($(ENABLE_ASAN), 1)
LOCAL_SANITIZE := hwaddress alignment bounds null unreachable integer
LOCAL_SANITIZE_DIAG := alignment bounds null unreachable integer
endif

LOCAL_POST_INSTALL_CMD := \
        cp $(LOCAL_PATH)/Common/shell/startpp.sh $(TARGET_OUT)/bin && \
        chmod 755 $(TARGET_OUT)/bin/startpp.sh

include $(BUILD_PREBUILT)  # Changed from BUILD_EXECUTABLE to BUILD_PREBUILT
