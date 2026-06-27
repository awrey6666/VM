#pragma once

#include "../Segment.h"
#include "../Variables.h"
#include <vector>

class StackSegment : public Segment {
private:
    std::vector<int> stack;
    Variables variables;

public:
    StackSegment();

    void push(int value);
    int pop();
    int topValue() const;
    void clear();

    Variables& getVariables();
    const Variables& getVariables() const;
    void loadVariables(const Variables& source);
};
