#pragma once

#include <stdexcept>
#include <string>

// Unlike assert(), checks remain active in Release builds.
inline void check(bool condition, const char *expression, int line) {
    if (!condition) {
        throw std::runtime_error("Line " + std::to_string(line) + ": " + expression);
    }
}

#define CHECK(expression) check(static_cast<bool>(expression), #expression, __LINE__)
