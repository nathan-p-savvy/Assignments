// FilterFactory.cpp — YOU finish the registry.

#include "FilterFactory.h"

#include "Blur.h"
#include "Brighten.h"
#include "FlipH.h"
#include "FlipV.h"
#include "Grayscale.h"
#include "Invert.h"
#include "Rotate.h"

#include <stdexcept>

const std::map<std::string, FilterFactory::Creator>& FilterFactory::registry() {
    // A function-local static is built the first time this line runs, then
    // reused on every later call. Each entry maps a name to a lambda.
    static const std::map<std::string, Creator> table = {
        {"blur",     [](const Operation&) { return std::make_unique<Blur>(); }},
        {"brighten", [](const Operation& op) { return std::make_unique<Brighten>(op.value); }},
         {"flipH",     [](const Operation&)    { return std::make_unique<FlipH>(); }},
        {"flipV",     [](const Operation&)    { return std::make_unique<FlipV>(); }},
        {"grayscale", [](const Operation&)    { return std::make_unique<Grayscale>(); }},
        {"invert",    [](const Operation&)    { return std::make_unique<Invert>(); }},
        {"rotate",    [](const Operation& op) { return std::make_unique<Rotate>(op.value); }},
    };
    return table;
}

std::unique_ptr<Filter> FilterFactory::create(const Operation& op) {
     const auto& table = registry();
    auto it = table.find(op.name);
    if (it == table.end()) {
        throw std::invalid_argument("no filter named '" + op.name + "'");
    }
    return it->second(op);
}

std::vector<std::string> FilterFactory::names() {
    std::vector<std::string> result;
    const auto& table = registry();
    result.reserve(table.size());
    for (const auto& [filterName, _] : table) {
        result.push_back(filterName);
    }
    return result;
}
