#pragma once

#include "Variables.h"
#include "Instruction.h"
#include <unordered_map>
#include <string>
#include <vector>

class RAM;

class Program {
private:
    int pid = 0;
    int ip = 0;
    int codeOffset = 0;
    std::vector<Instruction> instructions;
    std::unordered_map<std::string, int> registers;
    std::vector<int> stack;
    std::string sourceCode;
    std::unordered_map<std::string, int> labels;
    Variables variables;
    RAM* ram = nullptr;

public:
    Program();

    void setSourceCode(const std::string& code);
    std::string getSourceCode() const { return sourceCode; }

    void compile();

    int getPid() const { return pid; }
    void setPid(int value) { pid = value; }

    int getIp() const { return ip; }
    void setIp(int value) { ip = value; }

    int getCodeOffset() const { return codeOffset; }
    void setCodeOffset(int value) { codeOffset = value; }

    void setRam(RAM* memory) { ram = memory; }
    RAM* getRam() const { return ram; }

    std::vector<Instruction>& getInstructions();
    const std::vector<Instruction>& getInstructions() const;
    std::unordered_map<std::string, int>& getLabels();
    Variables& getVariables();

    int getRegister(const std::string& name) const;
    void setRegister(const std::string& name, int value);
    int& registerRef(const std::string& name);
    bool hasRegister(const std::string& name) const;

    void pushStack(int value);
    int popStack();
    bool stackEmpty() const;
    std::vector<int>& getStack();

    Instruction& getCurrentInstruction();
    bool isFinished() const;
};
