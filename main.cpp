#include "raylib.h"
#include <sstream>
#include <iomanip>

#include "globals.h"
#include "graphics.h"
#include "assets.h"
#include "keypad.h"
#include "utilities.h"

void update() {
    switch (programState) {
        case practice:
            isKeypadKeyDown();
            isKeypadKeyPressed();
            if (IsKeyPressed(KEY_R)) {
                programState = standby;
                play(clickSound);
            }
            break;
        case standby:
            startTime = std::chrono::steady_clock::now();
            if (isKeypadKeyPressed()) {
                programState = recording;
            }
            break;
        case recording:
            isKeypadKeyDown();
            isKeypadKeyPressed();
            if (IsKeyPressed(KEY_R)) {
                programState = saving;
                play(clickSound);
            }
            break;
        case saving:
            startTime = std::chrono::steady_clock::now() - std::chrono::milliseconds(picks.back().timestamp);

            if (IsKeyPressed(KEY_S)) {
                outputPicks("output.txt");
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
    SetConfigFlags(FLAG_VSYNC_HINT);
    InitWindow(800, 400, "Composer");
    SetTargetFPS(60);

    InitGraphics();
    InitAudioDevice();
    loadImages();
    loadSounds();
    loadFonts();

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
