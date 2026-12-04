// Kernel.cpp — YOU implement the functions marked TODO.

#include "Kernel.h"

#include <stdexcept>
#include <utility>

Kernel::Kernel(Matrix<double> weights) : weights_(std::move(weights)) {
   int r = weights_.rows();
    int c = weights_.cols();
    if (r != c || r < 3 || r % 2 == 0) {
        throw std::invalid_argument("Kernel weights must be square with an odd size >= 3");
    }
}

int Kernel::size() const { return weights_.rows(); }

double Kernel::operator()(int r, int c) const { return weights_(r, c); }

double Kernel::sum() const {
   double total = 0.0;
    for (double w : weights_) {
        total += w;
    }
    return total;
}

// ---- Named kernels. Values are in the README's kernel table. ----
//
// The initializer-list constructor makes these short:
//   return Kernel(Matrix<double>(3, 3, {0, 0, 0,
//                                       0, 1, 0,
//                                       0, 0, 0}));

Kernel Kernel::identity() {
    return Kernel(Matrix<double>(3, 3, {0, 0, 0,
                                        0, 1, 0,
                                        0, 0, 0}));   // provided as the example
}

Kernel Kernel::boxBlur() {
      return Kernel(Matrix<double>(3, 3, 1.0 / 9.0));
}

Kernel Kernel::gaussianBlur() {
    Matrix<double> m(3, 3, {1, 2, 1,
                            2, 4, 2,
                            1, 2, 1});
    m.forEach([](double& w) { w /= 16.0; });
    return Kernel(std::move(m));
}

Kernel Kernel::sharpen() {
   return Kernel(Matrix<double>(3, 3, { 0, -1,  0,
                                        -1,  5, -1,
                                         0, -1,  0}));
}

Kernel Kernel::edgeDetect() {
   return Kernel(Matrix<double>(3, 3, {-1, -1, -1,
                                        -1,  8, -1,
                                        -1, -1, -1}));
}

Kernel Kernel::emboss() {
    return Kernel(Matrix<double>(3, 3, {-2, -1, 0,
                                        -1,  1, 1,
                                         0,  1, 2}));
}

std::ostream& operator<<(std::ostream& os, const Kernel& k) {
      return os << k.weights_;
}
