LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE := ext_iconv
LOCAL_MODULE_FILENAME := iconv
LOCAL_SRC_FILES := $(TARGET_ARCH_ABI)/libiconv.a
LOCAL_EXPORT_C_INCLUDES := $(LOCAL_PATH)/../../include/android
include $(PREBUILT_STATIC_LIBRARY)
