#pragma once

#include "../Program.h"

#include "vector"
#include "string"
#include "iostream"

class SematicAnalyzer {
private:
    std::unordered_map<std::string, int> labels;
    Variables vars;
public:
    SematicAnalyzer();
    bool isNumber(const std::string& s);
    void analyze(std::vector<std::vector<std::string>>& tokens, Program& program);
};
