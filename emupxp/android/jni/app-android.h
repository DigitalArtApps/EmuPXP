#ifndef APP_ANDROID_H
#define APP_ANDROID_H

#include <jni.h>
#include "Common/File/AndroidStorage.h"

#ifdef __cplusplus
extern "C" {
#endif

JNIEnv *getEnv(void);
jclass findClass(const char *name);

#ifdef __cplusplus
}

class JNILocalFrame {
public:
	JNILocalFrame(JNIEnv *env, int capacity = 16) : env_(env) {
		env_->PushLocalFrame(capacity);
	}
	~JNILocalFrame() {
		env_->PopLocalFrame(nullptr);
	}
private:
	JNIEnv *env_;
};

inline bool CheckJavaException(JNIEnv *env, const char *location) {
	if (env->ExceptionCheck()) {
		env->ExceptionClear();
		return true;
	}
	return false;
}

inline jobject Android_GetActivity(JNIEnv *env) {
	return nullptr;
}

#endif

#endif
