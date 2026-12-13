#pragma once 
#include <string>
#include <cstdint>

struct SourceLocation {
    static std::string filename;
    static uint32_t line;
    static uint32_t column;
};

SourceLocation& spos;