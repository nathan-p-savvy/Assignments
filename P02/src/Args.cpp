// Args.cpp — YOU implement Args::parse and Args::print.
//
// The full spec (every option, every error message, the print format)
// is in the README. Read it first.

#include "Args.h"
#include "Console.h"   // printError, printUsage

#include <cstdlib>     // std::exit
#include <iostream>
#include <string>
#include <vector>

// -----------------------------------------------------------------------
// Helper functions. Put them in this unnamed namespace so they are
// private to this file (no other .cpp can see or collide with them).
//
// Suggested helpers (signatures are in the README's hints section):
//   isImageFile, fail, splitEq, looksLikeOption, takeValue, toInt
// -----------------------------------------------------------------------
namespace {

// Prints a colored error and the usage line, then exits.
// [[noreturn]] tells the compiler this function never returns.
[[noreturn]] void fail(const std::string& msg) {
    printError(msg);
    printUsage();
    std::exit(1);
}

bool isImageFile(const std::string& filename) {
    auto dot = filename.find_last_of('.');
    if (dot == std::string::npos)
        return false;

    std::string ext = filename.substr(dot);
    for (char& c : ext) {
        if (c >= 'A' && c <= 'Z')
            c = static_cast<char>(c - 'A' + 'a');
    }

    return ext == ".png" || ext == ".jpg" || ext == ".jpeg" || ext == ".bmp";
}

std::pair<std::string, std::string> splitEq(const std::string& token) {
    auto eq = token.find('=');
    if (eq == std::string::npos)
        return {token, ""};
    return {token.substr(0, eq), token.substr(eq + 1)};
}

bool looksLikeOption(const std::string& s) {
    if (s.size() < 2 || s[0] != '-')
        return false;
    if (s[1] == '-')
        return true;
    return !(s[1] >= '0' && s[1] <= '9');
}

std::string takeValue(const std::string& flag,
                      bool hasEq,
                      const std::string& inlineValue,
                      const std::vector<std::string>& tokens,
                      std::size_t& index) {
    if (hasEq) {
        if (inlineValue.empty())
            fail("'" + flag + "' requires an integer value");
        return inlineValue;
    }

    if (index + 1 >= tokens.size())
        fail("'" + flag + "' requires an integer value");

    const std::string& next = tokens[index + 1];
    if (looksLikeOption(next))
        fail("'" + flag + "' expected a value but got option '" + next + "'");

    ++index;
    return next;
}

int toInt(const std::string& flag, const std::string& text) {
    std::size_t used = 0;
    int val = 0;
    try {
        val = std::stoi(text, &used);
    } catch (...) {
        fail("invalid integer for '" + flag + "': '" + text + "'");
    }

    if (used != text.size())
        fail("invalid integer for '" + flag + "': '" + text + "'");

    return val;
}

}  // namespace

// -----------------------------------------------------------------------
// Args::parse
//
// Strategy:
//   1. Copy argv[1..argc-1] into a vector<string> (a queue of tokens).
//   2. Take the two required positional args off the front; validate them.
//   3. Loop over what's left, matching flags and valued options.
//      Append an Operation for each one to args.order as you go:
//        args.order.push_back({"grayscale", 0});
//        args.order.push_back({"brighten", n});
//   4. On any error, call fail(...) with a specific message.
// -----------------------------------------------------------------------
Args Args::parse(int argc, char* argv[]) {
    Args args;

    // Step 1 — this vector constructor copies a range of char* into strings
    std::vector<std::string> tokens(argv + 1, argv + argc);

    if (tokens.empty())
        fail("input and output files are required");
    if (tokens.size() < 2)
        fail("output file is required");

    args.input = tokens[0];
    args.output = tokens[1];

    if (!isImageFile(args.input))
        fail("input must be an image file (.png, .jpg, .jpeg, .bmp): '" + args.input + "'");
    if (!isImageFile(args.output))
        fail("output must be an image file (.png, .jpg, .jpeg, .bmp): '" + args.output + "'");

    for (std::size_t i = 2; i < tokens.size(); ++i) {
        const std::string& raw = tokens[i];
        bool hasEq = (raw.find('=') != std::string::npos);
        auto [flag, inlineVal] = splitEq(raw);

        if (flag == "--grayscale" || flag == "-g") {
            if (hasEq)
                fail("option '" + flag + "' does not take a value");
            args.order.push_back({"grayscale", 0});
        } else if (flag == "--blur" || flag == "-l") {
            if (hasEq)
                fail("option '" + flag + "' does not take a value");
            args.order.push_back({"blur", 0});
        } else if (flag == "--flipH" || flag == "-h") {
            if (hasEq)
                fail("option '" + flag + "' does not take a value");
            args.order.push_back({"flipH", 0});
        } else if (flag == "--flipV" || flag == "-v") {
            if (hasEq)
                fail("option '" + flag + "' does not take a value");
            args.order.push_back({"flipV", 0});
        } else if (flag == "--open") {
            if (hasEq)
                fail("option '" + flag + "' does not take a value");
            args.open = true;
        } else if (flag == "--brighten" || flag == "-b") {
            std::string valStr = takeValue(flag, hasEq, inlineVal, tokens, i);
            int n = toInt(flag, valStr);
            if (n < -255 || n > 255)
                fail("'" + flag + "' must be in [-255, 255]");
            args.order.push_back({"brighten", n});
        } else if (flag == "--rotate" || flag == "-r") {
            std::string valStr = takeValue(flag, hasEq, inlineVal, tokens, i);
            int n = toInt(flag, valStr);
            if (n != 0 && n != 90 && n != 180 && n != 270)
                fail("'" + flag + "' must be one of {0, 90, 180, 270}");
            args.order.push_back({"rotate", n});
        } else {
            fail("unknown option '" + raw + "'");
        }
    }

    return args;
}

// -----------------------------------------------------------------------
// Args::print — see the README for the exact format.
// -----------------------------------------------------------------------
void Args::print() const {
    std::cout << "INPUT   : " << input << "\n";
    std::cout << "OUTPUT  : " << output << "\n";
     std::cout << "ORDER   :";
    for (const auto& op : order) {
        std::cout << " " << op.label();
    }
    std::cout << "\n";
}