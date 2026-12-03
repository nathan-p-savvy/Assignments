// Image.cpp — YOU implement every Image member function.
//
// The README walks through each one. Do them in this order:
//   width/height -> constructor -> pixels -> at -> operator<< ->
//   load -> save -> toGrayscale

#include "Image.h"

#include "stb_image.h"         // declarations only; bodies are in stb_impl.cpp
#include "stb_image_write.h"

#include <algorithm>   // std::clamp, std::transform
#include <memory>      // std::unique_ptr
#include <stdexcept>   // std::invalid_argument, std::out_of_range, std::runtime_error

namespace {

std::string getLowerExtension(const std::string& filename) {
    auto dot = filename.find_last_of('.');
    if (dot == std::string::npos)
        return "";

    std::string ext = filename.substr(dot);
    for (char& c : ext) {
        if (c >= 'A' && c <= 'Z')
            c = static_cast<char>(c - 'A' + 'a');
    }
    return ext;
}

}  // namespace

Image::Image(int width, int height) {
if (width < 1 || height < 1) {
        throw std::invalid_argument("Image dimensions must be at least 1x1");
    }
    pixels_.assign(static_cast<std::size_t>(height),
                   std::vector<Pixel>(static_cast<std::size_t>(width), Pixel{0, 0, 0}));
}

Image Image::load(const std::string& filename) {
    int w = 0;
    int h = 0;
    int channelsInFile = 0;

    std::unique_ptr<unsigned char, decltype(&stbi_image_free)> data(
        stbi_load(filename.c_str(), &w, &h, &channelsInFile, 3),
        &stbi_image_free);

    if (!data) {
        throw std::runtime_error("cannot read image '" + filename + "'");
}

    Image img(w, h);
    const unsigned char* raw = data.get();

    for (int row = 0; row < h; ++row) {
        for (int col = 0; col < w; ++col) {
            std::size_t idx = (static_cast<std::size_t>(row) * static_cast<std::size_t>(w) +
                               static_cast<std::size_t>(col)) * 3;
            img.pixels_[row][col] = Pixel{
                static_cast<int>(raw[idx]),
                static_cast<int>(raw[idx + 1]),
                static_cast<int>(raw[idx + 2])
            };
        }
    }

    return img;

}

void Image::save(const std::string& filename, int jpegQuality) const {
 int w = width();
    int h = height();

    std::vector<unsigned char> buffer;
    buffer.reserve(static_cast<std::size_t>(w) * static_cast<std::size_t>(h) * 3);

    for (int row = 0; row < h; ++row) {
        for (int col = 0; col < w; ++col) {
            const Pixel& p = pixels_[row][col];
            buffer.push_back(static_cast<unsigned char>(std::clamp(p.r, 0, 255)));
            buffer.push_back(static_cast<unsigned char>(std::clamp(p.g, 0, 255)));
            buffer.push_back(static_cast<unsigned char>(std::clamp(p.b, 0, 255)));
        }
    }

    std::string ext = getLowerExtension(filename);
    int ok = 0;

    if (ext == ".jpg" || ext == ".jpeg") {
        ok = stbi_write_jpg(filename.c_str(), w, h, 3, buffer.data(), jpegQuality);
    } else if (ext == ".bmp") {
        ok = stbi_write_bmp(filename.c_str(), w, h, 3, buffer.data());
    } else {
        ok = stbi_write_png(filename.c_str(), w, h, 3, buffer.data(), w * 3);
    }

    if (ok == 0) {
        throw std::runtime_error("cannot write image '" + filename + "'");
    }
}

int Image::width() const {
 if (pixels_.empty()) {
        return 0;
    }
    return static_cast<int>(pixels_[0].size());
}

int Image::height() const {
    return static_cast<int>(pixels_.size());
}

Pixel& Image::at(int row, int col) {
   if (row < 0 || row >= height() || col < 0 || col >= width()) {
        throw std::out_of_range("Image::at(" + std::to_string(row) + ", " +
                                std::to_string(col) + ") out of bounds for " +
                                std::to_string(width()) + "x" + std::to_string(height()));
    }
    return pixels_[row][col];
}

const Pixel& Image::at(int row, int col) const {
     if (row < 0 || row >= height() || col < 0 || col >= width()) {
        throw std::out_of_range("Image::at(" + std::to_string(row) + ", " +
                                std::to_string(col) + ") out of bounds for " +
                                std::to_string(width()) + "x" + std::to_string(height()));
    }
    return pixels_[row][col];
}

Grid& Image::pixels() { 
    return pixels_; 
}
const Grid& Image::pixels() const { 
    return pixels_; 
}

void Image::toGrayscale() {
    for (auto& row : pixels_) {
        for (auto& p : row) {
            int gray = static_cast<int>(0.299 * p.r + 0.587 * p.g + 0.114 * p.b);
            p.r = gray;
            p.g = gray;
            p.b = gray;
        }
    }
}

std::ostream& operator<<(std::ostream& os, const Image& img) {
   return os << "Image(" << img.width() << " x " << img.height() << ")";
}