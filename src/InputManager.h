#pragma once
#include <string>
#include <unordered_map>
#include <raylib.h>
#if defined(PLATFORM_ANDROID)
#include "TouchControls.h"
#endif

struct Input {
    int key = -1;
    int gamepadButton = -1;
    bool isGamepadRightStick = false;
    bool isWASD = false;
    bool isMouse = false;
};

enum class BUTTON_STATE {PRESSED, RELEASED, HELD};

class InputManager {
    private:
    std::unordered_map<std::string, Input> actionMap;
    void loadDefaultBindings();
#if defined(PLATFORM_ANDROID)
    TouchControls touch;
#endif

    public:
    InputManager();
    void update();
    void drawTouchControls() const;
    void startTouchEditor();
    void stopTouchEditor();
    bool isTouchEditorOpen() const;
    void updateTouchEditor();
    void drawTouchEditor() const;
    void resetTouchLayout();
    void adjustTouchScale(float delta);
    void adjustTouchAlpha(float delta);
    void bindAction(std::string action, Input input);
    bool getButton(std::string action, BUTTON_STATE state);
    // float getAxis(std::string action);
    Vector2 getStick(std::string action);
    Vector2 getAimDirection() const;
};

inline InputManager::InputManager() {
    loadDefaultBindings();
}

inline void InputManager::loadDefaultBindings() {
    actionMap["Move"] = {
        .isWASD = true
    };
    actionMap["Look"] = {
        .isGamepadRightStick = true,
        .isMouse = true
    };
    actionMap["Fire"] = {
        .key = MOUSE_BUTTON_LEFT,
        .gamepadButton = GAMEPAD_BUTTON_RIGHT_TRIGGER_2,
        .isMouse = true
    };
    actionMap["Grenade"] = {
        .key = MOUSE_BUTTON_RIGHT,
        .gamepadButton = GAMEPAD_BUTTON_RIGHT_THUMB,
        .isMouse = true
    };
    actionMap["Dash"] = {
        .key = KEY_SPACE,
        .gamepadButton = GAMEPAD_BUTTON_LEFT_THUMB
    };
    actionMap["Reload"] = {
        .key = KEY_R,
        .gamepadButton = GAMEPAD_BUTTON_RIGHT_TRIGGER_1
    };
    actionMap["Retry"] = {
        .key = KEY_E,
        .gamepadButton = GAMEPAD_BUTTON_RIGHT_FACE_UP // Y?
    };
    actionMap["PickUp"] = {
        .key = KEY_F,
        .gamepadButton = GAMEPAD_BUTTON_LEFT_TRIGGER_2 // Y?
    };
    actionMap["Pause"] = {
        .key = KEY_P
    };
}

inline void InputManager::bindAction(std::string action, Input input) {
    actionMap[action] = input;
}

inline void InputManager::update() {
#if defined(PLATFORM_ANDROID)
    touch.update();
#endif
}

inline void InputManager::drawTouchControls() const {
#if defined(PLATFORM_ANDROID)
    touch.draw();
#endif
}

inline void InputManager::startTouchEditor() {
#if defined(PLATFORM_ANDROID)
    touch.startEdit();
#endif
}

inline void InputManager::stopTouchEditor() {
#if defined(PLATFORM_ANDROID)
    touch.stopEdit();
#endif
}

inline bool InputManager::isTouchEditorOpen() const {
#if defined(PLATFORM_ANDROID)
    return touch.isEditing();
#else
    return false;
#endif
}

inline void InputManager::updateTouchEditor() {
#if defined(PLATFORM_ANDROID)
    touch.updateEditor();
#endif
}

inline void InputManager::drawTouchEditor() const {
#if defined(PLATFORM_ANDROID)
    touch.drawEditor();
#endif
}

inline void InputManager::resetTouchLayout() {
#if defined(PLATFORM_ANDROID)
    touch.resetLayout();
#endif
}

inline void InputManager::adjustTouchScale(float delta) {
#if defined(PLATFORM_ANDROID)
    touch.adjustScale(delta);
#endif
}

inline void InputManager::adjustTouchAlpha(float delta) {
#if defined(PLATFORM_ANDROID)
    touch.adjustAlpha(delta);
#endif
}

inline bool InputManager::getButton(std::string action, BUTTON_STATE state) {
#if defined(PLATFORM_ANDROID)
    switch (state) {
    case BUTTON_STATE::PRESSED:
        return touch.isPressed(action);
    case BUTTON_STATE::RELEASED:
        return touch.isReleased(action);
    case BUTTON_STATE::HELD:
        return touch.isDown(action);
    }
#endif
    bool val = false;
    switch (state) {
    case BUTTON_STATE::PRESSED:
        if (actionMap[action].isMouse) val = IsMouseButtonPressed(actionMap[action].key);
        val |= IsKeyPressed(actionMap[action].key) || IsGamepadButtonPressed(0, actionMap[action].gamepadButton);
        break;
    
    case BUTTON_STATE::RELEASED:
        if (actionMap[action].isMouse) val = IsMouseButtonReleased(actionMap[action].key);
        val |= IsKeyReleased(actionMap[action].key) || IsGamepadButtonReleased(0, actionMap[action].gamepadButton);
        break;

    case BUTTON_STATE::HELD:
        if (actionMap[action].isMouse) val = IsMouseButtonDown(actionMap[action].key);
        val |= IsKeyDown(actionMap[action].key) || IsGamepadButtonDown(0, actionMap[action].gamepadButton);
        break;
    }
    return val;
}

inline Vector2 InputManager::getStick(std::string action) {
#if defined(PLATFORM_ANDROID)
    if (action == "Move") return touch.move();
    if (action == "Look") return touch.aim();
#endif
    if(!IsGamepadAvailable(0)) {
        if (actionMap[action].isWASD) {
            return {IsKeyDown(KEY_D) - IsKeyDown(KEY_A), IsKeyDown(KEY_S) - IsKeyDown(KEY_W)};
        }
    }
    if (actionMap[action].isGamepadRightStick)
        return {GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_X), GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_Y)};
    else
        return {GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X), GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y)}; 

    return {0, 0};
}

inline Vector2 InputManager::getAimDirection() const {
#if defined(PLATFORM_ANDROID)
    return touch.aim();
#else
    return {0, 0};
#endif
}
