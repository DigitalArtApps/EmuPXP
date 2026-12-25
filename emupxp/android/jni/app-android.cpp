#include <jni.h>
#include <android/log.h>
#include "android/jni/app-android.h"

JavaVM *g_jvm = nullptr;
extern jclass getTextRendererClass(void);

extern "C" void SetLibretroJVM(JavaVM *vm) {
    g_jvm = vm;
    __android_log_print(ANDROID_LOG_INFO, "EMUPXP-TEXT", "SetLibretroJVM: g_jvm set to %p", g_jvm);
}

JNIEnv *getEnv() {
    JNIEnv *env = nullptr;
    if (g_jvm) {
        jint res = g_jvm->GetEnv((void **)&env, JNI_VERSION_1_6);
        if (res == JNI_EDETACHED) {
            if (g_jvm->AttachCurrentThread(&env, nullptr) != JNI_OK) {
                return nullptr;
            }
        }
    }
    return env;
}

jclass findClass(const char *name) {
    JNIEnv *env = getEnv();
    if (!env) return nullptr;
    jclass local = env->FindClass(name);
    if (!local) {
        env->ExceptionClear();
        return nullptr;
    }
    return (jclass)env->NewGlobalRef(local);
}
