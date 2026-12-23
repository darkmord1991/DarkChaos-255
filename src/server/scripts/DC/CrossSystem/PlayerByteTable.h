/*
 * DarkChaos: one byte per character, for hooks that run for every player on every update.
 *
 * With 5,000 bots such a hook runs more than 100,000 times a second. A lock and a hash map per call, or a first look
 * at the session of each player, cost more than the work itself. Low guids are close together, so the bytes of all
 * online characters fit in a few hundred cache lines and stay in the cache.
 *
 * A byte is 0 until it is set. Pages are made on first use and stay until the server stops. Only the thread that
 * updates a character (its map thread, or the world thread at login and logout) may use the byte of that character.
 */

#ifndef DC_PLAYER_BYTE_TABLE_H
#define DC_PLAYER_BYTE_TABLE_H

#include "Define.h"

#include <array>
#include <atomic>

namespace DarkChaos
{
    class PlayerByteTable
    {
    public:
        PlayerByteTable() = default;
        PlayerByteTable(PlayerByteTable const&) = delete;
        PlayerByteTable& operator=(PlayerByteTable const&) = delete;

        ~PlayerByteTable()
        {
            for (std::atomic<Page*>& page : _pages)
                delete page.load(std::memory_order_relaxed);
        }

        std::atomic<uint8>& At(uint32 lowGuid)
        {
            std::atomic<Page*>& slot = _pages[lowGuid / BYTES_PER_PAGE];
            Page* page = slot.load(std::memory_order_acquire);
            if (!page)
                page = MakePage(slot);

            return (*page)[lowGuid % BYTES_PER_PAGE];
        }

    private:
        static constexpr uint32 BYTES_PER_PAGE = 1 << 16;
        static constexpr uint32 PAGES = 1 << 16; // enough for all 32-bit guids
        using Page = std::array<std::atomic<uint8>, BYTES_PER_PAGE>;

        static Page* MakePage(std::atomic<Page*>& slot)
        {
            Page* fresh = new Page();
            Page* existing = nullptr;
            if (slot.compare_exchange_strong(existing, fresh, std::memory_order_acq_rel, std::memory_order_acquire))
                return fresh;

            // another map thread made the page first
            delete fresh;
            return existing;
        }

        std::array<std::atomic<Page*>, PAGES> _pages{};
    };
}

#endif // DC_PLAYER_BYTE_TABLE_H
