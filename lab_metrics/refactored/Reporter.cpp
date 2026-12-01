// Версия после рефакторинга: switch заменён таблицей уровней.
#include "Reporter.h"
#include <iostream>

namespace {

struct Level {
    const char* prefix;
    std::ostream* out;
};

const Level kLevels[] = {
    {"[INFO] ", &std::cout},
    {"[WARN] ", &std::cerr},
    {"[ERROR] ", &std::cerr},
};

}  // namespace

void Reporter::report(const std::string& msg, int level) {
    Level l = {"", &std::cout};
    if (level >= 0 && level < 3) l = kLevels[level];
    *l.out << l.prefix << msg << std::endl;
}
