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
            if (isKeypadKeyPressed() || outputType == MUSIC) {
                programState = recording;
            }
            break;
        case recording:
            if (outputType == MUSIC) play(trackMusic);
            isKeypadKeyDown();
            isKeypadKeyPressed();
            if (IsKeyPressed(KEY_R)) {
                programState = saving;
                play(clickSound);
            }
            break;
        case saving:
            if (outputType == MUSIC) stop(trackMusic);

            startTime = std::chrono::steady_clock::now() - std::chrono::milliseconds(!picks.empty() ? picks.back().timestamp : 0);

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
    InitWindow(800, 400, "Composer");
    SetTargetFPS(1000);

    InitGraphics();
    InitAudioDevice();
    loadImages();
    loadSounds();
    loadMusic();
    loadFonts();

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        update();
        draw();

        EndDrawing();
    }

    unloadFonts();
    unloadMusic();
    unloadSounds();
    unloadImages();
    CloseAudioDevice();
    CloseWindow();

    return 0;
}
