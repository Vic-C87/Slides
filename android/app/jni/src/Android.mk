LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_MODULE := main

SDL_PATH := ../SDL

LOCAL_C_INCLUDES := \
	$(LOCAL_PATH)/$(SDL_PATH)/include \
	$(LOCAL_PATH)/include \
	$(LOCAL_PATH)/libs

# Hitta alla .cpp-filer i din symlänkade src-mapp
CPP_FILES := $(shell find -L $(LOCAL_PATH)/app_src -name '*.cpp')
LOCAL_SRC_FILES := $(CPP_FILES:$(LOCAL_PATH)/%=%)

LOCAL_SHARED_LIBRARIES := SDL2

LOCAL_LDLIBS := -lGLESv3 -lEGL -llog -landroid

LOCAL_CPPFLAGS := -std=c++20 -Wall -Wextra

include $(BUILD_SHARED_LIBRARY)

