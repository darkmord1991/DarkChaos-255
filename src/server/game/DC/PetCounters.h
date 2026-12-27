#ifndef DC_PET_COUNTERS_H
#define DC_PET_COUNTERS_H

#include "Define.h"
#include <array>
#include <atomic>

namespace DarkChaos
{
    enum class PetCounter : uint8
    {
        ChaseGivenUp,       // found no way to its target and stopped its attack
        ChaseSecondTry,     // no way to the spot behind the target, but one to another spot around it
        ChaseExtraSearch,   // one more path search, to another spot around the target
        FollowLongWay,      // a path back to the owner of more than twice the direct distance
        PlacedAfterDrop,    // put beside its owner, who dropped off a ledge
        PlacedLeftBehind,   // put beside its owner: far off and not coming closer
        RemovedForDistance, // taken away because its owner was too far off
        Loaded,             // came back from the database: spells, talents and health are set
        LoadedSlowly,       // the same, more than one second after it appeared
        Max
    };

    // What happened to the pets of players and of bots since the server started, for the bots' status report. The
    // numbers only grow: a reader keeps the last ones it saw and shows the difference.
    // Every map thread counts here. All of these are rare, so the threads do not fight over the cache lines.
    class PetCounters
    {
    public:
        static constexpr uint32 SLOW_LOAD_MS = 1000;

        static void Count(PetCounter counter, bool bot)
        {
            _counts[bot][uint8(counter)].fetch_add(1, std::memory_order_relaxed);
        }

        static void CountLoad(uint32 loadMs, bool bot)
        {
            Count(PetCounter::Loaded, bot);
            if (loadMs > SLOW_LOAD_MS)
                Count(PetCounter::LoadedSlowly, bot);

            uint32 longest = _longestLoadMs[bot].load(std::memory_order_relaxed);
            while (loadMs > longest &&
                !_longestLoadMs[bot].compare_exchange_weak(longest, loadMs, std::memory_order_relaxed)) { }
        }

        static uint64 Get(PetCounter counter, bool bot)
        {
            return _counts[bot][uint8(counter)].load(std::memory_order_relaxed);
        }

        // The longest pet load since the last call.
        static uint32 TakeLongestLoadMs(bool bot)
        {
            return _longestLoadMs[bot].exchange(0, std::memory_order_relaxed);
        }

    private:
        static inline std::array<std::array<std::atomic<uint64>, uint8(PetCounter::Max)>, 2> _counts{};
        static inline std::array<std::atomic<uint32>, 2> _longestLoadMs{};
    };
}

#endif
