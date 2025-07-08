#include "raylib.h"
#include <sstream>
#include <iomanip>

#include "globals.h"
#include "graphics.h"
#include "assets.h"
#include "keypad.h"
#include "export.h"

void update() {
    switch (programState) {
        case practice:
            isKeyboardKeyDown();
            isKeyboardKeyPressed();
            if (IsKeyPressed(KEY_R)) {
                programState = standby;
                play(clickSound);
            }
            break;
        case standby:
            startTime = std::chrono::steady_clock::now();
            if (isKeyboardKeyPressed()) {
                programState = recording;
            }
            break;
        case recording:
            isKeyboardKeyDown();
            isKeyboardKeyPressed();
            if (IsKeyPressed(KEY_R)) {
                programState = saving;
                play(clickSound);
            }
            break;
        case saving:
            if (IsKeyPressed(KEY_S)) {
                writePicksAsCArray("output.txt");
            }
            if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_D)) {
                picks.clear();
                play(clickSound);
                programState = practice;
            }
            break;
    }

}

void draw() {
    drawKeys();
    drawPicks();
    drawCounter();
}

int main() {
    SetConfigFlags(FLAG_VSYNC_HINT /*| FLAG_MSAA_4X_HINT*/);
    InitWindow(800, 400, "Composer");
    SetTargetFPS(60);

    InitGraphics();
    InitAudioDevice();
    loadImages();
    loadSounds();
    menu_font = LoadFont("");

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        update();
        draw();

        EndDrawing();
    }

    CloseAudioDevice();
    CloseWindow();

    return 0;
}
