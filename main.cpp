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

int main() {
    Settings::load();
    SCREENWIDTH = Settings::resX;
    SCREENHEIGHT = Settings::resY;
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(SCREENWIDTH, SCREENHEIGHT, "NullZone");
    if (!Settings::sounds) SetMasterVolume(0);
    else SetMasterVolume(100);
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
    CloseAudioDevice();
    CloseWindow();

    return 0;
}
