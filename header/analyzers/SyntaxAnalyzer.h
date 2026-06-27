#pragma once

#include "vector"
#include "string"


class SyntaxAnalyzer {
public:
    SyntaxAnalyzer();
    bool analyze(const std::vector<std::vector<std::string>>& tokens);
};