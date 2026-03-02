#pragma once

#include <thread>
#include <mutex>
#include <atomic>
#include <string>

enum class SPRITES { TILESET, GUNS, BULLET, PLAYER, COLLECTIBLES, PARTICLES, WALKER, SHOOTER, BOOM, GRENADE, CROSSHAIR,
                     EXPLOSION_PARTICLES, EXPLOSION, ALLY, ALLY_SPAWNER};

class SpritesManager
{
private:
    static const int numSprites = 15;
    std::string paths[numSprites];
    Image images[numSprites];
    Texture sprites[numSprites];
    std::thread loadingThread;
    void loadData();
public:
    void setup();
    std::atomic<bool> isLoading = false;
    std::atomic<float> unitLoaded = 0;
    SpritesManager();
    ~SpritesManager();
    void loadSprites();
    Texture sprite(SPRITES sprite);
    void unload();
};

SpritesManager::SpritesManager() {
    paths[(int)SPRITES::TILESET] = ("img/tilesetNew.png");
    paths[(int)SPRITES::GUNS] = ("img/gunsAlt.png");
    paths[(int)SPRITES::BULLET] = ("img/bullet.png");
    paths[(int)SPRITES::PLAYER] = ("img/charactah.png");
    paths[(int)SPRITES::COLLECTIBLES] = ("img/collectibles.png");
    paths[(int)SPRITES::PARTICLES] = ("img/particles.png");
    paths[(int)SPRITES::WALKER] = ("img/enemy1.png");
    paths[(int)SPRITES::SHOOTER] = ("img/enemy2.png");
    paths[(int)SPRITES::BOOM] = ("img/enemy3.png");
    paths[(int)SPRITES::GRENADE] = ("img/grenade.png");
    paths[(int)SPRITES::CROSSHAIR] = ("img/crosshair.png");
    paths[(int)SPRITES::EXPLOSION_PARTICLES] = ("img/explosionParticles.png");
    paths[(int)SPRITES::EXPLOSION] = ("img/explosion.png");
    paths[(int)SPRITES::ALLY] = ("img/ally.png");
    paths[(int)SPRITES::ALLY_SPAWNER] = ("img/allySpawner.png");
}

inline void SpritesManager::loadSprites() {
    if (!isLoading) {
        isLoading = true;
        loadingThread = std::thread(&SpritesManager::loadData, this);
    }
}

SpritesManager::~SpritesManager()
{
}

inline void SpritesManager::setup() {
    for (int i = 0; i < numSprites; i++) {
        sprites[i] = LoadTextureFromImage(images[i]);
        UnloadImage(images[i]);
    }
    isLoading = false;
}

inline Texture SpritesManager::sprite(SPRITES sprite)
{
    return sprites[(int)sprite];
}

inline void SpritesManager::unload()
{
    loadingThread.join();
    for (int i = 0; i < numSprites; i++) {
        UnloadTexture(sprites[i]);
    }
    
}

inline void SpritesManager::loadData() {
    for (int i = 0; i < numSprites; i++) {
        images[i] = LoadImage(paths[i].c_str());
        unitLoaded = (float)(i+1)/numSprites;
    }
    isLoading = false;
}
