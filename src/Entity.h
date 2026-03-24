#pragma once

#include "raylib.h"

class Entity {
protected:
    bool PHYSICS_HANDLE_WALL_REPULSION = false;
    const float REPULSION_STRENGTH = 5.0f;
private:
    float hitTimer = 0.3f;
    Vector2 actualRepulsion = { 0 };
public:
    Entity();
    virtual ~Entity();
    Vector2 position = { 0 };
    Vector2 repulsion = { 0 };
    Vector2 velocity = { 0 };
    Vector2 knockback = { 0 };
    Rectangle collider = { 0 };
    bool isAlive = true;
    bool active = false;
    float health = 100.0f;

    bool isEnemy = true;

    Vector2 colliderOffset = { 0 };
    bool justHit = false;

    virtual void update(float delta);
    virtual void draw() const;
    virtual void death();

    void takeDamage(float damage);
    void takeKnockDamage(float damage, Vector2 direction);
};

inline Entity::Entity() {}

inline Entity::~Entity() {}

inline void Entity::update(float delta) {
    velocity = Vector2Add(velocity, knockback);
    knockback = lerp(knockback, Vector2Zero(), 16);
    
    actualRepulsion = lerp(actualRepulsion, repulsion, 10);
    velocity = Vector2Add(velocity, Vector2Scale(actualRepulsion, REPULSION_STRENGTH));
    
    collider.x = position.x - colliderOffset.x;
    collider.y = position.y - colliderOffset.y;
    
    if (PHYSICS_HANDLE_WALL_REPULSION) {
        CollisionInfo info = MapLoader.checkCollisionsInfo(collider, velocity);
        collider = info.finalCollider;
        repulsion = info.repulsiveDirection;
    } else {
        collider = MapLoader.checkCollisions(collider, velocity);
    }

    position.x = collider.x + colliderOffset.x;
    position.y = collider.y + colliderOffset.y;

    if (justHit) {
        hitTimer -= delta;
        if (hitTimer <= 0) {
            hitTimer = 0.3f;
            justHit = false;
        }
    }
}

inline void Entity::draw() const {}

inline void Entity::death() {}

inline void Entity::takeDamage(float damage) {
    if (!isAlive) return;
    health -= damage;
    justHit = true;
    if (health <= 0) {
        health = 0;
        isAlive = false;
        death();
    }
}

inline void Entity::takeKnockDamage(float damage, Vector2 direction) {
    if (!isAlive) return;
    takeDamage(damage);
    knockback = Vector2Add(knockback, Vector2Scale(Vector2Normalize(direction), 270.0f));
}