#pragma once

#include <vector>
#include <stack>
#include <functional>
#include <algorithm>
#include "raylib.h"
#include "constants.h"

/**
 * ObjectPool - A high-performance memory pool for game entities
 * 
 * Benefits:
 * - O(1) object acquisition instead of O(n) push_back
 * - O(1) object release instead of O(n) erase
 * - No heap allocation during gameplay (pre-allocated)
 * - Cache-friendly memory layout
 * 
 * Usage:
 *   ObjectPool<Bullet> bulletPool(500);
 *   Bullet* b = bulletPool.acquire();
 *   bulletPool.release(b);
 *   bulletPool.forEachActive([](Bullet& b) { b.update(); });
 */
template<typename T>
class ObjectPool {
private:
    std::vector<T> objects;
    std::stack<size_t> freeIndices;
    size_t activeCount = 0;

public:
    /**
     * Create a pool with the specified initial capacity
     */
    explicit ObjectPool(size_t initialCapacity = 100) {
        objects.reserve(initialCapacity);
        // Pre-populate with inactive objects
        for (size_t i = 0; i < initialCapacity; ++i) {
            objects.emplace_back();
            objects[i].active = false;
            freeIndices.push(i);
        }
    }

    /**
     * Acquire an object from the pool
     * Returns nullptr if pool is exhausted
     */
    T* acquire() {
        // Expand pool if needed
        if (freeIndices.empty()) {
            size_t newIndex = objects.size();
            objects.emplace_back();
            objects[newIndex].active = false;
            freeIndices.push(newIndex);
        }

        size_t index = freeIndices.top();
        freeIndices.pop();
        
        T& obj = objects[index];
        obj.active = true;
        ++activeCount;
        
        return &obj;
    }

    /**
     * Release an object back to the pool
     */
    void release(T* obj) {
        if (!obj) return;
        
        size_t index = obj - objects.data();  // Calculate index from pointer
        if (index >= objects.size()) return;
        
        if (obj->active) {
            obj->active = false;
            freeIndices.push(index);
            --activeCount;
        }
    }

    /**
     * Release all active objects
     */
    void releaseAll() {
        for (auto& obj : objects) {
            if (obj.active) {
                obj.active = false;
                freeIndices.push(&obj - objects.data());
            }
        }
        activeCount = 0;
    }

    /**
     * Execute a function on all active objects
     * More efficient than iterating all objects
     */
    template<typename Func>
    void forEachActive(Func&& func) {
        for (auto& obj : objects) {
            if (obj.active) {
                func(obj);
            }
        }
    }

    /**
     * Execute a function on all active objects (const version)
     */
    template<typename Func>
    void forEachActive(Func&& func) const {
        for (const auto& obj : objects) {
            if (obj.active) {
                func(obj);
            }
        }
    }

    /**
     * Get count of active objects
     */
    size_t getActiveCount() const { return activeCount; }

    /**
     * Get total pool capacity
     */
    size_t getCapacity() const { return objects.size(); }

    /**
     * Check if pool has any active objects
     */
    bool hasActive() const { return activeCount > 0; }

    /**
     * Get pointer to object at index (for iteration)
     */
    T* getData() { return objects.data(); }
    const T* getData() const { return objects.data(); }

    /**
     * Get raw object reference by index (use with caution)
     */
    T& get(size_t index) { return objects[index]; }
    const T& get(size_t index) const { return objects[index]; }

    /**
     * Clear entire pool
     */
    void clear() {
        objects.clear();
        while (!freeIndices.empty()) freeIndices.pop();
        activeCount = 0;
    }

    /**
     * Resize pool (preserves existing objects)
     */
    void resize(size_t newCapacity) {
        size_t oldSize = objects.size();
        if (newCapacity > oldSize) {
            objects.reserve(newCapacity);
            for (size_t i = oldSize; i < newCapacity; ++i) {
                objects.emplace_back();
                objects[i].active = false;
                freeIndices.push(i);
            }
        }
    }
};

/**
 * BulletPool - Specialized pool for bullets with collision checking
 */
class BulletPool {
private:
    ObjectPool<Bullet> pool;

public:
    BulletPool(size_t capacity = GameConfig::MAX_BULLETS) : pool(capacity) {}

    Bullet* spawn(int type, float angle, Vector2 position, bool shotByEnemy = false, float damage = 0, float range = 0) {
        Bullet* b = pool.acquire();
        if (b) {
            b->reset(type, angle, position, shotByEnemy, damage, range);
        }
        return b;
    }

    void despawn(Bullet* b) {
        pool.release(b);
    }

    template<typename Func>
    void forEachActive(Func&& func) {
        pool.forEachActive([&func](Bullet& b) {
            if (b.active) func(b);
        });
    }

    size_t getActiveCount() const { return pool.getActiveCount(); }
    bool hasActive() const { return pool.hasActive(); }
    void clear() { pool.releaseAll(); }
};

/**
 * ParticlePool - Specialized pool for particles
 */
class ParticlePool {
private:
    struct ParticleNode {
        Vector2 position;
        Vector2 velocity;
        Vector2 acceleration;
        float rotation = 0;
        float angularVelocity = 0;
        float scale = 1;
        bool active = false;
        float lifeTime = 0;
        float maxLifeTime = 0;
        float damping = 0;
        float size = 5;
        int textureID = -1;
        int textureFrame = 0;
    };

    ObjectPool<ParticleNode> pool;
    static constexpr float PARTICLE_INACTIVE = -9999.0f;

public:
    ParticlePool(size_t capacity = GameConfig::MAX_PARTICLES_PER_SYSTEM) : pool(capacity) {}

    ParticleNode* spawn(Vector2 pos, Vector2 vel, float lifetime, float size = 5, int textureID = -1) {
        ParticleNode* p = pool.acquire();
        if (p) {
            p->position = pos;
            p->velocity = vel;
            p->acceleration = Vector2Zero();
            p->lifeTime = lifetime;
            p->maxLifeTime = lifetime;
            p->size = size;
            p->scale = 1.0f;
            p->textureID = textureID;
            p->active = true;
        }
        return p;
    }

    void despawn(ParticleNode* p) {
        pool.release(p);
    }

    void update(float delta) {
        pool.forEachActive([delta](ParticleNode& p) {
            if (!p.active) return;
            
            // Physics update
            p.velocity = Vector2Add(Vector2Scale(p.acceleration, delta), p.velocity);
            p.velocity = Vector2Scale(p.velocity, 1.0f - p.damping);
            p.position = Vector2Add(p.position, Vector2Scale(p.velocity, delta));
            
            // Lifetime
            p.lifeTime -= delta;
            if (p.lifeTime <= 0) {
                p.active = false;
                return;
            }
            
            // Scale fade
            float lifeRatio = p.lifeTime / p.maxLifeTime;
            p.scale = lifeRatio;
        });
    }

    template<typename Func>
    void forEachActive(Func&& func) {
        pool.forEachActive([&func](ParticleNode& p) {
            if (p.active) func(p);
        });
    }

    void clear() { pool.releaseAll(); }
    size_t getActiveCount() const { return pool.getActiveCount(); }
};

/**
 * ExplosivePool - Specialized pool for explosives
 */
class ExplosivePool {
private:
    struct ExplosiveNode {
        Vector2 position;
        Vector2 velocity;
        float detonationTime;
        float timePassed;
        bool active;
        bool detonating;
        float timeAfterDetonation;
        int frame;
        float scale;
        int rotation;
        float damage;
        bool damageApplied;
    };

    std::vector<ExplosiveNode> active;
    std::vector<ExplosiveNode> pool;
    static constexpr size_t MAX_SIZE = GameConfig::MAX_EXPLOSIVES;

public:
    ExplosivePool() {
        pool.reserve(MAX_SIZE);
        for (size_t i = 0; i < MAX_SIZE; ++i) {
            ExplosiveNode e = {};
            e.active = false;
            pool.push_back(e);
        }
    }

    ExplosiveNode* spawn(Vector2 position, Vector2 velocity, float damage, float timer) {
        // Find inactive in pool
        for (auto& e : pool) {
            if (!e.active) {
                e = {};
                e.position = position;
                e.velocity = velocity;
                e.damage = damage;
                e.detonationTime = timer;
                e.active = true;
                e.timePassed = 0;
                active.push_back(e);
                return &e;
            }
        }
        return nullptr;  // Pool exhausted
    }

    void despawn(ExplosiveNode* e) {
        if (!e) return;
        e->active = false;
        e->detonating = false;
        
        // Remove from active list
        auto it = std::find_if(active.begin(), active.end(),
            [e](const ExplosiveNode& node) { return &node == e; });
        if (it != active.end()) {
            active.erase(it);
        }
    }

    void update(float delta) {
        for (auto& e : active) {
            if (!e.active) continue;
            
            // Physics
            e.timePassed += delta;
            e.velocity = Vector2Lerp(e.velocity, Vector2Zero(), 2.0f * delta);
            e.position = Vector2Add(e.position, Vector2Scale(e.velocity, delta));
            
            // Detonation check
            if (!e.detonating && e.timePassed >= e.detonationTime) {
                e.detonating = true;
                e.timeAfterDetonation = 0;
                e.frame = 0;
                e.rotation = GetRandomValue(0, 360);
                e.scale = 10.0f * (GetRandomValue(80, 120) / 100.0f);
                e.damageApplied = false;
            }
            
            if (e.detonating) {
                e.timeAfterDetonation += delta;
                e.frame = static_cast<int>(e.timeAfterDetonation / 0.015f);
                
                // Apply damage at specific frame
                if (e.frame == 3 && !e.damageApplied) {
                    // TODO: Apply area damage through callback
                    e.damageApplied = true;
                }
                
                if (e.frame >= 12) {
                    despawn(&e);
                }
            }
        }
    }

    template<typename Func>
    void forEachActive(Func&& func) {
        for (auto& e : active) {
            if (e.active) func(e);
        }
    }

    void clear() {
        for (auto& e : pool) {
            e.active = false;
        }
        active.clear();
    }

    size_t getActiveCount() const { return active.size(); }
};

/**
 * SpatialGrid - O(1) collision detection through grid partitioning
 * 
 * Divides the game world into cells. Objects register to cells,
 * and collision checks only look at objects in nearby cells.
 */
/*
class SpatialGrid {
private:
    struct Cell {
        std::vector<Enemy*> enemies;
        std::vector<Bullet*> bullets;
    };

    float cellSize;
    int gridWidth;
    int gridHeight;
    std::vector<Cell> cells;

    int getCellIndex(int x, int y) const {
        return y * gridWidth + x;
    }

    int getCellIndex(Vector2 position) const {
        int x = static_cast<int>(position.x / cellSize);
        int y = static_cast<int>(position.y / cellSize);
        return getCellIndex(x, y);
    }

public:
    SpatialGrid(float worldWidth, float worldHeight, float size = GameConfig::SPATIAL_GRID_CELL_SIZE)
        : cellSize(size) {
        gridWidth = static_cast<int>(worldWidth / size) + 1;
        gridHeight = static_cast<int>(worldHeight / size) + 1;
        cells.resize(gridWidth * gridHeight);
    }

    void clear() {
        for (auto& cell : cells) {
            cell.enemies.clear();
            cell.bullets.clear();
        }
    }

    void insert(Enemy* enemy) {
        int index = getCellIndex(enemy->position);
        if (index >= 0 && index < static_cast<int>(cells.size())) {
            cells[index].enemies.push_back(enemy);
        }
    }

    void insert(Bullet* bullet) {
        int index = getCellIndex(bullet->position);
        if (index >= 0 && index < static_cast<int>(cells.size())) {
            cells[index].bullets.push_back(bullet);
        }
    }

    /*
     * Get all potential collision candidates near a position
     */
     /*
    void getNearby(Vector2 position, std::vector<Enemy*>& outEnemies, std::vector<Bullet*>& outBullets) {
        int x = static_cast<int>(position.x / cellSize);
        int y = static_cast<int>(position.y / cellSize);
        
        // Check 3x3 neighborhood
        for (int dy = -1; dy <= 1; ++dy) {
            for (int dx = -1; dx <= 1; ++dx) {
                int nx = x + dx;
                int ny = y + dy;
                
                if (nx >= 0 && nx < gridWidth && ny >= 0 && ny < gridHeight) {
                    int idx = getCellIndex(nx, ny);
                    const Cell& cell = cells[idx];
                    
                    outEnemies.insert(outEnemies.end(), cell.enemies.begin(), cell.enemies.end());
                    outBullets.insert(outBullets.end(), cell.bullets.begin(), cell.bullets.end());
                }
            }
        }
    }

    /**
     * Check if any bullet collides with any enemy in the vicinity
     * Returns true if collision found
     */
     /*
    bool checkBulletEnemyCollisions() {
        for (auto& cell : cells) {
            if (cell.bullets.empty() || cell.enemies.empty()) continue;
            
            for (auto* bullet : cell.bullets) {
                if (!bullet->active || bullet->shotByEnemy) continue;
                
                for (auto* enemy : cell.enemies) {
                    if (!enemy->active || enemy->dead) continue;
                    
                    if (CheckCollisionRecs(bullet->collider, enemy->collider)) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

    float getCellSize() const { return cellSize; }
};
*/
