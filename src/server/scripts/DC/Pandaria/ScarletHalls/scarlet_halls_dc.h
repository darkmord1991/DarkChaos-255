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
 * Scarlet Halls (map 1001): ids, the instance AI factory and the small helpers the five files share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/EasternKingdoms/ScarletHalls/scarlet_halls.h at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 * Normal mode only: the challenge mode, scenario and achievement parts of the source are not ported.
 *
 * DCPandariaSCH holds local equivalents of LoA-only core helpers, like DCPandariaNZT of the Siege of Niuzao Temple
 * port.
 */

#ifndef DEF_SCARLET_HALLS_DC_H
#define DEF_SCARLET_HALLS_DC_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInitArgs.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "Position.h"
#include "Random.h"
#include "WorldSession.h"
#include <vector>

namespace ScarletHalls
{
#define SCHScriptName "instance_scarlet_halls"
constexpr char const* DataHeader = "SCH";

uint32 const EncounterCount = 4;                // Commander Lindon counts as one, for his gate; he is no boss
uint32 const MapScarletHalls = 1001;

enum SCHDataTypes
{
    // Encounters (instance_encounters 2285-2293 for the three bosses). Also the ObjectData types of the four.
    DATA_BRAUN                  = 0,
    DATA_HARLAN                 = 1,
    DATA_KOEGLER                = 2,
    DATA_LINDON                 = 3,

    // SetData: the hounds have reached the guards behind Houndmaster Braun
    DATA_KILL_GUARDS            = 10,

    // SetGUID of a Starving Hound: the watchman with the dog food on him
    DATA_DOG_FOOD               = 11
};

enum SCHActions
{
    // Commander Lindon and his archers
    ACTION_SHOOT                = 1,
    ACTION_MELEE                = 2,
    ACTION_CEASE_FIRE           = 3,
    ACTION_EXPLODING_SHOTS      = 4,

    // The Hooded Crusader in Koegler's room
    ACTION_CODEX                = 5
};

enum SCHCreatures
{
    NPC_BRAUN                   = 59303,
    NPC_OBEDIENT_HOUND          = 59309,
    NPC_SCARLET_GUARDIAN        = 59299,
    NPC_SERGEANT_VERDONE        = 59302,

    NPC_HARLAN                  = 58632,
    NPC_SCARLET_DEFENDER        = 58998,

    NPC_KOEGLER                 = 59150,
    NPC_BOOK_CASE               = 59155,
    NPC_HOODED_CRUSADER         = 64738,

    NPC_COMMANDER_LINDON        = 59191,
    NPC_MASTER_ARCHER           = 59175,
    NPC_STARVING_HOUND          = 58876,
    NPC_VIGILANT_WATCHMAN       = 58898,
    NPC_STAKE                   = 58701,
    NPC_SCARLET_CANNONEER       = 59293
};

enum SCHGameObjects
{
    GO_LINDON_GATE              = 212160,
    GO_BRAUN_FIRE_WALL          = 210097,
    GO_HARLAN_DOOR              = 210480
};

enum SCHSharedSpells
{
    SPELL_HEROIC_DEFENSE        = 113436        // an archery target carried as a shield
};

template <class AI, class T>
inline AI* GetSCHAI(T* obj)
{
    return GetInstanceAI<AI>(obj, SCHScriptName);
}

#define RegisterSCHCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetSCHAI)
}

namespace DCPandariaSCH
{
// True for a playerbot: it neither clicks what it has to click nor runs from what it should.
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

inline Player* RandomPlayer(Creature* creature, float range)
{
    std::vector<Player*> const players = PlayersInSight(creature, range);
    return players.empty() ? nullptr : players[urand(0, uint32(players.size()) - 1)];
}

// Bots who are still outside when the door of a room shuts are taken in. The room is a box of the map's axes.
inline void GatherBots(Map* map, Position const& spot, float minX, float maxX, float minY, float maxY)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && IsBot(player) && !player->GetMovementMgr().IsBeingTeleported()
                && (player->GetPositionX() < minX || player->GetPositionX() > maxX
                    || player->GetPositionY() < minY || player->GetPositionY() > maxY))
                player->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(),
                    spot.GetOrientation());
}

// Turns the unit on the client and on the server at once; cones and front destinations read the server's angle.
inline void FaceNow(Unit* unit, float angle)
{
    angle = Position::NormalizeOrientation(angle);
    unit->SetOrientation(angle);
    unit->SetFacingTo(angle);
}

inline void FaceNow(Unit* unit, WorldObject const* target)
{
    FaceNow(unit, unit->GetAngle(target));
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

// DoAction of a creature, if it is there and has its AI.
inline void SendAction(Creature* creature, int32 action)
{
    if (creature && creature->IsAlive() && creature->IsAIEnabled)
        creature->AI()->DoAction(action);
}

// Sends the creature along the points. The spline wants its own position as the first point.
// Nothing tells the AI about the end: ask IsFollowingPoints.
inline void FollowPoints(Creature* creature, std::vector<Position> const& points, ForcedMovement forcedMovement)
{
    Movement::PointsArray path;
    path.reserve(points.size() + 1);
    path.emplace_back(creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ());
    for (Position const& point : points)
        path.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());

    creature->GetMotionMaster()->MoveSplinePath(&path, forcedMovement);
}

inline bool IsFollowingPoints(Creature* creature)
{
    return creature->GetMotionMaster()->GetCurrentMovementGeneratorType() == ESCORT_MOTION_TYPE;
}
}

#endif // DEF_SCARLET_HALLS_DC_H
