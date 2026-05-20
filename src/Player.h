#pragma once

#include "raylib.h"
#include "raymath.h"
#include "constants.h"

// Forward declarations
class mapLoader;
class Explosives;
class BulletPool;

extern std::vector<Bullet> bullets;

// External references (defined in game.cpp)
extern mapLoader* g_mapLoader;
extern InputManager input;
// extern Explosives* g_explosives;
extern BulletPool* g_bulletPool;

typedef struct breadCrumb {
    Vector2 position;
    bool active;
    float timePassed;
} breadCrumb;

class Player : public Entity {
private:
    Vector2 aimDel = { 0 };

    // Rectangle collider = Rectangle{0, 0, 40, 40};
    const float maxSpeed = 300;
    bool dashing = 0;
    Vector2 dashVelocity;
    Vector2 lookInput = { 0 };

    AnimatedSprite sprite = AnimatedSprite(SPRITES::PLAYER, 3, (int[]){8, 8, 8}, 10);

    float lastBreadCrumbTime = 0;
    HUD hud;

    float explosivePrimeTimer = 0;
    bool explosivePrimed = false;

    bool footStepFlag = false;

    Vector2 spriteSize = { 0 };

    Vector2 getGlobalMousePosition() const;
    void updateBreadcrumbs();
    void updateGun();
    void handleInput();
    void handleMovement();
public:
    Player();
    ~Player();
    camera cam = camera();
    Gun gun = Gun(WeaponConfig::Type::PISTOL);

    int charges = 3;

    void update(float delta) override;
    void draw() const override;
    void init();
    void updateHUD();
    void drawHUD();
    void fire();
    void reset();
    void death() override;

    std::vector<breadCrumb> breadCrumbs;
};

inline Vector2 Player::getGlobalMousePosition() const {
#if defined(PLATFORM_ANDROID)
    Vector2 aim = input.getAimDirection();
    if (Vector2LengthSqr(aim) < 0.01f) aim = lookInput;
    if (Vector2LengthSqr(aim) < 0.01f) aim = {1, 0};
    return Vector2Add(position, Vector2Scale(Vector2Normalize(aim), 800.0f));
#else
    return GetScreenToWorld2D(GetMousePosition(), cam.cam);
#endif
}

Player::Player() : Entity() {
    isEnemy = false;
}

Player::~Player() {}

inline void Player::init() {
    cam.init();
    sprite.refresh();
    sprite.scale = 5;
    spriteSize = sprite.getSize();
    collider = Rectangle{0, 0, 45.0f, 65.0f};
    colliderOffset = {22.5f, 32.5f};
}

inline void Player::update(float delta) {
    if (!isAlive) {
        sprite.playOnce(2);
        sprite.update();
        velocity = lerp(velocity, Vector2Zero(), 20);
    } else {
        handleInput();
        updateBreadcrumbs();
        updateGun();
        handleMovement();
    }
    Entity::update(delta);
    sprite.update();
    Vector2 camTarget = Vector2Add(position, Vector2{aimDel.x, aimDel.y});
    cam.update(camTarget);
    updateHUD();
}

inline void Player::draw() const {
    if (DEBUG)
        for (auto &&crumb : breadCrumbs) {
            DrawCircleV(crumb.position, 5, YELLOW);
        }
    if (justHit) BeginShaderMode(shaderManager[SHADER::FLASH]);
    sprite.draw(position);
    if (justHit) EndShaderMode();
    if (isAlive) gun.draw();
    if (explosivePrimeTimer > 0) {
        Vector2 mpos = getGlobalMousePosition();
        drawBar({mpos.x - 30, mpos.y - 30, 60, 10}, 1 - explosivePrimeTimer / 3.0f);
    }
}

inline void Player::updateHUD() {
    hud.update(gun.type, health/100.0f, gun.bulletsIn, gun.clips, charges);
}

inline void Player::fire() {
    if (gun.fire(false)) {
        Vector2 del = Vector2{cos(gun.rotation), sin(gun.rotation)};
        del = Vector2Scale(del, gun.kickback);
        cam.shake(del, gun.kickback / 5);
        knockback = Vector2Normalize(Vector2Subtract(position, getGlobalMousePosition()));
        knockback = Vector2Scale(knockback, gun.kickback*50);
    }
}

inline void Player::drawHUD() {
    hud.draw();
    if (gun.reloading) {
        hud.drawReloadingEffect(gun.reloadingTime / gun.reloadTime);
    }
}

inline void Player::updateBreadcrumbs() {
    lastBreadCrumbTime -= delta;
    if (lastBreadCrumbTime <= 0 && Vector2LengthSqr(velocity) != 0) {
        lastBreadCrumbTime = 0.2;
        breadCrumbs.push_back(breadCrumb{{position.x, position.y}, true, 0});
    }
    for (auto &&crumb : breadCrumbs)
    {
        crumb.timePassed += delta;
        if (crumb.timePassed >= 6) crumb.active = false;
    }
    for (auto it = breadCrumbs.begin(); it != breadCrumbs.end();) {
        if (!(it)->active) {
            it = breadCrumbs.erase(it);
        } else {
            ++ it;
        }
    }
}

inline void Player::updateGun() {

    bool shoot = gun.automatic ? input.getButton("Fire", BUTTON_STATE::HELD) : input.getButton("Fire", BUTTON_STATE::PRESSED);
    if (shoot) {
        fire();
    }

    gun.update(Vector2Add(lookInput, position), Vector2{position.x, position.y});
}

inline void Player::handleInput() {
    velocity = input.getStick("Move");

#if defined(PLATFORM_ANDROID)
    Vector2 stickDir = input.getStick("Look");
    if (Vector2LengthSqr(stickDir) > 0.01f) {
        lookInput = stickDir;
    }
#else
    Vector2 mouseDir = Vector2Subtract(getGlobalMousePosition(), position);
    Vector2 stickDir = input.getStick("Look");
    if (Vector2LengthSqr(GetMouseDelta()) > 0.0f) {
        lookInput = mouseDir;
    }
    else if (Vector2LengthSqr(stickDir) > 0.01f) {
        lookInput = stickDir;
    }
    else {
        lookInput = lookInput;
    }
#endif
    
    if (input.getButton("Dash", BUTTON_STATE::PRESSED) && dashing == 0 && charges > 0) {
        dashVelocity = Vector2Scale(Vector2Normalize(velocity), 10.0f*maxSpeed);
        dashing = true;
        charges--;
    }
    if(IsKeyPressed(KEY_G)) {
        throwGun(position, gun.type);
        gun = Gun(WeaponConfig::Type::NONE);
    }
    if (input.getButton("Reload", BUTTON_STATE::PRESSED)) {
        gun.reload();
    }

    if (input.getButton("Grenade", BUTTON_STATE::HELD) && charges > 0) {
        explosivePrimeTimer += delta;
        explosivePrimed = true;
    } else if (input.getButton("Grenade", BUTTON_STATE::RELEASED) && explosivePrimed) {
        explosives.addExplosive(position, Vector2Scale(Vector2Normalize(lookInput), 1400.0f*explosivePrimeTimer + 100), 100, 3 - explosivePrimeTimer);
        explosivePrimeTimer = 0;
        charges--;
        explosivePrimed = false;
    }
}

inline void Player::handleMovement() {
    velocity = Vector2ClampValue(velocity, 0, 1);
    velocity = Vector2Scale(velocity, maxSpeed);

    if (dashing) {
        knockback = Vector2Zero();
        velocity = dashVelocity;
        dashVelocity = lerp(dashVelocity, Vector2Zero(), 5);
        if (Vector2LengthSqr(dashVelocity) < maxSpeed * maxSpeed) {
            dashing = false;
        }
    }

    if (Vector2LengthSqr(velocity) > 10) {
        sprite.play(1);
        if (sprite.frame == 3 || sprite.frame == 7) {
            if (!footStepFlag) {
                footStepFlag = true;
                soundManager.playSoundWithVarPitch(SOUNDS::ALT_FOOT);
            }
        } else {
            footStepFlag = false;
        }
    } else {
        sprite.play(0);
    }

    if (lookInput.x > 0) sprite.flipH = false;
    else sprite.flipH = true;

#if defined(PLATFORM_ANDROID)
    aimDel = Vector2Add(aimDel, Vector2Scale(Vector2Normalize(lookInput), 18.0f * delta));
#else
    aimDel = Vector2Add(aimDel, Vector2Scale(Vector2Subtract(getGlobalMousePosition(), cam.cam.target), 0.5 * delta));
#endif
    aimDel = Vector2ClampValue(aimDel, -30/gun.scope, 30/gun.scope);

    float zoom = gun.scope * (1 - Vector2LengthSqr(velocity) / (maxSpeed * maxSpeed) * 0.02f);
    cam.setZoom(zoom);
}

inline void Player::reset() {
    isAlive = true;
    health = 100;
    Gun gun = Gun(WeaponConfig::Type::PISTOL);
    sprite.playingOnce = false;
}

inline void Player::death() {
    velocity = { 0 };
    printf("Player ded\n");
}
