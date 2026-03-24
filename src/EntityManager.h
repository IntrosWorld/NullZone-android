#pragma once

#include "raylib.h"
#include "Entity.h"
#include <vector>
#include <memory>
#include <algorithm>

class EntityManager {
private:
    std::vector<std::unique_ptr<Entity>> entities;

public:
    void update(float delta);
    void draw() const;
    void reset();

    int getEnemyCount() const;
    
    template<typename T, typename... Args>
    T* create(Args&&... args);

    template<typename Func>
    void forEachActive(Func&& func) const {
        for (const auto& e : entities) {
            if (e->isAlive) {
                func(*e);
            }
        }
    }
};

inline void EntityManager::update(float delta) {
    for (auto& e : entities) {
        e->update(delta);
        if (!e->isAlive) continue;
        g_bulletPool->forEachActive([&e](Bullet& b) {
            if (b.shotByEnemy == e->isEnemy) return;
            if (b.active && CheckCollisionRecs(e->collider, b.collider))
            {
                e->takeKnockDamage(b.damage, b.velocity);
                b.disable();
                soundManager.playSoundWithVarPitch(SOUNDS::HIT);
            }
        });
    }
}

inline void EntityManager::draw() const {
    for (const auto& e : entities)
    {
        e->draw();
    }
}

template<typename T, typename... Args>
T* EntityManager::create(Args&&... args)
{
    static_assert(std::is_base_of<Entity, T>::value,
                  "T must derive from Entity");

    auto entity = std::make_unique<T>(std::forward<Args>(args)...);
    T* ptr = entity.get();

    entities.push_back(std::move(entity));
    return ptr;
}

inline int EntityManager::getEnemyCount() const {
    int count = 0;
    for (const auto& e : entities) {
        if (e->isAlive && e->isEnemy)
            count++;
    }
    return count;
}

inline void EntityManager::reset() {
    entities.clear();
}