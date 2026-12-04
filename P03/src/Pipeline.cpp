// Pipeline.cpp — YOU implement these four functions.

#include "Pipeline.h"

#include <iostream>
#include <utility>   // std::move

void Pipeline::add(std::unique_ptr<Filter> f) {
    if (!f) {
        return;
    }
    filters_.push_back(std::move(f));
}

void Pipeline::run(Grid& pixels) const {
    for (const auto& f : filters_) {
        f->apply(pixels);
    }
}

void Pipeline::printSteps() const {
    std::cout << "FILTERS : ";
    if (filters_.empty()) {
        std::cout << "(none)\n";
        return;
    }
    
    for (size_t i = 0; i < filters_.size(); ++i) {
        if (i > 0) {
            std::cout << " -> ";
        }
        std::cout << filters_[i]->name();
    }
    std::cout << "\n";
}

int Pipeline::size() const {
     return static_cast<int>(filters_.size());
}
