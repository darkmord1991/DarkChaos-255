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
 * Black Rook Hold (map 1501): ids, places and the instance AI factory.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/BlackRookHoldDungeon/). LegionCore is GPL-2.0-or-later.
 */

#ifndef DEF_BLACK_ROOK_HOLD_DC_H
#define DEF_BLACK_ROOK_HOLD_DC_H

#include "../DarkheartThicket/legion_fight_helpers.h"
#include "CreatureAIImpl.h"
#include "GameObject.h"
#include "MotionMaster.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

namespace BlackRookHold
{
#define BRHScriptName "instance_black_rook_hold"
constexpr char const* DataHeader = "BRH";

uint32 const EncounterCount = 4;
uint32 const MapBlackRookHold = 1501;

enum BRHDataTypes
{
    // Encounters. Also the ObjectData types of the bosses.
    DATA_AMALGAM                = 0,
    DATA_ILLYSANNA              = 1,
    DATA_SMASHSPITE             = 2,
    DATA_KURTALOS               = 3,

    // GetData: 1 once Illysanna's nine guards are dead
    DATA_ILLYSANNA_GUARDS       = 10,

    // Objects
    DATA_AMALGAM_EXIT           = 20,
    DATA_COURTYARD_GATE_1       = 21,
    DATA_COURTYARD_GATE_2       = 22
};

enum BRHPersistentData
{
    PERSISTENT_CRYPT_WING       = 0,            // 1 the left wing is open, 2 the right one
    PERSISTENT_ILLYSANNA_GUARDS = 1,
    PERSISTENT_COUNT            = 2
};

enum BRHCreatures
{
    // Amalgam of Souls
    NPC_AMALGAM_OF_SOULS        = 98542,
    NPC_SOUL_ECHO               = 99090,
    NPC_RESTLESS_SOUL           = 99664,
    NPC_LORD_ETHELDRIN          = 99857,
    NPC_LADY_VELANDRAS          = 99858,
    NPC_STAELLIS                = 99426,
    NPC_SECRET_DOOR_STALKER     = 103662,

    // Illysanna Ravencrest
    NPC_ILLYSANNA               = 98696,
    NPC_COMMANDER_SHEMDAHSOHN   = 98706,
    NPC_RISEN_ARCHER            = 98275,
    NPC_RISEN_ARCANIST          = 98280,
    NPC_RISEN_SCOUT             = 98691,
    NPC_EYE_BEAM                = 100436,
    NPC_SOUL_TORN_VANGUARD      = 100485,
    NPC_ARENA_ARCANIST          = 100486,

    // Smashspite the Hateful
    NPC_SMASHSPITE              = 98949,
    NPC_FEL_BAT                 = 100759,
    NPC_FELSPITE_DOMINATOR      = 102788,
    NPC_FEL_BAT_PUP             = 102781,
    NPC_RISEN_SWORDSMAN         = 102094,
    NPC_RISEN_LANCER            = 102095,

    // Lord Kur'talos Ravencrest
    NPC_LATOSIUS                = 98970,
    NPC_KURTALOS                = 98965,
    NPC_DANTALIONAX             = 99611,
    NPC_SOUL_OF_RAVENCREST      = 101054,
    NPC_IMAGE_OF_LATOSIUS       = 101028,
    NPC_CLOUD_OF_HYPNOSIS       = 100994,
    NPC_STINGING_SWARM          = 101008,

    // On the way
    NPC_GHOSTLY_RETAINER        = 98366,
    NPC_GHOSTLY_PROTECTOR       = 98368,
    NPC_GHOSTLY_COUNCILOR       = 98370,
    NPC_FLYING_BLADE            = 100861,
    NPC_BOULDER                 = 111706
};

enum BRHGameObjects
{
    GO_CRYPT_LEFT               = 252327,
    GO_CRYPT_RIGHT              = 252328,
    GO_AMALGAM_GATE_1           = 247403,
    GO_AMALGAM_GATE_2           = 247404,
    GO_AMALGAM_GATE_3           = 247405,
    GO_AMALGAM_GATE_4           = 247406,
    GO_AMALGAM_EXIT             = 247407,
    GO_COURTYARD_GATE_1         = 245079,
    GO_COURTYARD_GATE_2         = 245080,
    GO_ILLYSANNA_ENTRANCE       = 247400,
    GO_ILLYSANNA_EXIT_1         = 247399,
    GO_ILLYSANNA_EXIT_2         = 247401,
    GO_SMASHSPITE_ENTRANCE      = 247402,
    GO_SMASHSPITE_EXIT_1        = 245104,
    GO_SMASHSPITE_EXIT_2        = 245105,
    GO_KURTALOS_ENTRANCE        = 247498
};

enum BRHActions
{
    ACTION_GUARDS_DEAD          = 1,            // to Illysanna
    ACTION_VOMIT                = 2,            // to a Fel Bat
    ACTION_KURTALOS_YIELDS      = 3,            // to Latosius
    ACTION_FAREWELL             = 4             // to the Soul of Ravencrest
};

// SetData of a flying blade (npc_brh_flying_blade)
enum BRHBladeData
{
    BLADE_LOOK                  = 1,            // the spell it wears
    BLADE_HIT                   = 2,            // the spell that hits whoever it touches
    BLADE_RETURNS               = 3             // 1: to and fro until it despawns, else once
};

Position const AmalgamCenter    = { 3251.35f, 7582.79f, 12.75f,  0.0f };
Position const IllysannaCenter  = { 3087.34f, 7296.29f, 103.52f, 0.0f };
Position const SmashspiteCenter = { 3269.27f, 7289.28f, 231.47f, 0.0f };
Position const KurtalosCenter   = { 3186.70f, 7411.99f, 270.38f, 0.0f };

template <class AI, class T>
inline AI* GetBRHAI(T* obj)
{
    return GetInstanceAI<AI>(obj, BRHScriptName);
}

#define RegisterBRHCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetBRHAI)
}

#endif // DEF_BLACK_ROOK_HOLD_DC_H
