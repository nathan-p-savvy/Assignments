// Color.cpp — YOU implement the functions marked TODO.
//
// Rule of thumb: build every result with the Color(int, int, int)
// constructor. It clamps, so your operators get the invariant for free.

#include "Color.h"

#include <algorithm>   // std::clamp
#include <cctype>      // std::isxdigit
#include <cmath>       // std::lround
#include <stdexcept>

// ---- provided ----

int Color::clamp(int value) {
    return std::clamp(value, 0, 255);
}

Color::Color() = default;

Color::Color(int r, int g, int b) : r_(clamp(r)), g_(clamp(g)), b_(clamp(b)) {}

int Color::r() const { return r_; }
int Color::g() const { return g_; }
int Color::b() const { return b_; }

// ---- TODO ----

Color Color::gray(int level) {
    return Color(level, level, level);
}

Color Color::fromHex(const std::string& hex) {
    std::string digits = hex;
    if (!digits.empty() && digits.front() == '#') {
        digits.erase(0, 1);
    }
    if (digits.size() != 6) {
        throw std::invalid_argument("Invalid hex color length: '" + hex + "'");
    }
    for (unsigned char ch : digits) {
        if (!std::isxdigit(ch)) {
            throw std::invalid_argument("Invalid hex digit in color: '" + hex + "'");
        }
    }

    int r = std::stoi(digits.substr(0, 2), nullptr, 16);
    int g = std::stoi(digits.substr(2, 2), nullptr, 16);
    int b = std::stoi(digits.substr(4, 2), nullptr, 16);
    return Color(r, g, b);    
}

int Color::operator[](int channel) const {
    if (channel == 0) return r_;
    if (channel == 1) return g_;
    if (channel == 2) return b_;
    throw std::out_of_range("Color channel index must be 0, 1, or 2");
}

int Color::luminance() const {
    return static_cast<int>(std::lround(0.299 * r_ + 0.587 * g_ + 0.114 * b_));
}

Color Color::operator+(const Color& other) const {
    return Color(r_ + other.r_, g_ + other.g_, b_ + other.b_);
}


Color Color::operator-(const Color& other) const {
    return Color(r_ - other.r_, g_ - other.g_, b_ - other.b_);
}

Color Color::operator+(int delta) const {
    return Color(r_ + delta, g_ + delta, b_ + delta);
}

Color Color::operator*(double factor) const {
    return Color(static_cast<int>(std::lround(r_ * factor)),
                 static_cast<int>(std::lround(g_ * factor)),
                 static_cast<int>(std::lround(b_ * factor)));
}

Color operator*(double factor, const Color& c) {
    return c * factor;
}

bool Color::operator==(const Color& other) const {
    return r_ == other.r_ && g_ == other.g_ && b_ == other.b_;
}

bool Color::operator!=(const Color& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Color& c) {
    os << "rgb(" << c.r_ << ", " << c.g_ << ", " << c.b_ << ")";
    return os;
}
