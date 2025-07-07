#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "raylib.h"
#include "globals.h"

inline Vector2 pivotOffset(Vector2 position, const Vector2 size, const Pivot::pivot pivot) {
    switch (pivot) {
    case Pivot::TopLeft:      position = {position.x,               position.y};               break;
    case Pivot::TopCenter:    position = {position.x - 0.5f*size.x, position.y};               break;
    case Pivot::TopRight:     position = {position.x - size.x,      position.y};               break;
    case Pivot::CenterLeft:   position = {position.x,               position.y - 0.5f*size.y}; break;
    case Pivot::Center:       position = {position.x - 0.5f*size.x, position.y - 0.5f*size.y}; break;
    case Pivot::CenterRight:  position = {position.x - size.x,      position.y - 0.5f*size.y}; break;
    case Pivot::BottomLeft:   position = {position.x,               position.y - size.y};      break;
    case Pivot::BottomCenter: position = {position.x - 0.5f*size.x, position.y - size.y};      break;
    case Pivot::BottomRight:  position = {position.x - size.x,      position.y - size.y};      break;
    }

    return position;
}

inline void drawText(const Text &text) {
    const Vector2 dimensions = MeasureTextEx(*text.font, text.str.c_str(), text.size * screen_scale, text.spacing);

    const Vector2 pos = pivotOffset({text.position.x * screen_size.x, text.position.y * screen_size.y}, dimensions, text.pivot);

    DrawTextEx(*text.font, text.str.c_str(), pos, dimensions.y, text.spacing, text.color);
}

inline void InitGraphics() {
    screen_size.x  = static_cast<float>(GetScreenWidth());
    screen_size.y = static_cast<float>(GetScreenHeight());
    screen_scale = std::min(screen_size.x, screen_size.y) / SCREEN_SCALE_DIVISOR;
    keySize = unscaledKeySize * screen_scale;
}

inline void drawKeys() {
    {
        const Vector2 rowDimensions = {4.0f * keySize, keySize};
        const Vector2 rowPosition = pivotOffset({0.5f * screen_size.x, 0.7f * screen_size.y}, rowDimensions, Pivot::Center);
        drawTexture((lastPressedKey == KEY_ONE   ? key1Pressed : key1), {rowPosition.x + keySize * 0.0f, rowPosition.y}, keySize);
        drawTexture((lastPressedKey == KEY_TWO   ? key2Pressed : key2), {rowPosition.x + keySize * 1.0f, rowPosition.y}, keySize);
        drawTexture((lastPressedKey == KEY_THREE ? key3Pressed : key3), {rowPosition.x + keySize * 2.0f, rowPosition.y}, keySize);
        drawTexture((lastPressedKey == KEY_FOUR  ? key4Pressed : key4), {rowPosition.x + keySize * 3.0f, rowPosition.y}, keySize);
    }

    {
        const Vector2 rowDimensions = {3.0f * keySize, keySize};
        const Vector2 rowPosition = pivotOffset({0.05f * screen_size.x, 0.7f * screen_size.y}, rowDimensions, Pivot::CenterLeft);

        switch (state) {
        case practice:
            drawTexture(keyRecord,        {rowPosition.x + keySize * 0.0f, rowPosition.y}, keySize);
            drawTexture(keySaveBlocked,   {rowPosition.x + keySize * 1.0f, rowPosition.y}, keySize);
            drawTexture(keyDeleteBlocked, {rowPosition.x + keySize * 2.0f, rowPosition.y}, keySize);
            break;
        case awaiting:
            drawTexture(keyRecordPressed, {rowPosition.x + keySize * 0.0f, rowPosition.y}, keySize);
            drawTexture(keySaveBlocked,   {rowPosition.x + keySize * 1.0f, rowPosition.y}, keySize);
            drawTexture(keyDeleteBlocked, {rowPosition.x + keySize * 2.0f, rowPosition.y}, keySize);
            break;
        case recording:
            drawTexture(keyRecordPressed, {rowPosition.x + keySize * 0.0f, rowPosition.y}, keySize);
            drawTexture(keySaveBlocked,   {rowPosition.x + keySize * 1.0f, rowPosition.y}, keySize);
            drawTexture(keyDeleteBlocked, {rowPosition.x + keySize * 2.0f, rowPosition.y}, keySize);
            break;
        case deciding:
            drawTexture(keyRecordBlocked, {rowPosition.x + keySize * 0.0f, rowPosition.y}, keySize);
            drawTexture(keySave,          {rowPosition.x + keySize * 1.0f, rowPosition.y}, keySize);
            drawTexture(keyDelete,        {rowPosition.x + keySize * 2.0f, rowPosition.y}, keySize);
            break;
        }
    }
}

#endif //GRAPHICS_H
