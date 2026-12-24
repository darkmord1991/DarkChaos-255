/*
 * DCQuestPhaseElsewhere.h
 *
 * The quest phase bits a player's quests have earned on this map, but that hold only in areas the player is not in
 * right now (world.dc_quest_phase, column `areas`). The player does not see those spawns from here, and will once
 * they get there.
 *
 * Playerbots need this: they choose where to go from the spawns they would see there. The quest phase layer belongs to
 * the scripts (src/server/scripts/DC/CrossSystem/QuestPhaseLayer.cpp), which a module cannot include, so the value is
 * kept on the player in a type both know. Only the player's own map thread writes and reads it.
 */

#ifndef DC_QUEST_PHASE_ELSEWHERE_H
#define DC_QUEST_PHASE_ELSEWHERE_H

#include "DataMap.h"
#include "Define.h"
#include "Player.h"

namespace DarkChaos
{
    struct QuestPhaseElsewhere : public DataMap::Base
    {
        uint32 mapId = 0;
        uint32 bits = 0;
    };

    inline constexpr char const* QUEST_PHASE_ELSEWHERE_KEY = "dc_quest_phase_elsewhere";

    inline uint32 GetQuestPhaseElsewhere(Player const* player)
    {
        QuestPhaseElsewhere const* elsewhere =
            player->CustomData.Get<QuestPhaseElsewhere>(QUEST_PHASE_ELSEWHERE_KEY);
        return elsewhere && elsewhere->mapId == player->GetMapId() ? elsewhere->bits : 0;
    }

    inline void SetQuestPhaseElsewhere(Player* player, uint32 bits)
    {
        if (!bits)
        {
            player->CustomData.Erase(QUEST_PHASE_ELSEWHERE_KEY);
            return;
        }

        QuestPhaseElsewhere* elsewhere =
            player->CustomData.GetDefault<QuestPhaseElsewhere>(QUEST_PHASE_ELSEWHERE_KEY);
        elsewhere->mapId = player->GetMapId();
        elsewhere->bits = bits;
    }
}

#endif
