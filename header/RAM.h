#pragma once

#include <vector>

#include "Program.h"
#include "Segment.h"
#include "segments/CodeSegment.h"
#include "segments/StackSegment.h"
#include "segments/DataSegment.h"

class RAM {
private:
    std::vector<Program*> memory;
    std::vector<Segment*> segments;

public:
    RAM();
    RAM(const Program& program);
    ~RAM();

    void addProgram(const Program& program);

    Program* getProgram(int index);
    std::vector<Program*>& getMemory();

    int getLastIndex() const;
    int getProgramCount() const;

    Segment* getSegment(int index);
    CodeSegment* getCodeSegment();
    StackSegment* getStackSegment();
};
