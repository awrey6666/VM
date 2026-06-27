#include "../header/analyzers/Lexer.h"



Lexer::Lexer() {}
std::vector<std::vector<std::string>> Lexer::tokenize(const std::string& source) {
    std::vector<std::vector<std::string>> allTokens;

    std::vector<std::string> tokens;
    std::string current;

    for (char c : source) {

        if (c == ' ' || c == ',' || c == '\t') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        }
        else if (c == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }

            if (!tokens.empty()) {
                allTokens.push_back(tokens);
                tokens.clear();
            }
        }
        else {
            current += c;
        }
    }

    if (!current.empty()) {
        tokens.push_back(current);
    }

    if (!tokens.empty()) {
        allTokens.push_back(tokens);
    }

    return allTokens;
}