/*
 * Dark Chaos - small per-thread helpers for performance diagnostics
 *
 * Used by the per-map tick summary (DC.Perf.MapSummary.*) and the map
 * updater workers. Everything here is cheap enough to call once per map
 * tick; nothing is meant for per-object hot paths.
 */

#ifndef DC_THREAD_UTILS_H
#define DC_THREAD_UTILS_H

#include "Define.h"

namespace DarkChaos
{
    // CPU time the calling thread has used, in nanoseconds; 0 where the platform gives none.
    AC_COMMON_API uint64 GetThreadCpuTimeNs();

    // Names the calling thread for top -H, perf and debuggers. Linux keeps the first 15 characters.
    // No-op on Windows and other platforms without a portable call.
    AC_COMMON_API void SetCurrentThreadName(char const* name);

    // True when the machine mixes fast and slow cores (e.g. Zen 5 + Zen 5c), judged from the cores'
    // maximum clocks. Linux only; false elsewhere.
    AC_COMMON_API bool HasMixedCoreSpeeds();

    // Whether the calling thread runs on one of the fast cores right now. Always false when
    // HasMixedCoreSpeeds() is false.
    AC_COMMON_API bool IsOnFastCore();
}

#endif // DC_THREAD_UTILS_H
