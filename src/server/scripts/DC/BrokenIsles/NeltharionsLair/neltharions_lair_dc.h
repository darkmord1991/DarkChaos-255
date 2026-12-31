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
 * Neltharion's Lair (map 1458): ids, places, the instance AI factory and the small helpers the files of this folder
 * share.
 *
 * Follows LegionCore Reforged (scripts/BrokenIsles/Dungeons/NeltharionsLair) and, for places, HavenCore
 * (scripts/BrokenIsles/NeltharionsLair). Both rest on TrinityCore, which is GPL-2.0-or-later. The code is written for
 * AzerothCore.
 */

#ifndef DEF_NELTHARIONS_LAIR_DC_H
#define DEF_NELTHARIONS_LAIR_DC_H

#include "Creature.h"
#include "CreatureAIImpl.h"
#include "CreatureTextMgr.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "Position.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "TemporarySummon.h"
#include "WorldSession.h"
#include <array>
#include <cmath>
#include <vector>

namespace NeltharionsLair
{
#define NLScriptName "instance_neltharions_lair_dc"
constexpr char const* DataHeader = "NLDC";

uint32 const MapNeltharionsLair = 1458;
uint32 const EncounterCount = 4;

enum NLDataTypes
{
    // Encounters (DungeonEncounter bits 0-3). Also the ObjectData types of the bosses.
    DATA_ROKMORA                = 0,
    DATA_ULAROGG                = 1,
    DATA_NARAXAS                = 2,
    DATA_DARGRUL                = 3,

    DATA_NARAXAS_FLOOR          = 10,
    DATA_HAMMER                 = 11
};

enum NLCreatures
{
    NPC_ROKMORA                 = 91003,
    NPC_ULAROGG                 = 91004,
    NPC_NARAXAS                 = 91005,
    NPC_DARGRUL                 = 91007,

    NPC_NAVARROGG               = 100700,
    NPC_EBONHORN_START          = 100701,
    NPC_EBONHORN                = 113526,
    NPC_ULAROGG_INTRO           = 105300,
    NPC_INTRO_SHAPER            = 105766,

    NPC_BLIGHTSHARD_SKITTER     = 97720,
    NPC_BELLOWING_IDOL          = 98081,
    NPC_MOUNTAIN_IDOL           = 100818,
    NPC_HELPER                  = 105811,       // invisible: carries the look of a ground effect
    NPC_WORMSPEAKER_DEVOUT      = 101075,
    NPC_MOLTEN_CHARSKIN         = 101476,
    NPC_CRYSTAL_WALL            = 101593,
    NPC_LAVA_GEYSER             = 108926,

    NPC_UNDERSTONE_DRUDGE       = 92350,
    NPC_DRUMS_OF_WAR            = 92387
};

enum NLGameObjects
{
    GO_ROKMORA_DOOR             = 248871,
    GO_ULAROGG_EXIT             = 248765,
    GO_ULAROGG_ENTRANCE         = 248763,
    GO_NARAXAS_ENTRANCE         = 248764,
    GO_NARAXAS_FLOOR            = 248851,
    GO_HAMMER_OF_KHAZGOROTH     = 250548
};

enum NLSharedSpells
{
    SPELL_BURNING_HATRED        = 200154        // the mark of a Charskin and a Demolisher on the one they hunt
};

// ---- the way through the lair ---------------------------------------------------------------------------------------

// The lair is five floors that only a fall or the river joins: the ledge at the entrance, the cavern below the
// waterfall, Rokmora's hall, everything from the river's end to Naraxas, and the Underking's cave below her.
enum NLSections : uint8
{
    SECTION_LEDGE               = 0,
    SECTION_CAVERN              = 1,
    SECTION_ROKMORA             = 2,
    SECTION_MARKET              = 3,
    SECTION_UNDERKING           = 4,

    SECTION_COUNT
};

struct Gate
{
    Position Before;                    // where the way ends
    float Radius;
    Position After;                     // where it goes on
    uint32 Boss;                        // has to be dead; EncounterCount: none
};

// Gates[n] leads out of section n.
std::array<Gate, SECTION_COUNT - 1> const Gates =
{{
    { { 2958.0f, 1000.0f, 367.5f },  60.0f, { 2946.2f, 1120.3f, 105.2f, 1.60f },  EncounterCount },
    { { 2950.0f, 1315.0f, 93.0f },   50.0f, { 2945.4f, 1342.3f, -2.1f, 2.48f },   EncounterCount },
    { { 2828.0f, 1334.0f, -2.8f },   45.0f, { 2564.7f, 1487.6f, -54.2f, 1.30f },  DATA_ROKMORA   },
    { { 3000.0f, 1815.0f, -60.5f },  60.0f, { 2954.0f, 1868.6f, -173.8f, 2.40f }, DATA_NARAXAS   }
}};

Position const MarketStart              = { 2793.01f, 1669.81f, -39.95f, 0.0f };    // behind Ularogg
Position const NaraxasGuidePlace        = { 3015.01f, 1802.78f, -61.26f, 2.24f };

inline uint8 SectionOf(WorldObject const* obj)
{
    float const z = obj->GetPositionZ();
    if (z > 200.0f)
        return SECTION_LEDGE;
    if (z > 40.0f)
        return SECTION_CAVERN;
    if (z < -110.0f)
        return SECTION_UNDERKING;
    if (z > -28.0f && obj->GetPositionX() > 2700.0f && obj->GetPositionY() < 1480.0f)
        return SECTION_ROKMORA;

    return SECTION_MARKET;
}

inline bool IsGateOpen(InstanceScript const* instance, uint8 gate)
{
    if (gate >= Gates.size())
        return false;

    uint32 const boss = Gates[gate].Boss;
    return boss == EncounterCount || instance->GetBossState(boss) == DONE;
}

inline void SendTo(Player* player, Position const& place)
{
    player->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), place.GetOrientation());
}

template <class AI, class T>
inline AI* GetNLAI(T* obj)
{
    return GetInstanceAI<AI>(obj, NLScriptName);
}

#define RegisterNLCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetNLAI)

// ---- small helpers --------------------------------------------------------------------------------------------------

// True for a playerbot: it neither clicks what it has to click nor hides behind a crystal by itself.
inline bool IsBot(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

// The living players of the map without game masters.
inline std::vector<Player*> LivingPlayers(Map* map)
{
    std::vector<Player*> players;
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster() && !player->GetMovementMgr().IsBeingTeleported())
                players.push_back(player);

    return players;
}

inline bool IsBotsOnly(Map* map)
{
    for (auto const& ref : map->GetPlayers())
        if (Player* player = ref.GetSource())
            if (!IsBot(player))
                return false;

    return true;
}

// Talk() that the whole lair reads: a creature's say reaches 25 yards.
inline void SayToMap(Creature* speaker, uint8 group, WorldObject const* target = nullptr)
{
    if (!speaker || sCreatureTextMgr->GetLocalizedChatString(speaker->GetEntry(), GENDER_MALE, group, 0,
        DEFAULT_LOCALE).empty())
        return;

    sCreatureTextMgr->SendChat(speaker, group, target, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_MAP);
}

// Turns the unit on the client and on the server at once; cones and lines read the server's angle.
inline void FaceNow(Unit* unit, WorldObject const* target)
{
    float const angle = unit->GetAngle(target);
    unit->SetOrientation(angle);
    unit->SetFacingTo(angle);
}

// A place on the floor around the centre, not behind a wall.
inline Position FloorSpotNear(WorldObject* centre, float minDist, float maxDist)
{
    return centre->GetFirstCollisionPosition(frand(minDist, maxDist), frand(0.0f, 2.0f * float(M_PI)));
}

// ---- the bosses -----------------------------------------------------------------------------------------------------

// What the four bosses share: the frame of the encounter and a leash around the home place.
struct NLBossAI : public BossAI
{
    NLBossAI(Creature* creature, uint32 bossId, float leash) : BossAI(creature, bossId), _leash(leash) { }

    void Reset() override
    {
        _Reset();
        ResetFight();
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        StartFight(who);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        EndFight();
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsInCombat() && !me->IsInEvadeMode() && me->GetDistance(me->GetHomePosition()) > _leash)
        {
            EnterEvadeMode(EVADE_REASON_BOUNDARY);
            return;
        }

        BossAI::UpdateAI(diff);
    }

protected:
    virtual void ResetFight() { }
    virtual void StartFight(Unit* /*who*/) { }
    virtual void EndFight() { }

    // Somebody else than the tank, the tank when nobody else is there.
    Unit* RandomTarget(float range, bool withTank = false)
    {
        Unit* target = nullptr;
        if (!withTank)
            target = SelectTarget(SelectTargetMethod::Random, 0, range, true, false);
        return target ? target : SelectTarget(SelectTargetMethod::Random, 0, range, true);
    }

private:
    float const _leash;
};
}

#endif // DEF_NELTHARIONS_LAIR_DC_H
