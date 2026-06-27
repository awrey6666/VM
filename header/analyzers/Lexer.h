#pragma once

#include "vector"
#include "string"


class Lexer {
public:
    Lexer();
    std::vector<std::vector<std::string>> tokenize(const std::string& line);
};