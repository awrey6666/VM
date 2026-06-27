#pragma once

#include "../Segment.h"
#include "../Instruction.h"
#include <vector>

class CodeSegment : public Segment {
private:
    std::vector<Instruction> code;

public:
    CodeSegment();

    void setCode(const std::vector<Instruction>& newCode);
    void addInstruction(const Instruction& instr);
    void clear();

    int size() const;
    Instruction& getInstruction(int index);
    const Instruction& getInstruction(int index) const;
    const std::vector<Instruction>& getCode() const;
};
