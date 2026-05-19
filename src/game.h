#pragma once

#include "raylib.h"
#include "raymath.h"
#include "constants.h"

// Forward declarations - no circular dependencies
class BulletPool;
class Player;
class Enemy;
class Bullet;
class Gun;
class mapLoader;
class Explosives;
class Camera2D;

// Function forward declarations
void throwGun(Vector2 position, gunType type);
void applyAreaDamage(Vector2 position, float damage, float radius);
void slowMo(float time, float factor);
void drawMinimap();
void drawGameOverScreen();
void toggleFullscreen();
void drawTimer();
void drawPauseMenu();
void drawLevelIntro();
Rectangle getTextureRect(const Texture& tex);
void showSettingsMenu();
void applySettings();
void hideSettingsMenu();

// Game systems
#include "math.h"
#include "camera.h"
#include "SpritesManager.h"
#include "ShaderManager.h"
#include "InputManager.h"
#include "Particles.h"
#include "SoundsManager.h"
#include "AnimatedSprite.h"
#include "mapLoader.h"
#include "Explosives.h"
#include "Gun.h"
#include "HUD.h"
#include "Bullet.h"
#include "pool.h"
#include "Entity.h"
#include "EntityManager.h"
#include "Player.h"
#include "Enemy.h"

// Global bullet pool - actual instance
BulletPool bulletPool;

// Global bullet pool pointer for entity access
BulletPool* g_bulletPool = nullptr;


// Enemy management
std::vector<std::unique_ptr<Enemy>> enemies;

// Legacy bullets vector (used by Player and Enemy for collision checks)
// std::vector<Bullet> bullets;


// Implementation of gunSpawnBullet (declared in Gun.h, needs pool.h)
inline Bullet* gunSpawnBullet(int type, float angle, Vector2 position, bool isEnemy, float damage, float range) {
    return g_bulletPool ? g_bulletPool->spawn(type, angle, position, isEnemy, damage, range) : nullptr;
}

// Global game managers
SpritesManager spriteManager;
SoundsManager soundManager;
ShaderManager shaderManager;
EntityManager entityManager;
InputManager input;
mapLoader MapLoader = mapLoader();

#include "Ally.h"
#include "Collectible.h"
#include "Menu.h"
#include "LevelMaker.h"

std::vector<Collectible> collectibles;

AllySpawner allySpawner = AllySpawner();

Explosives explosives;

Player* player = nullptr;

enum screens {LOADING, MAIN, LEVELSELECT, LEVELMAKER, GAME};
void startTransition(screens _nextScene);
void drawTransition();
void updateTransition();

screens currentScene = LOADING;

OverworldParticles overworldParticles({0, 0, 100*tileDrawSize, 100*tileDrawSize});
LevelMaker lvlMaker;

float slowMoTimer = 0;
float slowMoFactor = 0.5;
float percentLoaded = 0.0f;
float levelTimer = 0;
const float levelTime = 300;
bool gameWon = false;
bool gameOver = false;
bool paused = false;

const float levelIntroTime = 4;
float levelIntroTimer = 0;
mapData currentMapData = { 0 };
int currentLevel = 0;

bool isTransitioning = false;
bool transitionSceneChanged = false;
float transitionTimer = 0.0f;
float transitionTime = 0.5f;
screens nextScene = LOADING;

bool settingsOpen = false;

RenderTexture2D minimap;
RenderTexture2D mainDrawPass;
RenderTexture2D brightDraws;
RenderTexture2D blurredBrights;
void updateRenderTextures();

float val = 4;
float shockwaveTime = 1;
float gridTimer = 0;
Vector2 shockwavePosition = Vector2Zero();

class Game {
public:

    void init();
    void loadLevel(int level);
    void update();
    void draw();

    void unload();

    Rectangle drawRect = { 0 };
};

inline void Game::init() {
    spriteManager.loadSprites();
    soundManager.loadSounds();
    
    //apply settings
    applySettings();

    updateRenderTextures();
    
    // Initialize bullet pool
    g_bulletPool = &bulletPool;
}

inline void Game::loadLevel(int level) {
    mapData dat = MapLoader.generateLevel(level);
    printf("Loading seed: %d\n", level);
    player = entityManager.create<Player>();
    player->init();
    player->position = dat.playerPosition;
    printf("Loading Player at %.2f %.2f\n", dat.playerPosition.x, dat.playerPosition.y);
    player->cam.cam.target = dat.playerPosition;
    player->cam.cam.offset = { SCREENWIDTH/2.0f, SCREENHEIGHT/2.0f };
    player->cam.cam.zoom   = 1.0f;
    drawRect = {0, 0, 0, 0};
    printf("Placing enemies\n");
    for (int i = 0; i < dat.numEnemySpawnPositions; i++) {
        if (dat.enemyTypes[i] == 1) entityManager.create<ShooterEnemy>(dat.enemySpawnPositions[i], (WeaponConfig::Type)GetRandomValue(1, 6));
        else if (dat.enemyTypes[i] == 2) entityManager.create<BoomEnemy>(dat.enemySpawnPositions[i]);
        else entityManager.create<WalkerEnemy>(dat.enemySpawnPositions[i]);
    }
    allySpawner.position = dat.enemySpawnPositions[0];
    printf("Placing Collectibles\n");
    for (int i = 0; i < dat.numCollectibleSpawnPositions; i++) {
        collectibles.push_back(Collectible((CollectibleType)dat.collectibleTypes[i], (int)dat.collectibleData[i], dat.collectiblePositions[i]));
    }
    minimap = dat.minimap;
    allySpawner.init();
    levelTimer = levelTime;
    paused = false;
    levelIntroTimer = 0;
    currentMapData = dat;
    currentLevel = level;
}

inline void Game::update()
{
    if (IsKeyPressed(KEY_F11)) toggleFullscreen();
    if (IsKeyPressed(KEY_K)) {
        showSettingsMenu();
    }
    float reqDelta = 0;
    if (slowMoTimer > 0) {
        reqDelta = slowMoFactor * GetFrameTime();
        slowMoTimer -= GetFrameTime();
    } else {
        reqDelta = GetFrameTime();
    }
    delta = reqDelta;
    if (isTransitioning) updateTransition();

    switch (currentScene)
    {
    case LOADING:
        if (!spriteManager.isLoading && !soundManager.isLoading && !shaderManager.isLoading) {
            if (!isTransitioning) {
                spriteManager.setup();
                shaderManager.setup();
                shaderManager.setResolution(SCREENWIDTH, SCREENHEIGHT);
            }
            startTransition(MAIN);
        }
        break;
    case MAIN:
        gridTimer += GetFrameTime();
        SetShaderValue(shaderManager[SHADER::GRID], SHADER_LOCS::GRID_TIME, &gridTimer, SHADER_UNIFORM_FLOAT);
        if (IsKeyPressed(KEY_ENTER)) {
            lvlMaker.newLevel();
            currentScene = LEVELMAKER;
        }
        break;
    case LEVELSELECT:
        break;
    case GAME:
        if (input.getButton("Pause", BUTTON_STATE::PRESSED)) {
            paused = !paused;
            if (paused) ShowCursor();
            else HideCursor();
        }
        if (!player->isAlive) {
            gameOver = true;
            ShowCursor();
        }
        if (!paused) {
            allySpawner.update();
            entityManager.update(delta);
            bulletPool.forEachActive([](Bullet& b) {
                b.update();
            });
            explosives.update();
            if (!gameOver) levelTimer -= delta;
        }
        gameWon = entityManager.getEnemyCount() == 0;
        if (gameWon) {
            gameOver = true;
            ShowCursor();
        }
        overworldParticles.update();
        drawRect = player->cam.getViewRect();
        if (levelTimer <= 0) gameOver = true;
        break;
    case LEVELMAKER:
        lvlMaker.update();
        if (IsKeyPressed(KEY_X)) {
            currentScene = MAIN;
        }
        break;
    }
}

inline void Game::draw()
{
    ClearBackground(BLACK);
    switch (currentScene) {
    case LOADING:
        if (shaderManager.isLoading)
            shaderManager.loadShader();
        percentLoaded = static_cast<float>(spriteManager.unitLoaded + soundManager.unitLoaded + shaderManager.unitLoaded) * 100.0f / 3.0f;
        // DrawRectangle(0, 0, percentLoaded*SCREENWIDTH/100, SCREENHEIGHT, Fade(foregroundColour, 0.1));
        drawBar({SCREENWIDTH / 2 - 100, SCREENHEIGHT - 60, 200, 20}, percentLoaded / 100);
        drawMenuBackground("LOADING");
        DrawText(TextFormat("%.0f", percentLoaded), SCREENWIDTH/2 - MeasureText(TextFormat("%.0f", percentLoaded), 30)/2, SCREENHEIGHT/2 - 15, 30, foregroundColour);
        break;
    case MAIN:
        {
            Vector2 pos = GetMousePosition();
            pos.y = SCREENHEIGHT-pos.y;
            BeginBlendMode(BLEND_ALPHA);
            SetShaderValue(shaderManager[SHADER::GRID], SHADER_LOCS::GRID_CENTRE, &pos, SHADER_UNIFORM_VEC2);
            BeginShaderMode(shaderManager[SHADER::GRID]);
            DrawRectangle(0, 0, SCREENWIDTH, SCREENHEIGHT, WHITE);
            EndShaderMode();
            EndBlendMode();
        }
        
        DrawRectangle(0, 0, SCREENWIDTH, SCREENHEIGHT, Fade(BLACK, 0.1));
        drawMenuBackground("NULLZONE", false);
        if(drawButton({SCREENWIDTH - 120.0f, SCREENHEIGHT - 120.0f, 100, 100}, "START", 20, foregroundColour)) startTransition(LEVELSELECT);
        break;
    case LEVELSELECT: {
            drawMenuBackground("SELECT LEVEL");
            int width = MeasureText("Press ENTER to play random seed", 20);
            DrawText("Press ENTER to play random seed", SCREENWIDTH / 2 - width / 2, SCREENHEIGHT - 30, 20, WHITE);
            int lvl = drawLevelButtons(Rectangle{SCREENWIDTH / 2 - 400.0f, SCREENHEIGHT / 2.0f - 200.0f, 800, 400}, 64, 8);
            if (IsKeyPressed(KEY_ENTER)) lvl = GetRandomValue(100, 1000);
            if (lvl != -1 && !isTransitioning && !paused) {
                collectibles.clear();
                entityManager.reset();
                loadLevel(lvl);
                gameOver = false;
                gameWon = false;
                startTransition(GAME);
                HideCursor();
            }
            break;
        }
    case GAME:
        BeginTextureMode(mainDrawPass);
        BeginMode2D(player->cam.cam);
        MapLoader.draw(drawRect);
        bulletPool.forEachActive([](Bullet& b) {
            b.draw();
        });
        allySpawner.draw();
        entityManager.draw();
        explosives.draw();
        collectibles.erase(
            std::remove_if(collectibles.begin(), collectibles.end(), [](auto& collectible) {
                    if (!collectible.active) return true;
                    collectible.draw();
                    return false;
                }),
                collectibles.end()
        );
        overworldParticles.draw(Vector2Zero());
        EndMode2D();
        for (auto &&collectible : collectibles) {
            collectible.drawHUD();
        }
        EndTextureMode();
        if (Settings::shadersEnabled) {
            BeginTextureMode(brightDraws);
            ClearBackground(BLANK);
            BeginShaderMode(shaderManager[SHADER::BRIGHT_EXTRACTOR]);
            DrawTexturePro(mainDrawPass.texture, getTextureRect(mainDrawPass.texture), {0, 0, (float)SCREENWIDTH, (float)SCREENHEIGHT}, {0, 0}, 0, WHITE);
            EndShaderMode();
            EndTextureMode();
            float str = Settings::bloomStrength / 10.0f;
            SetShaderValue(shaderManager[SHADER::BLUR], SHADER_LOCS::BLUR_STRENGTH, &str, SHADER_UNIFORM_FLOAT);
            BeginTextureMode(blurredBrights);
            ClearBackground(BLANK);
            BeginShaderMode(shaderManager[SHADER::BLUR]);
            DrawTexturePro(brightDraws.texture, getTextureRect(brightDraws.texture), {0, 0, (float)SCREENWIDTH, (float)SCREENHEIGHT}, {0, 0}, 0, WHITE);
            EndShaderMode();
            EndTextureMode();
            shockwaveTime += delta;
            SetShaderValue(shaderManager[SHADER::SHOCKWAVE], SHADER_LOCS::SHOCKWAVE_TIME, &shockwaveTime, SHADER_UNIFORM_FLOAT);
            BeginShaderMode(shaderManager[SHADER::SHOCKWAVE]);
        }
        ClearBackground(BLACK);
        DrawTexturePro(mainDrawPass.texture, {0, 0, SCREENWIDTH, -SCREENHEIGHT}, {0, 0, (float)SCREENWIDTH, (float)SCREENHEIGHT}, {0, 0}, 0, WHITE);
        EndShaderMode();
        if (Settings::shadersEnabled) {
            BeginBlendMode(BLEND_ADDITIVE);
            DrawTexturePro(blurredBrights.texture, {0, 0, blurredBrights.texture.width, -blurredBrights.texture.height}, {0, 0, (float)SCREENWIDTH, (float)SCREENHEIGHT}, {0, 0}, 0, Fade(WHITE, 0.9));
            EndBlendMode();
        }
        drawMinimap();
        player->drawHUD();
        if (Settings::showFPS) DrawFPS(10, 10);
        drawTimer();
        if (Settings::shadersEnabled) {
            BeginShaderMode(shaderManager[SHADER::VIGNETTE]);
            DrawRectangle(0, 0, SCREENWIDTH, SCREENHEIGHT, WHITE);
            EndShaderMode();
        }
        if (gameOver) {
            drawGameOverScreen();
        }
        if (levelIntroTimer < levelIntroTime) {
            drawLevelIntro();
        }
        break;
    case LEVELMAKER:
        lvlMaker.draw();
        break;
    }
    if (isTransitioning) drawTransition();
    if (paused) {
        drawPauseMenu();
    }
    if (settingsOpen) {
        if (Settings::drawSettings()) hideSettingsMenu();
    }
}

inline void Game::unload()
{
    ShowCursor();
    if (IsRenderTextureValid(minimap)) UnloadRenderTexture(minimap);
    UnloadRenderTexture(mainDrawPass);
    UnloadRenderTexture(brightDraws);
    UnloadRenderTexture(blurredBrights);
    entityManager.reset();
    spriteManager.unload();
    soundManager.unload();
}

void throwGun(Vector2 position, gunType type) {
    collectibles.push_back(Collectible(GUN, (int)type, position));
}

void applyAreaDamage(Vector2 position, float damage, float radius) {
    slowMo(0.3f, 0.3f);
    Vector2 screenPos = GetWorldToScreen2D(position, player->cam.cam);
    if (Settings::shadersEnabled) {
        float ratio = (float)SCREENWIDTH / (float)SCREENHEIGHT;
        shockwavePosition = {(screenPos.x / SCREENWIDTH - 0.5f) * ratio + 0.5f,  1-screenPos.y / SCREENHEIGHT};
        SetShaderValue(shaderManager[SHADER::SHOCKWAVE], SHADER_LOCS::SHOCKWAVE_CENTRE, &shockwavePosition, SHADER_UNIFORM_VEC2);
        shockwaveTime = 0.05;
    }
    entityManager.forEachActive([position, damage, radius](Entity& e) {
        if (Vector2DistanceSqr(e.position, position) < radius*radius) {
            float unitDmg = (1.0f - Vector2Distance(e.position, position) / radius);
            Vector2 dir = Vector2Subtract(e.position, position);
            dir = Vector2Normalize(dir);
            e.takeKnockDamage(unitDmg*damage, dir);
        }
    });
    
    if (Vector2DistanceSqr(player->position, position) < 25*radius*radius) {
        player->cam.shakeExplosion(Vector2Distance(player->position, position));
        float distance = Vector2DistanceSqr(player->position, position);
        distance = Clamp(distance / 22500, 0, 0.8);
        SetSoundVolume(soundManager.getSound(SOUNDS::EXPLOSION), 1 - distance);
        soundManager.playSoundWithVarPitch(SOUNDS::EXPLOSION);
    }

    MapLoader.tileExplosion(position);
}

void slowMo(float time, float factor) {
    slowMoTimer = time;
    slowMoFactor = factor;
}

void drawMinimap() {
    DrawRectangleLines(10, SCREENHEIGHT - 110, 100, 100, WHITE);
    float startX = std::max(0.0f, player->position.x / tileDrawSize - 8);
    float startY = std::max(0.0f, player->position.y / tileDrawSize - 8);
    float endX = std::min(100.0f, player->position.x / tileDrawSize + 8);
    float endY = std::min(100.0f, player->position.y / tileDrawSize + 8);
    Rectangle srcRec = {startX, minimap.texture.height - endY, endX - startX,  - (endY - startY)};
    Rectangle dstRec = {15, SCREENHEIGHT - 105.0f, 90, 90};
    DrawTexturePro(minimap.texture, srcRec, dstRec, Vector2Zero(), 0, WHITE);
    DrawCircle(60, SCREENHEIGHT - 60, 2, foregroundColour);
}

void drawGameOverScreen() {
    DrawRectangle(0, 0, SCREENWIDTH, SCREENHEIGHT, Fade(BLACK, 0.7));
    if (gameWon) {
        DrawText("LEVEL CLEARED", SCREENWIDTH/2 - MeasureText("LEVEL CLEARED", 60)/2, SCREENHEIGHT/2 - 70, 60, foregroundColour);
        DrawText("Press E to return", SCREENWIDTH/2 - MeasureText("Press E to return", 30)/2, SCREENHEIGHT/2, 30, WHITE);
    } else {
        DrawText("GAME OVER", SCREENWIDTH/2 - MeasureText("GAME OVER", 60)/2, SCREENHEIGHT/2 - 70, 60, foregroundColour);
        DrawText("Press E to retry", SCREENWIDTH/2 - MeasureText("Press E to retry", 30)/2, SCREENHEIGHT/2, 30, WHITE);
    }
    if (input.getButton("Retry", BUTTON_STATE::RELEASED)) {
        startTransition(LEVELSELECT);
    }
}

void startTransition(screens _nextScene) {
    if (isTransitioning) return;
    nextScene = _nextScene;
    isTransitioning = true;
    transitionSceneChanged = false;
    transitionTimer = 0.0f;
}

void updateTransition() {
    transitionTimer += GetFrameTime();
    if (!transitionSceneChanged && transitionTimer / transitionTime >= 0.5f) {
        currentScene = nextScene;
        transitionSceneChanged = true;
    } 
    if (transitionTimer / transitionTime >= 1) isTransitioning = false;
}

void drawTransition() {
    float t = transitionTimer / transitionTime;
    
    if (t < 0.5f) {
        DrawRectangle(SCREENWIDTH*(sin(PI * t - 0.2) - 1), 0, SCREENWIDTH, SCREENHEIGHT, foregroundColour2);
        DrawRectangle(SCREENWIDTH*(sin(PI * t - 0.1) - 1), 0, SCREENWIDTH, SCREENHEIGHT, foregroundColour);
        DrawRectangle(SCREENWIDTH*(sin(PI * t) - 1), 0, SCREENWIDTH, SCREENHEIGHT, backgroundColour2);
    } else {
        DrawRectangle(SCREENWIDTH*(sin(PI * (t - 0.5f))), 0, SCREENWIDTH, SCREENHEIGHT, foregroundColour2);
        DrawRectangle(SCREENWIDTH*(sin(PI * (t - 0.5f) + 0.1)), 0, SCREENWIDTH, SCREENHEIGHT, foregroundColour);
        DrawRectangle(SCREENWIDTH*(sin(PI * (t - 0.5f) + 0.2)), 0, SCREENWIDTH, SCREENHEIGHT, backgroundColour2);
    }
}

inline void toggleFullscreen() {
    if (IsWindowFullscreen()) {
        SCREENWIDTH = Settings::resX;
        SCREENHEIGHT = Settings::resY;
        ToggleFullscreen();
        SetWindowSize(SCREENWIDTH, SCREENHEIGHT);
        shaderManager.setResolution(SCREENWIDTH, SCREENHEIGHT);
        updateRenderTextures();
        if (player != nullptr)
            player->cam.cam.offset = { SCREENWIDTH/2.0f, SCREENHEIGHT/2.0f };
    } else {
        SCREENWIDTH = GetMonitorWidth(0);
        SCREENHEIGHT = GetMonitorHeight(0);
        SetWindowSize(SCREENWIDTH, SCREENHEIGHT);
        ToggleFullscreen();
        shaderManager.setResolution(SCREENWIDTH, SCREENHEIGHT);
        updateRenderTextures();
        if (player != nullptr)
            player->cam.cam.offset = { SCREENWIDTH/2.0f, SCREENHEIGHT/2.0f };
    }
}

Rectangle getTextureRect(const Texture& tex) {
    return {0, 0, (float)tex.width, -(float)tex.height};
}

void drawPauseMenu() {
    gridTimer += GetFrameTime();
    SetShaderValue(shaderManager[SHADER::GRID], SHADER_LOCS::GRID_TIME, &gridTimer, SHADER_UNIFORM_FLOAT);
    DrawRectangle(0, 0, SCREENWIDTH, SCREENHEIGHT, Fade(BLACK, 0.5));
    Vector2 pos = GetMousePosition();
    pos.y = SCREENHEIGHT-pos.y;
    BeginBlendMode(BLEND_ALPHA);
    SetShaderValue(shaderManager[SHADER::GRID], SHADER_LOCS::GRID_CENTRE, &pos, SHADER_UNIFORM_VEC2);
    BeginShaderMode(shaderManager[SHADER::GRID]);
    DrawRectangle(0, 0, SCREENWIDTH, SCREENHEIGHT, WHITE);
    EndShaderMode();
    EndBlendMode();
    DrawRectangle(0, 0, SCREENWIDTH, SCREENHEIGHT, Fade(BLACK, 0.6));
    if (settingsOpen) return;
    drawMenuBackground("PAUSED", false);
    drawButton({SCREENWIDTH - 160, SCREENHEIGHT - 70, 150, 60}, "EXIT", 20, foregroundColour2);
    if (drawButton({SCREENWIDTH - 160, SCREENHEIGHT - 140, 150, 60}, "SETTINGS", 20, foregroundColour2)) showSettingsMenu();
    if (drawButton({SCREENWIDTH - 160, SCREENHEIGHT - 210, 150, 60}, "RESUME", 20, foregroundColour2)) {
        paused = false;
        HideCursor();
    };
}

void drawLevelIntro() {
    levelIntroTimer += GetFrameTime();
    float t = levelIntroTimer / levelIntroTime;
    float width = MeasureText(TextFormat("SECTOR %d", currentLevel), 40);
    float width1 = MeasureText(TextFormat("ENEMIES %d", currentMapData.numEnemySpawnPositions), 10);
    float width2 = MeasureText(TextFormat("CLEAR SECTOR IN 5 MINS"), 10);
    float boxWidth = 300;
    float boxHeight = 100;
    float T = 0.1f;
    if (t < T/2) {
        DrawRectangle(SCREENWIDTH/2 - boxWidth/2, SCREENHEIGHT/4 - boxHeight/2, boxWidth*sinf(PI*t/T), boxHeight, foregroundColour2);
    } else if (t < 1 - T/2) {
        DrawRectangle(SCREENWIDTH/2 - boxWidth/2, SCREENHEIGHT/4 - boxHeight/2, boxWidth, boxHeight, backgroundColour2);
        gridTimer += GetFrameTime();
        SetShaderValue(shaderManager[SHADER::GRID], SHADER_LOCS::GRID_TIME, &gridTimer, SHADER_UNIFORM_FLOAT);
        DrawRectangle(SCREENWIDTH/2 - boxWidth/2, SCREENHEIGHT/4 - boxHeight/2, boxWidth, boxHeight, Fade(BLACK, 0.5));
        Vector2 pos = {SCREENWIDTH/2, SCREENHEIGHT/4};
        BeginBlendMode(BLEND_ALPHA);
        SetShaderValue(shaderManager[SHADER::GRID], SHADER_LOCS::GRID_CENTRE, &pos, SHADER_UNIFORM_VEC2);
        BeginShaderMode(shaderManager[SHADER::GRID]);
        DrawRectangle(SCREENWIDTH/2 - boxWidth/2, SCREENHEIGHT/4 - boxHeight/2, boxWidth, boxHeight, WHITE);
        EndShaderMode();
        EndBlendMode();
        DrawRectangle(SCREENWIDTH/2 - boxWidth/2, SCREENHEIGHT/4 - boxHeight/2, boxWidth, boxHeight, Fade(BLACK, 0.5));
        DrawText(TextFormat("SECTOR %d", currentLevel), SCREENWIDTH/2 - width/2, SCREENHEIGHT/4 - boxHeight/2 + 10, 40, foregroundColour2);
        DrawText(TextFormat("ENEMIES %d", currentMapData.numEnemySpawnPositions), SCREENWIDTH/2 - width1/2, SCREENHEIGHT/4 - boxHeight/2 + 60, 10, foregroundColour);
        DrawText(TextFormat("CLEAR SECTOR IN 5 MINS"), SCREENWIDTH/2 - width2/2, SCREENHEIGHT/4 - boxHeight/2 + 80, 10, Fade(WHITE, 0.7f));        
        if (t < T) {
            DrawRectangle(SCREENWIDTH/2 - boxWidth/2 + boxWidth*sinf(PI*(t-T/2)/T), SCREENHEIGHT/4 - boxHeight/2, boxWidth*(1 - sinf(PI*(t-T/2)/T)), boxHeight, foregroundColour2);
        } else if (t > 1 - T) {
            DrawRectangle(SCREENWIDTH/2 - boxWidth/2, SCREENHEIGHT/4 - boxHeight/2, boxWidth*sinf(PI*(t-(1-T))/T), boxHeight, foregroundColour2);
        }
    } else {
        DrawRectangle(SCREENWIDTH/2 - boxWidth/2 + boxWidth*sinf(PI*(t-(1-T/2))/T), SCREENHEIGHT/4 - boxHeight/2, boxWidth*(1 - sinf(PI*(t-(1-T/2))/T)), boxHeight, foregroundColour2);
    }
}

void updateRenderTextures() {
    if (IsRenderTextureValid(mainDrawPass)) UnloadRenderTexture(mainDrawPass);
    if (IsRenderTextureValid(brightDraws)) UnloadRenderTexture(brightDraws);
    if (IsRenderTextureValid(blurredBrights)) UnloadRenderTexture(blurredBrights);
    mainDrawPass = LoadRenderTexture(SCREENWIDTH, SCREENHEIGHT);
    brightDraws = LoadRenderTexture(SCREENWIDTH, SCREENHEIGHT);
    blurredBrights = LoadRenderTexture(SCREENWIDTH, SCREENHEIGHT);
    SetTextureFilter(blurredBrights.texture, TEXTURE_FILTER_ANISOTROPIC_4X);
}

void drawTimer() {
    int mins = levelTimer / 60;
    int secs = (int)levelTimer % 60;
    int width = MeasureText(TextFormat("%02d:%02d", mins, secs), 20);
    DrawRectangleLines(SCREENWIDTH - width - 30, 10, width + 20, 40, WHITE);
    DrawRectangle(SCREENWIDTH - width - 28, 12, width + 16, 36, Fade(WHITE, 0.3f));
    DrawText(TextFormat("%02d:%02d", mins, secs), SCREENWIDTH - width - 20, 20, 20, levelTimer < 60 ? foregroundColour : WHITE);
}

void showSettingsMenu() {
    settingsOpen = true;
    paused = true;
    if (IsCursorHidden()) ShowCursor();
}

void applySettings() {
    if (!Settings::isFullscreen && (Settings::resX != SCREENWIDTH || Settings::resY != SCREENHEIGHT)) {
        SCREENHEIGHT = Settings::resY;
        SCREENWIDTH = Settings::resX;
        SetWindowSize(SCREENWIDTH, SCREENHEIGHT);
        shaderManager.setResolution(SCREENWIDTH, SCREENHEIGHT);
        updateRenderTextures();
        if (player != nullptr)
            player->cam.cam.offset = { SCREENWIDTH/2.0f, SCREENHEIGHT/2.0f };
    }
    if (Settings::isFullscreen ^ IsWindowFullscreen()) toggleFullscreen();
    SetMasterVolume(1.0f * Settings::sounds);
    SetTargetFPS(Settings::fps);
}

void hideSettingsMenu() {
    settingsOpen = false;
    if (!IsCursorHidden() && currentScene == GAME) HideCursor();
    Settings::save();
    applySettings();
    paused = false;
}