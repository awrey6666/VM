#include "../header/RAM.h"

RAM::RAM() {
    segments.push_back(new CodeSegment());
    segments.push_back(new StackSegment());
    segments.push_back(new DataSegment());
}

RAM::RAM(const Program& p) {
    memory.push_back(new Program(p));
    segments.push_back(new CodeSegment());
    segments.push_back(new StackSegment());
    segments.push_back(new DataSegment());
}

void RAM::addProgram(const Program& p) {
    memory.push_back(new Program(p));
}

RAM::~RAM() {
    for (Program* p : memory)
        delete p;

    for (Segment* s : segments)
        delete s;
}

Program* RAM::getProgram(int index) {
    if (index < 0 || index >= static_cast<int>(memory.size()))
        return nullptr;

    return memory[index];
}

std::vector<Program*>& RAM::getMemory() {
    return memory;
}

int RAM::getLastIndex() const {
    return memory.empty() ? -1 : static_cast<int>(memory.size()) - 1;
}

int RAM::getProgramCount() const {
    return static_cast<int>(memory.size());
}

Segment* RAM::getSegment(int index) {
    if (index < 0 || index >= static_cast<int>(segments.size()))
        return nullptr;

    return segments[index];
}

CodeSegment* RAM::getCodeSegment() {
    return static_cast<CodeSegment*>(segments[0]);
}

StackSegment* RAM::getStackSegment() {
    return static_cast<StackSegment*>(segments[1]);
}
