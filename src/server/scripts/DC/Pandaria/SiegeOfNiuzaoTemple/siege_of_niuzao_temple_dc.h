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
 * Siege of Niuzao Temple (map 1011): ids, the instance AI factory and the small helpers the six files share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/SiegeOfNiuzaoTemple/
 * siege_of_niuzao_temple.h at 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 * Normal mode only: the challenge mode, scenario and achievement parts of the source are not ported.
 *
 * DCPandariaNZT holds local equivalents of LoA-only core helpers, like DCPandariaSSB of the Stormstout Brewery port.
 */

#ifndef DEF_SIEGE_OF_NIUZAO_TEMPLE_DC_H
#define DEF_SIEGE_OF_NIUZAO_TEMPLE_DC_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInitArgs.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Position.h"
#include "WorldSession.h"
#include <vector>

namespace SiegeOfNiuzaoTemple
{
#define NZTScriptName "instance_siege_of_niuzao_temple"
constexpr char const* DataHeader = "SNT";

uint32 const EncounterCount = 4;
uint32 const MapSiegeOfNiuzaoTemple = 1011;

enum NZTDataTypes
{
    // Encounters (instance_encounters 1885-1896). Also the ObjectData types of the four bosses.
    DATA_JINBAK                 = 0,
    DATA_VOJAK                  = 1,
    DATA_PAVALAK                = 2,
    DATA_NERONOK                = 3,

    // SetData: Yang Ironclaw's charges blow the temple gate open
    DATA_BREACH_GATE            = 4,

    // Creatures
    DATA_SAP_PUDDLE             = 10,
    DATA_YANG_IRONCLAW          = 11,
    DATA_LI_CHU                 = 12,
    DATA_LO_CHU                 = 13,

    // Gameobjects
    DATA_FIRE_WALL              = 20,
    DATA_TEMPLE_GATE            = 21,
    DATA_HARDENED_RESIN         = 22
};

enum NZTCreatures
{
    // Vizier Jin'bak
    NPC_JINBAK                  = 61567,
    NPC_SAP_PUDDLE              = 61613,
    NPC_SAP_GLOBULE             = 61623,
    NPC_GLOBULE_SUMMON_DEST     = 61629,

    // Commander Vo'jak
    NPC_VOJAK                   = 61634,
    NPC_YANG_IRONCLAW           = 61620,
    NPC_LI_CHU                  = 61812,
    NPC_LO_CHU                  = 62794,
    NPC_SIKTHIK_WARDEN          = 62795,
    NPC_MANTID_TAR_KEG          = 61817,
    NPC_BARREL_TARGET           = 62684,
    NPC_INVISIBLE_STALKER       = 57478,
    NPC_VOJAK_SAP_PUDDLE        = 61579,
    NPC_SIKTHIK_SWARMER         = 63106,
    NPC_SIKTHIK_DEMOLISHER      = 61670,
    NPC_SIKTHIK_WARRIOR         = 61701,
    NPC_AMBERWING               = 61699,
    NPC_BREACHING_CHARGE        = 65168,

    // General Pa'valak
    NPC_PAVALAK                 = 61485,
    NPC_REINFORCEMENTS_SUMMONER = 61483,
    NPC_AMBER_SAPPER            = 61484,
    NPC_SIEGE_EXPLOSIVE         = 61452,
    NPC_PAVALAK_SOLDIER         = 61448,
    NPC_BLADE_RUSH_STALKER      = 63720,

    // Wing Leader Ner'onok
    NPC_NERONOK                 = 62205,
    NPC_CHUM_KIU                = 64517,

    // Trash
    NPC_CATAPULT_SOLDIER        = 62348,
    NPC_MANTID_CATAPULT         = 63565,
    NPC_SAP_SPRAY_PUDDLE        = 61965,
    NPC_RESIN_STALKER           = 61967,
    NPC_RESIN_SHELL             = 62208,
    NPC_WINDS_GRACE             = 67094,
    NPC_SHADO_PAN_PRISONER      = 64520
};

enum NZTGameObjects
{
    GO_FIRE_WALL                = 210097,       // on the way down from Vo'jak's platform
    GO_TEMPLE_GATE              = 212921,       // the gate Yang Ironclaw blows open
    GO_HARDENED_RESIN           = 213174,       // the way from Jin'bak to Yang Ironclaw
    GO_MANTID_CAGE              = 213935
};

template <class AI, class T>
inline AI* GetNZTAI(T* obj)
{
    return GetInstanceAI<AI>(obj, NZTScriptName);
}

#define RegisterNZTCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetNZTAI)
}

namespace DCPandariaNZT
{
// True for a playerbot: it neither clicks what it has to click nor jumps when it should.
inline bool IsBot(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

// True while a player who is neither a bot nor a game master is on the map; by default only the living count.
inline bool HasHuman(Map* map, bool aliveOnly = true)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (!IsBot(player) && !player->IsGameMaster() && (!aliveOnly || player->IsAlive()))
                return true;

    return false;
}

// True while nobody is left who could go on: every player around the place is dead, a game master or gone.
inline bool IsWipe(Map* map, Position const& center, float radius)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster() && player->IsWithinDist2d(&center, radius))
                return false;

    return true;
}

// Turns the unit on the client and on the server at once; cones and front destinations read the server's angle.
inline void FaceNow(Unit* unit, WorldObject const* target)
{
    float const angle = unit->GetAngle(target);
    unit->SetOrientation(angle);
    unit->SetFacingTo(angle);
}

// DoAction of a creature, if it is there and has its AI.
inline void SendAction(Creature* creature, int32 action)
{
    if (creature && creature->IsAlive() && creature->IsAIEnabled)
        creature->AI()->DoAction(action);
}

// Sends the creature along the points from the given one on. The spline wants its own position as the first point.
// Nothing tells the AI about the end: ask IsFollowingPoints.
inline void FollowPoints(Creature* creature, std::vector<Position> const& points, ForcedMovement forcedMovement,
    std::size_t first = 0, float offset = 0.0f)
{
    Movement::PointsArray path;
    path.reserve(points.size() - first + 1);
    path.emplace_back(creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ());
    for (std::size_t i = first; i < points.size(); ++i)
        path.emplace_back(points[i].GetPositionX() + offset, points[i].GetPositionY() + offset,
            points[i].GetPositionZ());

    creature->GetMotionMaster()->MoveSplinePath(&path, forcedMovement);
}

inline bool IsFollowingPoints(Creature* creature)
{
    return creature->GetMotionMaster()->GetCurrentMovementGeneratorType() == ESCORT_MOTION_TYPE;
}
}

#endif // DEF_SIEGE_OF_NIUZAO_TEMPLE_DC_H
