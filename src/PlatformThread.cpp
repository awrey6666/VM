#include "../header/PlatformThread.h"

#ifdef _WIN32

DWORD WINAPI PlatformThread::threadEntry(LPVOID param) {
    auto* taskPtr = static_cast<std::shared_ptr<std::function<void()>>*>(param);
    if (taskPtr && *taskPtr && (**taskPtr))
        (**taskPtr)();
    return 0;
}

void PlatformThread::start(std::function<void()> function) {
    join();
    task = std::make_shared<std::function<void()>>(std::move(function));
    handle = CreateThread(nullptr, 0, threadEntry, &task, 0, &id);
}

void PlatformThread::join() {
    if (!joinable())
        return;

    WaitForSingleObject(handle, INFINITE);
    CloseHandle(handle);
    handle = nullptr;
    id = 0;
    task.reset();
}

bool PlatformThread::joinable() const {
    return handle != nullptr;
}

#endif
