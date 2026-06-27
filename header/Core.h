#pragma once

#include <string>
#include "ALU.h"
#include "Program.h"
#include "Instruction.h"
#include "instructions.enums.h"

class Core {
private:
    int core_id;
    ALU alu;

    bool isNumber(const std::string& arg) const;
    int resolveOperand(const std::string& arg, Program* program) const;
    int resolveJumpTarget(const std::string& arg, Program* program) const;
    Instruction_ stringToEnum(const std::string& op) const;

public:
    explicit Core(int id);

    int getId() const;

    bool executeInstruction(Instruction& instr, Program* program);
    bool executeQuantum(Program* program, int quantum);
};
