// Tests.cpp — unit tests for Matrix, Color, Kernel, and Pipeline.
//
// The tests marked PROVIDED are written for you; they fail until your
// code is right, so use them as a checklist. Then write your own in the
// YOUR TESTS section (see the README for how many and what kind).
//
//   ./build/imgtool --test

#include "Tests.h"

#include "Color.h"
#include "FilterFactory.h"
#include "Kernel.h"
#include "Matrix.h"
#include "Pipeline.h"
#include "Test.h"
#include "Rotate.h"

#include <stdexcept>
#include <string>

namespace {

void provided(TestReport& t) {
    // ---- Matrix<int> ----
    Matrix<int> m(2, 3, {1, 2, 3,
                         4, 5, 6});
    t.check("Matrix rows", m.rows(), 2);
    t.check("Matrix cols", m.cols(), 3);
    t.check("Matrix at(1, 2)", m.at(1, 2), 6);
    t.checkThrows<std::out_of_range>("Matrix at(2, 0) throws", [&] { m.at(2, 0); });
    t.checkThrows<std::invalid_argument>("Matrix wrong value count throws",
                                         [] { Matrix<int>(2, 2, {1, 2, 3}); });

    Matrix<int> doubled = m;
    doubled.forEach([](int& x) { x *= 2; });
    t.check("Matrix forEach doubles", doubled, Matrix<int>(2, 3, {2, 4, 6, 8, 10, 12}));

    // ---- Color ----
    t.check("Color clamps in constructor", Color(300, -5, 128), Color(255, 0, 128));
    t.check("Color + int clamps", Color(250, 10, 0) + 10, Color(255, 20, 10));
    t.check("Color * 0.5", Color(200, 100, 51) * 0.5, Color(100, 50, 26));
    t.check("Color fromHex", Color::fromHex("#ff8000"), Color(255, 128, 0));
    t.checkThrows<std::invalid_argument>("Color fromHex bad input throws",
                                         [] { Color::fromHex("#ff80"); });
    t.check("Color operator[] green", Color(1, 2, 3)[1], 2);

    // ---- Kernel ----
    t.checkNear("sharpen sums to 1", Kernel::sharpen().sum(), 1.0);
    t.checkNear("edgeDetect sums to 0", Kernel::edgeDetect().sum(), 0.0);
    t.checkThrows<std::invalid_argument>("2x2 kernel throws",
                                         [] { Kernel(Matrix<double>(2, 2)); });

    // ---- Pipeline (Composite) ----
    auto inner = std::make_unique<Pipeline>("inner");
    inner->add(FilterFactory::create({"invert", 0}));
    Pipeline outer("outer");
    outer.add(FilterFactory::create({"brighten", 10}));
    outer.add(std::move(inner));
    t.check("nested pipeline name", outer.name(),
            std::string("outer[brighten(10) -> inner[invert]]"));

    Grid g(1, 1, Color(0, 0, 0));
    outer.apply(g);   // brighten 10 -> (10,10,10), invert -> (245,245,245)
    t.check("nested pipeline applies in order", g(0, 0), Color(245, 245, 245));
}

void yours(TestReport& t) {
      Matrix<double> emptyMat;
    t.check("empty Matrix is empty", emptyMat.empty(), true);
    t.checkThrows<std::out_of_range>("empty Matrix at(0, 0) throws",
                                     [&] { emptyMat.at(0, 0); });

    Matrix<double> dm(2, 2, {1.5, 2.5, 3.5, 4.5});
    t.check("non-empty Matrix is not empty", dm.empty(), false);
    t.checkThrows<std::out_of_range>("Matrix negative row throws",
                                     [&] { dm.at(-1, 0); });
    t.checkThrows<std::out_of_range>("Matrix negative col throws",
                                     [&] { dm.at(0, -1); });

    std::ostringstream matOut;
    matOut << Matrix<int>(2, 2, {1, 2, 3, 4});
    t.check("Matrix operator<< format", matOut.str(), std::string("[1, 2]\n[3, 4]"));

    Matrix<Color> cm(1, 2, {Color(10, 20, 30), Color(40, 50, 60)});
    t.check("Matrix<Color> element access", cm.at(0, 1), Color(40, 50, 60));

    // ---- Every Color operator, clamping at both ends, and bad fromHex ----
    t.check("Color::gray", Color::gray(120), Color(120, 120, 120));
    t.check("Color::gray clamps high", Color::gray(300), Color(255, 255, 255));
    t.check("Color::fromHex without #", Color::fromHex("00ff80"), Color(0, 255, 128));
    t.checkThrows<std::invalid_argument>("Color::fromHex non-hex throws",
                                         [] { Color::fromHex("#zzzzzz"); });
    t.checkThrows<std::out_of_range>("Color operator[] out of range throws",
                                     [] { (void)Color(1, 2, 3)[3]; });
    t.check("Color luminance rounds exact gray", Color::gray(254).luminance(), 254);

    t.check("Color + Color clamps high",
            Color(200, 100, 50) + Color(100, 200, 25), Color(255, 255, 75));
    t.check("Color - Color clamps low",
            Color(20, 100, 50) - Color(50, 40, 80), Color(0, 60, 0));
    t.check("Color + negative int clamps low",
            Color(10, 20, 30) + (-25), Color(0, 0, 5));
    t.check("double * Color friend operator",
            2.0 * Color(100, 150, 50), Color(200, 255, 100));
    t.check("Color != operator", Color(1, 2, 3) != Color(1, 2, 4), true);

    std::ostringstream colOut;
    colOut << Color(255, 128, 0);
    t.check("Color operator<< format", colOut.str(), std::string("rgb(255, 128, 0)"));

    // ---- Kernel sums ----
    t.checkNear("boxBlur sums to 1", Kernel::boxBlur().sum(), 1.0);
    t.checkNear("gaussianBlur sums to 1", Kernel::gaussianBlur().sum(), 1.0);
    t.checkNear("emboss sums to 1", Kernel::emboss().sum(), 1.0);

    // ---- Filters & presets on hand-built tiny Grids ----
    Grid small(2, 3, {
        Color(10, 0, 0), Color(20, 0, 0), Color(30, 0, 0),
        Color(40, 0, 0), Color(50, 0, 0), Color(60, 0, 0)
    });

    Rotate(90).apply(small);
    t.check("Rotate 90 swaps rows and cols", small.rows() == 3 && small.cols() == 2, true);
    t.check("Rotate 90 top-left pixel", small(0, 0), Color(40, 0, 0));
    t.check("Rotate 90 bottom-right pixel", small(2, 1), Color(30, 0, 0));

    auto vividFilter = FilterFactory::create({"vivid", 0});
    t.check("vivid preset composite name", vividFilter->name(),
            std::string("vivid[gaussian -> sharpen -> brighten(20)]"));
}

}  // namespace

bool runAllTests() {
    TestReport t;
    provided(t);
    yours(t);
    return t.summary();
}
