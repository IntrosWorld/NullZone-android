#pragma once

extern Player player;
extern std::vector<Bullet> bullets;
extern BulletPool* g_bulletPool;

enum enemyState {IDLE, PATROLLING, CHASING, DEAD};

class Enemy {
public:
    Vector2 position = Vector2Zero();
    Vector2 velocity = Vector2Zero();
    Vector2 size = Vector2Zero();
    Vector2 knockback = Vector2Zero();
    bool active = true;
    bool dead = false;
    float removeTimer = 5;
    int health = 0;
    float speed = 0;
    bool justHit = false;
    float hitTimer = 0.3f;
    float weight = 0;
    Rectangle collider = { 0 };
    enemyState state;

    Enemy(int _health, int colliderWidth, int colliderHeight, float _weight)
    : health(_health),
      size{(float)colliderWidth, (float)colliderHeight},
      weight(_weight),
      collider{0, 0, (float)colliderWidth, (float)colliderHeight}
    {   }

    void move() {
        collider.x = position.x;
        collider.y = position.y;
        collider = MapLoader.checkCollisions(collider, velocity);
        position = Vector2{collider.x, collider.y};
    }

    virtual void update() {};
    virtual void draw() {};
    virtual void death() {};

    void damageCheck(Bullet& bullet) {
        if (CheckCollisionRecs(collider, bullet.collider) && !bullet.shotByEnemy) {
            applyDamage(bullet.damage, bullet.velocity, 1);
            bullet.disable();
        }
    }

    void hitManager() {
        if (justHit) {
            hitTimer -= delta;
            if (hitTimer <= 0) {
                hitTimer = 0.3f;
                justHit = false;
            }
        }
    }

    void baseUpdate() {
        if(!dead) {
            g_bulletPool->forEachActive([this](Bullet& b) {
                damageCheck(b);
            });
        } else {
            removeTimer -= delta;
            if (removeTimer <= 0) active = false;
        }
        knockback = lerp(knockback, Vector2Zero(), 6);
        hitManager();
    }

    void applyDamage(float damage, Vector2 direction, float impactMultiplier) {
        health -= damage;
        justHit = true;
        knockback = Vector2Add(knockback, Vector2Scale(direction, 200*impactMultiplier/weight));
        if (health <= 0) {
            if (!dead) {
                dead = true;
                death();
            }
        }
    }
};

#include "enemies/WalkerEnemy.h"
#include "enemies/ShooterEnemy.h"
#include "enemies/BoomEnemy.h"
