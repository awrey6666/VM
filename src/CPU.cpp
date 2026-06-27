#include "../header/CPU.h"

CPU::CPU(int core_count) {
    for (int i = 0; i < core_count; ++i) {
        cores.emplace_back(i);
    }
}

int CPU::coreCount() {
    return static_cast<int>(cores.size());
}

Core* CPU::getCore(int id) {
    if (id < 0 || id >= static_cast<int>(cores.size()))
        return nullptr;

    return &cores[id];
}

CPU::~CPU() = default;
