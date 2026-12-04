// FlipV.cpp — YOU implement this.

#include "FlipV.h"

#include <utility>   // std::swap

std::string FlipV::name() const {
    return "flipV";
}

void FlipV::apply(Grid& pixels) {
    size_t height = pixels.size();
    for (size_t row = 0; row < height / 2; ++row) {
        std::swap(pixels[row], pixels[height - 1 - row]);
    }
}
