// Rotate.cpp — YOU implement this.

#include "Rotate.h"

#include <stdexcept>

Rotate::Rotate(int degrees) : degrees_(degrees) {
    if (degrees_ != 0 && degrees_ != 90 && degrees_ != 180 && degrees_ != 270) {
        throw std::invalid_argument("Rotate degrees must be 0, 90, 180, or 270");
    }
}

std::string Rotate::name() const {
    return "rotate(" + std::to_string(degrees_) + ")";
}

void Rotate::apply(Grid& pixels) {
    if (degrees_ == 0 || pixels.empty() || pixels[0].empty()) {
        return;
    }

    size_t H = pixels.size();
    size_t W = pixels[0].size();

    if (degrees_ == 90) {
        Grid result(W, std::vector<Pixel>(H));
        for (size_t row = 0; row < H; ++row) {
            for (size_t col = 0; col < W; ++col) {
                result[col][H - 1 - row] = pixels[row][col];
            }
        }
        pixels = std::move(result);
    } else if (degrees_ == 180) {
        Grid result(H, std::vector<Pixel>(W));
        for (size_t row = 0; row < H; ++row) {
            for (size_t col = 0; col < W; ++col) {
                result[H - 1 - row][W - 1 - col] = pixels[row][col];
            }
        }
        pixels = std::move(result);
    } else if (degrees_ == 270) {
        Grid result(W, std::vector<Pixel>(H));
        for (size_t row = 0; row < H; ++row) {
            for (size_t col = 0; col < W; ++col) {
                result[W - 1 - col][row] = pixels[row][col];
            }
        }
        pixels = std::move(result);
    }
}
