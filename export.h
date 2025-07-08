#ifndef EXPORT_H
#define EXPORT_H

#include "globals.h"
#include <fstream>

inline void writePicksAsCArray(const std::string& filename) {
    std::ofstream out(filename);
    if (!out) {
        throw std::runtime_error("Failed to open file for writing.");
    }

    out << "Pick track[] = {\n    ";

    for (size_t i = 0; i < picks.size(); ++i) {
        out << "{" << picks[i].type << "," << picks[i].timestamp << "}";
        if (i + 1 != picks.size()) out << ", ";
    }

    out << "\n};";
}

#endif //EXPORT_H
