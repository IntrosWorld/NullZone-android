#pragma once

enum class SOUNDS { PISTOL, SMG, RIFLE, SHOTGUN, SNIPER, RPG, WALKING, EXPLOSION, HIT, PICKUP, FOOT, ALT_FOOT };

class SoundsManager {
private:
    static const int numAliases = 10;
    static const int soundAliasCount = 12;
    static const int numSounds = 12;
    Sound sounds[numSounds];
    Sound soundAliases[soundAliasCount][numAliases];
    int currentPlayingAlias[soundAliasCount];
    std::string paths[numSounds];
    std::thread loadingThread;
    void loadData();
public:
    std::atomic<float> unitLoaded = 0;
    std::atomic<float> isLoading = false;
    SoundsManager();
    void loadSounds();
    Sound getSound(SOUNDS sound);
    void playSound(int id);
    void playSoundWithVarPitch(SOUNDS sound);
    void playSoundWithVarPitch(int id);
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
}

inline void SoundsManager::loadSounds() {
    if (!isLoading) {
        isLoading = true;
        unitLoaded = 0;
        loadingThread = std::thread(&SoundsManager::loadData, this);
    }
}

inline Sound SoundsManager::getSound(SOUNDS sound) {
    return sounds[(int)sound];
}

inline void SoundsManager::playSound(int id) {
    if (!soundEnabled) return;
    if (id < soundAliasCount)
        PlaySound(soundAliases[id][(currentPlayingAlias[id]++)%numAliases]);
    else
        PlaySound(sounds[id]);
}

inline void SoundsManager::playSoundWithVarPitch(SOUNDS sound) {
    if (!soundEnabled) return;
    int id = (int)sound;
    float pitch = 0.9f + (float)GetRandomValue(0, 20) / 100.0f; 
    if (id < soundAliasCount) {
        SetSoundPitch(soundAliases[id][(currentPlayingAlias[id])%numAliases], pitch);
        PlaySound(soundAliases[id][(currentPlayingAlias[id]++)%numAliases]);
    } else {
        SetSoundPitch(sounds[id], pitch);
        PlaySound(sounds[id]);
    }
}

inline void SoundsManager::playSoundWithVarPitch(int id) {
    if (!soundEnabled) return;
    float pitch = 0.9f + (float)GetRandomValue(0, 20) / 100.0f; 
    if (id < soundAliasCount) {
        SetSoundPitch(soundAliases[id][(currentPlayingAlias[id])%numAliases], pitch);
        PlaySound(soundAliases[id][(currentPlayingAlias[id]++)%numAliases]);
    } else {
        SetSoundPitch(sounds[id], pitch);
        PlaySound(sounds[id]);
    }
}

inline void SoundsManager::unload() {
    loadingThread.join();
    printf("Sounds are unloading here\n");
    for (int i = 0; i < soundAliasCount; i++) {
        for (int j = 0; j < numAliases; j++) {
            UnloadSoundAlias(soundAliases[i][j]);
        }
    }
    for (int i = 0; i < numSounds; i++)
    {
        UnloadSound(sounds[i]);
    }
}

inline void SoundsManager::loadData() {
    InitAudioDevice();

    for (int i = 0; i < numSounds; i++) {
        sounds[i] = LoadSound(paths[i].c_str());
        unitLoaded = (float)(i+1)/numSounds;
    }

    for (int i = 0; i < soundAliasCount; i++) {
        for (int j = 0; j < numAliases; j++) {
            soundAliases[i][j] = LoadSoundAlias(sounds[i]);
        }
    }
    isLoading = false;
}

extern SoundsManager soundManager;
