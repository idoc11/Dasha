#include "Application.h"
#include <stdexcept>

int Application::run(const std::vector<double>& data, int mode) {
    if (!validator_.check(data)) {
        reporter_.report("data rejected by validator", 2);
        return 1;
    }
    try {
        double r = processor_.process(data, mode);
        reporter_.report(modeName(mode) + ": " + std::to_string(r), 0);
    } catch (const std::invalid_argument& e) {
        reporter_.report(e.what(), 1);
        return 2;
    }
    return 0;
}

std::string Application::modeName(int mode) const {
    return mode == 0 ? "sum of abs" : mode == 1 ? "sum of squares" : "first";
}
