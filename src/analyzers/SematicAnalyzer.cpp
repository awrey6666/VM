#include "../header/analyzers/SematicAnalyzer.h"
#include "../header/Program.h"
#include <iostream>

SematicAnalyzer::SematicAnalyzer() = default;

bool SematicAnalyzer::isNumber(const std::string& s) {
    if (s.empty()) return false;

    size_t start = (s[0] == '-') ? 1 : 0;
    for (size_t i = start; i < s.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(s[i])))
            return false;
    }

    return true;
}

void SematicAnalyzer::analyze(std::vector<std::vector<std::string>>& tokens, Program& program) {
    auto& labels = program.getLabels();

    for (size_t i = 0; i < tokens.size(); ++i) {
        if (tokens[i].empty())
            continue;

        if (tokens[i].size() >= 2 && tokens[i][1] == "EQU")
            continue;

        const std::string& op = tokens[i][0];

        if (op == "label")
            continue;

        if (op == "jmp" || op == "je" || op == "jne" ||
            op == "jg" || op == "jge" || op == "jl" || op == "jle") {
            if (tokens[i].size() < 2)
                continue;

            const std::string& label = tokens[i][1];
            if (labels.find(label) == labels.end()) {
                std::cout << "label " << label
                          << " not found in line: " << i << std::endl;
            }
        }
    }
}
