/*
 * Dark Chaos - small per-thread helpers for performance diagnostics
 */

#include "dc_thread_utils.h"

#include <algorithm>
#include <cstring>
#include <string>

#ifdef _WIN32
#include <windows.h>
#else
#include <pthread.h>
#include <time.h>
#endif

#ifdef __linux__
#include <fstream>
#include <sched.h>
#include <thread>
#include <vector>
#endif

namespace
{
#ifdef __linux__
    // Fast/slow split from each core's maximum clock in sysfs. Cores within 10% of the highest
    // maximum count as fast. Built once; the core layout does not change while the server runs.
    struct CoreSpeedMap
    {
        std::vector<bool> Fast;
        bool Mixed = false;

        CoreSpeedMap()
        {
            unsigned const count = std::max(1u, std::thread::hardware_concurrency());
            std::vector<uint64> maxKhz(count, 0);
            uint64 highest = 0;
            uint64 lowest = UINT64_MAX;

            for (unsigned cpu = 0; cpu < count; ++cpu)
            {
                std::ifstream file("/sys/devices/system/cpu/cpu" + std::to_string(cpu) + "/cpufreq/cpuinfo_max_freq");
                uint64 khz = 0;
                if (!(file >> khz) || !khz)
                    return;

                maxKhz[cpu] = khz;
                highest = std::max(highest, khz);
                lowest = std::min(lowest, khz);
            }

            if (lowest * 10 >= highest * 9)
                return;

            Fast.resize(count);
            for (unsigned cpu = 0; cpu < count; ++cpu)
                Fast[cpu] = maxKhz[cpu] * 10 >= highest * 9;

            Mixed = true;
        }
    };

    CoreSpeedMap const& GetCoreSpeedMap()
    {
        static CoreSpeedMap const map;
        return map;
    }
#endif
}

uint64 DarkChaos::GetThreadCpuTimeNs()
{
#ifdef _WIN32
    FILETIME creation, exit, kernel, user;
    if (!GetThreadTimes(GetCurrentThread(), &creation, &exit, &kernel, &user))
        return 0;

    ULARGE_INTEGER k, u;
    k.LowPart = kernel.dwLowDateTime;
    k.HighPart = kernel.dwHighDateTime;
    u.LowPart = user.dwLowDateTime;
    u.HighPart = user.dwHighDateTime;
    return (k.QuadPart + u.QuadPart) * 100; // 100 ns units
#else
    timespec ts{};
    if (clock_gettime(CLOCK_THREAD_CPUTIME_ID, &ts) != 0)
        return 0;

    return uint64(ts.tv_sec) * 1000000000ull + uint64(ts.tv_nsec);
#endif
}

void DarkChaos::SetCurrentThreadName(char const* name)
{
#if defined(__linux__)
    char buffer[16];
    std::strncpy(buffer, name, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';
    pthread_setname_np(pthread_self(), buffer);
#elif defined(__APPLE__)
    pthread_setname_np(name);
#else
    (void)name;
#endif
}

bool DarkChaos::HasMixedCoreSpeeds()
{
#ifdef __linux__
    return GetCoreSpeedMap().Mixed;
#else
    return false;
#endif
}

bool DarkChaos::IsOnFastCore()
{
#ifdef __linux__
    CoreSpeedMap const& map = GetCoreSpeedMap();
    if (!map.Mixed)
        return false;

    int const cpu = sched_getcpu();
    return cpu >= 0 && std::size_t(cpu) < map.Fast.size() && map.Fast[cpu];
#else
    return false;
#endif
}
