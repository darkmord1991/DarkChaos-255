#ifndef DC_STABLE_ROLL_H
#define DC_STABLE_ROLL_H

#include "Define.h"

namespace DarkChaos
{
    // A random number that is always the same for the same character and salt, so a bot keeps its looks and the traits
    // of its pets without a row in the database. splitmix64 finalizer: cheap, and it spreads neighbouring GUIDs (bots
    // are created in blocks) over the whole range.
    constexpr uint32 StableRoll(uint32 guid, uint32 salt)
    {
        uint64 h = uint64(guid) * 0x9E3779B97F4A7C15ull;
        h ^= uint64(salt) * 0xBF58476D1CE4E5B9ull;
        h ^= h >> 30;
        h *= 0xBF58476D1CE4E5B9ull;
        h ^= h >> 27;
        h *= 0x94D049BB133111EBull;
        h ^= h >> 31;
        return uint32(h & 0xFFFFFFFFull);
    }
}

#endif
