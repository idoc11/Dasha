#pragma once
#include "DataProcessor.h"
#include "Reporter.h"
#include "Validator.h"
#include <string>
#include <vector>

// Связывает проверку, обработку и вывод результата.
class Application {
public:
    int run(const std::vector<double>& data, int mode);

private:
    std::string modeName(int mode) const;

    Validator validator_;
    DataProcessor processor_;
    Reporter reporter_;
};
