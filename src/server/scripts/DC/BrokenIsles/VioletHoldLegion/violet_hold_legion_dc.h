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
 * Assault on Violet Hold (map 1544): ids, places, the instance AI factory and the small helpers the files of this
 * folder share.
 *
 * Follows LegionCore Reforged (scripts/BrokenIsles/Dungeons/VioletHoldLegion). It rests on LegionCore and TrinityCore,
 * which are GPL-2.0-or-later. The numbers of a step (points of the invaders, places of portals and cells, texts) are
 * those of its header; the code is written for AzerothCore.
 *
 * Not to be mixed up with the Violet Hold of WotLK (map 608, scripts/Northrend/VioletHold): nothing here touches it.
 */

#ifndef DEF_VIOLET_HOLD_LEGION_DC_H
#define DEF_VIOLET_HOLD_LEGION_DC_H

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

namespace VioletHoldLegion
{
#define VHLScriptName "instance_violet_hold_legion"
constexpr char const* DataHeader = "VHL";

uint32 const MapVioletHoldLegion = 1544;
uint32 const EncounterCount = 8;
uint8 const StepCount = 3;

enum VHLDataTypes
{
    // Encounters (DungeonEncounter bits 0-7). Also the ObjectData types of the bosses.
    DATA_SHIVERMAW              = 0,
    DATA_KAAHRJ                 = 1,
    DATA_MILLIFICENT            = 2,
    DATA_FESTERFACE             = 3,
    DATA_SAELORN                = 4,
    DATA_ANUBESSET              = 5,
    DATA_THALENA                = 6,
    DATA_BETRUG                 = 7,

    // Get/SetData
    DATA_EVENT_STATE            = 10,           // an EncounterState: NOT_STARTED, SPECIAL, IN_PROGRESS, FAIL, DONE
    DATA_BOTS_ONLY              = 11,           // 1 while no living player with a game client is here

    // Creatures and objects
    DATA_SINCLARI               = 20,
    DATA_MAIN_DOOR              = 21,
    DATA_CELL_DOOR              = 30            // + the boss: its cell
};

// Which bosses this run has (boss + 1, 0 = not drawn yet)
enum VHLPersistentData
{
    PERSIST_BOSS_1              = 0,
    PERSIST_BOSS_2,
    PERSIST_BOSS_3,

    PERSIST_DATA_COUNT
};

enum VHLCreatures
{
    NPC_SHIVERMAW               = 101951,
    NPC_KAAHRJ                  = 101950,
    NPC_MILLIFICENT             = 101976,
    NPC_FESTERFACE              = 101995,
    NPC_SAELORN                 = 102387,
    NPC_ANUBESSET               = 102246,
    NPC_THALENA                 = 102431,
    NPC_BETRUG                  = 102446,

    NPC_SINCLARI                = 102278,
    NPC_GUARD                   = 102266,
    NPC_PORTAL                  = 102279,
    NPC_INTRO_PORTAL            = 102281,
    NPC_LORD_MALGATH            = 102282,

    NPC_INTRO_RAVENER           = 102269,
    NPC_INTRO_INVADER           = 102270,
    NPC_INTRO_DESTROYER         = 102272,
    NPC_INTRO_INFILTRATOR       = 102273,

    NPC_FELGUARD_DESTROYER      = 102368,
    NPC_FELSTALKER_RAVENER      = 102369,
    NPC_EREDAR_INVADER          = 102370,
    NPC_SHADOW_COUNCIL_WARLOCK  = 102380,

    NPC_INFILTRATOR_ASSASSIN    = 102395,
    NPC_WRATHLORD_BULWARK       = 102397,
    NPC_BLAZING_INFERNAL        = 102398,
    NPC_EREDAR_SHADOW_MENDER    = 102400,

    NPC_KEEPER_AXE              = 102302,
    NPC_GUARDIAN_SOULS          = 102335,
    NPC_KEEPER_DREADLORD        = 102336,
    NPC_GUARDIAN_EYES           = 102337,

    NPC_EYEBOMB                 = 103146,
    NPC_SOUL_VORTEX             = 103312,
    NPC_SHADOW_BEAST            = 103561
};

enum VHLGameObjects
{
    GO_MAIN_DOOR                = 247002,
    GO_ACTIVATION_CRYSTAL       = 193611,       // the four in the hall
    GO_INTRO_CRYSTAL            = 193615,

    GO_CELL_SHIVERMAW           = 246999,
    GO_CELL_KAAHRJ              = 247000,
    GO_CELL_MILLIFICENT         = 246990,
    GO_CELL_FESTERFACE          = 246998,
    GO_CELL_SAELORN             = 246993,
    GO_CELL_ANUBESSET           = 247385,
    GO_CELL_THALENA             = 246997
};

enum VHLSharedSpells
{
    SPELL_ARCANE_LIGHTNING      = 57930,        // the picture only
    SPELL_PORTAL_CHANNEL        = 202268,
    SPELL_ESSENCE               = 202781        // Thal'ena: Essence of the Blood Princess
};

enum VHLActions
{
    // Bosses
    ACTION_RELEASED             = 1,            // the cell is open: come out and fight
    ACTION_CAGED,                               // the group failed: back into the cell

    // Guards and Sinclari
    ACTION_RETREAT,
    ACTION_RETURN,

    // Invaders and keepers
    ACTION_MARCH                                // on to the main door
};

enum VHLAIData
{
    DATA_AT_DOOR                = 1             // 1 while an invader works on the seal of the main door
};

enum VHLPoints
{
    POINT_START_SPOT            = 100,
    POINT_DOOR,
    POINT_AIR,
    POINT_GROUND
};

struct BossPlace
{
    uint32 Entry;
    Position Cell;                              // where it waits
    Position Start;                             // where it walks to and fights from
};

// Indexed by the encounter
std::array<BossPlace, EncounterCount> const BossPlaces =
{{
    { NPC_SHIVERMAW,   { 4584.25f, 3953.36f, 78.05f,  0.87f }, { 4598.52f, 3973.44f, 77.96f, 0.95f } },
    { NPC_KAAHRJ,      { 4639.03f, 3933.32f, 87.06f,  1.61f }, { 4638.79f, 3955.60f, 86.97f, 1.61f } },
    { NPC_MILLIFICENT, { 4652.85f, 4057.39f, 78.03f,  4.25f }, { 4650.04f, 4051.10f, 77.97f, 4.25f } },
    { NPC_FESTERFACE,  { 4682.18f, 4076.76f, 86.59f,  4.13f }, { 4669.23f, 4060.56f, 86.48f, 4.03f } },
    { NPC_SAELORN,     { 4708.36f, 4014.38f, 91.81f,  3.08f }, { 4691.27f, 4014.39f, 91.72f, 3.14f } },
    { NPC_ANUBESSET,   { 4693.14f, 3957.83f, 70.25f,  2.37f }, { 4672.41f, 3976.15f, 69.96f, 2.37f } },
    { NPC_THALENA,     { 4616.37f, 4082.22f, 82.72f,  4.98f }, { 4619.39f, 4071.58f, 82.64f, 4.98f } },
    { NPC_BETRUG,      { 4692.00f, 4006.37f, 115.68f, 3.00f }, { 4663.58f, 4014.95f, 82.72f, 3.01f } }
}};

Position const HallInsideDoor   = { 4577.63f, 4015.38f, 83.60f, 6.27f };
Position const GuardExit        = { 4556.62f, 4015.16f, 83.67f, 3.14f };
Position const DoorSeal         = { 4585.82f, 4015.32f, 83.47f, 3.14f };
Position const HallCentre       = { 4628.95f, 4013.66f, 77.97f, 3.08f };

template <class AI, class T>
inline AI* GetVHLAI(T* obj)
{
    return GetInstanceAI<AI>(obj, VHLScriptName);
}

#define RegisterVHLCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetVHLAI)

// ---- small helpers --------------------------------------------------------------------------------------------------

// True for a playerbot: it neither clicks what it has to click nor steps out of a mark by itself.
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

// Talk() that the whole hall reads: it is more than 100 yards wide and a creature's say reaches 25.
inline void SayToMap(Creature* speaker, uint8 group, WorldObject const* target = nullptr)
{
    if (!speaker || sCreatureTextMgr->GetLocalizedChatString(speaker->GetEntry(), GENDER_MALE, group, 0,
        DEFAULT_LOCALE).empty())
        return;

    sCreatureTextMgr->SendChat(speaker, group, target, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_MAP);
}

// 3.3.5 has no areas that hold an aura on whoever stands in them (Legion's aura 395): the owner's script calls this
// twice a second, and the aura ends by itself soon after the player has left the circle.
inline void HoldAuraInside(Unit* owner, float radius, uint32 spellId, int32 hold = 1600)
{
    for (Player* player : LivingPlayers(owner->GetMap()))
    {
        if (!player->IsWithinDist3d(owner, radius))
            continue;

        Aura* aura = player->GetAura(spellId, owner->GetGUID());
        if (!aura)
        {
            aura = owner->AddAura(spellId, player);
            if (aura)
                aura->SetMaxDuration(hold);
        }

        if (aura)
            aura->SetDuration(hold);
    }
}

// Turns the unit on the client and on the server at once; cones and lines read the server's angle.
inline void FaceNow(Unit* unit, float angle)
{
    unit->SetOrientation(angle);
    unit->SetFacingTo(angle);
}

// A place on the floor around the centre, not behind a wall.
inline Position FloorSpotNear(WorldObject* centre, float minDist, float maxDist)
{
    return centre->GetFirstCollisionPosition(frand(minDist, maxDist), frand(0.0f, 2.0f * float(M_PI)));
}

// ---- the prisoners --------------------------------------------------------------------------------------------------

// What the eight bosses share: they sit in their cell, passive and out of reach, until the event lets them out, and a
// group that dies puts them back. A boss that loses its target while somebody still lives only starts its fight again.
struct VHLBossAI : public BossAI
{
    VHLBossAI(Creature* creature, uint32 bossId) : BossAI(creature, bossId), _boss(bossId) { }

    void InitializeAI() override
    {
        BossAI::InitializeAI();
        Lock();
    }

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

    void DoAction(int32 action) override
    {
        if (!me->IsAlive())
            return;

        if (action == ACTION_RELEASED && !_free)
        {
            _free = true;
            _walkOut = 0;
            me->setActive(true);
            me->SetVisible(true);
            me->SetHomePosition(BossPlaces[_boss].Start);
            WalkOut();
        }
        else if (action == ACTION_CAGED)
        {
            Position const& cell = BossPlaces[_boss].Cell;
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            Lock();
            me->InterruptNonMeleeSpells(true);
            me->RemoveAllAuras();
            me->CombatStop(true);
            me->GetThreatMgr().ClearAllThreat();
            EngagementOver();
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
            me->SetHomePosition(cell);
            me->NearTeleportTo(cell.GetPositionX(), cell.GetPositionY(), cell.GetPositionZ(), cell.GetOrientation());
            me->ClearUnitState(UNIT_STATE_EVADE);
            me->SetFullHealth();
            Reset();
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (id == POINT_START_SPOT && (type == POINT_MOTION_TYPE || type == EFFECT_MOTION_TYPE))
            Unlock();
    }

    void UpdateAI(uint32 diff) override
    {
        // The walk out of the cell is a few yards. Should its end never be told, the fight begins all the same.
        if (_free && !_unlocked)
        {
            _walkOut += diff;
            if (_walkOut >= 12000)
                Unlock();
            return;
        }

        if (!_unlocked)
            return;

        BossAI::UpdateAI(diff);
    }

protected:
    virtual void ResetFight() { }
    virtual void StartFight(Unit* /*who*/) { }
    virtual void EndFight() { }

    virtual void WalkOut()
    {
        me->SetWalk(false);
        me->GetMotionMaster()->MovePoint(POINT_START_SPOT, BossPlaces[_boss].Start);
    }

    void Unlock()
    {
        if (_unlocked || !_free)
            return;

        _unlocked = true;
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
        if (instance->GetData(DATA_BOTS_ONLY))
            DoZoneInCombat();
    }

    void Lock()
    {
        _free = false;
        _unlocked = false;
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetImmuneToAll(true);
    }

    bool IsFree() const { return _free; }

    // Somebody else than the tank, the tank when nobody else is there.
    Unit* RandomTarget(float range, bool withTank = false)
    {
        Unit* target = nullptr;
        if (!withTank)
            target = SelectTarget(SelectTargetMethod::Random, 0, range, true, false);
        return target ? target : SelectTarget(SelectTargetMethod::Random, 0, range, true);
    }

private:
    uint32 const _boss;
    uint32 _walkOut = 0;
    bool _free = false;
    bool _unlocked = false;
};
}

#endif // DEF_VIOLET_HOLD_LEGION_DC_H
