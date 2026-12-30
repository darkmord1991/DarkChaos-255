/*
 * DarkChaos: release level cap (DC.LevelCap.Max).
 *
 * Pandaria opens in releases, each with a highest level: 206 (Jade Forest and the Valley of the Four Winds), then
 * 209, 215, 221, 228 and 230. MaxPlayerLevel stays 255: DC systems, the gameplay harness and the welcome addon read
 * it as the top of the game, and lowering it would change all of them. This gate drops experience instead:
 * - at or above the cap nothing is gained;
 * - below it a gain is clipped so that it ends at the cap. The rested bonus GiveXP adds to a kill after the hooks
 *   can leave a few points in the cap level's bar, never a level; Recruit-a-Friend's triple XP is clipped as well.
 *
 * Every experience source of the core and of DC (kills, quests, exploration, battlegrounds, professions) passes
 * OnPlayerGiveXP before GiveXP. GM commands that set a level or force experience are not limited, and neither is a
 * level that a quest or an item sets directly. Bots are limited like players.
 *
 * 0 (the default) turns the gate off; a value at or above MaxPlayerLevel is ignored. Read at startup and on
 * .reload config.
 */

#include "Chat.h"
#include "Config.h"
#include "Log.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "World.h"
#include "WorldConfig.h"
#include "WorldSession.h"

#include <algorithm>
#include <atomic>

namespace
{
    std::atomic<uint32> s_levelCap{ 0 };

    class dc_release_level_cap_world : public WorldScript
    {
    public:
        dc_release_level_cap_world() : WorldScript("dc_release_level_cap_world", { WORLDHOOK_ON_AFTER_CONFIG_LOAD }) { }

        void OnAfterConfigLoad(bool /*reload*/) override
        {
            uint32 cap = sConfigMgr->GetOption<uint32>("DC.LevelCap.Max", 0);
            uint32 const maxLevel = sWorld->getIntConfig(CONFIG_MAX_PLAYER_LEVEL);
            if (cap >= maxLevel)
            {
                LOG_ERROR("server.loading", "DC.LevelCap.Max = {} is not below MaxPlayerLevel {}: the release level "
                    "cap stays off.", cap, maxLevel);
                cap = 0;
            }

            if (cap)
                LOG_INFO("server.loading", ">> Release level cap: experience stops at level {}", cap);

            s_levelCap.store(cap, std::memory_order_relaxed);
        }
    };

    class dc_release_level_cap_player : public PlayerScript
    {
    public:
        dc_release_level_cap_player()
            : PlayerScript("dc_release_level_cap_player", { PLAYERHOOK_ON_GIVE_EXP, PLAYERHOOK_ON_LEVEL_CHANGED }) { }

        // Map thread. Reads only the player's own fields, its group and the XP table.
        void OnPlayerGiveXP(Player* player, uint32& amount, Unit* /*victim*/, uint8 /*xpSource*/) override
        {
            uint32 const cap = s_levelCap.load(std::memory_order_relaxed);
            if (!cap || !amount)
                return;

            uint32 const level = player->GetLevel();
            if (level >= cap)
            {
                amount = 0;
                return;
            }

            // The rest of this level, then every level up to the cap.
            uint32 const current = player->GetUInt32Value(PLAYER_XP);
            uint32 const next = player->GetUInt32Value(PLAYER_NEXT_LEVEL_XP);
            uint64 left = next > current ? next - current : 0;
            for (uint32 l = level + 1; l < cap; ++l)
                left += sObjectMgr->GetXPForLevel(uint8(l));

            // Recruit-a-Friend triples the amount inside GiveXP.
            if (player->GetsRecruitAFriendBonus(true))
                left = (left + 2) / 3;

            amount = uint32(std::min<uint64>(amount, left));
        }

        void OnPlayerLevelChanged(Player* player, uint8 /*oldLevel*/) override
        {
            uint32 const cap = s_levelCap.load(std::memory_order_relaxed);
            if (!cap || player->GetLevel() != cap)
                return;

            WorldSession* session = player->GetSession();
            if (!session || session->IsBot())
                return;

            ChatHandler(session).PSendSysMessage("|cff00ccff[Level cap]|r You have reached level {}, the highest level "
                "of this release. Experience resumes when the next part opens.", cap);
        }
    };
}

void AddSC_dc_release_level_cap()
{
    new dc_release_level_cap_world();
    new dc_release_level_cap_player();
}
