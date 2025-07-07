#include "raylib.h"
#include "globals.h"
#include "graphics.h"
#include "assets.h"
#include "keypad.h"

int main() {
    SetConfigFlags(FLAG_VSYNC_HINT /*| FLAG_MSAA_4X_HINT*/);
    InitWindow(800, 300, "Composer");
    SetTargetFPS(60);

    InitGraphics();
    InitAudioDevice();
    loadImages();
    loadSounds();
    menu_font = LoadFont("");

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        isKeyboardKeyDown();
        isKeyboardKeyPressed();



        drawKeys();

        EndDrawing();
    }

    CloseAudioDevice();
    CloseWindow();

    return 0;
}
