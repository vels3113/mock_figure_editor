#pragma once

#include <string>

typedef unsigned int Tool_t;

struct Button {
    std::string label;
    Tool_t tool;
    bool is_default;
};