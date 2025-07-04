#include "raylib.h"
#include "globals.h"
#include "graphics.h"
#include "assets.h"

int main() {
    SetConfigFlags(FLAG_VSYNC_HINT /*| FLAG_MSAA_4X_HINT*/);
    InitWindow(800, 600, "Composer");
    SetTargetFPS(60);

    InitGraphics();
    InitAudioDevice();
    loadImages();
    menu_font = LoadFont("");

    while (!WindowShouldClose()) {
        BeginDrawing();

        Text text = {"Hello world"};
        drawText(text);
        drawKeys();

        EndDrawing();
    }

    CloseAudioDevice();
    CloseWindow();

    return 0;
}