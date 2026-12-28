#include "SaveTransferBridge.h"

#include "OfflineDBManager.h"

#include "cocos2d.h"

#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
#include "platform/android/jni/JniHelper.h"
#include <jni.h>
#endif

USING_NS_CC;

void SaveTransferBridge::exportSave() {
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
    OfflineDBManager db;
    if (!db.openDB()) {
        return;
    }

    const std::string temporaryPath =
        FileUtils::getInstance()->getWritablePath() +
        "SonHaOffline_Backup.sav";
    if (!db.exportSaveFile(temporaryPath)) {
        db.closeDB();
        return;
    }
    db.closeDB();

    cocos2d::JniMethodInfo methodInfo;
    if (cocos2d::JniHelper::getStaticMethodInfo(
            methodInfo,
            "com/sonha/offline/AppActivity",
            "exportSaveWithPicker",
            "(Ljava/lang/String;)V")) {
        jstring path = methodInfo.env->NewStringUTF(temporaryPath.c_str());
        methodInfo.env->CallStaticVoidMethod(
            methodInfo.classID,
            methodInfo.methodID,
            path);
        methodInfo.env->DeleteLocalRef(path);
        methodInfo.env->DeleteLocalRef(methodInfo.classID);
    }
#else
    OfflineDBManager db;
    if (!db.openDB()) {
        return;
    }
    db.exportSaveFile(FileUtils::getInstance()->getWritablePath() +
                      "SonHaOffline_Backup.sav");
    db.closeDB();
#endif
}

void SaveTransferBridge::importSave() {
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
    cocos2d::JniMethodInfo methodInfo;
    if (cocos2d::JniHelper::getStaticMethodInfo(
            methodInfo,
            "com/sonha/offline/AppActivity",
            "importSaveWithPicker",
            "()V")) {
        methodInfo.env->CallStaticVoidMethod(
            methodInfo.classID,
            methodInfo.methodID);
        methodInfo.env->DeleteLocalRef(methodInfo.classID);
    }
#endif
}

bool SaveTransferBridge::importSaveFromTemporaryFile(
    const std::string& temporaryPath) {
    OfflineDBManager db;
    if (!db.openDB()) {
        return false;
    }
    const bool result = db.importSaveFile(temporaryPath);
    db.closeDB();
    return result;
}

#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
extern "C" JNIEXPORT void JNICALL
Java_com_sonha_offline_AppActivity_nativeImportSaveFromPath(
    JNIEnv* env,
    jclass,
    jstring temporaryPath) {
    if (!temporaryPath) {
        return;
    }
    const char* path =
        env->GetStringUTFChars(temporaryPath, nullptr);
    if (!path) {
        return;
    }
    SaveTransferBridge::importSaveFromTemporaryFile(path);
    env->ReleaseStringUTFChars(temporaryPath, path);
}

extern "C" JNIEXPORT void JNICALL
Java_com_sonha_offline_AppActivity_nativePrepareExportSave(
    JNIEnv*,
    jclass) {
    SaveTransferBridge::exportSave();
}
#endif
