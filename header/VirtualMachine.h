#pragma once

#include "RAM.h"
#include "CPU.h"
#include "OperatingSystem.h"
#include "PlatformThread.h"
#include <string>
#include <vector>

class VirtualMachine {
private:
    RAM* ram;
    CPU* cpu;
    OperatingSystem* os;
    std::vector<PlatformThread> threads;

public:
    VirtualMachine();
    explicit VirtualMachine(int core_count);
    ~VirtualMachine();

    int addProgram(const std::string& path);
    void load();
    void run();
};
