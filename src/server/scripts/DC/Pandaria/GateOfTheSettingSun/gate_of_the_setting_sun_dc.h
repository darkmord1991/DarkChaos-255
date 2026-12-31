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
 * Gate of the Setting Sun (map 962): ids, the instance AI factory and the small helpers the files of this folder share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/GateOfTheSettingSun/
 * gate_of_the_setting_sun.h at 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 * Normal mode only: the challenge mode, scenario and achievement parts of the source are not ported.
 *
 * DCPandariaGSS holds local equivalents of LoA-only core helpers, like DCPandariaNZT of the Niuzao Temple port.
 */

#ifndef DEF_GATE_OF_THE_SETTING_SUN_DC_H
#define DEF_GATE_OF_THE_SETTING_SUN_DC_H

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
#include "Vehicle.h"
#include "WorldSession.h"
#include <vector>

namespace GateOfTheSettingSun
{
#define GSSScriptName "instance_gate_of_the_setting_sun"
constexpr char const* DataHeader = "GSS";

uint32 const EncounterCount = 4;
uint32 const MapGateOfTheSettingSun = 962;

enum GSSDataTypes
{
    // Encounters (instance_encounters 1985-1996). Also the ObjectData types of the four bosses.
    DATA_KIPTILAK               = 0,
    DATA_GADOK                  = 1,
    DATA_RIMOK                  = 2,
    DATA_RAIGONN                = 3,

    // SetData(..., DONE): a player has reached the place. Area triggers and the instance's own check both send it.
    DATA_FIRST_DOOR             = 10,
    DATA_CORNER_A               = 11,
    DATA_CORNER_B               = 12,
    DATA_BEFORE_GADOK           = 13,
    DATA_GADOK_INTRO            = 14,

    // SetData(..., DONE) and GetData: the signal flame on the tower stairs burns
    DATA_BRAZIER                = 15,
    // SetData: somebody has pulled the lever of the lift
    DATA_LIFT                   = 16,
    // SetData: EncounterState of the cannons in the courtyard, see SetArtillery
    DATA_ARTILLERY              = 17,

    // Creatures
    DATA_WEAK_SPOT              = 30,
    DATA_DEFENDER_A             = 31,
    DATA_DEFENDER_B             = 32,
    DATA_TRAINEE                = 33,
    DATA_BLAST_TARGET_A         = 34,
    DATA_BLAST_TARGET_B         = 35,
    DATA_BLAST_TARGET_C         = 36,
    // GetGuidData: one of many
    DATA_RANDOM_BOMBARDER       = 37,
    DATA_RANDOM_BOMB_STALKER    = 38,

    // Gameobjects
    DATA_ENTRANCE_DOOR          = 40,
    DATA_WALL_A                 = 41,
    DATA_WALL_B                 = 42,
    DATA_WALL_C                 = 43,
    DATA_GREAT_DOOR_LEFT        = 44,
    DATA_GREAT_DOOR_RIGHT       = 45,
    DATA_SIGNAL_FIRE            = 46,
    DATA_SIGNAL_BRAZIER         = 47,
    DATA_LIFT_PLATFORM          = 48
};

enum GSSCreatures
{
    NPC_KIPTILAK                = 56906,
    NPC_GADOK                   = 56589,
    NPC_RIMOK                   = 56636,
    NPC_RAIGONN                 = 56877,

    // The wall
    NPC_BOMBARDER               = 56706,
    NPC_BOMB_STALKER            = 56709,
    NPC_BLAST_TARGET_A          = 63992,
    NPC_BLAST_TARGET_B          = 59721,
    NPC_BLAST_TARGET_C          = 63991,
    NPC_BLAST_CASTER            = 59723,
    NPC_FALL_DEFENDER           = 58202,
    NPC_INFILTRATOR             = 58108,
    NPC_WIND_SHAPER             = 59801,
    NPC_RIMOK_GUARD             = 56876,
    NPC_ROPE                    = 64710,
    NPC_ROPE_SEAT               = 64740,
    NPC_CANNONEER               = 66905,
    NPC_SPINE_DEFENDER          = 65337,
    NPC_SPINE_DEFENDER_A        = 56742,
    NPC_SPINE_DEFENDER_B        = 56743,
    NPC_SPINE_TRAINEE           = 56745,
    NPC_BRAZIER_CREDIT          = 64553,        // quest credit of Lighting the Way (31363)

    // Kip'tilak and the munitions
    NPC_VOLATILE_MUNITION       = 56896,
    NPC_STABLE_MUNITION         = 56917,
    NPC_BLAST_NORTH_M           = 56911,
    NPC_BLAST_SOUTH_M           = 56918,
    NPC_BLAST_EAST_M            = 56919,
    NPC_BLAST_WEST_M            = 56920,
    NPC_BLAST_NORTH_P           = 59205,
    NPC_BLAST_SOUTH_P           = 59206,
    NPC_BLAST_EAST_P            = 59207,
    NPC_BLAST_WEST_P            = 59208,

    // Ga'dok
    NPC_STALKER_NORTH_SOUTH     = 56932,
    NPC_STALKER_WEST_EAST       = 56913,
    NPC_STRIKER                 = 59778,
    NPC_DISRUPTOR               = 59794,
    NPC_ACID_BOMB               = 59813,

    // Ri'mok
    NPC_ADD_GENERATOR           = 59834,
    NPC_SWARMER                 = 59835,
    NPC_SABOTEUR                = 60447,

    // Raigonn
    NPC_WEAK_SPOT               = 56895,
    NPC_PROTECTORATE            = 56929,
    NPC_ENGULFER                = 56912,
    NPC_SWARM_BRINGER           = 56930,
    NPC_ARTILLERY               = 59819,
    NPC_ARTILLERY_TO_WALL       = 66904
};

enum GSSGameObjects
{
    GO_ENTRANCE_DOOR            = 212982,
    GO_KIPTILAK_WALLS           = 214629,
    GO_KIPTILAK_EXIT            = 212983,
    GO_MANTID_BOMB              = 215757,
    GO_RIMOK_DOOR               = 212985,       // between the tower and Ri'mok's stairs
    GO_RAIGONN_DOOR             = 212986,       // between the stairs of the wall and the courtyard
    GO_COURTYARD_EXIT           = 214261,
    GO_WALL_A                   = 213200,
    GO_WALL_B                   = 213199,
    GO_WALL_C                   = 213198,
    GO_GREAT_DOOR_LEFT          = 211245,       // the outer gate, gone when Ri'mok is dead
    GO_GREAT_DOOR_RIGHT         = 211246,
    GO_SIGNAL_FIRE              = 213507,
    GO_SIGNAL_BRAZIER           = 211129,
    GO_LIFT                     = 211013,
    GO_LIFT_LEVER               = 211284
};

enum GSSActions
{
    ACTION_INTRO                = 1,            // the bosses and the three pandaren in the tower
    ACTION_HURL_BOULDER,                        // the stalkers behind the corners of the wall
    ACTION_SIGNAL_LIT,                          // Ri'mok shows himself
    ACTION_GATE_BROKEN,                         // Raigonn comes in and can be fought
    ACTION_ROPE_DOWN,                           // the ropes to the courtyard can be used
    ACTION_CANNONEERS,                          // the pandaren gunners run to the courtyard
    ACTION_RUN_LEFT,
    ACTION_RUN_RIGHT,
    ACTION_SPAWN_SWARMERS,
    ACTION_SPAWN_SABOTEURS,
    ACTION_STOP_SPAWNING,
    ACTION_WEAK_SPOT_DEAD
};

enum GSSSharedSpells
{
    SPELL_MUNITION_EXPLOSION    = 107153,       // four explosions run away from the caster
    SPELL_SABOTAGE_BLAST        = 113645        // damage within two yards around the target
};

template <class AI, class T>
inline AI* GetGSSAI(T* obj)
{
    return GetInstanceAI<AI>(obj, GSSScriptName);
}

#define RegisterGSSCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetGSSAI)
}

namespace DCPandariaGSS
{
// True for a playerbot: it neither clicks what it has to click nor rides what it has to ride.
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
inline bool IsWipe(Map* map, Position const& center, float radius, float minHeight = -10000.0f)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster() && player->GetPositionZ() >= minHeight
                && player->IsWithinDist2d(&center, radius))
                return false;

    return true;
}

// The doors of a fight close at once. Playerbots that were still on their way are put to the given place inside.
inline void PullBotsInside(Map* map, Position const& center, float insideRadius, float outsideRadius,
    Position const& place)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (IsBot(player) && player->IsAlive() && !player->GetVehicle()
                && !player->GetMovementMgr().IsBeingTeleported()
                && !player->IsWithinDist2d(&center, insideRadius) && player->IsWithinDist2d(&center, outsideRadius))
                player->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                    place.GetOrientation());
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

// Lets players click a cannon or a rope, or takes that away again.
inline void SetClickable(Creature* creature, bool clickable)
{
    if (clickable)
    {
        creature->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        creature->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }
    else
    {
        creature->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        creature->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }
}

// Sends the creature along the points. The spline wants its own position as the first point. Nothing tells the AI
// about the end: ask IsFollowingPoints.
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

#endif // DEF_GATE_OF_THE_SETTING_SUN_DC_H
