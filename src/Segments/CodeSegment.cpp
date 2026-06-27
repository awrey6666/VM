#include "../../header/segments/CodeSegment.h"

CodeSegment::CodeSegment() : Segment("code") {}

void CodeSegment::setCode(const std::vector<Instruction>& newCode) {
    code = newCode;
}

void CodeSegment::addInstruction(const Instruction& instr) {
    code.push_back(instr);
}

void CodeSegment::clear() {
    code.clear();
}

int CodeSegment::size() const {
    return static_cast<int>(code.size());
}

Instruction& CodeSegment::getInstruction(int index) {
    return code.at(index);
}

const Instruction& CodeSegment::getInstruction(int index) const {
    return code.at(index);
}

const std::vector<Instruction>& CodeSegment::getCode() const {
    return code;
}
