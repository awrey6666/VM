#include "../header/Program.h"
#include "../header/RAM.h"
#include "../header/segments/CodeSegment.h"
#include "../header/analyzers/Lexer.h"
#include "../header/analyzers/SyntaxAnalyzer.h"
#include "../header/analyzers/SematicAnalyzer.h"
#include "../header/Parser.h"
#include <iostream>
#include <cctype>

namespace {

bool isNumber(const std::string& s) {
    if (s.empty()) return false;

    size_t start = (s[0] == '-') ? 1 : 0;
    for (size_t i = start; i < s.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(s[i])))
            return false;
    }

    return true;
}

} // namespace

Program::Program() = default;

void Program::setSourceCode(const std::string& code) {
    sourceCode = code;
}

std::unordered_map<std::string, int>& Program::getLabels() {
    return labels;
}

std::vector<Instruction>& Program::getInstructions() {
    return instructions;
}

const std::vector<Instruction>& Program::getInstructions() const {
    return instructions;
}

Variables& Program::getVariables() {
    return variables;
}

int Program::getRegister(const std::string& name) const {
    auto it = registers.find(name);
    if (it == registers.end())
        return 0;
    return it->second;
}

void Program::setRegister(const std::string& name, int value) {
    registers[name] = value;
}

int& Program::registerRef(const std::string& name) {
    return registers[name];
}

bool Program::hasRegister(const std::string& name) const {
    return registers.count(name) > 0;
}

void Program::pushStack(int value) {
    stack.push_back(value);
}

int Program::popStack() {
    if (stack.empty())
        return 0;

    int value = stack.back();
    stack.pop_back();
    return value;
}

bool Program::stackEmpty() const {
    return stack.empty();
}

std::vector<int>& Program::getStack() {
    return stack;
}

Instruction& Program::getCurrentInstruction() {
    if (ram) {
        CodeSegment* code = ram->getCodeSegment();
        return code->getInstruction(codeOffset + ip);
    }

    return instructions.at(ip);
}

bool Program::isFinished() const {
    return ip >= static_cast<int>(instructions.size());
}

void Program::compile() {
    labels.clear();
    variables.clear();

    Parser parser;
    sourceCode = parser.delete_probels(sourceCode);

    Lexer lexer;
    std::vector<std::vector<std::string>> tokens = lexer.tokenize(sourceCode);

    if (tokens.empty()) {
        std::cout << "No source code to compile." << std::endl;
        return;
    }

    std::vector<std::vector<std::string>> programTokens;
    for (const auto& line : tokens) {
        if (line.size() >= 3 && line[1] == "EQU") {
            int value = isNumber(line[2])
                ? std::stoi(line[2])
                : variables.getVariable(line[2]);
            variables.setVariable(line[0], value);
            continue;
        }

        programTokens.push_back(line);
    }

    Program parsed = parser.parse(programTokens);
    instructions = parsed.getInstructions();

    for (size_t i = 0; i < instructions.size(); ++i) {
        if (instructions[i].getOperation() == "label" &&
            !instructions[i].getArguments().empty()) {
            labels[instructions[i].getArguments()[0]] = static_cast<int>(i);
        }
    }

    for (const auto& instr : instructions) {
        std::cout << instr.getOperation() << " ";
        for (const auto& arg : instr.getArguments()) {
            std::cout << arg << " ";
        }
        std::cout << std::endl;
    }

    SyntaxAnalyzer syntaxAnalyzer;
    syntaxAnalyzer.analyze(programTokens);

    SematicAnalyzer sematicAnalyzer;
    sematicAnalyzer.analyze(programTokens, *this);
}
