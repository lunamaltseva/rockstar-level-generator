#ifndef GLOBALS_H
#define GLOBALS_H

#include <string>
#include <vector>
#include <chrono>

#include "raylib.h"

inline std::chrono::steady_clock::time_point startTime;
inline KeyboardKey lastPressedKey;
inline float unscaledKeySize = 120.0f;
inline Font menu_font;

struct Pick {
    KeyboardKey type;
    long long timestamp;
};

inline std::vector<Pick> picks;

inline enum ProgramState {
    practice,
    standby,
    recording,
    saving
} programState = practice;

// UI
inline constexpr float SCREEN_SCALE_DIVISOR = 700.0f; // The divisor was found through experimentation
                                                      // to scale things accordingly to look pleasant.
inline Vector2 screen_size;
inline float screen_scale;                            // Used to scale str/UI components size and displacements based on the screen_size size
inline float keySize;

inline Texture2D key1, key2, key3, key4, key1Pressed, key2Pressed, key3Pressed, key4Pressed;
inline Texture2D keyRecord, keyRecordPressed, keyRecordBlocked;
inline Texture2D keySave, keySaveBlocked;
inline Texture2D keyDelete, keyDeleteBlocked;
inline Texture2D counter;

inline Sound key1Sound, key2Sound, key3Sound, key4Sound;
inline Sound clickSound;

namespace Pivot {
    enum pivot {
        TopLeft,    TopCenter,    TopRight,
        CenterLeft, Center,       CenterRight,
        BottomLeft, BottomCenter, BottomRight
    };
}

struct Text {
    std::string str;
    Color color = WHITE;

    Font *font = &menu_font;
    float size = 80.0f;
    float spacing = 4.0f;

    Vector2 position = {0.5f, 0.5f};
    Pivot::pivot pivot = Pivot::Center;
};

inline Vector2 pivotOffset(Vector2 position, Vector2 size, Pivot::pivot pivot);
inline void drawText(const Text &text);

void loadImages();
void unloadImages();
void drawTexture(const Texture2D &texture, Vector2 pos, float size);
void drawTexture(const Texture2D &texture, Vector2 pos, Vector2 size);
void loadSounds();
void unloadSounds();
void play(const Sound &sound);
void stop(const Sound &sound);

#endif //GLOBALS_H
