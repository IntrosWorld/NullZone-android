#include "raylib.h"
#include "raymath.h"
#include <vector>
#include <memory>
#include <algorithm>
#include <iostream>
#include "src/globals.h"
#include "src/settings.h"
#include "src/game.h"

Game game = Game();

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
#if defined(PLATFORM_ANDROID)
    SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(0, 0, "NullZone");
    Settings::load();
    SCREENWIDTH = GetScreenWidth();
    SCREENHEIGHT = GetScreenHeight();
#else
    Settings::load();
    SCREENWIDTH = Settings::resX;
    SCREENHEIGHT = Settings::resY;
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(SCREENWIDTH, SCREENHEIGHT, "NullZone");
    InitAudioDevice();
#endif
#if !defined(PLATFORM_ANDROID)
    if (!Settings::sounds) SetMasterVolume(0);
    else SetMasterVolume(1);
#endif
    game.init();
    SetTargetFPS(Settings::fps);
    while(!WindowShouldClose()) {
        game.update();

        BeginDrawing();
        ClearBackground(BLACK);
        game.draw();
        EndDrawing();
    }
    game.unload();
#if !defined(PLATFORM_ANDROID)
    CloseAudioDevice();
#endif
    CloseWindow();

    return 0;
}
