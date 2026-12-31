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
 * Mogu'shan Palace (map 994): ids, the instance AI factory and the small helpers the files share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/MogushanPalace/mogu_shan_palace.h at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 * Normal mode only: the challenge mode, scenario, heroic and achievement parts of the source are not ported.
 *
 * Not to be confused with map 1008, the raid Mogu'shan Vaults.
 * DCPandariaMGP holds local equivalents of LoA-only core helpers, like DCPandariaNZT of the Siege of Niuzao Temple.
 */

#ifndef DEF_MOGUSHAN_PALACE_DC_H
#define DEF_MOGUSHAN_PALACE_DC_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInitArgs.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "Position.h"
#include "WorldSession.h"
#include <cmath>
#include <vector>

namespace MogushanPalace
{
#define MGPScriptName "instance_mogu_shan_palace"
constexpr char const* DataHeader = "MGP";

uint32 const EncounterCount = 3;
uint32 const MapMogushanPalace = 994;

enum MGPDataTypes
{
    // Encounters (instance_encounters 2085-2093)
    DATA_TRIAL_OF_THE_KING      = 0,
    DATA_GEKKAN                 = 1,    // also the ObjectData type of the boss
    DATA_XIN                    = 2,    // also the ObjectData type of the boss

    // Creatures
    DATA_XIN_AT_THE_TRIAL       = 10,
    DATA_KUAI                   = 11,
    DATA_MING                   = 12,
    DATA_HAIYAN                 = 13,
    DATA_TRIAL_SCOUT            = 14,
    DATA_BEACON                 = 15,

    // Gameobjects
    DATA_TRIAL_CHEST            = 20,
    DATA_GEKKAN_TREASURE        = 21
};

enum MGPPersistentData
{
    PERSISTENT_TRIAL_CHEST_LOOTED = 0,
    PERSISTENT_DATA_COUNT
};

enum MGPCreatures
{
    // Trial of the King
    NPC_XIN_AT_THE_TRIAL        = 61884,
    NPC_KUAI                    = 61442,
    NPC_MU_SHIBA                = 61453,
    NPC_MING                    = 61444,
    NPC_WHIRLING_DERVISH        = 61626,
    NPC_HAIYAN                  = 61445,
    NPC_GURTHAN_SCRAPPER        = 61447,
    NPC_GURTHAN_SCRAPPER_2      = 61549,
    NPC_HARTHAK_ADEPT           = 61449,
    NPC_HARTHAK_ADEPT_2         = 61550,
    NPC_KARGESH_GRUNT           = 61450,
    NPC_KARGESH_GRUNT_2         = 61551,
    NPC_TRIAL_SCOUT             = 64243,
    NPC_BEACON                  = 64250,

    // Gekkan
    NPC_GEKKAN                  = 61243,
    NPC_GEKKAN_IRONHIDE         = 61337,
    NPC_GEKKAN_SKULKER          = 61338,
    NPC_GEKKAN_ORACLE           = 61339,
    NPC_GEKKAN_HEXXER           = 61340,
    NPC_GLINTROK_IRONHIDE       = 61242,

    // Xin the Weaponmaster
    NPC_XIN                     = 61398,
    NPC_ANIMATED_STAFF          = 61433,
    NPC_ANIMATED_AXE            = 61451,
    NPC_CROSSBOW                = 61679,
    NPC_FAINTLY_GLOWING_GEM     = 63808,
    NPC_QUILEN_GUARDIAN         = 61387,
    NPC_BLADE_LAUNCHER          = 994001        // DC: the two of the World Triggers 59481 that throw the blades
};

enum MGPGameObjects
{
    GO_DOOR_BEFORE_TRIAL        = 213594,
    GO_DOOR_AFTER_TRIAL         = 213593,
    GO_SECRET_STEPS             = 213810,       // the lid over the stairs into the cave
    GO_DOOR_BEFORE_XIN_1        = 213595,
    GO_DOOR_BEFORE_XIN_2        = 213596,
    GO_GEKKAN_TREASURE_DOOR     = 214654,
    GO_TRIAL_CHEST              = 214520,
    GO_GEKKAN_TREASURE          = 214794,
    GO_MOGU_ELEVATOR            = 212162
};

template <class AI, class T>
inline AI* GetMGPAI(T* obj)
{
    return GetInstanceAI<AI>(obj, MGPScriptName);
}

#define RegisterMGPCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetMGPAI)
}

namespace DCPandariaMGP
{
// True for a playerbot: it neither clicks what it has to click nor jumps where it should.
inline bool IsBot(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

// True while a player who is no bot is on the map; by default only the living count.
inline bool HasHuman(Map* map, bool aliveOnly = true)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (!IsBot(player) && (!aliveOnly || player->IsAlive()))
                return true;

    return false;
}

inline bool CanFight(Player const* player)
{
    return player && player->IsAlive() && !player->IsGameMaster();
}

// True while nobody is left who could go on: every player around the place is dead, a game master or gone.
inline bool IsWipe(Map* map, Position const& center, float radius)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (CanFight(player) && player->IsWithinDist2d(&center, radius))
                return false;

    return true;
}

// Bots who are not in the room when its fight begins are taken in: the door closes, or the way in is a jump.
inline void GatherBots(Map* map, Position const& spot, float radius, float height)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (CanFight(player) && IsBot(player) && !player->GetMovementMgr().IsBeingTeleported()
                && (!player->IsWithinDist2d(&spot, radius)
                    || std::fabs(player->GetPositionZ() - spot.GetPositionZ()) > height))
                player->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(),
                    spot.GetOrientation());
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

// Bosses are neither pushed nor pulled away.
inline void MakeSteadfast(Creature* creature)
{
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK_DEST, true);
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_PULL_TOWARDS, true);
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_PULL_TOWARDS_DEST, true);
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

#endif // DEF_MOGUSHAN_PALACE_DC_H
