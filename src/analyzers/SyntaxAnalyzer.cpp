#include "../header/analyzers/SyntaxAnalyzer.h"
#include "vector"
#include "string"
#include "iostream"

SyntaxAnalyzer::SyntaxAnalyzer() {}
bool SyntaxAnalyzer::analyze(const std::vector<std::vector<std::string>>& tokens) {
    if (tokens.empty()) return false;
    
    // mov, add, sub, mul, div, mod, inc, dec, and, or, xor, not, cmp, jmp, je, jne, jg, jge, jl, jle, call (print, scan), label


    for(int i = 0; i < tokens.size(); i++) {
        if(tokens[i].empty()) continue;
        std::string op = tokens[i][0];
        if(tokens[i][1] == "EQU"){
            if(tokens[i].size() != 3){
                std::cout << "Syntax error in line : " << i << std::endl;
            }
            continue;
        }
        if(op == "mov" || op == "add" || op == "sub" ||
            op == "mul" || op == "div" || op == "mod" ||
            op == "and" || op == "or"  || op == "xor" ||
            op == "cmp") {
            if(tokens[i].size() != 3) {
                std::cout << "Syntax error in line: " << i << std::endl;
                continue;
            }
        }
        else if(op == "inc" || op == "dec" || op == "not" ||
                op == "print" || op == "jmp" || op == "je" ||
                op == "jne" || op == "jl" || op == "jle" ||
                op == "jg" || op == "jge" || op == "label") {
            if(tokens[i].size() != 2) {
                std::cout << "Syntax error in line: " << i << std::endl;
                continue;
            }
        }
        else {
            std::cout << "Syntax error in line: " << i  << std::endl;
            continue;
        }
    }

    return false;
}