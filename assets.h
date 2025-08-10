#ifndef ASSETS_H
#define ASSETS_H

#include "globals.h"

inline void loadFonts() {
    menu_font = LoadFont("");
}

inline void unloadFonts() {
    UnloadFont(menu_font);
}

inline void loadImages() {
    key1                = LoadTexture("data/textures/key1.png");
    key2                = LoadTexture("data/textures/key2.png");
    key3                = LoadTexture("data/textures/key3.png");
    key4                = LoadTexture("data/textures/key4.png");
    key1Pressed         = LoadTexture("data/textures/key1_pressed.png");
    key2Pressed         = LoadTexture("data/textures/key2_pressed.png");
    key3Pressed         = LoadTexture("data/textures/key3_pressed.png");
    key4Pressed         = LoadTexture("data/textures/key4_pressed.png");

    keyRecord           = LoadTexture("data/textures/key_record.png");
    keyRecordPressed    = LoadTexture("data/textures/key_record_pressed.png");
    keyRecordBlocked    = LoadTexture("data/textures/key_record_blocked.png");
    keySave             = LoadTexture("data/textures/key_save.png");
    keySaveBlocked      = LoadTexture("data/textures/key_save_blocked.png");
    keyDelete           = LoadTexture("data/textures/key_delete.png");
    keyDeleteBlocked    = LoadTexture("data/textures/key_delete_blocked.png");

    counter             = LoadTexture("data/textures/counter.png");
}

inline void unloadImages() {
    UnloadTexture(key1);
    UnloadTexture(key2);
    UnloadTexture(key3);
    UnloadTexture(key4);
    UnloadTexture(key1Pressed);
    UnloadTexture(key2Pressed);
    UnloadTexture(key3Pressed);
    UnloadTexture(key4Pressed);

    UnloadTexture(keyRecord);
    UnloadTexture(keyRecordPressed);
    UnloadTexture(keyRecordBlocked);
    UnloadTexture(keySave);
    UnloadTexture(keySaveBlocked);
    UnloadTexture(keyDelete);
    UnloadTexture(keyDeleteBlocked);

    UnloadTexture(counter);
}

inline void drawTexture(const Texture2D &texture, const Vector2 pos, const float size) {
    drawTexture(texture, pos, {size, size});
}

inline void drawTexture(const Texture2D &texture, const Vector2 pos, const Vector2 size) {
    const Rectangle source = { 0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height) };
    const Rectangle destination = { pos.x, pos.y, size.x, size.y };
    DrawTexturePro(texture, source, destination, { 0.0f, 0.0f }, 0.0f, WHITE);
}

inline void loadSounds() {
    key1Sound =  LoadSound("data/sounds/1.ogg");
    key2Sound =  LoadSound("data/sounds/2.ogg");
    key3Sound =  LoadSound("data/sounds/3.ogg");
    key4Sound =  LoadSound("data/sounds/4.ogg");
    clickSound = LoadSound("data/sounds/click.ogg");
}

inline void unloadSounds() {
    UnloadSound(key1Sound);
    UnloadSound(key1Sound);
    UnloadSound(key1Sound);
    UnloadSound(key1Sound);
    UnloadSound(clickSound);
}

inline void play(const Sound &sound) {
    PlaySound(sound);
}

inline void stop(const Sound &sound) {
    StopSound(sound);
}

inline void loadMusic() {
    trackMusic = LoadMusicStream("data/music/track.ogg");
}

inline void unloadMusic() {
    UnloadMusicStream(trackMusic);
}

inline void play(Music &music) {
    PlayMusicStream(music);
    UpdateMusicStream(music);
}

inline void stop(Music &music) {
    SeekMusicStream(music, 0.0f);
    UpdateMusicStream(music);
    StopMusicStream(music);
}

#endif //ASSETS_H
