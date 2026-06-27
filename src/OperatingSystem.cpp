#include "../header/OperatingSystem.h"
#include "../header/PlatformThread.h"

OperatingSystem::OperatingSystem() {
#ifdef _WIN32
    InitializeCriticalSection(&cs);
#endif
}

OperatingSystem::~OperatingSystem() {
#ifdef _WIN32
    DeleteCriticalSection(&cs);
#endif
}

void OperatingSystem::schedulerLoop() {
    while (!shutdown.load() && hasWork()) {
        platformSleepMs(1);
    }
}

void OperatingSystem::createProcess(Program* program) {
#ifdef _WIN32
    EnterCriticalSection(&cs);
    program->setPid(nextPid++);
    readyQueue.push(program);
    ++totalProcesses;
    LeaveCriticalSection(&cs);
#endif
}

void OperatingSystem::markFinished(Program* /*program*/) {
    finishedProcesses.fetch_add(1);
}

bool OperatingSystem::hasWork() const {
    return finishedProcesses.load() < totalProcesses;
}

void OperatingSystem::returnProgram(Program* program) {
#ifdef _WIN32
    EnterCriticalSection(&cs);
    readyQueue.push(program);
    LeaveCriticalSection(&cs);
#endif
}

Program* OperatingSystem::getNextProgram() {
#ifdef _WIN32
    while (!shutdown.load()) {
        EnterCriticalSection(&cs);

        if (!readyQueue.empty()) {
            Program* program = readyQueue.front();
            readyQueue.pop();
            LeaveCriticalSection(&cs);
            return program;
        }

        LeaveCriticalSection(&cs);

        if (finishedProcesses.load() >= totalProcesses)
            return nullptr;

        platformSleepMs(1);
    }
#endif

    return nullptr;
}

void OperatingSystem::requestShutdown() {
    shutdown.store(true);
}
