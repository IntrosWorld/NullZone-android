#pragma once
#include <string>
#include <unordered_map>
#include <raylib.h>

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

    public:
    InputManager();
    void bindAction(std::string action, Input input);
    bool getButton(std::string action, BUTTON_STATE state);
    // float getAxis(std::string action);
    Vector2 getStick(std::string action);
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

inline bool InputManager::getButton(std::string action, BUTTON_STATE state) {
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