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
 * Shado-Pan Monastery (map 959): ids, positions, the instance AI factory and the small helpers the six SPM files
 * share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/ShadopanMonastery/shadopan_monastery.h
 * at 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md. Normal mode only: the
 * challenge mode, scenario, currency and achievement criteria of the source are not ported.
 *
 * DCPandariaSPM holds local equivalents of LoA-only core helpers, like DCPandariaSSB of the Stormstout Brewery port.
 */

#ifndef DEF_SHADOPAN_MONASTERY_DC_H
#define DEF_SHADOPAN_MONASTERY_DC_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "Position.h"
#include "WorldSession.h"
#include <array>
#include <cmath>
#include <list>

namespace ShadoPanMonastery
{
#define SPMScriptName "instance_shadopan_monastery"
constexpr char const* DataHeader = "SPM";

uint32 const EncounterCount = 4;
uint32 const MapShadoPanMonastery = 959;

enum SPMDataTypes
{
    // Encounters (instance_encounters 1785-1796). Also the ObjectData types of the four bosses.
    DATA_GU_CLOUDSTRIKE         = 0,
    DATA_MASTER_SNOWDRIFT       = 1,
    DATA_SHA_OF_VIOLENCE        = 2,
    DATA_TARAN_ZHU              = 3,

    // Get/SetData
    DATA_SNOWDRIFT_EVENT        = 4,            // the lesson of the novices: an EncounterState
    DATA_ICE_ARCHERY            = 5,            // the two archery ranges: an EncounterState
    DATA_FIRE_ARCHERY           = 6,

    // Creatures
    DATA_AZURE_SERPENT          = 10,
    DATA_SNOWDRIFT_REFEREE      = 11,
    DATA_SNOWDRIFT_OUTRO        = 12,

    // Gameobjects
    DATA_SNOWDRIFT_ENTRANCE     = 20,
    DATA_SNOWDRIFT_FIRE_WALL    = 21,
    DATA_SNOWDRIFT_POSSESSIONS  = 22,
    DATA_TARAN_ZHU_CACHE        = 23,
    DATA_CONTAINMENT_OVERRIDE   = 24,
    DATA_SHA_PRISON_1           = 25,
    DATA_SHA_PRISON_2           = 26,
    DATA_SHA_PRISON_3           = 27
};

enum SPMPersistentData
{
    PERSIST_SNOWDRIFT_EVENT_DONE    = 0,
    PERSIST_ICE_ARCHERY_DONE,
    PERSIST_FIRE_ARCHERY_DONE,

    PERSIST_DATA_COUNT
};

enum SPMCreatures
{
    // Gu Cloudstrike
    NPC_GU_CLOUDSTRIKE          = 56747,
    NPC_AZURE_SERPENT           = 56754,
    NPC_STATIC_FIELD_STALKER    = 56803,
    NPC_SHADO_PAN_GUARDIAN      = 59741,

    // Master Snowdrift
    NPC_MASTER_SNOWDRIFT        = 56541,
    NPC_SNOWDRIFT_NOVICE        = 56395,
    NPC_SNOWDRIFT_POSITION      = 56397,
    NPC_FRAGRANT_LOTUS          = 56472,
    NPC_FLYING_SNOW             = 56473,
    NPC_SNOWDRIFT_REFEREE       = 56505,
    NPC_JADE_STAFF              = 56678,
    NPC_SNOWDRIFT_CLONE         = 56713,
    NPC_BALL_OF_FIRE            = 59225,
    NPC_SNOWDRIFT_OUTRO         = 64387,

    // Sha of Violence
    NPC_SHA_OF_VIOLENCE         = 56719,
    NPC_LESSER_VOLATILE_ENERGY  = 66652,
    NPC_VOLATILE_ENERGY         = 56766,
    NPC_DESTROYING_SHA          = 56765,
    NPC_SHA_MANIFESTATION       = 58201,

    // Taran Zhu
    NPC_TARAN_ZHU               = 56884,
    NPC_GRIPPING_HATRED         = 59804,

    // Trash
    NPC_ICE_ARCHER              = 64549,
    NPC_FIRE_ARCHER             = 56767,
    NPC_ICE_ARROW_TARGET        = 64550,
    NPC_RESIDUAL_HATRED         = 58803,
    NPC_VESTIGE_OF_HATRED       = 58807,
    NPC_FRAGMENT_OF_HATRED      = 58810,
    NPC_HATEFUL_ESSENCE         = 58812,
    NPC_SLAIN_DEFENDER          = 58794,
    NPC_SHADO_PAN_AMBUSHER      = 59752,
    NPC_SHADO_PAN_WARDEN        = 59751,
    NPC_UNSTABLE_ENERGY         = 59811,
    NPC_TRAINING_TARGET         = 60162,
    NPC_SHADO_PAN_NOVICE        = 65407
};

enum SPMGameObjects
{
    GO_CLOUDSTRIKE_ENTRANCE     = 210863,
    GO_CLOUDSTRIKE_EXIT         = 210864,
    GO_SNOWDRIFT_ENTRANCE       = 213194,
    GO_SNOWDRIFT_FIRE_WALL      = 212908,
    GO_SNOWDRIFT_DOJO_DOOR      = 210800,
    GO_SNOWDRIFT_EXIT           = 210862,
    GO_SNOWDRIFT_POSSESSIONS    = 214519,
    GO_SHA_ENTRANCE             = 210867,
    GO_SHA_EXIT                 = 210866,
    GO_TARAN_ZHU_CACHE          = 213888,
    GO_CONTAINMENT_OVERRIDE     = 213457,
    GO_SHA_PRISON_1             = 212062,
    GO_SHA_PRISON_2             = 212063,
    GO_SHA_PRISON_3             = 212064
};

enum SPMSharedSpells
{
    SPELL_HATRED                = 107085,       // Taran Zhu: the hate bar (MoP's alternate power 113)
    SPELL_HAZE_OF_HATE          = 107087,
    SPELL_HAZE_OF_HATE_VISUAL   = 107217,
    SPELL_EXPLOSION             = 106966,       // Volatile Energy and its lesser kind
    SPELL_RESPECT               = 118918
};

enum SPMActions
{
    ACTION_GU_INTRO             = 1,
    ACTION_GU_SERPENT_HALF,
    ACTION_GU_SERPENT_LOW,
    ACTION_GU_SERPENT_DEAD,
    ACTION_SERPENT_PHASE_2,

    ACTION_SNOWDRIFT_START_LESSON,
    ACTION_SNOWDRIFT_NOVICES_LEARN,
    ACTION_SNOWDRIFT_NOVICES_START,
    ACTION_SNOWDRIFT_NOVICES_DONE,
    ACTION_SNOWDRIFT_MINIBOSSES_START,
    ACTION_SNOWDRIFT_MINIBOSSES_DONE,
    ACTION_SNOWDRIFT_FISTS_OVER,
    ACTION_SNOWDRIFT_HURL_CHI_OVER,
    ACTION_REFEREE_START,
    ACTION_REFEREE_RESET,
    ACTION_REFEREE_NOVICE_DEFEATED,
    ACTION_REFEREE_MINIBOSS_DEFEATED,
    ACTION_CLONE_BALLS_OF_FIRE,
    ACTION_STAFF_RELEASED,
    ACTION_STAFF_CALLED,

    ACTION_PRISONED_SHA_RELEASED,
    ACTION_UNSTABLE_ENERGY_SOURCE_DIED
};

template <class AI, class T>
inline AI* GetSPMAI(T* obj)
{
    return GetInstanceAI<AI>(obj, SPMScriptName);
}

#define RegisterSPMCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetSPMAI)
}

namespace DCPandariaSPM
{
// LoA's GetPositionWithDistInOrientation: the point dist yards from the object along the given orientation.
inline Position GetPositionAhead(WorldObject const* object, float dist, float orientation)
{
    return Position(object->GetPositionX() + dist * std::cos(orientation),
        object->GetPositionY() + dist * std::sin(orientation), object->GetPositionZ(), object->GetOrientation());
}

// True while nobody is left who could go on: every player of the map is dead, a game master or gone.
inline bool IsWipe(Map* map)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster())
                return false;

    return true;
}

// True for a playerbot: it neither clicks what it has to click nor stands still when it should.
inline bool IsBot(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

// True while a living player who is no bot is on the map.
inline bool HasHuman(Map* map)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !IsBot(player))
                return true;

    return false;
}

// Bots who are not at the place when a door shuts behind the group are taken in.
inline void GatherBots(Map* map, Position const& spot, float radius, float height)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster() && IsBot(player)
                && !player->GetMovementMgr().IsBeingTeleported()
                && (!player->IsWithinDist2d(&spot, radius)
                    || std::fabs(player->GetPositionZ() - spot.GetPositionZ()) > height))
                player->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(),
                    spot.GetOrientation());
}

// True while the unit moves: a player's own movement or a spline the server drives (bots, charges, knockbacks).
inline bool IsUnitMoving(Unit const* unit)
{
    return unit->isMoving() || !unit->movespline->Finalized() || unit->HasUnitMovementFlag(MOVEMENTFLAG_FALLING);
}

// Turns the unit on the client and on the server at once; cones and front destinations read the server's angle.
inline void FaceNow(Unit* unit, WorldObject const* target)
{
    float const angle = unit->GetAngle(target);
    unit->SetOrientation(angle);
    unit->SetFacingTo(angle);
}

// DoAction of a creature of the instance, if it is there and has its AI.
inline void SendAction(InstanceScript* instance, uint32 type, int32 action)
{
    if (!instance)
        return;

    if (Creature* creature = instance->GetCreature(type))
        if (creature->IsAIEnabled)
            creature->AI()->DoAction(action);
}

// The end of a fight that nobody dies in (Snowdrift, his students, Taran Zhu): out of combat for good, friendly.
inline void YieldFight(Creature* creature)
{
    creature->InterruptNonMeleeSpells(false);
    creature->RemoveAllAuras();
    // After the auras: the scripts of some of them hand the unit back to the fight when they end.
    creature->SetReactState(REACT_PASSIVE);
    creature->AttackStop();
    creature->CombatStop(true);
    creature->GetThreatMgr().ClearAllThreat();
    creature->GetThreatMgr().RemoveMeFromThreatLists();
    if (creature->IsAIEnabled)
        creature->AI()->EngagementOver();
    creature->GetMotionMaster()->Clear();
    creature->GetMotionMaster()->MoveIdle();
    creature->StopMoving();
    creature->SetFaction(FACTION_FRIENDLY);
}
}

#endif // DEF_SHADOPAN_MONASTERY_DC_H
