#pragma once
#include "raylib.h"
#include <fstream>
#include "Menu.h"
#include "globals.h"

namespace Settings
{
    int resX;
    int resY;
    int fps;
    bool isFullscreen;
    bool sounds;
    bool showFPS;
    bool shadersEnabled;
    int bloomStrength;
    
    void save() {
#if defined(PLATFORM_ANDROID)
        return;
#else
        std::ofstream file("settings.txt");
        file << resX << std::endl;
        file << resY << std::endl;
        file << fps  << std::endl;
        file << isFullscreen << std::endl;
        file << sounds << std::endl;
        file << showFPS << std::endl;
        file << shadersEnabled << std::endl;
        file << bloomStrength << std::endl;
        file.close();
#endif
    }

    void initialiseDefaults() {
#if defined(PLATFORM_ANDROID)
        fps = 60;
        isFullscreen = true;
        sounds = true;
        resX = GetScreenWidth() > 0 ? GetScreenWidth() : 1280;
        resY = GetScreenHeight() > 0 ? GetScreenHeight() : 720;
        showFPS = false;
        shadersEnabled = true;
        bloomStrength = 25;
#else
        fps = 144;  //GetMonitorRefreshRate(GetCurrentMonitor());
        isFullscreen = false;
        sounds = true;
        resX = 1000;
        resY = 800;
        showFPS = false;
        shadersEnabled = true;
        bloomStrength = 40;
#endif
        save();
    }

    void load() {
#if defined(PLATFORM_ANDROID)
        initialiseDefaults();
        return;
#else
        std::ifstream file("settings.txt");
        if (!file.is_open()) {
            initialiseDefaults();
            return;
        }
        file >> resX;
        file >> resY;
        file >> fps ;
        file >> isFullscreen;
        file >> sounds;
        file >> showFPS;
        file >> shadersEnabled;
        file >> bloomStrength;
        file.close();
#endif
    }

    bool drawSettings() {
        int sh = GetScreenHeight();
        int sw = GetScreenWidth();
        int labelOffset = 140;
        int buttonOffset = 520;

        drawMenuBackground("SETTINGS", false);

        DrawText("SOUNDS", labelOffset, 80, 30, foregroundColour2);
        if (drawButton({buttonOffset, 80, 180, 40}, sounds ? "ON" : "OFF", 20, foregroundColour2)) sounds = !sounds;

        DrawText("FULLSCREEN", labelOffset, 140, 30, foregroundColour2);
        if (drawButton({buttonOffset, 140, 180, 40}, isFullscreen ? "ON" : "OFF", 20, foregroundColour2)) isFullscreen = !isFullscreen;
        
        DrawText("SCREEN WIDTH", labelOffset, 200, 30, foregroundColour2);
        drawSlider({buttonOffset, 200, 180, 40}, &resX, 100, 20);

        DrawText("SCREEN HEIGHT", labelOffset, 260, 30, foregroundColour2);
        drawSlider({buttonOffset, 260, 180, 40}, &resY, 100, 20);

        DrawText("FRAMERATE", labelOffset, 320, 30, foregroundColour2);
        drawSlider({buttonOffset, 320, 180, 40}, &fps, 2, 20);

        DrawText("SHOW FPS", labelOffset, 380, 30, foregroundColour2);
        if (drawButton({buttonOffset, 380, 180, 40}, showFPS ? "ON" : "OFF", 20, foregroundColour2)) showFPS = !showFPS;

        DrawText("ENABLE SHADERS", labelOffset, 440, 30, foregroundColour2);
        if (drawButton({buttonOffset, 440, 180, 40}, shadersEnabled ? "ON" : "OFF", 20, foregroundColour2)) shadersEnabled = !shadersEnabled;

        DrawText("BLOOM STRENGTH", labelOffset, 500, 30, foregroundColour2);
        drawSlider({buttonOffset, 500, 180, 40}, &bloomStrength, 5, 20);

        DrawText("CONTROLLER", labelOffset, 560, 30, foregroundColour2);
        drawButton({buttonOffset, 560, 180, 40}, IsGamepadAvailable(0) ? "CONNECTED" : "DISCONNECTED", 20, foregroundColour2);

        return drawButton({labelOffset, sh - 60, 180, 40}, "APPLY", 20, foregroundColour2);
    }
} // namespace Settings
