#pragma once

#include <vector>
#include <memory>
#include <thread>
#include <mutex>

#include "Core.h"
#include "RAM.h"
#include "OperatingSystem.h"

class CPU {
private:
    std::vector<Core> cores;
public:
    CPU(int core_count);

    ~CPU();

    int coreCount();
    Core* getCore(int id);
};