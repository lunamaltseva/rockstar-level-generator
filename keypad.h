#ifndef KEYPAD_H
#define KEYPAD_H

#include "raylib.h"
#include "globals.h"

inline bool isKeypadKeyPressed() {
    KeyboardKey key = KEY_NULL;
    if (IsKeyPressed(KEY_ONE))        key = KEY_ONE;
    else if (IsKeyPressed(KEY_TWO))   key = KEY_TWO;
    else if (IsKeyPressed(KEY_THREE)) key = KEY_THREE;
    else if (IsKeyPressed(KEY_FOUR))  key = KEY_FOUR;

    if (key == KEY_ONE || key == KEY_TWO || key == KEY_THREE || key == KEY_FOUR) {
        lastPressedKey = key;

        if (outputType == KEYS) {
            stop(key1Sound); stop(key2Sound); stop(key3Sound); stop(key4Sound);
            switch (key) {
                case KEY_ONE:   play(key1Sound); break;
                case KEY_TWO:   play(key2Sound); break;
                case KEY_THREE: play(key3Sound); break;
                case KEY_FOUR:  play(key4Sound); break;
            }
        }

        if (programState == recording || programState == standby) {
            long long timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - startTime).count();
            picks.push_back({key, timestamp});
        }

        return true;
    }
    return false;
}

inline void isKeypadKeyDown() {
    if (IsKeyDown(lastPressedKey)) {
        return;
    }

    lastPressedKey = KEY_NULL;
}

#endif //KEYPAD_H
