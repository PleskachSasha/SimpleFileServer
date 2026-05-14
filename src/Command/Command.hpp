#pragma once
#include <cstdint>

enum class Command : uint8_t {
    unknown,
    inform,
    copy,
    read,
    exit
};