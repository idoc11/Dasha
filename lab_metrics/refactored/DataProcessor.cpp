// Версия после рефакторинга: ветвление по режиму заменено таблицей
// функций, каждый режим вынесен в отдельную функцию.
#include "DataProcessor.h"
#include <cmath>
#include <stdexcept>

namespace {

double sumOfAbs(const std::vector<double>& data) {
    double result = 0.0;
    for (double v : data) result += std::fabs(v);
    return result;
}

double sumOfSquares(const std::vector<double>& data) {
    double result = 0.0;
    for (double v : data) result += v * v;
    return result;
}

double firstValue(const std::vector<double>& data) {
    return data[0];
}

using Mode = double (*)(const std::vector<double>&);
const Mode kModes[] = {sumOfAbs, sumOfSquares};

}  // namespace

double DataProcessor::process(const std::vector<double>& data, int mode) {
    if (data.empty()) throw std::invalid_argument("empty data");
    bool known = mode >= 0 && mode < 2;
    return known ? kModes[mode](data) : firstValue(data);
}
