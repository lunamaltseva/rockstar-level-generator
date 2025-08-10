#ifndef UTILITIES_H
#define UTILITIES_H

#include "globals.h"
#include <fstream>

inline std::string getTimeString() {
    if (programState == recording) {
        long long elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - startTime
        ).count();
        return formatTime(elapsedMs);
    }

    if (!picks.empty()) {
        return formatTime(picks.back().timestamp);
    }

    return "0.0s";
}

inline std::string formatTime(long long ms) {
    return std::to_string(ms / 1000) + "." + std::to_string((ms % 1000) / 100) + "s";
}

inline void outputPicks(const std::string& filename) {
    std::ofstream out(filename);
    if (!out) throw std::runtime_error("Failed to open file for writing.");

    out << "inline const size_t trackSize = " << picks.size() << ";\ninline Pick track[trackSize] = {\n    ";

    for (size_t i = 0; i < picks.size(); ++i) {
        out << "{static_cast<KeyboardKey>(" << picks[i].type << ")," << picks[i].timestamp << "}";
        if (i + 1 != picks.size()) out << ", ";
    }

    out << "\n};";
}

inline float getLineY(int keyType, const float* lineYs) {
    switch (keyType) {
    case KEY_ONE:   return lineYs[0];
    case KEY_TWO:   return lineYs[1];
    case KEY_THREE: return lineYs[2];
    case KEY_FOUR:  return lineYs[3];
    default:        return 0.0f;
    }
}

#endif //UTILITIES_H
