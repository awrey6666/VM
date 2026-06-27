#include "../../header/segments/StackSegment.h"

StackSegment::StackSegment() : Segment("stack") {}

void StackSegment::push(int value) {
    stack.push_back(value);
}

int StackSegment::pop() {
    if (stack.empty())
        return 0;

    int val = stack.back();
    stack.pop_back();
    return val;
}

int StackSegment::topValue() const {
    if (stack.empty())
        return 0;

    return stack.back();
}

void StackSegment::clear() {
    stack.clear();
    variables.clear();
}

Variables& StackSegment::getVariables() {
    return variables;
}

const Variables& StackSegment::getVariables() const {
    return variables;
}

void StackSegment::loadVariables(const Variables& source) {
    for (const auto& entry : source.getAll()) {
        variables.setVariable(entry.first, entry.second);
    }
}
