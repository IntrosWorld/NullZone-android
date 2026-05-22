#pragma once

extern InputManager input;

class Ally : public Entity {
    private:
        Vector2 size = Vector2Zero();
        float removeTimer = 5;
        float speed = 250;
        float weight = 0;

        AnimatedSprite sprite = AnimatedSprite(SPRITES::ALLY, 3, (int[]){4, 4, 5}, 10);
        Vector2 patrolPoint = { 0 };
        bool dirtyPatrolPoint = true;
        float patrolWaitTime = 0;
        float reactionTime = GetRandomValue(0, 100) * 0.5f * 0.01f + 0.2f;
        float range = 0;
        float timeSinceInSight = 0;

        float timeSinceMoved = 0;
        float maxStillTime = 0.8f;
    
        Vector2 wallRepulsion = { 0 };

        void baseUpdate() {
            
        }

    public:
        Vector2 target = Vector2Zero();
        Vector2 moveTarget = Vector2Zero();
        bool enemyInSight = false;
        Gun gun = Gun(WeaponConfig::Type::PISTOL);
        bool foundBreadCrumb = false;
        Entity* targetEnemy = nullptr;
        
        Ally(Vector2 pos, gunType gType) {
            position = pos;
            gun = Gun(gType);
            sprite.refresh();
            sprite.scale = 5;
            sprite.play(0);
            weight = 2;
            health = 40;
            size = {40.0f, 80.0f}; 
            gun.update({position.x + GetRandomValue(-100, 100), position.y + GetRandomValue(-100, 100)}, position);
            range = GunData[(int)gType - 1].range;
            collider = {0, 0, size.x, size.y};
            colliderOffset = {20.0f, 40.0f};
            PHYSICS_HANDLE_WALL_REPULSION = true;
            active = true;
            isAlive = true;
            isEnemy = false;
        }

        bool hasValidTarget() const {
            return targetEnemy &&
                targetEnemy->isAlive &&
                targetEnemy->isEnemy;
        }
    
        void update(float delta) override {
            if (!active) return;
            if (health < 0 && isAlive) {
                sprite.playOnce(2);
                return;
            }

            if(!isAlive) {
                removeTimer -= delta;
                if (removeTimer <= 0) active = false;
                velocity = lerp(velocity, Vector2Zero(), 20);
            }

            sprite.update();
            Entity::update(delta);


            if (!isAlive) return;
            if (gun.bulletsIn == 0) gun.reload();

            if (!hasValidTarget()) {
                targetEnemy = nullptr;

                entityManager.forEachActive([&](Entity& e) {
                    if (!e.isEnemy || !e.isAlive) return;

                    if (Vector2DistanceSqr(position, e.position) < range * range) {
                        if (MapLoader.rayCast(position, e.position)) {
                            targetEnemy = &e;
                        }
                    }
                });

                enemyInSight = false;
            }
            else
            {
                if (MapLoader.rayCast(position, targetEnemy->position)) {
                    target = targetEnemy->position;
                    enemyInSight = true;
                }
                else enemyInSight = false;
            }

            if (Vector2DistanceSqr(position, player->position) > 4000) {
                moveTarget = player->position;
                sprite.play(1);
            } else {
                sprite.play(0);
                if (timeSinceMoved < maxStillTime) {
                    timeSinceMoved += delta;
                } else {
                    timeSinceMoved = 0;
                    maxStillTime = 0.6f + 0.8f * GetRandomValue(0, 100) / 100.0f;
                    moveTarget = Vector2Add(position, Vector2Scale(Vector2Rotate(Vector2{1.0f, 0.0f}, GetRandomValue(0, 360)), 30));
                }
            }
            
            velocity = {moveTarget.x - position.x, moveTarget.y - position.y};
            if (Vector2LengthSqr(velocity) > 0.001f) {
                velocity = Vector2Normalize(velocity);
                velocity = Vector2Scale(velocity, speed);
            }
            else {
                velocity = Vector2Zero();
            }

            if (velocity.x > 0) sprite.flipH = false;
            else if (velocity.x < 0) sprite.flipH = true;
            else if (target.x > position.x) sprite.flipH = false;
            else if (target.x < position.x) sprite.flipH = true;

            gun.update(target, Vector2{position.x, position.y + 20});
            if (enemyInSight) {
                if (timeSinceInSight > reactionTime && Vector2DistanceSqr(position, targetEnemy->position) <= range*range) {
                    gun.fire(false);
                } else {
                    timeSinceInSight += delta;
                }
            } else {
                timeSinceInSight = std::max(timeSinceInSight - delta, 0.0f);
            }
        }
    
        void draw() const override {
            if (!active) return;
            sprite.draw(position);
            if (justHit) {
                sprite.draw(position, WHITE);
            }
            gun.draw();
            if (DEBUG) {
                DrawCircleV(patrolPoint, 5, RED);
                DrawCircleV(moveTarget, 10, GREEN);
                DrawLineV(position, Vector2Add(position, wallRepulsion), WHITE);
                DrawText(TextFormat("%.2f %.2f\n%f", timeSinceInSight, reactionTime, Vector2Distance(position, player->position)), position.x, position.y, 10, WHITE);
            }
        }
        
        void death() override {
            sprite.playOnce(2);
            throwGun(Vector2Add(position, Vector2Scale(Vector2Rotate(Vector2{1, 0}, GetRandomValue(0, 628) / 100.0), 30)), gun.type);
            gun = Gun(WeaponConfig::Type::NONE);
        }
};

class AllySpawner {
    private:
    AnimatedSprite sprite = AnimatedSprite(SPRITES::ALLY_SPAWNER, 1, (int[]){10}, 10);
    
    public:
    bool active = false;
    Vector2 position = { 0 };

    void init() {
        sprite.refresh();
        sprite.scale = 3;
        active = true;
    }

    void update() {
        if (!active) return;
        sprite.update();
    }

    void draw() {
        if (!active) return;
        sprite.draw(position);
        if (Vector2DistanceSqr(position, player->position) < 900) {
            int w = 7;
            DrawRectangleLines(position.x - w, position.y + 10, 2*w, 2*w, WHITE);
            DrawText("E", position.x - MeasureText("E", 10) / 2, position.y + 10 + (2*w - 10) / 2, 10, WHITE);

            if (input.getButton("PickUp", BUTTON_STATE::PRESSED)) {
                active = false;
                printf("Spawning ally at: %.2f, %.2f\n", position.x, position.y);
                entityManager.create<Ally>(position, (WeaponConfig::Type)GetRandomValue(1, 6));
            }
        }
    }
};
