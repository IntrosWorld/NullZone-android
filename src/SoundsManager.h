#pragma once

#if defined(PLATFORM_ANDROID)
#include <jni.h>
#include <android_native_app_glue.h>
extern "C" struct android_app* GetAndroidApp(void);
#endif

enum class SOUNDS { PISTOL, SMG, RIFLE, SHOTGUN, SNIPER, RPG, WALKING, EXPLOSION, HIT, PICKUP, FOOT, ALT_FOOT, TEST_TONE };

class SoundsManager {
private:
    static const int numAliases = 10;
    static const int soundAliasCount = 12;
    static const int numSounds = 13;
    Sound sounds[numSounds] = {};
    Sound soundAliases[soundAliasCount][numAliases] = {};
    int currentPlayingAlias[soundAliasCount] = {};
    std::string paths[numSounds];
    std::thread loadingThread;
    bool soundsLoaded = false;
    bool loadRequested = false;
    double nextLoadAttempt = 0.0;
    int loadAttempts = 0;
#if defined(PLATFORM_ANDROID)
    int androidSoundIds[numSounds] = {};
    jclass androidAudioClassRef = nullptr;
#endif
    void loadData();
    float soundVolume(int id) const;
    void playAndroidSound(int id, float pitch);
#if defined(PLATFORM_ANDROID)
    JNIEnv* androidEnv(bool& attached);
    jclass androidAudioClass(JNIEnv* env);
    void clearAndroidException(JNIEnv* env, const char* context);
    bool androidAudioInit();
    int androidAudioLoad(const char* path);
    void androidAudioPlay(int soundId, float volume, float pitch);
    void androidAudioRelease();
#endif
public:
    std::atomic<float> unitLoaded = 0;
    std::atomic<float> isLoading = false;
    SoundsManager();
    void loadSounds();
    void update();
    Sound getSound(SOUNDS sound);
    void playSound(int id);
    void playSoundWithVarPitch(SOUNDS sound);
    void playSoundWithVarPitch(int id);
    const char* soundName(int id) const;
    void unload();
};

SoundsManager::SoundsManager() {
    paths[(int)SOUNDS::PISTOL] = ("audio/pistol.wav");
    paths[(int)SOUNDS::SMG] = ("audio/smg.wav");
    paths[(int)SOUNDS::RIFLE] = ("audio/rifle.wav");
    paths[(int)SOUNDS::SHOTGUN] = ("audio/shotgun.wav");
    paths[(int)SOUNDS::SNIPER] = ("audio/sniper.wav");
    paths[(int)SOUNDS::RPG] = ("audio/rpg.wav");
    paths[(int)SOUNDS::WALKING] = "audio/walking.wav";
    paths[(int)SOUNDS::EXPLOSION] = "audio/explosion.wav";
    paths[(int)SOUNDS::HIT] = "audio/hit.wav";
    paths[(int)SOUNDS::PICKUP] = "audio/pickup.wav";
    paths[(int)SOUNDS::FOOT] = "audio/footstep.wav";
    paths[(int)SOUNDS::ALT_FOOT] = "audio/footstep1.wav";
    paths[(int)SOUNDS::TEST_TONE] = "audio/test_tone.wav";
}

inline void SoundsManager::loadSounds() {
#if defined(PLATFORM_ANDROID)
    loadRequested = true;
    update();
#else
    if (!isLoading) {
        isLoading = true;
        unitLoaded = 0;
        loadingThread = std::thread(&SoundsManager::loadData, this);
    }
#endif
}

inline void SoundsManager::update() {
#if defined(PLATFORM_ANDROID)
    if (!loadRequested || soundsLoaded || isLoading) return;

    double now = GetTime();
    if (now < nextLoadAttempt) return;
    nextLoadAttempt = now + 0.75;
    loadAttempts++;

    isLoading = true;
    unitLoaded = 0;
    loadData();
#endif
}

#if defined(PLATFORM_ANDROID)
inline JNIEnv* SoundsManager::androidEnv(bool& attached) {
    attached = false;
    android_app* app = GetAndroidApp();
    if (app == nullptr || app->activity == nullptr || app->activity->vm == nullptr) {
        TraceLog(LOG_WARNING, "AUDIO: Android app/activity/vm unavailable");
        return nullptr;
    }

    JNIEnv* env = nullptr;
    JavaVM* vm = app->activity->vm;
    if (vm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6) != JNI_OK) {
        if (vm->AttachCurrentThread(&env, nullptr) != JNI_OK) {
            TraceLog(LOG_WARNING, "AUDIO: Failed to attach JNI thread");
            return nullptr;
        }
        attached = true;
    }
    return env;
}

inline void SoundsManager::clearAndroidException(JNIEnv* env, const char* context) {
    if (env != nullptr && env->ExceptionCheck()) {
        env->ExceptionDescribe();
        env->ExceptionClear();
        TraceLog(LOG_WARNING, "AUDIO: JNI exception in %s", context);
    }
}

inline jclass SoundsManager::androidAudioClass(JNIEnv* env) {
    if (env == nullptr) return nullptr;
    if (androidAudioClassRef != nullptr) return androidAudioClassRef;

    android_app* app = GetAndroidApp();
    if (app == nullptr || app->activity == nullptr || app->activity->clazz == nullptr) return nullptr;

    jobject activity = app->activity->clazz;
    jclass activityClass = env->GetObjectClass(activity);
    jmethodID getClassLoader = env->GetMethodID(activityClass, "getClassLoader", "()Ljava/lang/ClassLoader;");
    jobject classLoader = env->CallObjectMethod(activity, getClassLoader);
    clearAndroidException(env, "getClassLoader");

    jclass classLoaderClass = env->FindClass("java/lang/ClassLoader");
    jmethodID loadClass = env->GetMethodID(classLoaderClass, "loadClass", "(Ljava/lang/String;)Ljava/lang/Class;");
    jstring className = env->NewStringUTF("com.nullzone.game.AndroidAudio");
    jclass localClass = static_cast<jclass>(env->CallObjectMethod(classLoader, loadClass, className));
    clearAndroidException(env, "load AndroidAudio");

    if (localClass != nullptr) {
        androidAudioClassRef = static_cast<jclass>(env->NewGlobalRef(localClass));
        env->DeleteLocalRef(localClass);
    }

    if (className != nullptr) env->DeleteLocalRef(className);
    if (classLoaderClass != nullptr) env->DeleteLocalRef(classLoaderClass);
    if (classLoader != nullptr) env->DeleteLocalRef(classLoader);
    if (activityClass != nullptr) env->DeleteLocalRef(activityClass);

    if (androidAudioClassRef == nullptr) TraceLog(LOG_WARNING, "AUDIO: Could not resolve AndroidAudio Java class");
    return androidAudioClassRef;
}

inline bool SoundsManager::androidAudioInit() {
    bool attached = false;
    JNIEnv* env = androidEnv(attached);
    if (env == nullptr) return false;

    jclass cls = androidAudioClass(env);
    if (cls == nullptr) {
        if (attached) GetAndroidApp()->activity->vm->DetachCurrentThread();
        return false;
    }

    jmethodID init = env->GetStaticMethodID(cls, "init", "(Landroid/app/Activity;)V");
    if (init != nullptr) {
        env->CallStaticVoidMethod(cls, init, GetAndroidApp()->activity->clazz);
        clearAndroidException(env, "AndroidAudio.init");
    }

    if (attached) GetAndroidApp()->activity->vm->DetachCurrentThread();
    return init != nullptr;
}

inline int SoundsManager::androidAudioLoad(const char* path) {
    bool attached = false;
    JNIEnv* env = androidEnv(attached);
    if (env == nullptr) return 0;

    int soundId = 0;
    jclass cls = androidAudioClass(env);
    jmethodID load = (cls != nullptr) ? env->GetStaticMethodID(cls, "load", "(Ljava/lang/String;)I") : nullptr;
    if (load != nullptr) {
        jstring assetPath = env->NewStringUTF(path);
        soundId = env->CallStaticIntMethod(cls, load, assetPath);
        clearAndroidException(env, "AndroidAudio.load");
        env->DeleteLocalRef(assetPath);
    }

    if (attached) GetAndroidApp()->activity->vm->DetachCurrentThread();
    return soundId;
}

inline void SoundsManager::androidAudioPlay(int soundId, float volume, float pitch) {
    bool attached = false;
    JNIEnv* env = androidEnv(attached);
    if (env == nullptr) return;

    jclass cls = androidAudioClass(env);
    jmethodID play = (cls != nullptr) ? env->GetStaticMethodID(cls, "play", "(IFF)V") : nullptr;
    if (play != nullptr) {
        env->CallStaticVoidMethod(cls, play, soundId, volume, pitch);
        clearAndroidException(env, "AndroidAudio.play");
    }

    if (attached) GetAndroidApp()->activity->vm->DetachCurrentThread();
}

inline void SoundsManager::androidAudioRelease() {
    bool attached = false;
    JNIEnv* env = androidEnv(attached);
    if (env == nullptr) return;

    jclass cls = androidAudioClass(env);
    jmethodID release = (cls != nullptr) ? env->GetStaticMethodID(cls, "release", "()V") : nullptr;
    if (release != nullptr) {
        env->CallStaticVoidMethod(cls, release);
        clearAndroidException(env, "AndroidAudio.release");
    }

    if (attached) GetAndroidApp()->activity->vm->DetachCurrentThread();
}
#endif

inline void SoundsManager::playAndroidSound(int id, float pitch) {
#if defined(PLATFORM_ANDROID)
    if (!soundsLoaded) {
        TraceLog(LOG_WARNING, "AUDIO: Skipped Android sound %d, loaded=%d", id, soundsLoaded);
        return;
    }
    if (id < 0 || id >= numSounds || androidSoundIds[id] == 0) {
        TraceLog(LOG_WARNING, "AUDIO: Skipped Android sound %d, invalid id", id);
        return;
    }
    androidAudioPlay(androidSoundIds[id], soundVolume(id), pitch);
    TraceLog(LOG_INFO, "AUDIO: Play Android SoundPool %d -> %d", id, androidSoundIds[id]);
#else
    (void)id;
    (void)pitch;
#endif
}

inline Sound SoundsManager::getSound(SOUNDS sound) {
    return sounds[(int)sound];
}

inline const char* SoundsManager::soundName(int id) const {
    static const char* names[numSounds] = {
        "PISTOL", "SMG", "RIFLE", "SHOTGUN",
        "SNIPER", "RPG", "WALK", "EXPLODE",
        "HIT", "PICKUP", "FOOT", "FOOT 2", "TONE"
    };
    if (id < 0 || id >= numSounds) return "UNKNOWN";
    return names[id];
}

inline float SoundsManager::soundVolume(int id) const {
#if defined(PLATFORM_ANDROID)
    if (id == (int)SOUNDS::FOOT) return 1.0f;
    if (id == (int)SOUNDS::ALT_FOOT) return 1.0f;
    if (id == (int)SOUNDS::TEST_TONE) return 0.85f;
    return 1.0f;
#else
    (void)id;
    return 1.0f;
#endif
}

inline void SoundsManager::playSound(int id) {
    if (!soundEnabled) return;
#if defined(PLATFORM_ANDROID)
    playAndroidSound(id, 1.0f);
    return;
#endif
    if (!soundsLoaded || !IsAudioDeviceReady()) {
        TraceLog(LOG_WARNING, "AUDIO: Skipped sound %d, loaded=%d ready=%d", id, soundsLoaded, IsAudioDeviceReady());
        return;
    }
    if (id < 0 || id >= numSounds || sounds[id].stream.buffer == NULL) {
        TraceLog(LOG_WARNING, "AUDIO: Skipped sound %d, missing buffer", id);
        return;
    }
    TraceLog(LOG_INFO, "AUDIO: Play sound %d", id);
    if (id < soundAliasCount) {
        Sound& sound = soundAliases[id][(currentPlayingAlias[id]++) % numAliases];
        SetSoundVolume(sound, soundVolume(id));
        PlaySound(sound);
    } else {
        SetSoundVolume(sounds[id], soundVolume(id));
        PlaySound(sounds[id]);
    }
}

inline void SoundsManager::playSoundWithVarPitch(SOUNDS sound) {
    if (!soundEnabled) return;
    int id = (int)sound;
    float pitch = 0.9f + (float)GetRandomValue(0, 20) / 100.0f; 
#if defined(PLATFORM_ANDROID)
    playAndroidSound(id, pitch);
    return;
#endif
    if (!soundsLoaded || !IsAudioDeviceReady()) {
        TraceLog(LOG_WARNING, "AUDIO: Skipped sound %d, loaded=%d ready=%d", id, soundsLoaded, IsAudioDeviceReady());
        return;
    }
    if (id < 0 || id >= numSounds || sounds[id].stream.buffer == NULL) {
        TraceLog(LOG_WARNING, "AUDIO: Skipped sound %d, missing buffer", id);
        return;
    }
    TraceLog(LOG_INFO, "AUDIO: Play pitched sound %d", id);
    if (id < soundAliasCount) {
        Sound& sound = soundAliases[id][(currentPlayingAlias[id]++) % numAliases];
        SetSoundVolume(sound, soundVolume(id));
        SetSoundPitch(sound, pitch);
        PlaySound(sound);
    } else {
        SetSoundVolume(sounds[id], soundVolume(id));
        SetSoundPitch(sounds[id], pitch);
        PlaySound(sounds[id]);
    }
}

inline void SoundsManager::playSoundWithVarPitch(int id) {
    if (!soundEnabled) return;
    float pitch = 0.9f + (float)GetRandomValue(0, 20) / 100.0f; 
#if defined(PLATFORM_ANDROID)
    playAndroidSound(id, pitch);
    return;
#endif
    if (!soundsLoaded || !IsAudioDeviceReady()) {
        TraceLog(LOG_WARNING, "AUDIO: Skipped sound %d, loaded=%d ready=%d", id, soundsLoaded, IsAudioDeviceReady());
        return;
    }
    if (id < 0 || id >= numSounds || sounds[id].stream.buffer == NULL) {
        TraceLog(LOG_WARNING, "AUDIO: Skipped sound %d, missing buffer", id);
        return;
    }
    TraceLog(LOG_INFO, "AUDIO: Play pitched sound %d", id);
    if (id < soundAliasCount) {
        Sound& sound = soundAliases[id][(currentPlayingAlias[id]++) % numAliases];
        SetSoundVolume(sound, soundVolume(id));
        SetSoundPitch(sound, pitch);
        PlaySound(sound);
    } else {
        SetSoundVolume(sounds[id], soundVolume(id));
        SetSoundPitch(sounds[id], pitch);
        PlaySound(sounds[id]);
    }
}

inline void SoundsManager::unload() {
    if (loadingThread.joinable()) loadingThread.join();
    printf("Sounds are unloading here\n");
#if defined(PLATFORM_ANDROID)
    androidAudioRelease();
#endif
    if (!soundsLoaded) return;
    for (int i = 0; i < soundAliasCount; i++) {
        for (int j = 0; j < numAliases; j++) {
#if !defined(PLATFORM_ANDROID)
            UnloadSoundAlias(soundAliases[i][j]);
#endif
        }
    }
#if !defined(PLATFORM_ANDROID)
    for (int i = 0; i < numSounds; i++)
    {
        UnloadSound(sounds[i]);
    }
#endif
}

inline void SoundsManager::loadData() {
#if defined(PLATFORM_ANDROID)
    bool javaReady = androidAudioInit();
    for (int i = 0; i < numSounds; i++) {
        sounds[i] = {};
        if (javaReady) {
            androidSoundIds[i] = androidAudioLoad(paths[i].c_str());
            TraceLog(LOG_INFO, "AUDIO: Android SoundPool id %d -> %d", i, androidSoundIds[i]);
        }
        unitLoaded = (float)(i + 1) / numSounds;
    }
    isLoading = false;
    soundsLoaded = true;
    playAndroidSound((int)SOUNDS::TEST_TONE, 1.0f);
#else
    for (int i = 0; i < numSounds; i++) {
        sounds[i] = LoadSound(paths[i].c_str());
        if (sounds[i].stream.buffer == NULL) TraceLog(LOG_WARNING, "AUDIO: Sound %d missing buffer after load", i);
        else TraceLog(LOG_INFO, "AUDIO: Sound %d ready", i);
        unitLoaded = (float)(i+1)/numSounds;
    }

    for (int i = 0; i < soundAliasCount; i++) {
        for (int j = 0; j < numAliases; j++) {
            soundAliases[i][j] = LoadSoundAlias(sounds[i]);
            if (soundAliases[i][j].stream.buffer == NULL) {
                TraceLog(LOG_WARNING, "AUDIO: Alias %d:%d missing buffer after load", i, j);
            }
        }
        currentPlayingAlias[i] = 0;
    }
    isLoading = false;
    soundsLoaded = true;
#endif
}

extern SoundsManager soundManager;
