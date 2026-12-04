// Rotate.cpp — YOU port your P03 version to Matrix<Color>.
//
// The constructor carries over unchanged. In apply(), build the result as
//   Grid result(newRows, newCols);
// and index with result(r, c) instead of result[r][c].

#include "Rotate.h"

#include <stdexcept>
#include <utility>

Rotate::Rotate(int degrees) : degrees_(degrees) {
    if (degrees_ != 0 && degrees_ != 90 && degrees_ != 180 && degrees_ != 270)
        throw std::invalid_argument("Rotate: degrees must be 0, 90, 180, or 270");
}

std::string Rotate::name() const {
    return "rotate(" + std::to_string(degrees_) + ")";
}

void Rotate::apply(Grid& pixels) {
    if (degrees_ == 0 || pixels.empty()) {
        return;
    }

    int H = pixels.rows();
    int W = pixels.cols();

    if (degrees_ == 90) {
        Grid result(W, H);
        for (int r = 0; r < H; ++r) {
            for (int c = 0; c < W; ++c) {
                result(c, H - 1 - r) = pixels(r, c);
            }
        }
        pixels = std::move(result);
    } else if (degrees_ == 180) {
        Grid result(H, W);
        for (int r = 0; r < H; ++r) {
            for (int c = 0; c < W; ++c) {
                result(H - 1 - r, W - 1 - c) = pixels(r, c);
            }
        }
        pixels = std::move(result);
    } else if (degrees_ == 270) {
        Grid result(W, H);
        for (int r = 0; r < H; ++r) {
            for (int c = 0; c < W; ++c) {
                result(W - 1 - c, r) = pixels(r, c);
            }
        }
        pixels = std::move(result);
    }
}
