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

#include <functional>
#include <memory>
#include <vector>

class PlatformThread {
public:
    PlatformThread() = default;

    template<typename Function>
    explicit PlatformThread(Function&& function) {
        start(std::function<void()>(std::forward<Function>(function)));
    }

    ~PlatformThread() {
        join();
    }

    PlatformThread(const PlatformThread&) = delete;
    PlatformThread& operator=(const PlatformThread&) = delete;

    PlatformThread(PlatformThread&& other) noexcept
        : handle(other.handle),
          id(other.id),
          task(std::move(other.task)) {
        other.handle = nullptr;
        other.id = 0;
    }

    PlatformThread& operator=(PlatformThread&& other) noexcept {
        if (this != &other) {
            join();
            handle = other.handle;
            id = other.id;
            task = std::move(other.task);
            other.handle = nullptr;
            other.id = 0;
        }
        return *this;
    }

    void start(std::function<void()> function);
    void join();
    bool joinable() const;

private:
#ifdef _WIN32
    HANDLE handle = nullptr;
    DWORD id = 0;
    std::shared_ptr<std::function<void()>> task;

    static DWORD WINAPI threadEntry(LPVOID param);
#endif
};

inline unsigned getHardwareConcurrency() {
#ifdef _WIN32
    SYSTEM_INFO info{};
    GetSystemInfo(&info);
    return info.dwNumberOfProcessors > 0 ? info.dwNumberOfProcessors : 1;
#else
    return 1;
#endif
}

inline void platformYield() {
#ifdef _WIN32
    SwitchToThread();
#endif
}

inline void platformSleepMs(unsigned ms) {
#ifdef _WIN32
    Sleep(ms);
#endif
}
