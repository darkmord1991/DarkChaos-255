/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU Affero General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Scarlet Monastery of Pandaria (map 1004): ids, the instance AI factory and the small helpers the files share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/ScarletMonastery/scarlet_monastery.h at 02665d9f). LoA is GPL-2.0-or-later; its
 * copyright holders are listed in its THANKS.md.
 * Normal mode only: the challenge mode, scenario and achievement parts of the source are not ported, and Hallow's End
 * stays in the old Scarlet Monastery (map 189). That dungeon and its scripts are not touched: the names here differ.
 *
 * DCPandariaSCM holds local equivalents of LoA-only core helpers, like DCPandariaSCH of the Scarlet Halls port.
 */

#ifndef DEF_SCARLET_MONASTERY_MOP_DC_H
#define DEF_SCARLET_MONASTERY_MOP_DC_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "DataMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Position.h"
#include "Random.h"
#include "WorldSession.h"
#include <list>
#include <vector>

namespace ScarletMonasteryMoP
{
#define SCMScriptName "instance_scarlet_monastery_mop"
constexpr char const* DataHeader = "SCM";

uint32 const EncounterCount = 4;                // Durand and Whitemane are one fight, but each has a state
uint32 const MapScarletMonastery = 1004;

enum SCMDataTypes
{
    // Encounters (instance_encounters 2385-2393 for the first three). Also the ObjectData types of the four.
    DATA_THALNOS                = 0,
    DATA_KORLOFF                = 1,
    DATA_WHITEMANE              = 2,
    DATA_DURAND                 = 3,

    // ObjectData; SetData opens (1) and closes (0) the door
    DATA_WHITEMANE_DOOR         = 10,
    DATA_CRUSADER_OUTRO         = 11,

    // SetGUID of the Hooded Crusader in Whitemane's room: the player who used the blades
    DATA_BLADES_USED            = 12
};

enum SCMActions
{
    // Whitemane
    ACTION_INTRO                = 1,            // Durand is down
    // Durand
    ACTION_REVIVE               = 2,
    ACTION_FALL                 = 3,            // she died while he lay there
    // Both: the other one gave up
    ACTION_RESET                = 4,
    // The Hooded Crusader at the entrance
    ACTION_ANNOUNCE             = 5
};

enum SCMCreatures
{
    NPC_THALNOS                 = 59789,
    NPC_FALLEN_CRUSADER         = 59884,
    NPC_EMPOWERING_SPIRIT       = 59893,
    NPC_EMPOWERED_ZOMBIE        = 59930,
    NPC_EVICTED_SOUL            = 59974,

    NPC_KORLOFF                 = 59223,
    NPC_SCORCHED_EARTH          = 59507,

    NPC_DURAND                  = 60040,
    NPC_WHITEMANE               = 2303977,      // MoP's 3977, which map 189 holds

    NPC_SCARLET_FANATIC         = 58555,
    NPC_SCARLET_PURIFIER        = 58569,
    NPC_SCARLET_ZEALOT          = 58590,
    NPC_SPIRIT_OF_REDEMPTION    = 58592,
    NPC_SCARLET_JUDICATOR       = 58605,
    NPC_SCARLET_INITIATE        = 58783,

    NPC_CRUSADER_INTRO          = 64838,
    NPC_CRUSADER_OUTRO          = 64842,
    NPC_BLADES_CREDIT           = 64835
};

enum SCMGameObjects
{
    GO_THALNOS_DOOR             = 211844,
    GO_KORLOFF_DOOR             = 210564,
    GO_WHITEMANE_DOOR           = 210563,
    GO_BLADE_UNQUENCHABLE       = 214293,
    GO_BLADE_PROVIDENCE         = 214294
};

enum SCMQuests
{
    QUEST_UNTO_DUST             = 31514
};

Position const ChapelPos = { 740.48f, 606.35f, 15.027f, 6.26f };        // where Whitemane comes to

template <class AI, class T>
inline AI* GetSCMAI(T* obj)
{
    return GetInstanceAI<AI>(obj, SCMScriptName);
}

#define RegisterSCMCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetSCMAI)
}

namespace DCPandariaSCM
{
// True for a playerbot: it does not click what it has to click.
inline bool IsBot(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

// The living players a creature may take for a target: in range, in sight and no game master.
inline std::vector<Player*> PlayersInSight(Creature* creature, float range)
{
    std::vector<Player*> players;
    for (auto const& ref : creature->GetMap()->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster() && creature->IsWithinDist(player, range)
                && creature->IsWithinLOSInMap(player))
                players.push_back(player);

    return players;
}

inline Player* NearestPlayer(Creature* creature, float range)
{
    Player* nearest = nullptr;
    for (Player* player : PlayersInSight(creature, range))
        if (!nearest || creature->GetExactDistSq(player) < creature->GetExactDistSq(nearest))
            nearest = player;

    return nearest;
}

// Turns the unit on the client and on the server at once; cones and front destinations read the server's angle.
inline void FaceNow(Unit* unit, WorldObject const* target)
{
    float const angle = Position::NormalizeOrientation(unit->GetAngle(target));
    unit->SetOrientation(angle);
    unit->SetFacingTo(angle);
}

// DoAction of a creature, if it is there and has its AI.
inline void SendAction(Creature* creature, int32 action)
{
    if (creature && creature->IsAlive() && creature->IsAIEnabled)
        creature->AI()->DoAction(action);
}

// Kills a creature the script ends, as the players' kill. The core pays loot, experience and credit only when players
// did half of its health in damage, and a blow the script takes back does not count there.
inline void KillForPlayers(Creature* creature)
{
    if (!creature->IsAlive())
        return;

    if (!creature->hasLootRecipient())
        if (Player* player = NearestPlayer(creature, 100.0f))
            creature->SetLootRecipient(player);

    creature->LowerPlayerDamageReq(creature->GetMaxHealth());

    // By a player's hand when there is one: the seasonal chest does not count a creature that kills itself
    Player* killer = creature->GetLootRecipient();
    if (killer && killer->IsInMap(creature))
        Unit::Kill(killer, creature);
    else
        creature->KillSelf();
}

// The mark of a creature that was raised once: nobody shall raise it again and again for its experience.
struct RaisedMark : public DataMap::Base { };
constexpr char const* RaisedMarkKey = "DCScarletMonasteryRaised";

// The corpses of the Scarlet Crusade around a priest, the nearest first.
inline std::vector<Creature*> CrusadeCorpses(Creature* priest, float range, std::size_t limit)
{
    std::list<Creature*> found;
    for (uint32 entry : { ScarletMonasteryMoP::NPC_SCARLET_FANATIC, ScarletMonasteryMoP::NPC_SCARLET_PURIFIER,
        ScarletMonasteryMoP::NPC_SCARLET_ZEALOT, ScarletMonasteryMoP::NPC_SCARLET_JUDICATOR,
        ScarletMonasteryMoP::NPC_SCARLET_INITIATE })
        priest->GetCreatureListWithEntryInGrid(found, entry, range);

    found.remove_if([priest](Creature* creature)
    {
        return creature->getDeathState() != DeathState::Corpse || creature->CustomData.Get<RaisedMark>(RaisedMarkKey)
            || !priest->IsWithinLOSInMap(creature);
    });
    found.sort([priest](Creature* left, Creature* right)
    {
        return priest->GetExactDistSq(left) < priest->GetExactDistSq(right);
    });

    std::vector<Creature*> corpses(found.begin(), found.end());
    if (corpses.size() > limit)
        corpses.resize(limit);

    return corpses;
}
}

#endif // DEF_SCARLET_MONASTERY_MOP_DC_H
