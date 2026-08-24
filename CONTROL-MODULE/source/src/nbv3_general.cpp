#include <android/log.h>
#include <cstdint>

#include "zygisk.hpp"

namespace {

constexpr const char *kLogTag = "NBV3-GENERAL";

bool isNormalAppUid(jint uid) {
    if (uid < 0) {
        return false;
    }

    constexpr jint kPerUserRange = 100000;
    constexpr jint kAppStart = 10000;
    constexpr jint kIsolatedStart = 99000;
    const jint app_id = uid % kPerUserRange;
    return app_id >= kAppStart && app_id < kIsolatedStart;
}

class UtfString final {
public:
    UtfString(JNIEnv *env, jstring value) : env_(env), value_(value) {
        if (env_ != nullptr && value_ != nullptr) {
            chars_ = env_->GetStringUTFChars(value_, nullptr);
        }
    }

    ~UtfString() {
        if (env_ != nullptr && value_ != nullptr && chars_ != nullptr) {
            env_->ReleaseStringUTFChars(value_, chars_);
        }
    }

    const char *c_str() const { return chars_ != nullptr ? chars_ : "<unknown>"; }

    UtfString(const UtfString &) = delete;
    UtfString &operator=(const UtfString &) = delete;

private:
    JNIEnv *env_;
    jstring value_;
    const char *chars_ = nullptr;
};

class Nbv3CompatGeneral final : public zygisk::ModuleBase {
public:
    void onLoad(zygisk::Api *api, JNIEnv *env) override {
        api_ = api;
        env_ = env;
    }

    void preAppSpecialize(zygisk::AppSpecializeArgs *args) override {
        if (api_ == nullptr || args == nullptr) {
            return;
        }

        const UtfString package(env_, args->nice_name);
        const uint32_t flags = api_->getFlags();
        const bool deny_target = (flags & zygisk::PROCESS_ON_DENYLIST) != 0;
        const bool granted_root = (flags & zygisk::PROCESS_GRANTED_ROOT) != 0;
        const bool child_zygote = args->is_child_zygote != nullptr && *args->is_child_zygote;
        const bool normal_app = isNormalAppUid(args->uid);

        __android_log_print(ANDROID_LOG_INFO, kLogTag, "[NBV3-GENERAL] preAppSpecialize");
        __android_log_print(ANDROID_LOG_INFO, kLogTag, "[NBV3-GENERAL] package=%s",
                            package.c_str());
        __android_log_print(ANDROID_LOG_INFO, kLogTag, "[NBV3-GENERAL] deny-target=%s",
                            deny_target ? "true" : "false");

        if (!deny_target || granted_root || child_zygote || !normal_app) {
            return;
        }

        __android_log_print(ANDROID_LOG_INFO, kLogTag,
                            "[NBV3-GENERAL] FORCE_DENYLIST_UNMOUNT REQUESTED");
        api_->setOption(zygisk::FORCE_DENYLIST_UNMOUNT);
        __android_log_print(ANDROID_LOG_INFO, kLogTag,
                            "[NBV3-GENERAL] FORCE_DENYLIST_UNMOUNT COMPLETE");
    }

private:
    zygisk::Api *api_ = nullptr;
    JNIEnv *env_ = nullptr;
};

}  // namespace

REGISTER_ZYGISK_MODULE(Nbv3CompatGeneral)
