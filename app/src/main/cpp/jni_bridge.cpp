#include <jni.h>
#include "offset_config.h"
#include "inject_gate.h"

namespace werse::math {
struct Vec3 { float x, y, z; };
struct Vec2 { float x, y; bool valid; };
Vec2 world_to_screen(const Vec3& pos, const float m[16], int width, int height);
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_werse_overlay_NativeBridge_isOffsetsReady(JNIEnv*, jobject) {
    werse::config::BuildOffsets cfg{};
    return werse::config::is_ready(cfg) ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_werse_overlay_NativeBridge_checkTargetGate(
    JNIEnv* env, jobject, jint pid, jstring path
) {
    std::string native_path;
    if (path != nullptr) {
        const char* chars = env->GetStringUTFChars(path, nullptr);
        if (chars != nullptr) {
            native_path.assign(chars);
            env->ReleaseStringUTFChars(path, chars);
        }
    }
    auto res = werse::inject::validate_target(static_cast<pid_t>(pid), native_path);
    return env->NewStringUTF(res.detail.c_str());
}
