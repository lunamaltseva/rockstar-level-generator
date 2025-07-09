#ifndef GRAPHICS_H
#define GRAPHICS_H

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
    const Vector2 dimensions = MeasureTextEx(*text.font, text.str.c_str(), text.size * screenScale, text.spacing);

    const Vector2 pos = pivotOffset({text.position.x * screenSize.x, text.position.y * screenSize.y}, dimensions, text.pivot);

    DrawTextEx(*text.font, text.str.c_str(), pos, dimensions.y, text.spacing, text.color);
}

inline void InitGraphics() {
    screenSize.x  = static_cast<float>(GetScreenWidth());
    screenSize.y = static_cast<float>(GetScreenHeight());
    screenScale = std::min(screenSize.x, screenSize.y) / SCREEN_SCALE_DIVISOR;
    keySize = unscaledKeySize * screenScale;
}

inline void drawCounter() {
    const Vector2 rowDimensions = {3.0f * keySize, keySize};
    const Vector2 rowPosition = pivotOffset(
        {0.95f * screenSize.x, 0.85f * screenSize.y},
        rowDimensions,
        Pivot::CenterRight
    );
    drawTexture(counter, rowPosition, rowDimensions);

    std::string timeString = getTimeString();

    Text time = { timeString };
    time.position = {0.72f, 0.85f};
    time.size = 75.0f;
    time.pivot = Pivot::CenterLeft;

    drawText(time);
}


inline void drawPicks() {
    const float stringsY[] = {
        screenSize.y * 0.15f,
        screenSize.y * 0.3f,
        screenSize.y * 0.45f,
        screenSize.y * 0.6f
    };

    for (float y : stringsY) {
        DrawLineEx({0, y}, {screenSize.x, y}, 3.0f, GRAY);
    }

    const float keySize = unscaledKeySize * screenScale * 0.8f;

    const long long currentMs = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - startTime
    ).count();

    for (const auto &v : picks) {
        const long long elapsedSincePick = currentMs - v.timestamp;
        const float x = screenSize.x - 0.13f * static_cast<float>(elapsedSincePick);

        float y = getLineY(v.type, stringsY);

        const Vector2 pos = pivotOffset({x, y}, {keySize, keySize}, Pivot::Center);

        drawPickTexture(v.type, pos, keySize);
    }
}

inline void drawPickTexture(int keyType, const Vector2 &pos, float size) {
    switch (keyType) {
    case KEY_ONE:   drawTexture(key1, pos, size); break;
    case KEY_TWO:   drawTexture(key2, pos, size); break;
    case KEY_THREE: drawTexture(key3, pos, size); break;
    case KEY_FOUR:  drawTexture(key4, pos, size); break;
    }
}

inline void drawKeys() {
    drawMainKeys();
    drawControlKeys();
}

inline void drawMainKeys() {
    const Vector2 rowDimensions = {4.0f * keySize, keySize};
    const Vector2 rowPosition = pivotOffset(
        {0.5f * screenSize.x, 0.85f * screenSize.y},
        rowDimensions,
        Pivot::Center
    );

    struct KeyData {
        int keyType;
        Texture regular;
        Texture pressed;
    } keys[] = {
        { KEY_ONE,   key1, key1Pressed },
        { KEY_TWO,   key2, key2Pressed },
        { KEY_THREE, key3, key3Pressed },
        { KEY_FOUR,  key4, key4Pressed }
    };

    for (int i = 0; i < 4; ++i) {
        const auto& k = keys[i];
        Texture tex = (lastPressedKey == k.keyType) ? k.pressed : k.regular;
        drawTexture(tex, {rowPosition.x + keySize * i, rowPosition.y}, keySize);
    }
}

inline void drawControlKeys() {
    const Vector2 rowDimensions = {3.0f * keySize, keySize};
    const Vector2 rowPosition = pivotOffset(
        {0.05f * screenSize.x, 0.85f * screenSize.y},
        rowDimensions,
        Pivot::CenterLeft
    );

    struct ControlRow {
        Texture record;
        Texture save;
        Texture del;
    };

    ControlRow textures;
    switch (programState) {
    case practice:
        textures = { keyRecord, keySaveBlocked, keyDeleteBlocked };
        break;
    case standby: case recording:
        textures = { keyRecordPressed, keySaveBlocked, keyDeleteBlocked };
        break;
    case saving:
        textures = { keyRecordBlocked, keySave, keyDelete };
        break;
    }

    drawTexture(textures.record, {rowPosition.x + keySize * 0, rowPosition.y}, keySize);
    drawTexture(textures.save,   {rowPosition.x + keySize * 1, rowPosition.y}, keySize);
    drawTexture(textures.del,    {rowPosition.x + keySize * 2, rowPosition.y}, keySize);
}

#endif //GRAPHICS_H
