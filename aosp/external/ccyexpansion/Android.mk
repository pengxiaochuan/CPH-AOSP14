
LOCAL_PATH := $(call my-dir)
DEMOCOMMON_DIR := $(LOCAL_PATH)

########################################################################
# CcyAgent
########################################################################
include $(CLEAR_VARS)
LOCAL_MODULE := androidexservice
LOCAL_INIT_RC := CcyExpansionService.rc
LOCAL_SRC_FILES := androidexservice  # Remove the ./

LOCAL_MODULE_CLASS := EXECUTABLES
LOCAL_MODULE_TAGS := optional
LOCAL_MODULE_PATH := $(TARGET_OUT_EXECUTABLES)

LOCAL_SHARED_LIBRARIES := libbinder libc++ libcurl \
	           libcutils libjsoncpp liblog \
		   libutils 

# For prebuilt executables, we don't need to specify shared libraries
# as they should already be linked in the binary


include $(BUILD_PREBUILT)  # Changed from BUILD_EXECUTABLE to BUILD_PREBUILT
