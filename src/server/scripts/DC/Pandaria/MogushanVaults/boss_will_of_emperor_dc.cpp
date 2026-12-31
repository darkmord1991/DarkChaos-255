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
 * Mogu'shan Vaults (map 1008): Will of the Emperor.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/MogushanVault/boss_will_of_emperor.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_ancient_mogu_machine           creature 60648 (runs the fight)
 *   boss_jin_qin_xi                    creatures 60399 Qin-xi, 60400 Jan-xi
 *   npc_woe_add_generic                creatures 60396 Rage, 60397 Strength, 60398 Courage
 *   npc_woe_titan_spark                creature 60480
 *   go_ancien_control_console          gameobject 211584
 *   spell_devastating_arc_eff          spell 116835
 *   spell_woe_stomp                    spell 116969
 *   spell_energizing_smash             spell 116550
 *
 * The fight: the console wakes the terracotta army. Waves of the Emperor's Rage (hunts one player), Strength (a cone
 * in front of it that grows) and Courage (a shield in front, hunts a tank) leap out of the alcoves. After a minute
 * and a half Qin-xi and Jan-xi join, who share their health. Each of them strikes a Devastating Combo of five blows
 * (heroic: ten) every half minute: arc left, right, ahead, or a stomp. Every few minutes gas fills the room; heroic:
 * all the time.
 *
 * DC deltas vs LoA:
 *   * The machine runs the encounter: state, waves, gas, wipe and victory in one place. In LoA both bosses set the
 *     state, and each evaded for itself.
 *   * Opportunistic Strike needs no button: who avoids every blow of a combo strikes back by himself with the last one.
 *     Growing Opportunity counts the avoided blows on the player's bar.
 *   * The bosses strike the combo themselves. LoA put a second creature (60575) on their back to have two casts at
 *     once.
 *   * Bots stand still in a combo, a smash and an explosion; each takes only a part of a bot's health.
 *   * The Emperor's Courage was called into the alcoves of the Strength; it has its own.
 *   * Its shield takes nine tenths of the damage from the front, but not of that from bots, who do not walk around it.
 *   * Limits: at most 8 (25 players: 16) of the Rage, 4 (8) of the others and 10 sparks at a time; a wave waits for
 *     room.
 *   * Whoever stays on the upper gallery is thrown down into the arena every two seconds, not only once.
 *   * If only bots are in the room, the console works by itself after ten seconds.
 *   * The magnetic armour pulls back the one it holds. LoA's row for Qin-xi's pull (116919) belongs to a keg race.
 *   * Titan Gas: the machine itself hurts the players in the arena once a second and gives them half again as much
 *     damage (116782). The spells 116779 and 118320 would search 500 yards three times a second; 116803 aims at
 *     creatures, LoA turned it to the players, who got 25 % more on top.
 *   * No lightning between the alcoves (127732, creature 55091) and no achievement. No berserk, as in LoA.
 */

#include "Containers.h"
#include "Creature.h"
#include "EventMap.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include "../pandaria_script_helpers.h"
#include "mogushan_vaults_dc.h"
#include <algorithm>
#include <array>
#include <list>
#include <vector>

using namespace MogushanVaults;

namespace
{
enum WillSpells
{
    // Qin-xi, Jan-xi
    SPELL_STOMP                     = 116969,
    SPELL_ARC_LEFT                  = 117003,
    SPELL_ARC_RIGHT                 = 117005,
    SPELL_ARC_CENTER                = 117006,
    SPELL_DEVASTATING_ARC           = 116835,       // the blow the three of them trigger
    SPELL_MAGNETIC_ARMOR_QIN        = 116815,
    SPELL_MAGNETIZED_QIN            = 116818,
    SPELL_MAGNETIC_ARMOR_JAN        = 117193,
    SPELL_MAGNETIZED_JAN            = 117195,
    SPELL_GROWING_OPPORTUNITY       = 117854,
    SPELL_OPPORTUNISTIC_STRIKE      = 116809,

    // Ancient Mogu Machine
    SPELL_TITAN_GAS                 = 116782,

    // The Emperor's Rage, Courage and Strength
    SPELL_FOCUSED_ASSAULT           = 116525,
    SPELL_UNARMORED                 = 116535,
    SPELL_FOCUSED_DEFENSE           = 116778,
    SPELL_IMPEDING_THRUST           = 117485,
    SPELL_HALF_PLATE                = 116537,
    SPELL_PHALANX_WALL              = 116549,
    SPELL_ENERGIZING_SMASH          = 116550,
    SPELL_ENERGIZED                 = 116605,
    SPELL_FULL_PLATE                = 116540,

    // Titan Spark
    SPELL_FOCUSED_ENERGY            = 116829,
    SPELL_ENERGY_OF_CREATION        = 116805,

    // Stock pictures
    SPELL_SKYBEAM                   = 45213,        // Lightning Stormcloud Visual
    SPELL_SPAWN_IN                  = 41232,        // Teleport Visual Only
    SPELL_EXPLOSION                 = 35426,        // Arcane Explosion Visual
    SPELL_STRIKE_MARK               = 64469         // Void Zone Visual (46265 leaves a Dark Fiend behind)
};

enum WillEvents
{
    // Ancient Mogu Machine
    EVENT_BEGIN                     = 1,
    EVENT_CHECK_ROOM,
    EVENT_SUMMON_RAGE,
    EVENT_SUMMON_HEAVY,
    EVENT_SUMMON_BOSSES,
    EVENT_TITAN_GAS,
    EVENT_TITAN_GAS_TICK,
    EVENT_TITAN_GAS_END,

    // The way out of an alcove
    EVENT_SPAWN_IN,
    EVENT_SHOW,
    EVENT_LEAP,
    EVENT_FIGHT,

    // Qin-xi, Jan-xi
    EVENT_POWER,
    EVENT_MAGNETIC_ARMOR,

    // The Emperor's Strength and Courage
    EVENT_ENERGIZING_SMASH,
    EVENT_IMPEDING_THRUST,
    EVENT_CHECK_TARGET
};

enum WillActions
{
    ACTION_CONSTRUCT_APPEAR         = 100
};

enum WillTexts
{
    TALK_ENDLESS_ARMY               = 0,
    TALK_RAGE                       = 1,
    TALK_STRENGTH                   = 2,
    TALK_COURAGE                    = 3,
    TALK_TITAN_GAS_START            = 4,
    TALK_TITAN_GAS_END              = 5,
    TALK_EMPERORS_WILL              = 6,
    TALK_ANNOUNCE_BOSSES            = 7,
    TALK_ANNOUNCE_STRENGTH          = 8,
    TALK_ANNOUNCE_COURAGE           = 9,
    TALK_ANNOUNCE_GAS               = 10,
    TALK_MACHINE_HUMS               = 11
};

enum WillMisc
{
    DISPLAY_INVISIBLE               = 11686,
    POINT_LANDING                   = 1
};

Position const ArenaCenter = { 3869.67f, 1550.34f, 362.282f, 0.0f };
Position const ConsolePlace = { 3942.4f, 1550.3f, 369.6f, 0.0f };
float const ArenaRadius = 81.5f;
float const ArenaFloor = 362.19f;
float const GalleryHeight = 369.0f;
float const DodgeReach = 20.0f;

std::array<Position, 6> const RageAlcoves =
{ {
    { 3814.52f, 1537.23f, 398.33f, 0.19f },
    { 3813.38f, 1550.42f, 398.33f, 6.27f },
    { 3814.84f, 1563.42f, 398.33f, 6.08f },
    { 3814.64f, 1537.17f, 367.72f, 0.19f },
    { 3813.38f, 1550.36f, 367.72f, 6.27f },
    { 3814.87f, 1563.53f, 367.72f, 6.07f }
} };

std::array<Position, 8> const StrengthAlcoves =
{ {
    { 3835.68f, 1598.06f, 398.91f, 5.45f },
    { 3853.23f, 1608.38f, 398.91f, 5.13f },
    { 3835.51f, 1598.20f, 368.30f, 5.45f },
    { 3853.45f, 1607.81f, 368.30f, 5.13f },
    { 3835.31f, 1502.10f, 398.91f, 0.82f },
    { 3853.10f, 1491.93f, 398.91f, 1.14f },
    { 3835.22f, 1501.85f, 368.30f, 0.82f },
    { 3853.05f, 1492.02f, 368.30f, 1.14f }
} };

std::array<Position, 8> const CourageAlcoves =
{ {
    { 3874.45f, 1612.35f, 398.91f, 4.79f },
    { 3895.20f, 1612.17f, 398.91f, 4.46f },
    { 3874.43f, 1611.79f, 368.30f, 4.79f },
    { 3895.31f, 1612.18f, 368.30f, 4.46f },
    { 3874.40f, 1488.01f, 398.91f, 1.48f },
    { 3895.32f, 1487.56f, 398.91f, 1.81f },
    { 3874.36f, 1487.67f, 368.30f, 1.48f },
    { 3895.39f, 1487.81f, 368.30f, 1.81f }
} };

std::vector<Player*> GetArenaFighters(Unit const* unit)
{
    return DCPandariaMSV::GetFighters(unit->GetMap(), ArenaCenter, ArenaRadius);
}

bool IsWillInProgress(InstanceScript const* instance)
{
    return instance && instance->GetBossState(DATA_WILL_OF_EMPEROR) == IN_PROGRESS;
}

// Everybody of the army waits unseen in its alcove, flashes, shows itself and leaps into the arena.
struct AlcoveAI : public ScriptedAI
{
    AlcoveAI(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void AttackStart(Unit* target) override
    {
        if (_fights)
            ScriptedAI::AttackStart(target);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (_fights)
            ScriptedAI::MoveInLineOfSight(who);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == EFFECT_MOTION_TYPE && pointId == POINT_LANDING && !_fights)
            _events.RescheduleEvent(EVENT_FIGHT, 2s);
    }

protected:
    void Hide()
    {
        _fights = false;
        _events.Reset();
        me->SetDisplayId(DISPLAY_INVISIBLE);
        me->LoadEquipment(0, true);
        DCPandariaMSV::MakeProp(me);
    }

    void StartWayOut(Milliseconds untilSpawnIn, Milliseconds untilShow)
    {
        DoCastSelf(SPELL_SKYBEAM, true);
        _events.ScheduleEvent(EVENT_SPAWN_IN, untilSpawnIn);
        _events.ScheduleEvent(EVENT_SHOW, untilShow);
    }

    // True while the events of the way out are its business.
    bool UpdateWayOut(uint32 diff)
    {
        if (_fights)
            return false;

        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SPAWN_IN:
                    DoCastSelf(SPELL_SPAWN_IN, true);
                    Announce(false);
                    break;
                case EVENT_SHOW:
                    me->RemoveAurasDueToSpell(SPELL_SKYBEAM);
                    me->LoadEquipment(1, true);
                    me->SetDisplayId(me->GetNativeDisplayId());
                    Announce(true);
                    _events.ScheduleEvent(EVENT_LEAP, 2s);
                    break;
                case EVENT_LEAP:
                {
                    Position goal = DCPandariaMSV::PointFrom(*me, 15.0f, me->GetAngle(&ArenaCenter));
                    goal.m_positionZ = ArenaFloor;
                    me->GetMotionMaster()->MoveJump(goal, 20.0f, 20.0f, POINT_LANDING);
                    // In case the landing is never reported.
                    _events.ScheduleEvent(EVENT_FIGHT, 6s);
                    break;
                }
                case EVENT_FIGHT:
                    _events.Reset();
                    _fights = true;
                    // Strength and Courage are immune in their rows: they would only follow the players.
                    me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC
                        | UNIT_FLAG_IMMUNE_TO_NPC);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->SetInCombatWithZone();
                    StartFight();
                    return true;
                default:
                    break;
            }
        }

        return true;
    }

    // What the machine says when it flashes, and when it shows itself.
    virtual void Announce(bool shown) = 0;
    virtual void StartFight() = 0;

    void MachineSays(uint8 group)
    {
        if (Creature* machine = _instance ? _instance->GetCreature(DATA_ANCIENT_MOGU_MACHINE) : nullptr)
            DCPandaria::SayIfText(machine, group);
    }

    // From now on it attacks nobody else.
    void Hunt(Player* target, uint32 markSpellId)
    {
        if (Player* before = ObjectAccessor::GetPlayer(*me, _hunted))
            before->RemoveAurasDueToSpell(markSpellId, me->GetGUID());

        _hunted.Clear();
        if (!target)
            return;

        _hunted = target->GetGUID();
        me->AddAura(markSpellId, target);
        me->GetThreatMgr().AddThreat(target, 1.0f);
        me->GetThreatMgr().FixateTarget(target);
        AttackStart(target);
    }

    // Another one once the hunted is dead or gone.
    bool NeedsPrey() const
    {
        Player* hunted = ObjectAccessor::GetPlayer(*me, _hunted);
        return !hunted || !hunted->IsAlive() || !hunted->IsWithinDist2d(&ArenaCenter, ArenaRadius)
            || !me->GetThreatMgr().IsThreatenedBy(hunted, true);
    }

    InstanceScript* _instance;
    EventMap _events;
    ObjectGuid _hunted;
    bool _fights = false;
};

struct Blow
{
    uint32 SpellId;
    float Turn;                                     // from the direction the combo began with
};

std::array<Blow, 4> const Blows =
{ {
    { SPELL_ARC_LEFT,   float(M_PI) / 2.0f  },
    { SPELL_ARC_RIGHT,  -float(M_PI) / 2.0f },
    { SPELL_ARC_CENTER, 0.0f                },
    { SPELL_STOMP,      0.0f                }
} };
}

// 60648 - Ancient Mogu Machine
struct npc_ancient_mogu_machine : public ScriptedAI
{
    npc_ancient_mogu_machine(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()),
        _summons(creature)
    {
        me->SetCombatMovement(false);
        DCPandariaMSV::MakeProp(me);
    }

    void Reset() override
    {
        // The first state of a boss counts as loading: without this the doors stay open at the first pull.
        if (_instance && _instance->GetBossState(DATA_WILL_OF_EMPEROR) == TO_BE_DECIDED)
            _instance->SetBossState(DATA_WILL_OF_EMPEROR, NOT_STARTED);
    }

    void AttackStart(Unit* /*target*/) override { }

    void MoveInLineOfSight(Unit* /*who*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        damage = 0;
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_CONSOLE_USED)
            Start();
        else if (action == ACTION_ENCOUNTER_WON)
            Win();
    }

    void SummonSpark(Position const& position)
    {
        if (_runs && CountAlive(NPC_TITAN_SPARK) < 10)
            me->SummonCreature(NPC_TITAN_SPARK, position, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3 * IN_MILLISECONDS);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_started)
        {
            UpdateWaiting(diff);
            return;
        }

        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (!_started)
                return;
        }
    }

private:
    // Nobody but bots around the console: none of them would touch it.
    void UpdateWaiting(uint32 diff)
    {
        if (_waitTimer > diff)
        {
            _waitTimer -= diff;
            return;
        }

        _waitTimer = 2 * IN_MILLISECONDS;
        bool const onlyBots = _instance && _instance->IsBossDone(DATA_ELEGON)
            && !_instance->IsBossDone(DATA_WILL_OF_EMPEROR)
            && !DCPandariaMSV::HasHuman(me->GetMap(), ArenaCenter, 200.0f)
            && IsConsoleQuiet();
        _botSeconds = onlyBots ? _botSeconds + 2 : 0;
        // Ten seconds when all of them are in the arena, a minute at most.
        bool const isTogether = _botSeconds && DCPandariaMSV::GetFighters(me->GetMap(), ArenaCenter, ArenaRadius).size()
            >= DCPandariaMSV::GetFighters(me->GetMap(), ArenaCenter).size();
        if (_botSeconds >= (isTogether ? 10u : 60u))
            Start();
    }

    // Somebody is at the console, and the fight with its keepers is over.
    bool IsConsoleQuiet() const
    {
        std::vector<Player*> const fighters = DCPandariaMSV::GetFighters(me->GetMap(), ConsolePlace, 40.0f);
        if (fighters.empty() || std::ranges::any_of(fighters, [](Player* player) { return player->IsInCombat(); }))
            return false;

        std::list<Creature*> keepers;
        me->GetCreatureListWithEntryInGrid(keepers, NPC_MOGUSHAN_SECRET_KEEPER, 200.0f);
        return std::ranges::none_of(keepers, [](Creature const* keeper)
        {
            return keeper->IsAlive() && keeper->IsWithinDist2d(&ConsolePlace, 40.0f);
        });
    }

    void Start()
    {
        if (_started || !_instance || _instance->IsBossDone(DATA_WILL_OF_EMPEROR))
            return;

        _started = true;
        _botSeconds = 0;
        me->setActive(true);
        DCPandaria::SayIfText(me, TALK_MACHINE_HUMS);
        _events.Reset();
        _events.ScheduleEvent(EVENT_BEGIN, 6s);
    }

    void Begin()
    {
        _runs = true;
        _strengthNext = true;
        _instance->SetBossState(DATA_WILL_OF_EMPEROR, IN_PROGRESS);
        DCPandaria::SayIfText(me, TALK_ENDLESS_ARMY);
        ThrowDown();

        _events.ScheduleEvent(EVENT_CHECK_ROOM, 2s);
        _events.ScheduleEvent(EVENT_SUMMON_RAGE, 5s);
        _events.ScheduleEvent(EVENT_SUMMON_BOSSES, 84s);
        _events.ScheduleEvent(EVENT_TITAN_GAS, me->GetMap()->IsHeroic() ? 12s : 225s);
    }

    void ExecuteEvent(uint32 eventId)
    {
        bool const is25 = me->GetMap()->Is25ManRaid();
        switch (eventId)
        {
            case EVENT_BEGIN:
                Begin();
                break;
            case EVENT_CHECK_ROOM:
                if (DCPandariaMSV::IsWipe(me->GetMap(), ArenaCenter, ArenaRadius))
                {
                    Fail();
                    return;
                }

                ThrowDown();
                _events.Repeat(2s);
                break;
            case EVENT_SUMMON_RAGE:
                SummonWave(NPC_EMPERORS_RAGE, RageAlcoves, is25 ? 4 : 2, is25 ? 16 : 8);
                _events.ScheduleEvent(EVENT_SUMMON_HEAVY, 5s, 10s);
                _events.Repeat(32s, 40s);
                break;
            case EVENT_SUMMON_HEAVY:
                if (_strengthNext)
                    SummonWave(NPC_EMPERORS_STRENGTH, StrengthAlcoves, is25 ? 2 : 1, is25 ? 8 : 4);
                else
                    SummonWave(NPC_EMPERORS_COURAGE, CourageAlcoves, is25 ? 2 : 1, is25 ? 8 : 4);

                _strengthNext = !_strengthNext;
                break;
            case EVENT_SUMMON_BOSSES:
                for (uint32 type : { DATA_QIN_XI, DATA_JAN_XI })
                    DCPandariaMSV::SendAction(_instance->GetCreature(type), ACTION_CONSTRUCT_APPEAR);
                break;
            case EVENT_TITAN_GAS:
                DCPandaria::SayIfText(me, TALK_TITAN_GAS_START);
                DCPandaria::SayIfText(me, TALK_ANNOUNCE_GAS);
                _events.ScheduleEvent(EVENT_TITAN_GAS_TICK, 1s);
                // Heroic: it stays until the end.
                if (me->GetMap()->IsHeroic())
                    break;

                // Nobody leaves the alcoves while the gas is in the room.
                _events.CancelEvent(EVENT_SUMMON_RAGE);
                _events.CancelEvent(EVENT_SUMMON_HEAVY);
                _events.ScheduleEvent(EVENT_TITAN_GAS_END, 30s);
                _events.Repeat(210s);
                break;
            case EVENT_TITAN_GAS_TICK:
                for (Player* player : GetArenaFighters(me))
                {
                    DCPandariaMSV::StrikeWith(me, player, SPELL_TITAN_GAS);
                    if (player->IsAlive())
                        DCPandariaMSV::HoldAura(me, player, SPELL_TITAN_GAS, 2s);
                }

                _events.Repeat(1s);
                break;
            case EVENT_TITAN_GAS_END:
                _events.CancelEvent(EVENT_TITAN_GAS_TICK);
                DCPandaria::SayIfText(me, TALK_TITAN_GAS_END);
                _events.ScheduleEvent(EVENT_SUMMON_RAGE, 11s);
                break;
            default:
                break;
        }
    }

    std::size_t CountAlive(uint32 entry) const
    {
        std::size_t count = 0;
        for (ObjectGuid const& guid : _summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->GetEntry() == entry && summon->IsAlive())
                    ++count;

        return count;
    }

    template <std::size_t Size>
    void SummonWave(uint32 entry, std::array<Position, Size> const& alcoves, std::size_t count, std::size_t limit)
    {
        std::size_t const alive = CountAlive(entry);
        if (alive >= limit)
            return;

        std::vector<Position> places(alcoves.begin(), alcoves.end());
        Acore::Containers::RandomResize(places, std::min(count, limit - alive));
        for (Position const& place : places)
            me->SummonCreature(entry, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10 * IN_MILLISECONDS);
    }

    // Who stays on the gallery is thrown into the arena.
    void ThrowDown()
    {
        for (Player* player : GetArenaFighters(me))
        {
            if (player->GetPositionZ() < GalleryHeight || player->GetMovementMgr().IsBeingTeleported())
                continue;

            Position const goal = DCPandariaMSV::PointFrom(ArenaCenter, 25.0f, ArenaCenter.GetAngle(player));
            if (DCPandariaMSV::IsBot(player))
                player->NearTeleportTo(goal.GetPositionX(), goal.GetPositionY(), goal.GetPositionZ() + 0.5f,
                    player->GetOrientation());
            else
                player->GetMotionMaster()->MoveJump(goal, std::max(15.0f, player->GetExactDist2d(&goal)), 12.0f);
        }
    }

    void Win()
    {
        if (!_started)
            return;

        _started = false;
        _runs = false;
        for (uint32 type : { DATA_QIN_XI, DATA_JAN_XI })
            if (Creature* boss = _instance->GetCreature(type))
            {
                _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, boss);
                // The one that was not hit last falls with the other, for the same group.
                DCPandariaMSV::KillForPlayers(boss, &ArenaCenter, ArenaRadius);
            }

        _instance->SetBossState(DATA_WILL_OF_EMPEROR, DONE);
        CleanUp();
    }

    void Fail()
    {
        _started = false;
        _runs = false;
        // First, because the bosses stay in the fight as long as it is in progress.
        _instance->SetBossState(DATA_WILL_OF_EMPEROR, NOT_STARTED);
        for (uint32 type : { DATA_QIN_XI, DATA_JAN_XI })
            if (Creature* boss = _instance->GetCreature(type))
            {
                _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, boss);
                if (boss->IsAlive())
                    boss->AI()->EnterEvadeMode();
            }

        CleanUp();
    }

    void CleanUp()
    {
        _events.Reset();
        _summons.DespawnAll();
        for (uint32 spellId : { SPELL_TITAN_GAS, SPELL_DEVASTATING_ARC, SPELL_MAGNETIZED_QIN, SPELL_MAGNETIZED_JAN,
            SPELL_GROWING_OPPORTUNITY, SPELL_FOCUSED_ASSAULT, SPELL_FOCUSED_DEFENSE, SPELL_FOCUSED_ENERGY,
            SPELL_IMPEDING_THRUST })
            DCPandariaMSV::RemoveAuraFromPlayers(me, spellId);

        me->CombatStop(true);
        me->setActive(false);
    }

    InstanceScript* _instance;
    SummonList _summons;
    EventMap _events;
    uint32 _waitTimer = 2 * IN_MILLISECONDS;
    uint32 _botSeconds = 0;
    bool _started = false;                          // from the use of the console on
    bool _runs = false;                             // six seconds later
    bool _strengthNext = true;
};

// 60399 - Qin-xi, 60400 - Jan-xi
struct boss_jin_qin_xi : public AlcoveAI
{
    boss_jin_qin_xi(Creature* creature) : AlcoveAI(creature)
    {
        me->SetFloatValue(UNIT_FIELD_COMBATREACH, 10.0f);
        me->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 5.0f);
    }

    bool CanRespawn() override
    {
        return !_instance || !_instance->IsBossDone(DATA_WILL_OF_EMPEROR);
    }

    void Reset() override
    {
        Hide();
        EndCombo();
        _magnetized.Clear();
        me->RemoveAllAuras();
        me->SetRegeneratingPower(false);
        me->setPowerType(POWER_ENERGY);
        me->SetMaxPower(POWER_ENERGY, me->GetMap()->IsHeroic() ? 40 : 20);
        me->SetPower(POWER_ENERGY, 0);
        me->SetHealth(me->GetMaxHealth());
        // Jan-xi has the loot of both; Qin-xi's corpse stays closed, whoever of the two is hit last.
        if (IsQin())
            me->SetLootMode(0);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // The machine decides when the fight is over.
        if (IsWillInProgress(_instance) || !_EnterEvadeMode(why))
            return;

        Position const home = me->GetHomePosition();
        me->GetMotionMaster()->Clear();
        me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
        me->ClearUnitState(UNIT_STATE_EVADE);
        Reset();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_CONSTRUCT_APPEAR && !_fights)
            StartWayOut(6s, 6500ms);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        // The death of one ends the fight in JustDied.
        if (!damage || !IsWillInProgress(_instance) || damage >= me->GetHealth())
            return;

        Creature* other = _instance->GetCreature(IsQin() ? DATA_JAN_XI : DATA_QIN_XI);
        if (other && other->IsAlive())
            DCPandariaMSV::ShareDamage(other, damage);
    }

    void JustDied(Unit* /*killer*/) override
    {
        EndCombo();
        DCPandariaMSV::SendAction(_instance ? _instance->GetCreature(DATA_ANCIENT_MOGU_MACHINE) : nullptr,
            ACTION_ENCOUNTER_WON);
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateWayOut(diff))
            return;

        if (_aimed.IsRunning(me))
            return;

        if (_blowsLeft)
        {
            if (_blowFell)
                CountDodgers();

            if (--_blowsLeft)
                NextBlow();
            else
            {
                StrikeBack();
                EndCombo();
                _events.RescheduleEvent(EVENT_POWER, 2s, 4s);
            }

            return;
        }

        if (!UpdateVictim())
        {
            // In the way of a fight without anybody in reach only for a moment: the machine looks after the room.
            me->SetInCombatWithZone();
            return;
        }

        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_POWER:
                    GainPower();
                    if (_blowsLeft)
                        return;
                    break;
                case EVENT_MAGNETIC_ARMOR:
                    HoldVictim();
                    _events.Repeat(1s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    bool IsQin() const
    {
        return me->GetEntry() == NPC_QIN_XI;
    }

    // Both come at once, so only one of them has the machine speak.
    void Announce(bool shown) override
    {
        if (!IsQin())
            MachineSays(shown ? TALK_EMPERORS_WILL : TALK_ANNOUNCE_BOSSES);
    }

    void StartFight() override
    {
        if (_instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        if (Player* player = me->SelectNearestPlayer(ArenaRadius))
            AttackStart(player);

        _events.ScheduleEvent(EVENT_POWER, 500ms);
        _events.ScheduleEvent(EVENT_MAGNETIC_ARMOR, 12s);
    }

    // The bar fills in half a minute; full, and with somebody in front of him, he begins the combo.
    void GainPower()
    {
        bool const heroic = me->GetMap()->IsHeroic();
        me->ModifyPower(POWER_ENERGY, 2);
        Unit* victim = me->GetVictim();
        if (me->GetPower(POWER_ENERGY) >= me->GetMaxPower(POWER_ENERGY) && victim && me->IsWithinDist2d(victim, 20.0f))
        {
            BeginCombo(me->GetAngle(victim));
            return;
        }

        if (heroic)
            _events.Repeat(1s, 2s);
        else
            _events.Repeat(2s, 4s);
    }

    uint32 BlowCount() const
    {
        return me->GetMap()->IsHeroic() ? 10 : 5;
    }

    void BeginCombo(float angle)
    {
        _blowsLeft = BlowCount();
        _lastBlow = Blows.size();
        _comboAngle = angle;
        me->SetPower(POWER_ENERGY, 0);
        me->AttackStop();
        me->SetControlled(true, UNIT_STATE_ROOT);
        for (Player* player : GetArenaFighters(me))
            player->RemoveAurasDueToSpell(SPELL_GROWING_OPPORTUNITY, me->GetGUID());

        NextBlow();
    }

    // Never the same blow twice in a row.
    void NextBlow()
    {
        std::size_t next = urand(0, uint32(Blows.size()) - (_lastBlow < Blows.size() ? 2 : 1));
        if (_lastBlow < Blows.size() && next >= _lastBlow)
            ++next;

        _lastBlow = next;
        Blow const& blow = Blows[next];
        float const angle = Position::NormalizeOrientation(_comboAngle + blow.Turn);
        if (blow.SpellId != SPELL_STOMP)
        {
            Position const place = DCPandariaMSV::PointFrom(*me, 12.0f, angle);
            if (Creature* mark = me->SummonTrigger(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                angle, 3 * IN_MILLISECONDS, true))
                mark->CastSpell(mark, SPELL_STRIKE_MARK, true);
        }

        _blowFell = _aimed.Start(me, angle, blow.SpellId);
    }

    // Whoever stood near and was not hit by the blow that just fell has one more in his favour.
    void CountDodgers()
    {
        bool const stomp = _lastBlow < Blows.size() && Blows[_lastBlow].SpellId == SPELL_STOMP;
        for (Player* player : DCPandariaMSV::GetFighters(me->GetMap(), *me, DodgeReach))
        {
            if (DCPandariaMSV::IsBot(player))
                continue;

            // The blow leaves a mark; a fresh one has nearly its full time left.
            Aura* mark = DCPandariaMSV::GetAuraFor(player, stomp ? SPELL_STOMP : SPELL_DEVASTATING_ARC);
            if (mark && mark->GetDuration() > mark->GetMaxDuration() - int32(1500))
                player->RemoveAurasDueToSpell(SPELL_GROWING_OPPORTUNITY, me->GetGUID());
            else
                me->AddAura(SPELL_GROWING_OPPORTUNITY, player);
        }
    }

    void StrikeBack()
    {
        for (Player* player : DCPandariaMSV::GetFighters(me->GetMap(), *me, DodgeReach))
        {
            Aura* opportunity = player->GetAura(SPELL_GROWING_OPPORTUNITY, me->GetGUID());
            if (!opportunity || opportunity->GetStackAmount() < BlowCount())
                continue;

            opportunity->Remove();
            DCPandariaMSV::StrikeWith(player, me, SPELL_OPPORTUNISTIC_STRIKE);
            if (!me->IsAlive())
                return;
        }
    }

    void EndCombo()
    {
        _blowsLeft = 0;
        me->SetControlled(false, UNIT_STATE_ROOT);
    }

    // The one he fights can not go further than sixteen yards.
    void HoldVictim()
    {
        uint32 const armor = IsQin() ? SPELL_MAGNETIC_ARMOR_QIN : SPELL_MAGNETIC_ARMOR_JAN;
        uint32 const magnetized = IsQin() ? SPELL_MAGNETIZED_QIN : SPELL_MAGNETIZED_JAN;
        if (!me->HasAura(armor))
            me->AddAura(armor, me);

        Player* victim = me->GetVictim() ? me->GetVictim()->ToPlayer() : nullptr;
        ObjectGuid const guid = victim ? victim->GetGUID() : ObjectGuid::Empty;
        if (guid != _magnetized)
            if (Player* before = ObjectAccessor::GetPlayer(*me, _magnetized))
                before->RemoveAurasDueToSpell(magnetized, me->GetGUID());

        bool const held = guid == _magnetized;
        _magnetized = guid;
        if (!victim)
            return;

        DCPandariaMSV::HoldAura(me, victim, magnetized, 10s);
        if (!held || me->GetExactDist2d(victim) <= 16.0f)
            return;

        Position place = DCPandariaMSV::PointFrom(*me, 6.0f, me->GetAngle(victim));
        place.m_positionZ = ArenaFloor;
        victim->GetMotionMaster()->MoveJump(place, 35.0f, 10.0f);
    }

    DCPandariaMSV::AimedCast _aimed;
    ObjectGuid _magnetized;
    float _comboAngle = 0.0f;
    std::size_t _lastBlow = 0;
    uint32 _blowsLeft = 0;                          // the one that is being struck included
    bool _blowFell = false;
};

// 60396 - Emperor's Rage, 60397 - Emperor's Strength, 60398 - Emperor's Courage
struct npc_woe_add_generic : public AlcoveAI
{
    npc_woe_add_generic(Creature* creature) : AlcoveAI(creature), _scale(creature->GetObjectScale()) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        Hide();
        if (me->GetEntry() != NPC_EMPERORS_STRENGTH)
        {
            me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
        }

        StartWayOut(8s, 13s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        // It goes with the fight; the machine that called it cleans up.
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        // The wall of shields. Bots do not walk around it.
        if (me->GetEntry() == NPC_EMPERORS_COURAGE && attacker && attacker != me && !DCPandariaMSV::IsBot(attacker)
            && me->HasInArc(float(M_PI), attacker))
            damage /= 10;
    }

    void JustDied(Unit* /*killer*/) override
    {
        Hunt(nullptr, HuntMark());
        if (!me->GetMap()->IsHeroic() || !IsWillInProgress(_instance))
            return;

        if (Creature* machine = _instance->GetCreature(DATA_ANCIENT_MOGU_MACHINE))
            if (npc_ancient_mogu_machine* ai = CAST_AI(npc_ancient_mogu_machine, machine->AI()))
                ai->SummonSpark(*me);
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateWayOut(diff) || _aimed.IsRunning(me))
            return;

        if (!UpdateVictim())
        {
            me->SetInCombatWithZone();
            if (Player* player = me->SelectNearestPlayer(ArenaRadius))
                AttackStart(player);

            return;
        }

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CHECK_TARGET:
                    if (NeedsPrey())
                        Hunt(ChoosePrey(), HuntMark());

                    _events.Repeat(1s);
                    break;
                case EVENT_ENERGIZING_SMASH:
                    Smash();
                    _events.Repeat(8s);
                    break;
                case EVENT_IMPEDING_THRUST:
                    if (me->GetVictim() && me->IsWithinMeleeRange(me->GetVictim()))
                        DoCastVictim(SPELL_IMPEDING_THRUST);

                    _events.Repeat(3s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 HuntMark() const
    {
        return me->GetEntry() == NPC_EMPERORS_RAGE ? SPELL_FOCUSED_ASSAULT : SPELL_FOCUSED_DEFENSE;
    }

    void Announce(bool shown) override
    {
        switch (me->GetEntry())
        {
            case NPC_EMPERORS_RAGE:
                if (shown)
                    MachineSays(TALK_RAGE);
                break;
            case NPC_EMPERORS_STRENGTH:
                MachineSays(shown ? TALK_STRENGTH : TALK_ANNOUNCE_STRENGTH);
                break;
            default:
                MachineSays(shown ? TALK_COURAGE : TALK_ANNOUNCE_COURAGE);
                break;
        }
    }

    void StartFight() override
    {
        switch (me->GetEntry())
        {
            case NPC_EMPERORS_RAGE:
                me->AddAura(SPELL_UNARMORED, me);
                me->HandleEmoteCommand(EMOTE_ONESHOT_POINT);
                _events.ScheduleEvent(EVENT_CHECK_TARGET, 100ms);
                break;
            case NPC_EMPERORS_STRENGTH:
                me->AddAura(SPELL_FULL_PLATE, me);
                if (Player* player = ChoosePrey())
                {
                    me->GetThreatMgr().AddThreat(player, 300.0f);
                    AttackStart(player);
                }

                _events.ScheduleEvent(EVENT_ENERGIZING_SMASH, 5s, 10s);
                break;
            default:
                me->AddAura(SPELL_HALF_PLATE, me);
                me->AddAura(SPELL_PHALANX_WALL, me);
                me->HandleEmoteCommand(EMOTE_ONESHOT_SALUTE);
                _events.ScheduleEvent(EVENT_CHECK_TARGET, 100ms);
                _events.ScheduleEvent(EVENT_IMPEDING_THRUST, 3s);
                break;
        }
    }

    // The Rage hunts whoever is no tank and not hunted yet; Strength and Courage look for the tank furthest away.
    Player* ChoosePrey() const
    {
        std::vector<Player*> players = GetArenaFighters(me);
        if (players.empty())
            return nullptr;

        bool const rage = me->GetEntry() == NPC_EMPERORS_RAGE;
        std::vector<Player*> wanted;
        for (Player* player : players)
            if (player->HasTankSpec() != rage && (!rage || !player->HasAura(SPELL_FOCUSED_ASSAULT)))
                wanted.push_back(player);

        if (wanted.empty())
            wanted.swap(players);

        if (rage)
            return Acore::Containers::SelectRandomContainerElement(wanted);

        return *std::max_element(wanted.begin(), wanted.end(), [this](Player const* left, Player const* right)
        {
            return me->GetExactDist2d(left) < me->GetExactDist2d(right);
        });
    }

    // Every smash reaches further than the last.
    void Smash()
    {
        Unit* victim = me->GetVictim();
        if (!victim || !me->IsWithinDist2d(victim, 15.0f) || !_aimed.Start(me, victim, SPELL_ENERGIZING_SMASH))
            return;

        me->AddAura(SPELL_ENERGIZED, me);
        if (_smashes < 10)
            me->SetObjectScale(_scale * (1.0f + 0.1f * float(++_smashes)));
    }

    DCPandariaMSV::AimedCast _aimed;
    float _scale;
    uint32 _smashes = 0;
};

// 60480 - Titan Spark: hunts one player and bursts, near him or where it is killed
struct npc_woe_titan_spark : public ScriptedAI
{
    npc_woe_titan_spark(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
        me->SetSpeedRate(MOVE_RUN, 0.47f);
        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
        me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
        me->SetInCombatWithZone();
    }

    void AttackStart(Unit* /*target*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustDied(Unit* /*killer*/) override
    {
        if (Player* hunted = ObjectAccessor::GetPlayer(*me, _hunted))
            hunted->RemoveAurasDueToSpell(SPELL_FOCUSED_ENERGY, me->GetGUID());

        if (IsWillInProgress(_instance))
            Burst();
    }

    void UpdateAI(uint32 diff) override
    {
        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = 500;
        Player* hunted = ObjectAccessor::GetPlayer(*me, _hunted);
        if (!hunted || !hunted->IsAlive() || !hunted->IsWithinDist2d(&ArenaCenter, ArenaRadius))
        {
            Hunt();
            return;
        }

        if (me->IsWithinDist2d(hunted, 4.0f))
            Unit::Kill(me, me);
    }

private:
    void Hunt()
    {
        std::vector<Player*> players = GetArenaFighters(me);
        if (players.empty())
            return;

        std::vector<Player*> others;
        for (Player* player : players)
            if (!player->HasTankSpec())
                others.push_back(player);

        if (!others.empty())
            players.swap(others);

        Player* hunted = Acore::Containers::SelectRandomContainerElement(players);
        _hunted = hunted->GetGUID();
        me->AddAura(SPELL_FOCUSED_ENERGY, hunted);
        me->GetMotionMaster()->Clear();
        // Without a victim the core stops every chase.
        me->Attack(hunted, false);
        me->GetMotionMaster()->MoveChase(hunted);
    }

    // Hurts the players, and hastens the constructs.
    void Burst()
    {
        me->CastSpell(me, SPELL_EXPLOSION, true);
        Creature* machine = _instance->GetCreature(DATA_ANCIENT_MOGU_MACHINE);
        if (!machine)
            return;

        for (Player* player : DCPandariaMSV::GetFighters(me->GetMap(), *me, 8.0f))
            DCPandariaMSV::StrikeWith(machine, player, SPELL_ENERGY_OF_CREATION,
                DCPandariaMSV::IsBot(player) ? 0.25f : 1.0f);

        std::list<Creature*> constructs;
        me->GetCreatureListWithEntryInGrid(constructs, { NPC_QIN_XI, NPC_JAN_XI, NPC_EMPERORS_RAGE,
            NPC_EMPERORS_STRENGTH, NPC_EMPERORS_COURAGE }, 8.0f);
        for (Creature* construct : constructs)
            if (construct->IsAlive() && !construct->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
                machine->AddAura(SPELL_ENERGY_OF_CREATION, construct);
    }

    InstanceScript* _instance;
    ObjectGuid _hunted;
    uint32 _timer = 1 * IN_MILLISECONDS;
};

// 211584 - Ancient Control Console
struct go_ancien_control_console : public GameObjectAI
{
    go_ancien_control_console(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse)
            return false;

        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || (!instance->IsBossDone(DATA_ELEGON) && !player->IsGameMaster()))
            return true;

        DCPandariaMSV::SendAction(instance->GetCreature(DATA_ANCIENT_MOGU_MACHINE), ACTION_CONSOLE_USED);
        return true;
    }
};

// 116835 - Devastating Arc: a combo leaves a bot that stands in every blow half of its health
class spell_devastating_arc_eff : public SpellScript
{
    PrepareSpellScript(spell_devastating_arc_eff);

    void Spare()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(DCPandariaMSV::SpareBot(target, GetHitDamage(), target->GetMap()->IsHeroic() ? 6 : 10));
    }

    // MoP's "I Got Hit!" (117853) has nothing to do here: the boss looks at the mark of the blow itself.
    void NoForceCast(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_devastating_arc_eff::Spare);
        OnEffectHitTarget += SpellEffectFn(spell_devastating_arc_eff::NoForceCast, EFFECT_2, SPELL_EFFECT_FORCE_CAST);
    }
};

// 116969 - Stomp
class spell_woe_stomp : public SpellScript
{
    PrepareSpellScript(spell_woe_stomp);

    void Spare()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(DCPandariaMSV::SpareBot(target, GetHitDamage(), target->GetMap()->IsHeroic() ? 6 : 10));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_woe_stomp::Spare);
    }
};

// 116550 - Energizing Smash: a circle around a point ten yards ahead, a yard wider with every smash
class spell_energizing_smash : public SpellScript
{
    PrepareSpellScript(spell_energizing_smash);

    void KeepCircle(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        Position const point = DCPandariaMSV::PointFrom(*caster, 10.0f, caster->GetOrientation());
        Aura* energized = caster->GetAura(SPELL_ENERGIZED);
        float const radius = std::min(20.0f, 10.0f + (energized ? float(energized->GetStackAmount()) : 0.0f));
        targets.remove_if([&point, radius](WorldObject const* target)
        {
            return target->GetExactDist2d(&point) > radius;
        });
    }

    void Spare()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(DCPandariaMSV::SpareBot(target, GetHitDamage(), 20));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_energizing_smash::KeepCircle, EFFECT_ALL,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnHit += SpellHitFn(spell_energizing_smash::Spare);
    }
};

void AddSC_boss_will_of_emperor_dc()
{
    RegisterMSVCreatureAI(npc_ancient_mogu_machine);
    RegisterMSVCreatureAI(boss_jin_qin_xi);
    RegisterMSVCreatureAI(npc_woe_add_generic);
    RegisterMSVCreatureAI(npc_woe_titan_spark);
    RegisterMSVGameObjectAI(go_ancien_control_console);
    RegisterSpellScript(spell_devastating_arc_eff);
    RegisterSpellScript(spell_woe_stomp);
    RegisterSpellScript(spell_energizing_smash);
}
