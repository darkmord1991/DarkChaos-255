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
 * Scholomance of Pandaria (map 1007): ids, places, the instance AI factory and the small helpers the files share.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/Scholomance/scholomance.h at 02665d9f). LoA is GPL-2.0-or-later; its copyright
 * holders are listed in its THANKS.md.
 * The challenge mode, scenario and achievement parts of the source are not ported.
 *
 * Not to be confused with the old Scholomance (map 289, the core's scripts) and DC's own version of it (map 822,
 * scripts/DC/ScholomanceDC). Neither is touched: every name here carries the suffix _mop_dc.
 *
 * DCPandariaSMC holds local equivalents of LoA-only core helpers, like DCPandariaSCM of the Scarlet Monastery port.
 */

#ifndef DEF_SCHOLOMANCE_MOP_DC_H
#define DEF_SCHOLOMANCE_MOP_DC_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "Position.h"
#include "Random.h"
#include "WorldSession.h"
#include <cmath>
#include <vector>

namespace ScholomanceMoP
{
#define SMCScriptName "instance_scholomance_mop_dc"
constexpr char const* DataHeader = "SMC";

uint32 const EncounterCount = 5;
uint32 const MapScholomance = 1007;

enum SMCDataTypes
{
    // Encounters (instance_encounters 2485-2499). Also the ObjectData types of the five.
    DATA_CHILLHEART             = 0,
    DATA_JANDICE                = 1,
    DATA_RATTLEGORE             = 2,
    DATA_LILIAN                 = 3,
    DATA_GANDLING               = 4,

    // ObjectData
    DATA_PHYLACTERY             = 10,
    DATA_ICE_WALL               = 11,
    DATA_GANDLING_INTRO         = 12,
    DATA_TALKING_SKULL          = 13,
    DATA_CHILLHEART_DOOR        = 14,
    DATA_LILIAN_CHEST           = 15,

    // GetData: 1 as soon as Darkmaster Gandling and Lilian Voss have left the hall of Rattlegore
    DATA_HALL_FREE              = 20,
    // SetGuidData: this player is sent into one of the six rooms. GetData: how many rooms can take somebody
    DATA_LESSON                 = 21,

    // ObjectData: the doors of the six rooms, DATA_ROOM_DOOR + SMCRooms
    DATA_ROOM_DOOR              = 30
};

enum SMCActions
{
    // Shared
    ACTION_START                = 1,            // phylactery, ice wall
    ACTION_STOP                 = 2,            // phylactery, ice wall
    // Chillheart
    ACTION_PHYLACTERY_DEAD      = 3,
    // Lilian Voss
    ACTION_CAPTIVE              = 4,            // Gandling has brought her to the place of the ritual
    ACTION_FIGHT                = 5,
    ACTION_RAISED               = 6,            // her soul is back
    // Gandling at the ritual
    ACTION_TALK                 = 7,
    ACTION_RITUAL               = 8,            // Lilian went back to her place
    ACTION_LEAVE                = 9
};

enum SMCCreatures
{
    // Instructor Chillheart
    NPC_CHILLHEART              = 58633,
    NPC_PHYLACTERY              = 58664,
    NPC_ICE_WALL                = 68291,
    NPC_FRIGID_GRASP            = 57860,
    NPC_BOOK_SPOT               = 58917,
    NPC_TOME_ARCANE             = 59707,
    NPC_TOME_FIRE               = 66240,
    NPC_TOME_SHADOW             = 59227,
    NPC_ARCANE_BOMB_FALLING     = 59711,
    NPC_ARCANE_BOMB_MARK        = 58753,
    NPC_ACOLYTE                 = 58757,
    NPC_NEOPHYTE                = 58823,

    // Jandice Barov
    NPC_JANDICE                 = 59184,
    NPC_JANDICE_ILLUSION        = 59220,
    NPC_GRAVITY_FLUX            = 67272,
    NPC_CANDLESTICK_MAGE        = 59467,
    NPC_BRITTLE_SKELETON        = 59503,

    // Rattlegore
    NPC_RATTLEGORE              = 59153,
    NPC_BONEWEAVER              = 59193,
    NPC_WOVEN_BONEGUARD         = 59242,
    NPC_BONE_PILE               = 59304,
    NPC_SOULFLAME               = 59316,

    // Lilian Voss
    NPC_LILIAN                  = 59200,
    NPC_LILIAN_SOUL             = 58791,
    NPC_GANDLING_INTRO          = 58875,
    NPC_CARVER                  = 59368,
    NPC_MEAT_GRAFT              = 59980,

    // Darkmaster Gandling
    NPC_GANDLING                = 59080,
    NPC_FAILED_STUDENT          = 59078,
    NPC_FRESH_SUBJECT           = 59099,
    NPC_EXPIRED_SUBJECT         = 59100,

    NPC_TALKING_SKULL           = 64562,
    NPC_ALEXEI_BAROV            = 64683
};

enum SMCGameObjects
{
    GO_CHILLHEART_INTRO_DOOR    = 211259,
    GO_CHILLHEART_EXIT_DOOR     = 211258,
    GO_JANDICE_DOOR             = 211257,
    GO_RATTLEGORE_DOOR          = 211256,
    GO_RATTLEGORE_EXIT_DOOR     = 211262,
    GO_LILIAN_DOOR              = 211261,
    GO_LILIAN_CHEST_DOOR        = 210781,
    GO_LILIAN_EXIT_DOOR         = 210771,
    GO_GANDLING_DOOR_1          = 211260,
    GO_GANDLING_DOOR_2          = 210789,
    GO_COFFER                   = 211277,       // the Coffer of Forgotten Souls
    GO_ROOM_EAST_LOW            = 210783,
    GO_ROOM_NORTH_LOW           = 210784,
    GO_ROOM_WEST_LOW            = 210788,
    GO_ROOM_EAST_HIGH           = 210785,
    GO_ROOM_NORTH_HIGH          = 210787,
    GO_ROOM_WEST_HIGH           = 210786
};

// Darkmaster Gandling's side rooms: one of each pair on the floor of his hall, one on its gallery
enum SMCRooms : uint8
{
    ROOM_EAST_LOW,
    ROOM_NORTH_LOW,
    ROOM_WEST_LOW,
    ROOM_EAST_HIGH,
    ROOM_NORTH_HIGH,
    ROOM_WEST_HIGH,

    ROOM_COUNT,
    ROOM_NONE = ROOM_COUNT
};

// Where a lesson begins, one place per room (the dump's stalkers 59167)
Position const RoomPos[ROOM_COUNT] =
{
    {  30.6f, 132.5f, 74.0f, 4.71f },
    { -19.2f,  57.7f, 74.1f, 0.0f  },
    {  30.7f, -12.7f, 71.3f, 1.57f },
    {  31.3f, 145.5f, 83.9f, 4.71f },
    { -55.1f,  57.9f, 83.9f, 0.0f  },
    {  31.1f, -28.2f, 83.9f, 1.57f }
};

Position const GandlingHallPos = { 38.0f, 57.8f, 74.2f, 3.14f };    // before him, where a pupil comes back to
Position const RitualLilianPos = { 200.17f, 83.82f, 107.76f, 1.56f };
Position const RitualGandlingPos = { 220.98f, 68.88f, 109.64f, 2.25f };

template <class AI, class T>
inline AI* GetSMCAI(T* obj)
{
    return GetInstanceAI<AI>(obj, SMCScriptName);
}

#define RegisterSMCCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetSMCAI)
}

namespace DCPandariaSMC
{
// True for a playerbot: it does not click what it has to click.
inline bool IsBot(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

inline bool CanFight(Player const* player)
{
    return player && player->IsAlive() && !player->IsGameMaster();
}

// The living players around a place, without game masters.
inline std::vector<Player*> GetFighters(Map* map, Position const& center, float radius)
{
    std::vector<Player*> fighters;
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (CanFight(player) && player->IsWithinDist3d(&center, radius))
                fighters.push_back(player);

    return fighters;
}

inline Player* RandomFighter(Map* map, Position const& center, float radius)
{
    std::vector<Player*> const fighters = GetFighters(map, center, radius);
    return fighters.empty() ? nullptr : fighters[urand(0, uint32(fighters.size()) - 1)];
}

// Bots who are not in the room when its fight begins are taken in: the door closes behind the others. The halls end at
// doors to the north and south, so the borders are given with the radius.
inline void GatherBots(Map* map, Position const& spot, float radius, float minY = -1000.0f, float maxY = 1000.0f)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (CanFight(player) && IsBot(player) && !player->GetMovementMgr().IsBeingTeleported()
                && (!player->IsWithinDist3d(&spot, radius) || player->GetPositionY() < minY
                    || player->GetPositionY() > maxY))
                player->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(),
                    spot.GetOrientation());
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

// Bosses are neither pushed nor pulled away.
inline void MakeSteadfast(Creature* creature)
{
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK_DEST, true);
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_PULL_TOWARDS, true);
    creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_PULL_TOWARDS_DEST, true);
}

// Kills a creature the script ends, as the players' kill. The core pays loot, experience and credit only when players
// did half of its health in damage, and a blow the script takes back does not count there.
inline void KillForPlayers(Creature* creature, float radius)
{
    if (!creature->IsAlive())
        return;

    if (!creature->hasLootRecipient())
    {
        std::vector<Player*> const fighters = GetFighters(creature->GetMap(), creature->GetPosition(), radius);
        if (!fighters.empty())
            creature->SetLootRecipient(fighters.front());
    }

    creature->LowerPlayerDamageReq(creature->GetMaxHealth());

    // By a player's hand when there is one: the seasonal chest does not count a creature that kills itself
    Player* killer = creature->GetLootRecipient();
    if (killer && killer->IsInMap(creature))
        Unit::Kill(killer, creature);
    else
        creature->KillSelf();
}

// The side room of Darkmaster Gandling's hall a place lies in, its corridor included; ROOM_NONE elsewhere.
inline uint8 RoomOf(Position const& pos)
{
    float const x = pos.GetPositionX();
    float const y = pos.GetPositionY();
    float const z = pos.GetPositionZ();
    if (z < 66.0f || z > 95.0f)
        return ScholomanceMoP::ROOM_NONE;

    bool const high = z > 79.0f;
    // The low doors lie 21 yards from the middle of the hall, those on the gallery 29
    float const reach = high ? 29.5f : 22.0f;
    float const east = y - 57.8f;
    float const south = x - 30.8f;

    if (std::fabs(south) < 25.0f && east > reach)
        return high ? ScholomanceMoP::ROOM_EAST_HIGH : ScholomanceMoP::ROOM_EAST_LOW;
    if (std::fabs(south) < 25.0f && -east > reach + (high ? 0.0f : 2.0f))
        return high ? ScholomanceMoP::ROOM_WEST_HIGH : ScholomanceMoP::ROOM_WEST_LOW;
    if (std::fabs(east) < 25.0f && -south > reach)
        return high ? ScholomanceMoP::ROOM_NORTH_HIGH : ScholomanceMoP::ROOM_NORTH_LOW;

    return ScholomanceMoP::ROOM_NONE;
}
}

#endif // DEF_SCHOLOMANCE_MOP_DC_H
