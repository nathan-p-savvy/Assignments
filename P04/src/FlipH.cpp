// FlipH.cpp — YOU port your P03 version to Matrix<Color>.
//
// Hint: pixels(row, col), pixels.rows(), pixels.cols(); std::swap two elements.

#include "FlipH.h"

#include <utility>   // std::swap

std::string FlipH::name() const {
    return "flipH";
}

void FlipH::apply(Grid& pixels) {
    int rows = pixels.rows();
    int cols = pixels.cols();
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols / 2; ++c) {
            std::swap(pixels(r, c), pixels(r, cols - 1 - c));
        }
    }
}
