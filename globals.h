#ifndef GLOBALS_H
#define GLOBALS_H

#include <string>
#include <vector>
#include <chrono>

#include "raylib.h"

// Output type
inline enum OutputType {
    KEYS,
    MUSIC
} outputType = MUSIC;

// Mechanics
inline std::chrono::steady_clock::time_point startTime;
inline KeyboardKey lastPressedKey;

struct Pick {
    KeyboardKey type;
    long long timestamp;
};
inline std::vector<Pick> picks;

// UI
inline constexpr float SCREEN_SCALE_DIVISOR = 700.0f;
inline float unscaledKeySize = 120.0f;
inline Vector2 screenSize;
inline float screenScale;
inline float keySize;

namespace Pivot {
    enum pivot {
        TopLeft,    TopCenter,    TopRight,
        CenterLeft, Center,       CenterRight,
        BottomLeft, BottomCenter, BottomRight
    };
}

// Text
inline Font menu_font;

struct Text {
    std::string str;
    Color color = WHITE;

    Font *font = &menu_font;
    float size = 80.0f;
    float spacing = 4.0f;

    Vector2 position = {0.5f, 0.5f};
    Pivot::pivot pivot = Pivot::Center;
};

// Textures
inline Texture2D key1, key2, key3, key4, key1Pressed, key2Pressed, key3Pressed, key4Pressed;
inline Texture2D keyRecord, keyRecordPressed, keyRecordBlocked;
inline Texture2D keySave, keySaveBlocked;
inline Texture2D keyDelete, keyDeleteBlocked;
inline Texture2D counter;

// Sounds & Music
inline Sound key1Sound, key2Sound, key3Sound, key4Sound;
inline Sound clickSound;

inline Music trackMusic;

// Program State
inline enum ProgramState {
    practice,
    standby,
    recording,
    saving
} programState = practice;

// graphics.h
inline Vector2 pivotOffset(Vector2 position, Vector2 size, Pivot::pivot pivot);
inline void drawText(const Text &text);
inline void InitGraphics();
inline void drawCounter();
inline void drawPicks();
inline void drawPickTexture(int keyType, const Vector2 &pos, float size);
inline void drawKeys();
inline void drawMainKeys();
inline void drawControlKeys();

// assets.h
void loadImages();
void unloadImages();
void drawTexture(const Texture2D &texture, Vector2 pos, float size);
void drawTexture(const Texture2D &texture, Vector2 pos, Vector2 size);
void loadSounds();
void unloadSounds();
void play(const Sound &sound);
void stop(const Sound &sound);

// keypad.h
inline bool isKeypadKeyPressed();
inline void isKeypadKeyDown();

// utilities.h
inline std::string getTimeString();
inline std::string formatTime(long long ms);
inline void outputPicks(const std::string& filename);
inline float getLineY(int keyType, const float* lineYs);

#endif //GLOBALS_H
