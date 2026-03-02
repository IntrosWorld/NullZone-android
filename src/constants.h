#pragma once

#include "raylib.h"

// ============================================================================
// GAME CONFIGURATION
// ============================================================================

namespace GameConfig {
    // Screen settings
    constexpr int DEFAULT_SCREEN_WIDTH = 1000;
    constexpr int DEFAULT_SCREEN_HEIGHT = 800;
    constexpr int TARGET_FPS = 144;

    // Tile settings
    constexpr int TILE_DRAW_SIZE = 96;
    constexpr int MAP_WIDTH = 100;
    constexpr int MAP_HEIGHT = 100;

    // Object pool sizes (scalable limits)
    constexpr int MAX_BULLETS = 500;
    constexpr int MAX_PARTICLES_PER_SYSTEM = 200;
    constexpr int MAX_EXPLOSIVES = 50;
    constexpr int MAX_OVERWORLD_PARTICLES = 500;
    constexpr int MAX_COLLECTIBLES = 100;
    constexpr int MAX_ENEMIES = 100;

    // Performance tuning
    constexpr float SPATIAL_GRID_CELL_SIZE = 128.0f;
    constexpr int FRUSTUM_CULL_DISTANCE = 2000;
    constexpr int LOD_UPDATE_DISTANCE = 1500;
    constexpr int MAX_RAYCAST_DISTANCE = 800;
    constexpr float RAYCAST_STEP = 5.0f;

    // Memory
    constexpr bool ENABLE_OBJECT_POOLING = true;
    constexpr bool ENABLE_SPATIAL_PARTITIONING = true;
    constexpr bool ENABLE_FRUSTUM_CULLING = true;
}

// ============================================================================
// PLAYER CONFIGURATION
// ============================================================================

namespace PlayerConfig {
    constexpr float MAX_SPEED = 300.0f;
    constexpr float DASH_SPEED_MULTIPLIER = 10.0f;
    constexpr int MAX_CHARGES = 3;
    constexpr float MAX_HEALTH = 100.0f;
    constexpr float DASH_COOLDOWN = 0.5f;
    constexpr float KNOCKBACK_MULTIPLIER = 200.0f;
    constexpr float COLLIDER_WIDTH = 45.0f;
    constexpr float COLLIDER_HEIGHT = 65.0f;
    constexpr float COLLIDER_OFFSET_X = 22.5f;
    constexpr float COLLIDER_OFFSET_Y = 32.5f;
}

// ============================================================================
// ENEMY CONFIGURATION
// ============================================================================

namespace EnemyConfig {
    constexpr float DEFAULT_SPEED = 200.0f;
    constexpr float DETECTION_RADIUS_SQR = 640000.0f;  // 800^2
    constexpr float PATROL_POINT_DISTANCE_SQR = 1600.0f;  // 40^2
    constexpr float DEFAULT_WEIGHT = 2.0f;
    constexpr float REMOVE_TIMER = 5.0f;
    constexpr float HIT_TIMER = 0.3f;
    constexpr float KNOCKBACK_FORCE = 200.0f;

    // Enemy types
    enum class Type : int {
        WALKER = 0,
        SHOOTER = 1,
        BOOM = 2
    };

    // Enemy states
    enum class State : int {
        IDLE = 0,
        PATROLLING = 1,
        CHASING = 2,
        DEAD = 3
    };
}

// ============================================================================
// WEAPON CONFIGURATION
// ============================================================================

namespace WeaponConfig {
    enum class Type : int {
        NONE = 0,
        PISTOL = 1,
        SMG = 2,
        RIFLE = 3,
        SHOTGUN = 4,
        SNIPER = 5,
        RPG = 6
    };

    // Bullet settings
    constexpr float BULLET_SPEED = 900.0f;
    constexpr float EXPLOSIVE_BULLET_SPEED = 450.0f;
    constexpr float BULLET_COLLIDER_SIZE = 4.0f;

    // Reload settings
    constexpr float MIN_REACTION_TIME = 0.2f;
    constexpr float REACTION_TIME_VARIANCE = 0.8f;
}

// Backward compatibility - put in global namespace
typedef WeaponConfig::Type gunType;

// ============================================================================
// EXPLOSIVE CONFIGURATION
// ============================================================================

namespace ExplosiveConfig {
    constexpr float DEFAULT_DAMAGE = 100.0f;
    constexpr float DEFAULT_RADIUS = 20.0f;
    constexpr float DEFAULT_TIMER = 3.0f;
    constexpr float EXPLOSION_SCALE_MIN = 0.8f;
    constexpr float EXPLOSION_SCALE_MAX = 1.2f;
    constexpr int EXPLOSION_FRAMES = 12;
    constexpr float FRAME_DURATION = 0.015f;
}

// ============================================================================
// CAMERA CONFIGURATION
// ============================================================================

namespace CameraConfig {
    constexpr float MIN_SHAKE = -200.0f;
    constexpr float MAX_SHAKE = 200.0f;
    constexpr float SHAKE_DECAY = 2.5f;
    constexpr float ZOOM_LERP_RATE = 2.0f;
    constexpr float TARGET_LERP_RATE = 25.0f;
    constexpr float ROTATION_LERP_RATE = 15.0f;
    constexpr float MAX_ROTATION = 30.0f;
    constexpr float MAX_ZOOM = 2.0f;
    constexpr float MIN_ZOOM = 0.5f;
}

// ============================================================================
// EFFECTS CONFIGURATION
// ============================================================================

namespace EffectsConfig {
    // Slow motion
    constexpr float DEFAULT_SLOWMO_FACTOR = 0.5f;
    constexpr float DAMAGE_SLOWMO_TIME = 0.2f;
    constexpr float DAMAGE_SLOWMO_FACTOR = 0.6f;
    constexpr float DEATH_SLOWMO_TIME = 1.0f;
    constexpr float DEATH_SLOWMO_FACTOR = 0.1f;

    // Screen shake
    constexpr float EXPLOSION_SHAKE_RANGE = 500.0f;
    constexpr float MAX_SHAKE_VALUE = 15.0f;

    // Vision
    constexpr float VISION_BLUR_DECAY = 1.5f;
    constexpr float SNIPER_BLUR = 2.0f;
    constexpr float SHOTGUN_BLUR = 2.0f;

    // Flash
    constexpr float FLASH_DURATION = 0.3f;

    // Trauma (camera shake accumulation)
    constexpr float TRAUMA_MULTIPLIER = 5.0f;
    constexpr float TRAUMA_SQUARED = true;
}

// ============================================================================
// PARTICLE CONFIGURATION
// ============================================================================

namespace ParticleConfig {
    constexpr int DEFAULT_AMOUNT = 20;
    constexpr float DEFAULT_LIFETIME = 1.0f;
    constexpr float DEFAULT_INITIAL_VELOCITY = 10.0f;
    constexpr float DEFAULT_DAMPING = 0.0f;
    constexpr float DEFAULT_SCALE = 1.0f;
    constexpr float LERP_SCALE_RATE = 3.0f;

    // Shooting particles
    constexpr float SHOOT_VELOCITY = 100.0f;
    constexpr float SHOOT_SPREAD = 1.5f;
    constexpr float SHOOT_LIFETIME = 0.2f;

    // Overworld particles
    constexpr float WIND_CHANGE_INTERVAL = 2.0f;
    constexpr float WIND_STRENGTH = 30.0f;
    constexpr float PARTICLE_SPEED = 300.0f;
}

// ============================================================================
// SCENE/SCREEN DEFINITIONS
// ============================================================================

namespace SceneConfig {
    enum class Screen : int {
        LOADING = 0,
        MAIN = 1,
        LEVEL_SELECT = 2,
        LEVEL_MAKER = 3,
        GAME = 4
    };
}

// ============================================================================
// COLLECTIBLE CONFIGURATION
// ============================================================================

namespace CollectibleConfig {
    enum class Type : int {
        AMMO = 0,
        HEALTH = 1,
        GUN = 2,
        CHARGE = 3
    };
}

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

namespace MathUtils {
    // Clamp value between min and max
    template<typename T>
    constexpr T clamp(T value, T min_val, T max_val) {
        return value < min_val ? min_val : (value > max_val ? max_val : value);
    }

    // Linear interpolation
    constexpr float lerp(float a, float b, float t) {
        return a + (b - a) * t;
    }

    // Exponential decay for smooth transitions
    constexpr float exp2_decay(float t, float rate) {
        return exp2(-rate * t);
    }

    // Distance squared (avoids sqrt for comparisons)
    constexpr float dist_sq(Vector2 a, Vector2 b) {
        float dx = a.x - b.x;
        float dy = a.y - b.y;
        return dx * dx + dy * dy;
    }
}

// ============================================================================
// COLOR PALETTE
// ============================================================================

namespace Colors {
    constexpr Color BACKGROUND = {23, 0, 29, 255};
    constexpr Color BACKGROUND_2 = {69, 3, 39, 255};
    constexpr Color FOREGROUND = {255, 5, 70, 255};
    constexpr Color FOREGROUND_2 = {156, 23, 59, 255};
    constexpr Color DEBUG_YELLOW = {255, 255, 0, 255};
    constexpr Color DEBUG_GREEN = {0, 255, 0, 255};
    constexpr Color DEBUG_RED = {255, 0, 0, 255};
    constexpr Color DEBUG_WHITE = {255, 255, 255, 255};
}

// ============================================================================
// DEPENDENCY FORWARD DECLARATIONS
// ============================================================================

// Forward declarations to break circular dependencies
class Player;
class Enemy;
class Bullet;
class Gun;
class mapLoader;
class Explosives;
class Camera2D;
class SoundsManager;
class SpritesManager;

// Function pointer types for callbacks
using DamageCallback = void(*)(float damage, Vector2 direction);
using DeathCallback = void(*)();
using CollisionCallback = bool(*)(Rectangle rect);
