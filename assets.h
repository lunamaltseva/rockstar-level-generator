#ifndef ASSETS_H
#define ASSETS_H

#include "raylib.h"
#include "globals.h"

#include <string>
#include <cassert>

inline void loadImages() {
    key1 = LoadTexture("data/textures/key1.png");
    key2 = LoadTexture("data/textures/key2.png");
    key3 = LoadTexture("data/textures/key3.png");
    key4 = LoadTexture("data/textures/key4.png");
    key1Pressed = LoadTexture("data/textures/key1_pressed.png");
    key2Pressed = LoadTexture("data/textures/key2_pressed.png");
    key3Pressed = LoadTexture("data/textures/key3_pressed.png");
    key4Pressed = LoadTexture("data/textures/key4_pressed.png");
}

inline void unloadImages() {

}

inline void drawTexture(const Texture2D &texture, const Vector2 pos, const float size) {
    drawTexture(texture, pos, {size, size});
}

inline void drawTexture(const Texture2D &texture, const Vector2 pos, const Vector2 size) {
    const Rectangle source = { 0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height) };
    const Rectangle destination = { pos.x, pos.y, size.x, size.y };
    DrawTexturePro(texture, source, destination, { 0.0f, 0.0f }, 0.0f, WHITE);
}

inline Sprite loadSprite(
    const std::string &fileNamePrefix,
    const std::string &fileNameSuffix,
    size_t frameCount,
    bool loop,
    size_t framesToSkip
) {
    assert(frameCount < 100);

    Sprite result = {
        frameCount, framesToSkip, 0, 0, loop, 0, new Texture2D[frameCount]
    };

    for (size_t i = 0; i < frameCount; ++i) {
        std::string file_name;
        if (frameCount < 10) {
            file_name = fileNamePrefix;
            file_name += std::to_string(i);
            file_name += fileNameSuffix;
        } else {
            file_name = fileNamePrefix;
            file_name += i < 10 ? ("0" + std::to_string(i)) : std::to_string(i);
            file_name += fileNameSuffix;
        }
        result.frames[i] = LoadTexture(file_name.c_str());
    }

    return result;
}

inline void unloadSprite(Sprite &sprite) {
    assert(sprite.frames != nullptr);

    for (size_t i = 0; i < sprite.frameCount; ++i) {
        UnloadTexture(sprite.frames[i]);
    }
    delete[] sprite.frames;
    sprite.frames = nullptr;
}

inline void drawSprite(Sprite &sprite, const Vector2 pos, const float size) {
    drawSprite(sprite, pos, size, size);
}

inline void drawSprite(Sprite &sprite, const Vector2 pos, const float width, const float height) {
    drawTexture(sprite.frames[sprite.frameIndex], pos, {width, height});

    if (sprite.prevGameFrame == gameFrame) return;

    if (sprite.framesSkipped < sprite.framesToSkip) {
        ++sprite.framesSkipped;
    }
    else {
        sprite.framesSkipped = 0;

        ++sprite.frameIndex;
        if (sprite.frameIndex >= sprite.frameCount) {
            sprite.frameIndex = sprite.loop ? 0 : sprite.frameCount - 1;
        }
    }
    sprite.prevGameFrame = gameFrame;
}

inline void loadSounds() {

}

inline void unloadSounds() {

}

#endif //ASSETS_H
