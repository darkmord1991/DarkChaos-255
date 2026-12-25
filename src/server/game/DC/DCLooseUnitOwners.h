#ifndef DC_LOOSE_UNIT_OWNERS_H
#define DC_LOOSE_UNIT_OWNERS_H

#include "ObjectGuid.h"
#include <array>
#include <atomic>

namespace DarkChaos
{
    // Remembers the players who got a unit that names them as its owner but is not in their m_Controlled list (a summon
    // that is no pet, guardian or totem, or a script that sets the owner). Without this, an empty list does not prove
    // that a player has no unit.
    // An entry stays until the server stops, also when the unit is gone or the player logs out. Two players can share a
    // bit. Both only make the answer "maybe" where "no" was possible.
    class LooseUnitOwners
    {
    public:
        static void Add(ObjectGuid player)
        {
            _bits[Word(player)].fetch_or(Bit(player), std::memory_order_relaxed);
        }

        static bool MayContain(ObjectGuid player)
        {
            return (_bits[Word(player)].load(std::memory_order_relaxed) & Bit(player)) != 0;
        }

    private:
        static constexpr uint32 WORDS = 16384; // 1,048,576 bits, 128 KB

        static uint32 Word(ObjectGuid player) { return uint32((player.GetCounter() / 64) % WORDS); }
        static uint64 Bit(ObjectGuid player) { return uint64(1) << (player.GetCounter() % 64); }

        static inline std::array<std::atomic<uint64>, WORDS> _bits{};
    };
}

#endif
