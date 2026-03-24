#pragma once

extern Player* player;
extern std::vector<Bullet> bullets;
extern BulletPool* g_bulletPool;

enum enemyState {IDLE, PATROLLING, CHASING, DEAD};

class Enemy : public Entity {
public:
    Vector2 size = Vector2Zero();
    float removeTimer = 5;
    float speed = 0;
    float weight = 0;
    enemyState state;

    Enemy(int _health, int colliderWidth, int colliderHeight, float _weight)
    : size{(float)colliderWidth, (float)colliderHeight},
      weight(_weight)
    {
        health = _health;
        collider = {0, 0, (float)colliderWidth, (float)colliderHeight};
    }

    void move() {
        collider.x = position.x;
        collider.y = position.y;
        collider = MapLoader.checkCollisions(collider, velocity);
        position = Vector2{collider.x, collider.y};
    }

    virtual void update(float delta) {
        Entity::update(delta);
        if(!isAlive) {
            removeTimer -= delta;
            if (removeTimer <= 0) active = false;
        }
    };

    void damageCheck(Bullet& bullet) {
        if (CheckCollisionRecs(collider, bullet.collider) && !bullet.shotByEnemy) {
            // applyDamage(bullet.damage, bullet.velocity, 1);
            takeKnockDamage(bullet.damage, bullet.velocity);
            bullet.disable();
        }
    }
};

#include "enemies/WalkerEnemy.h"
#include "enemies/ShooterEnemy.h"
#include "enemies/BoomEnemy.h"
