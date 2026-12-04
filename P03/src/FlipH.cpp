// FlipH.cpp — YOU implement this.

#include "FlipH.h"

#include <utility>   // std::swap

std::string FlipH::name() const {
    return "flipH";
}

void FlipH::apply(Grid& pixels) {
    for (auto& row : pixels) {
        size_t width = row.size();
        for (size_t col = 0; col < width / 2; ++col) {
            std::swap(row[col], row[width - 1 - col]);
        }
    }
}
