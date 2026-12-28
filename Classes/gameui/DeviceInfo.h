#ifndef __DEVICE_INFO_H__
#define __DEVICE_INFO_H__

#include "cocos2d.h"

#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
#include "platform/android/jni/JniHelper.h"
#include <jni.h>
#endif

class DeviceInfo {
public:
    // Lấy phần trăm pin hiện tại của thiết bị (trên Android)
    static float 	getDeviceBatteryPercentage();
    static int 		getOSVersion();
};

#endif // __DEVICE_INFO_H__