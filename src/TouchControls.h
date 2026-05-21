#pragma once

#include "raylib.h"
#include "raymath.h"
#include <algorithm>
#include <array>
#include <string>

enum class TouchAction {
    Fire,
    Grenade,
    Dash,
    Reload,
    Retry,
    PickUp,
    Pause,
    Count
};

class TouchControls {
private:
    std::array<bool, (size_t)TouchAction::Count> down{};
    std::array<bool, (size_t)TouchAction::Count> previous{};
    Vector2 moveVector = {0, 0};
    Vector2 aimVector = {1, 0};
    Vector2 moveOrigin = {0, 0};
    Vector2 moveKnob = {0, 0};
    Vector2 aimOrigin = {0, 0};
    Vector2 aimKnob = {0, 0};
    Vector2 lastAimTouch = {0, 0};
    Vector2 aimStartTouch = {0, 0};
    Vector2 aimStartVector = {1, 0};
    int moveTouchId = -1;
    int aimTouchId = -1;
    bool moveActive = false;
    bool aimActive = false;
    bool aimWasHeld = false;
    float padRadius = 80.0f;
    float aimRadius = 62.0f;
    float buttonRadius = 48.0f;
    float fireRadius = 72.0f;
    float controlScale = 1.0f;
    float alpha = 0.65f;
    bool editMode = false;
    int editingControl = -1;
    bool layoutReady = false;
    Vector2 customMove = {0, 0};
    Vector2 customAim = {0, 0};
    Vector2 customFire = {0, 0};
    Vector2 customDash = {0, 0};
    Vector2 customGrenade = {0, 0};
    Vector2 customReload = {0, 0};
    Vector2 customPickup = {0, 0};
    Vector2 customPause = {0, 0};
    std::array<Texture2D, 4> actionIcons{};
    bool actionIconsLoaded = false;

    Rectangle pauseRect() const;
    Vector2 fireCenter() const;
    Vector2 dashCenter() const;
    Vector2 grenadeCenter() const;
    Vector2 reloadCenter() const;
    Vector2 pickupCenter() const;
    Vector2 pauseCenter() const;
    void setAction(TouchAction action, bool value);
    static void drawRoundControl(Vector2 center, float radius, const char* label, bool active, Color accent, const Texture2D* icon = nullptr);
    static bool pointInCircle(Vector2 point, Vector2 center, float radius);
    static Vector2 screenPoint(Vector2 point);
    void processPoint(Vector2 pos, bool allowMovement);
    void ensureLayout();
    void ensureActionIcons();
    int hitEditableControl(Vector2 pos) const;

public:
    void update();
    void draw() const;
    void startEdit();
    void stopEdit();
    bool isEditing() const;
    void updateEditor();
    void drawEditor() const;
    void resetLayout();
    void adjustScale(float delta);
    void adjustAlpha(float delta);
    bool isDown(const std::string& action) const;
    bool isPressed(const std::string& action) const;
    bool isReleased(const std::string& action) const;
    Vector2 move() const;
    Vector2 aim() const;
};

inline Rectangle TouchControls::pauseRect() const {
    float size = buttonRadius * 1.15f;
    Vector2 center = pauseCenter();
    return {center.x - size * 0.5f, center.y - size * 0.5f, size, size};
}

inline Vector2 TouchControls::fireCenter() const {
    return customFire;
}

inline Vector2 TouchControls::dashCenter() const {
    return customDash;
}

inline Vector2 TouchControls::grenadeCenter() const {
    return customGrenade;
}

inline Vector2 TouchControls::reloadCenter() const {
    return customReload;
}

inline Vector2 TouchControls::pickupCenter() const {
    return customPickup;
}

inline Vector2 TouchControls::pauseCenter() const {
    return customPause;
}

inline bool TouchControls::pointInCircle(Vector2 point, Vector2 center, float radius) {
    return Vector2DistanceSqr(point, center) <= radius * radius;
}

inline Vector2 TouchControls::screenPoint(Vector2 point) {
    if (point.x >= 0.0f && point.x <= 1.5f && point.y >= 0.0f && point.y <= 1.5f) {
        return {point.x * GetScreenWidth(), point.y * GetScreenHeight()};
    }
    return point;
}

inline void TouchControls::setAction(TouchAction action, bool value) {
    down[(size_t)action] = value;
}

inline void TouchControls::ensureLayout() {
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();
    float base = (float)((sw < sh) ? sw : sh);
    padRadius = base * 0.15f * controlScale;
    aimRadius = base * 0.10f * controlScale;
    buttonRadius = base * 0.065f * controlScale;
    fireRadius = base * 0.105f * controlScale;

    if (!layoutReady) {
        customMove = {padRadius + base * 0.075f, sh - padRadius - base * 0.075f};
        float right = sw - std::max(58.0f, base * 0.095f);
        float actionColumn = sw - std::max(164.0f, base * 0.285f);
        customFire = {right, sh - fireRadius - std::max(36.0f, base * 0.070f)};
        customDash = {actionColumn, sh - buttonRadius - std::max(20.0f, base * 0.034f)};
        customPickup = {actionColumn, customDash.y - buttonRadius * 2.08f};
        customGrenade = {actionColumn, customPickup.y - buttonRadius * 2.08f};
        customReload = {right, customGrenade.y};
        customAim = {sw - std::max(132.0f, base * 0.230f), std::max(base * 0.30f, sh * 0.42f)};
        customPause = {sw - buttonRadius * 0.65f - 18.0f, buttonRadius * 0.65f + 18.0f};
        layoutReady = true;
    }

    moveOrigin = customMove;
    aimOrigin = customAim;
    if (!moveActive) moveKnob = moveOrigin;
    aimKnob = Vector2Add(aimOrigin, Vector2Scale(Vector2Normalize(aimVector), aimRadius * 0.45f));
    ensureActionIcons();
}

inline void TouchControls::ensureActionIcons() {
    if (actionIconsLoaded) return;
    actionIcons[0] = LoadTexture("img/touch/dash.png");
    actionIcons[1] = LoadTexture("img/touch/grenade.png");
    actionIcons[2] = LoadTexture("img/touch/reload.png");
    actionIcons[3] = LoadTexture("img/touch/use.png");
    actionIconsLoaded = true;
}

inline void TouchControls::processPoint(Vector2 pos, bool allowMovement) {
    int sw = GetScreenWidth();
    pos = screenPoint(pos);

    if (CheckCollisionPointRec(pos, pauseRect())) {
        setAction(TouchAction::Pause, true);
        return;
    }
    if (pointInCircle(pos, fireCenter(), fireRadius)) {
        if (!previous[(size_t)TouchAction::Fire]) TraceLog(LOG_INFO, "TOUCH: Fire button down");
        setAction(TouchAction::Fire, true);
        return;
    }
    if (pointInCircle(pos, dashCenter(), buttonRadius)) {
        setAction(TouchAction::Dash, true);
        return;
    }
    if (pointInCircle(pos, grenadeCenter(), buttonRadius)) {
        setAction(TouchAction::Grenade, true);
        return;
    }
    if (pointInCircle(pos, reloadCenter(), buttonRadius)) {
        setAction(TouchAction::Reload, true);
        return;
    }
    if (pointInCircle(pos, pickupCenter(), buttonRadius)) {
        setAction(TouchAction::PickUp, true);
        return;
    }

    if (allowMovement && pos.x < sw * 0.45f) {
        Vector2 delta = Vector2Subtract(pos, moveOrigin);
        moveVector = Vector2ClampValue(delta, 0, padRadius);
        moveKnob = Vector2Add(moveOrigin, moveVector);
        moveVector = Vector2Scale(moveVector, 1.0f / padRadius);
        moveActive = true;
        moveTouchId = 0;
    } else if (aimWasHeld || pointInCircle(pos, aimOrigin, aimRadius * 2.15f)) {
        if (!aimWasHeld) {
            aimStartTouch = pos;
            aimStartVector = Vector2LengthSqr(aimVector) > 0.01f ? Vector2Normalize(aimVector) : Vector2{1, 0};
        } else {
            Vector2 drag = Vector2Subtract(pos, aimStartTouch);
            if (Vector2LengthSqr(drag) > 0.25f) {
                Vector2 adjusted = Vector2Add(Vector2Scale(aimStartVector, aimRadius * 0.28f), Vector2Scale(drag, 3.2f));
                if (Vector2LengthSqr(adjusted) > 0.01f) aimVector = Vector2Normalize(adjusted);
            }
        }
        lastAimTouch = pos;
        aimActive = true;
        aimWasHeld = true;
        aimKnob = Vector2Add(aimOrigin, Vector2Scale(Vector2Normalize(aimVector), aimRadius * 0.55f));
    }
}

inline void TouchControls::update() {
    previous = down;
    down.fill(false);
    moveVector = {0, 0};
    moveActive = false;
    aimActive = false;
    moveTouchId = -1;
    aimTouchId = -1;
    bool aimHeldThisFrame = false;

    ensureLayout();

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        processPoint(GetMousePosition(), true);
        int count = GetTouchPointCount();
        if (count > 1) {
            if (count > 8) count = 8;
            for (int i = 1; i < count; i++) {
                processPoint(GetTouchPosition(i), true);
            }
        }
    }
    aimHeldThisFrame = aimActive;
    if (!aimHeldThisFrame) aimWasHeld = false;
    ensureLayout();
}

inline void TouchControls::drawRoundControl(Vector2 center, float radius, const char* label, bool active, Color accent, const Texture2D* icon) {
    Color line = active ? accent : Fade(WHITE, 0.65f);
    Color fill = active ? Fade(accent, 0.28f) : Fade(WHITE, 0.10f);
    DrawCircleV(center, radius, fill);
    DrawCircleLines((int)center.x, (int)center.y, radius, line);
    if (icon && icon->id > 0) {
        float iconSize = radius * 0.92f;
        Rectangle src = {0.0f, 0.0f, (float)icon->width, (float)icon->height};
        Rectangle dst = {center.x - iconSize * 0.5f, center.y - iconSize * 0.5f, iconSize, iconSize};
        DrawTexturePro(*icon, src, dst, Vector2Zero(), 0.0f, line);
        return;
    }
    int fontSize = (int)(radius * 0.34f);
    int width = MeasureText(label, fontSize);
    DrawText(label, (int)(center.x - width / 2), (int)(center.y - fontSize / 2), fontSize, line);
}

inline void TouchControls::draw() const {
    Color accent = {255, 5, 70, 255};
    Color deep = {69, 3, 39, 255};
    float a = alpha;

    DrawCircleV(moveOrigin, padRadius, Fade(deep, 0.58f * a));
    DrawCircleLines((int)moveOrigin.x, (int)moveOrigin.y, padRadius, Fade(WHITE, 0.78f * a));
    DrawCircleV(moveActive ? moveKnob : moveOrigin, padRadius * 0.42f, Fade(accent, (moveActive ? 0.50f : 0.28f) * a));
    DrawCircleLines((int)(moveActive ? moveKnob.x : moveOrigin.x), (int)(moveActive ? moveKnob.y : moveOrigin.y), padRadius * 0.42f, Fade(WHITE, 0.88f * a));

    DrawCircleV(aimOrigin, aimRadius, Fade(deep, 0.42f * a));
    DrawCircleLines((int)aimOrigin.x, (int)aimOrigin.y, aimRadius, Fade(WHITE, 0.70f * a));
    DrawCircleV(aimKnob, aimRadius * 0.34f, Fade(accent, (aimActive ? 0.48f : 0.24f) * a));
    DrawCircleLines((int)aimKnob.x, (int)aimKnob.y, aimRadius * 0.34f, Fade(WHITE, 0.82f * a));

    drawRoundControl(fireCenter(), fireRadius, "FIRE", down[(size_t)TouchAction::Fire], accent);
    drawRoundControl(dashCenter(), buttonRadius, "", down[(size_t)TouchAction::Dash], accent, &actionIcons[0]);
    drawRoundControl(grenadeCenter(), buttonRadius, "", down[(size_t)TouchAction::Grenade], accent, &actionIcons[1]);
    drawRoundControl(reloadCenter(), buttonRadius, "", down[(size_t)TouchAction::Reload], accent, &actionIcons[2]);
    drawRoundControl(pickupCenter(), buttonRadius, "", down[(size_t)TouchAction::PickUp], accent, &actionIcons[3]);

    Rectangle pause = pauseRect();
    DrawRectangleRec(pause, Fade(deep, down[(size_t)TouchAction::Pause] ? 0.55f : 0.30f));
    DrawRectangleLinesEx(pause, 1, Fade(WHITE, 0.70f));
    float barW = pause.width * 0.16f;
    DrawRectangle((int)(pause.x + pause.width * 0.34f), (int)(pause.y + pause.height * 0.25f), (int)barW, (int)(pause.height * 0.5f), Fade(WHITE, 0.85f));
    DrawRectangle((int)(pause.x + pause.width * 0.52f), (int)(pause.y + pause.height * 0.25f), (int)barW, (int)(pause.height * 0.5f), Fade(WHITE, 0.85f));
}

inline int TouchControls::hitEditableControl(Vector2 pos) const {
    pos = screenPoint(pos);
    if (pointInCircle(pos, moveOrigin, padRadius)) return 0;
    if (pointInCircle(pos, aimOrigin, aimRadius)) return 1;
    if (pointInCircle(pos, fireCenter(), fireRadius)) return 2;
    if (pointInCircle(pos, dashCenter(), buttonRadius)) return 3;
    if (pointInCircle(pos, grenadeCenter(), buttonRadius)) return 4;
    if (pointInCircle(pos, reloadCenter(), buttonRadius)) return 5;
    if (pointInCircle(pos, pickupCenter(), buttonRadius)) return 6;
    if (CheckCollisionPointRec(pos, pauseRect())) return 7;
    return -1;
}

inline void TouchControls::startEdit() {
    ensureLayout();
    editMode = true;
    editingControl = -1;
}

inline void TouchControls::stopEdit() {
    editMode = false;
    editingControl = -1;
}

inline bool TouchControls::isEditing() const {
    return editMode;
}

inline void TouchControls::resetLayout() {
    layoutReady = false;
    controlScale = 1.0f;
    alpha = 0.65f;
    ensureLayout();
}

inline void TouchControls::adjustScale(float delta) {
    controlScale = Clamp(controlScale + delta, 0.65f, 1.45f);
    layoutReady = false;
    ensureLayout();
}

inline void TouchControls::adjustAlpha(float delta) {
    alpha = Clamp(alpha + delta, 0.25f, 1.0f);
}

inline void TouchControls::updateEditor() {
    ensureLayout();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        editingControl = hitEditableControl(GetMousePosition());
    }
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && editingControl >= 0) {
        Vector2 pos = screenPoint(GetMousePosition());
        switch (editingControl) {
        case 0: customMove = pos; break;
        case 1: customAim = pos; break;
        case 2: customFire = pos; break;
        case 3: customDash = pos; break;
        case 4: customGrenade = pos; break;
        case 5: customReload = pos; break;
        case 6: customPickup = pos; break;
        case 7: customPause = pos; break;
        }
        ensureLayout();
    }
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) editingControl = -1;
}

inline void TouchControls::drawEditor() const {
    draw();
    DrawRectangle(0, 0, GetScreenWidth(), 44, Fade(BLACK, 0.72f));
    const char* label = "DRAG CONTROLS - USE SIZE/ALPHA - DONE TO SAVE";
    DrawText(label, GetScreenWidth()/2 - MeasureText(label, 18)/2, 13, 18, WHITE);
}

inline bool TouchControls::isDown(const std::string& action) const {
    if (action == "Fire") return down[(size_t)TouchAction::Fire];
    if (action == "Grenade") return down[(size_t)TouchAction::Grenade];
    if (action == "Dash") return down[(size_t)TouchAction::Dash];
    if (action == "Reload") return down[(size_t)TouchAction::Reload];
    if (action == "Retry") return down[(size_t)TouchAction::Retry];
    if (action == "PickUp") return down[(size_t)TouchAction::PickUp];
    if (action == "Pause") return down[(size_t)TouchAction::Pause];
    return false;
}

inline bool TouchControls::isPressed(const std::string& action) const {
    if (action == "Retry") return false;
    bool now = isDown(action);
    if (action == "Fire") return now && !previous[(size_t)TouchAction::Fire];
    if (action == "Grenade") return now && !previous[(size_t)TouchAction::Grenade];
    if (action == "Dash") return now && !previous[(size_t)TouchAction::Dash];
    if (action == "Reload") return now && !previous[(size_t)TouchAction::Reload];
    if (action == "PickUp") return now && !previous[(size_t)TouchAction::PickUp];
    if (action == "Pause") return now && !previous[(size_t)TouchAction::Pause];
    return false;
}

inline bool TouchControls::isReleased(const std::string& action) const {
    if (action == "Retry") {
        return down[(size_t)TouchAction::Fire] && !previous[(size_t)TouchAction::Fire];
    }
    bool now = isDown(action);
    if (action == "Fire") return !now && previous[(size_t)TouchAction::Fire];
    if (action == "Grenade") return !now && previous[(size_t)TouchAction::Grenade];
    if (action == "Dash") return !now && previous[(size_t)TouchAction::Dash];
    if (action == "Reload") return !now && previous[(size_t)TouchAction::Reload];
    if (action == "PickUp") return !now && previous[(size_t)TouchAction::PickUp];
    if (action == "Pause") return !now && previous[(size_t)TouchAction::Pause];
    return false;
}

inline Vector2 TouchControls::move() const {
    return moveVector;
}

inline Vector2 TouchControls::aim() const {
    return aimVector;
}
