#pragma once

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include <queue>
#include <atomic>

#include "Program.h"

class OperatingSystem {
private:
    std::queue<Program*> readyQueue;

#ifdef _WIN32
    CRITICAL_SECTION cs{};
#endif

    int nextPid = 1;
    int totalProcesses = 0;
    std::atomic<int> finishedProcesses{0};
    std::atomic<bool> shutdown{false};

public:
    OperatingSystem();
    ~OperatingSystem();

    void createProcess(Program* program);

    Program* getNextProgram();
    void returnProgram(Program* program);
    void markFinished(Program* program);

    void schedulerLoop();
    bool hasWork() const;
    void requestShutdown();
};
