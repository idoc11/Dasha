#pragma once
#include <vector>

// Обработка набора значений в одном из трёх режимов.
class DataProcessor {
public:
    double process(const std::vector<double>& data, int mode);
};
