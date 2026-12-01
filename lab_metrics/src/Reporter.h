#pragma once
#include <string>

// Вывод сообщений с уровнем важности.
class Reporter {
public:
    void report(const std::string& msg, int level);
};
