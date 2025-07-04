#ifndef GLOBALS_H
#define GLOBALS_H

#include <string>

#include "raylib.h"

inline size_t gameFrame = 0;
inline KeyboardKey lastPressedKey;
inline float unscaledKeySize = 80.0f;
inline Font menu_font;

// UI
inline constexpr float SCREEN_SCALE_DIVISOR = 700.0f; // The divisor was found through experimentation
                                                      // to scale things accordingly to look pleasant.
inline Vector2 screen_size;
inline float screen_scale;                            // Used to scale str/UI components size and displacements based on the screen_size size
inline float keySize;

struct Sprite {
    size_t frameCount    = 0;
    size_t framesToSkip = 3;
    size_t framesSkipped = 0;
    size_t frameIndex    = 0;
    bool loop = true;
    size_t prevGameFrame = 0;
    Texture2D *frames = nullptr;
};

inline Texture2D key1, key2, key3, key4, key1Pressed, key2Pressed, key3Pressed, key4Pressed;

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
    float size = 32.0f;
    float spacing = 4.0f;

    Vector2 position = {0.5f, 0.5f};
    Pivot::pivot pivot = Pivot::Center;
};

inline Vector2 pivotOffset(Vector2 position, Vector2 size, Pivot::pivot pivot);
inline void drawText(const Text &text);

void loadImages();
void unloadImages();
inline void drawTexture(const Texture2D &texture, Vector2 pos, float size);
inline void drawTexture(const Texture2D &texture, Vector2 pos, Vector2 size);
Sprite loadSprite(const std::string &fileNamePrefix, const std::string &fileNameSuffix, size_t frameCount, bool loop, size_t framesToSkip);
void unloadSprite(Sprite &sprite);
void drawSprite(Sprite &sprite, Vector2 pos, float size);
void drawSprite(Sprite &sprite, Vector2 pos, float width, float height);
void loadSounds();
void unloadSounds();

#endif //GLOBALS_H
