#include "DeviceInfo.h"

#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
#include "platform/android/jni/JniHelper.h"
#include <jni.h>
#elif (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)


#ifdef __OBJC__
#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#endif

#endif

float DeviceInfo::getDeviceBatteryPercentage()
{
    float batteryLevel = 100.0f; // Giá trị mặc định nếu không lấy được
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
    cocos2d::JniMethodInfo methodInfo;
    // Thay "org/cocos2dx/cpp/AppActivity" bằng package của bạn nếu cần
    if (cocos2d::JniHelper::getStaticMethodInfo(methodInfo,
            "org/cocos2dx/cpp/AppActivity",
            "getBatteryLevel",
            "()F"))
    {
        batteryLevel = methodInfo.env->CallStaticFloatMethod(methodInfo.classID, methodInfo.methodID);
        methodInfo.env->DeleteLocalRef(methodInfo.classID);
    }
#elif (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
#if defined(__OBJC__)
    UIDevice *device = [UIDevice currentDevice];
    device.batteryMonitoringEnabled = YES;
    float level = device.batteryLevel; // Trả về giá trị từ 0.0 đến 1.0, hoặc -1 nếu không khả dụng
    if (level < 0) {
        batteryLevel = 100.0f;
    } else {
        batteryLevel = level * 100.0f;
    }
#endif
    
#endif
    return batteryLevel;
}

//Lay ten thong tin phien ban thiet bi
int DeviceInfo::getOSVersion()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
    cocos2d::JniMethodInfo methodInfo;
    if (cocos2d::JniHelper::getStaticMethodInfo(methodInfo,
            "org/cocos2dx/cpp/AppActivity",  // Đường dẫn phải trùng với package trong Java
            "getAndroidVersion",
            "()I"))
    {
        jint version = methodInfo.env->CallStaticIntMethod(methodInfo.classID, methodInfo.methodID);
        methodInfo.env->DeleteLocalRef(methodInfo.classID);
        return (int)version;
    }
    return -1; // Lỗi

#elif (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
#if defined(__OBJC__)  // Kiểm tra mã Objective-C
    #import <UIKit/UIKit.h>
    NSString* version = [[UIDevice currentDevice] systemVersion];
    return [version intValue];  // Trả về số nguyên của phiên bản iOS
#else
    return -1; // Tránh lỗi biên dịch nếu không dùng Objective-C
#endif
#endif

    return -1; // Mặc định nếu không phải Android hoặc iOS
}
