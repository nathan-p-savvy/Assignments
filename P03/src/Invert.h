#pragma once
#include "Filter.h"

// Creates a photographic negative by inverting every channel: c -> 255 - c.
class Invert : public Filter {
public:
    void apply(Grid& pixels) override;
    std::string name() const override;   // "invert"
};