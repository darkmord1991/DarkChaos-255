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
 * Mogu'shan Vaults (map 1008): The Spirit Kings.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/MogushanVault/boss_spirit_kings.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_spirit_kings_controller       creature 60984
 *   boss_spirit_kings                  creatures 60709 Qiang, 60710 Subetai, 60708 Meng, 60701 Zian
 *   npc_pinning_arrow                  creature 60958
 *   npc_undying_shadow                 creature 60731
 *   npc_flanking_mogu                  creature 60847
 *   spell_massive_attacks              spell 117921
 *   spell_volley                       spells 118094, 118105, 118106
 *   spell_pinned_down                  spell 118135
 *   spell_maddening_shout              spell 117708
 *   spell_sleight_of_hand              spell 118162
 *   spell_shield_of_darkness           spell 117697
 *   spell_coalescing_shadow            spell 117558
 *
 * The fight: four kings one after the other. A king yields at 5 % and goes back to his place, but keeps one ability:
 * Qiang his flanking orders, Subetai the pillage, Meng the maddening shout, Zian the undying shadows. In heroic mode
 * the next king comes when the one before him is at 30 %, and every king has one ability more. Ten minutes for all
 * four.
 *
 * DC deltas vs LoA:
 *   * The kings die together when the fourth yields. Qiang has the loot of all four, as the data has it; the
 *     encounter's credit goes to the controller, creature 60984. LoA paid personal loot.
 *   * Maddening Shout set the raid against itself and only a blow of a comrade broke its shield. Player against
 *     player in a raid is not safe here and bots never do it. The shout breaks when at least two (25 players: four)
 *     others stand within 8 yards, and after 21 seconds by itself. Its damage over time is as before.
 *   * Rain of Arrows: at most three (25 players: eight) players are pinned. The arrow stood on its victim as on a
 *     vehicle; here it stands beside him, and it breaks by itself after 30 seconds.
 *   * Massive Attack is shared by everybody in front of Qiang, and by the bots within its 12 yards wherever they stand,
 *     because bots do not line up. Annihilate, the volleys and the charging mogu take at most 30 % of a bot's health.
 *   * The three volleys hit the arc they are aimed at (104, 45 and 30 degrees). LoA only drew these arcs and hit all
 *     within 104 degrees every time.
 *   * Cowardice throws back a part of the damage of each second, not of the last blow only, and at most a tenth of the
 *     attacker's health a second. Meng walks around alone meanwhile; LoA let him flee, which forbids him to cast.
 *   * Meng's rage is his energy bar (0 to 100). Delirious doubles its growth; in LoA it did nothing.
 *   * A Coalescing Shadow shrinks from full size to a tenth in 30 seconds and then rises again. LoA's timer was 60
 *     seconds against a scale worked out for 30, so the pool doubled in size first. Never more than three shadows.
 *   * Impervious Shield makes Qiang immune and no more. LoA answered every blow against it with a Massive Attack.
 *   * Shield of Darkness answers every blow of a player, but only one of all bots together.
 *   * The flanking mogu are summoned when they attack. LoA kept 48 of them standing around the hall.
 *   * Nobody can start the fight before Lorewalker Cho has told his story; Qiang is not attackable until then.
 *   * No achievement (Getting Hot In Here).
 */

#include "Containers.h"
#include "Creature.h"
#include "EventMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include "../pandaria_script_helpers.h"
#include "mogushan_vaults_dc.h"
#include <algorithm>
#include <array>
#include <list>
#include <unordered_map>
#include <vector>

using namespace MogushanVaults;

namespace
{
enum SpiritKingsSpells
{
    // All of them
    SPELL_INACTIVE                  = 118205,
    SPELL_INACTIVE_STUN             = 118319,       // stun and faction 35
    SPELL_ACTIVATION_VISUAL         = 118212,
    SPELL_KING_BERSERK              = 120207,
    SPELL_GHOST_VISUAL              = 22650,        // stock: Ghost Visual

    // Qiang
    SPELL_FLANKING_ORDERS           = 117910,       // also when he has yielded
    SPELL_MASSIVE_ATTACK            = 117921,
    SPELL_ANNIHILATE                = 117948,
    SPELL_IMPERVIOUS_SHIELD         = 117961,       // heroic
    SPELL_OVERHAND_STRIKE           = 117917,       // the flanking mogu

    // Subetai
    SPELL_PILLAGE                   = 118049,       // also when he has yielded
    SPELL_VOLLEY_1                  = 118094,
    SPELL_VOLLEY_2                  = 118105,
    SPELL_VOLLEY_3                  = 118106,
    SPELL_RAIN_OF_ARROWS            = 118122,
    SPELL_PINNED_DOWN               = 118135,
    SPELL_SLEIGHT_OF_HAND           = 118162,       // heroic

    // Meng
    SPELL_MADDENING_SHOUT           = 117708,       // also when he has yielded
    SPELL_CRAZED                    = 117737,
    SPELL_COWARDICE                 = 117756,
    SPELL_COWARDICE_DAMAGE          = 117829,
    SPELL_CRAZY_THOUGHT             = 117833,
    SPELL_DELIRIOUS                 = 117837,       // heroic

    // Zian
    SPELL_SHADOW_BLAST              = 117628,
    SPELL_CHARGED_SHADOWS           = 117685,
    SPELL_SHIELD_OF_DARKNESS        = 117697,       // heroic
    SPELL_UNDYING_SHADOW            = 117514,       // the shadows; also when he has yielded
    SPELL_COALESCING_SHADOW         = 117539,
    SPELL_FIXATE                    = 118303
};

enum SpiritKingsEvents
{
    // Controller
    EVENT_CHECK_ROOM                = 1,
    EVENT_KINGS_BERSERK,

    // Shared abilities: they go on after a king has yielded
    EVENT_FLANKING_ORDERS,
    EVENT_PILLAGE,
    EVENT_MADDENING_SHOUT,
    EVENT_UNDYING_SHADOWS,

    // Qiang
    EVENT_MASSIVE_ATTACK,
    EVENT_ANNIHILATE,
    EVENT_IMPERVIOUS_SHIELD,

    // Subetai
    EVENT_VOLLEY_1,
    EVENT_VOLLEY_2,
    EVENT_VOLLEY_3,
    EVENT_RAIN_OF_ARROWS,
    EVENT_SLEIGHT_OF_HAND,

    // Meng
    EVENT_RAGE,
    EVENT_THROW_BACK,
    EVENT_CRAZY_THOUGHT,
    EVENT_DELIRIOUS,
    EVENT_WANDER,

    // Zian
    EVENT_SHADOW_BLAST,
    EVENT_CHARGED_SHADOWS,
    EVENT_SHIELD_OF_DARKNESS
};

enum SpiritKingsActions
{
    ACTION_KING_READY               = 100,          // Qiang can be attacked
    ACTION_KING_MARK,                               // this king is the next one
    ACTION_KING_BERSERK
};

enum SpiritKingsTexts
{
    TALK_AGGRO                      = 0,
    TALK_VANQUISHED                 = 1,
    TALK_INTRO                      = 2,
    TALK_SLAY                       = 3,
    TALK_SHARED                     = 4,
    TALK_SHARED_EMOTE               = 5,

    // Meng has one line more
    TALK_MENG_VANQUISHED_COWARD     = 2,
    TALK_MENG_INTRO                 = 3,
    TALK_MENG_SLAY                  = 4,
    TALK_MENG_SHOUT                 = 5,
    TALK_MENG_SHOUT_EMOTE           = 6
};

enum SpiritKingsMisc
{
    DATA_KING_STATE                 = 1,            // GetData of a king
    POINT_PILLAGE                   = 1,
    POINT_RETURN                    = 2,
    POINT_WANDER                    = 3,
    POINT_FLANK_END                 = 4,
    MAX_UNDYING_SHADOWS             = 3,
    MOGU_IN_A_FLANK                 = 6
};

enum KingState : uint32
{
    KING_WAITING,
    KING_READY,
    KING_FIGHTING,
    KING_VANQUISHED
};

// The order they fight in.
std::array<uint32, 4> const KingOrder = { DATA_QIANG, DATA_SUBETAI, DATA_MENG, DATA_ZIAN };

Position const KingsCenter = { 4226.0f, 1593.0f, 438.85f, 0.0f };
float const KingsRoomRadius = 48.0f;

uint32 SharedEventOf(uint32 entry)
{
    switch (entry)
    {
        case NPC_QIANG:
            return EVENT_FLANKING_ORDERS;
        case NPC_SUBETAI:
            return EVENT_PILLAGE;
        case NPC_MENG:
            return EVENT_MADDENING_SHOUT;
        default:
            return EVENT_UNDYING_SHADOWS;
    }
}

// How far a volley spreads to both sides together.
float VolleyArc(uint32 baseSpellId)
{
    switch (baseSpellId)
    {
        case SPELL_VOLLEY_2:
            return float(M_PI) / 4.0f;
        case SPELL_VOLLEY_3:
            return float(M_PI) / 6.0f;
        default:
            return float(M_PI) * 104.0f / 180.0f;
    }
}
}

// 60984 - Controller
struct boss_spirit_kings_controller : public ScriptedAI
{
    boss_spirit_kings_controller(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        _events.Reset();
        _running = false;
        // The first state of a boss counts as loading: without this the doors stay open at the first pull.
        if (_instance && _instance->GetBossState(DATA_SPIRIT_KINGS) == TO_BE_DECIDED)
            _instance->SetBossState(DATA_SPIRIT_KINGS, NOT_STARTED);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        damage = 0;
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_ENCOUNTER_START:
                Start();
                break;
            case ACTION_ENCOUNTER_RESET:
                Fail();
                break;
            case ACTION_KING_LOW:
                if (_running && me->GetMap()->IsHeroic())
                    ActivateNext();
                break;
            case ACTION_KING_VANQUISHED:
                if (!_running)
                    break;

                if (++_vanquished >= KingOrder.size())
                    Win();
                else if (!me->GetMap()->IsHeroic() || _vanquished > _activated)
                    ActivateNext();
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_running)
        {
            UpdateWaiting(diff);
            return;
        }

        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_KINGS_BERSERK)
            {
                _berserk = true;
                for (uint32 type : KingOrder)
                    DCPandariaMSV::SendAction(GetKing(type), ACTION_KING_BERSERK);

                continue;
            }

            if (DCPandariaMSV::IsWipe(me->GetMap(), KingsCenter, KingsRoomRadius))
            {
                Fail();
                return;
            }

            AnnounceNext();
            _events.Repeat(2s);
        }
    }

private:
    Creature* GetKing(uint32 type) const
    {
        Creature* king = _instance ? _instance->GetCreature(type) : nullptr;
        return king && king->IsAlive() ? king : nullptr;
    }

    // Before the fight: Qiang stands ready as soon as the way here is free and the story told.
    void UpdateWaiting(uint32 diff)
    {
        if (_waitTimer > diff)
        {
            _waitTimer -= diff;
            return;
        }

        _waitTimer = 2 * IN_MILLISECONDS;
        if (!_instance || _instance->IsBossDone(DATA_SPIRIT_KINGS) || !_instance->IsBossDone(DATA_GARAJAL))
            return;

        if (_instance->GetData(DATA_KINGS_STORY) != DONE)
        {
            // Without Cho nobody would ever open the hall. The controller only runs with players around.
            if (!_instance->GetCreature(DATA_LOREWALKER_CHO))
                _instance->SetData(DATA_KINGS_STORY, DONE);

            return;
        }

        Creature* qiang = GetKing(DATA_QIANG);
        if (!qiang || qiang->IsInEvadeMode())
            return;

        if (qiang->AI()->GetData(DATA_KING_STATE) == KING_WAITING)
            qiang->AI()->DoAction(ACTION_KING_READY);

        if (!_introduced && !DCPandariaMSV::IsWipe(me->GetMap(), KingsCenter, KingsRoomRadius))
        {
            _introduced = true;
            DCPandaria::SayIfText(qiang, TALK_INTRO);
        }
    }

    void Start()
    {
        if (_running || !_instance || _instance->IsBossDone(DATA_SPIRIT_KINGS))
            return;

        _running = true;
        _berserk = false;
        _activated = 0;
        _vanquished = 0;
        _announced = 0;
        _instance->SetBossState(DATA_SPIRIT_KINGS, IN_PROGRESS);
        me->setActive(true);
        MarkNext();

        _events.Reset();
        _events.ScheduleEvent(EVENT_CHECK_ROOM, 3s);
        _events.ScheduleEvent(EVENT_KINGS_BERSERK, 10min);
    }

    void ActivateNext()
    {
        if (_activated + 1 >= KingOrder.size())
            return;

        ++_activated;
        if (Creature* king = GetKing(KingOrder[_activated]))
        {
            king->AI()->DoAction(ACTION_KING_ACTIVATE);
            if (_berserk)
                king->AI()->DoAction(ACTION_KING_BERSERK);
        }

        MarkNext();
    }

    void MarkNext()
    {
        if (_activated + 1 < KingOrder.size())
            DCPandariaMSV::SendAction(GetKing(KingOrder[_activated + 1]), ACTION_KING_MARK);
    }

    // The next king speaks up when the one who fights is nearly beaten.
    void AnnounceNext()
    {
        if (_activated + 1 >= KingOrder.size() || _announced > _activated)
            return;

        Creature* king = GetKing(KingOrder[_activated]);
        if (!king || !king->HealthBelowPct(me->GetMap()->IsHeroic() ? 40 : 15))
            return;

        _announced = _activated + 1;
        if (Creature* next = GetKing(KingOrder[_announced]))
            DCPandaria::SayIfText(next, next->GetEntry() == NPC_MENG ? TALK_MENG_INTRO : TALK_INTRO);
    }

    void Fail()
    {
        if (!_running)
            return;

        // First, because every king that evades reports back here.
        _running = false;
        _events.Reset();
        ClearPlayers();
        for (uint32 type : KingOrder)
            if (Creature* king = GetKing(type))
                king->AI()->EnterEvadeMode();

        _instance->SetBossState(DATA_SPIRIT_KINGS, NOT_STARTED);
        me->setActive(false);
    }

    void Win()
    {
        _running = false;
        _events.Reset();
        ClearPlayers();
        for (uint32 type : KingOrder)
            if (Creature* king = GetKing(type))
            {
                _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, king);
                if (type != DATA_QIANG)
                    king->SetLootMode(0);

                king->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                king->RemoveAurasDueToSpell(SPELL_GHOST_VISUAL);
                // Qiang yielded minutes ago; whoever tapped him then may be gone.
                DCPandariaMSV::KillForPlayers(king, &KingsCenter, KingsRoomRadius);
            }

        _instance->SetBossState(DATA_SPIRIT_KINGS, DONE);
        me->GetMap()->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, NPC_SPIRIT_KINGS_CONTROLLER, me);
        DCPandariaMSV::ReportKill(me, KingsCenter, KingsRoomRadius);
        me->setActive(false);
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_MADDENING_SHOUT, SPELL_PINNED_DOWN, SPELL_FIXATE, SPELL_COWARDICE_DAMAGE })
            DCPandariaMSV::RemoveAuraFromPlayers(me, spellId);
    }

    InstanceScript* _instance;
    EventMap _events;
    uint32 _waitTimer = 2 * IN_MILLISECONDS;
    std::size_t _activated = 0;                     // index in KingOrder of the last king that joined
    std::size_t _announced = 0;
    std::size_t _vanquished = 0;
    bool _running = false;
    bool _berserk = false;
    bool _introduced = false;
};

// 60709 - Qiang the Merciless, 60710 - Subetai the Swift, 60708 - Meng the Demented, 60701 - Zian of the Endless Shadow
struct boss_spirit_kings : public ScriptedAI
{
    boss_spirit_kings(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()),
        _summons(creature)
    {
    }

    bool CanRespawn() override
    {
        return !_instance || !_instance->IsBossDone(DATA_SPIRIT_KINGS);
    }

    void Reset() override
    {
        _events.Reset();
        _sharedEvents.Reset();
        _summons.DespawnAll();
        _thrownBack.clear();
        _state = KING_WAITING;
        _low = false;
        _yields = false;
        _coward = false;
        me->ResetLootMode();
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->RestoreFaction();
        me->RemoveAurasDueToSpell(SPELL_GHOST_VISUAL);
        if (IsMeng())
        {
            me->SetRegeneratingPower(false);
            me->setPowerType(POWER_ENERGY);
            me->SetMaxPower(POWER_ENERGY, 100);
            me->SetPower(POWER_ENERGY, 0);
        }
        else if (me->GetEntry() == NPC_SUBETAI)
            // His template leaves stuns open, for the time of his Sleight of Hand.
            me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_STUN, true);

        if (_instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

        // A stunned king could not walk home: on the way back JustReachedHome does it.
        if (!me->IsInEvadeMode())
            Freeze();
    }

    void JustReachedHome() override
    {
        ScriptedAI::JustReachedHome();
        Freeze();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        ScriptedAI::EnterEvadeMode(why);
        DCPandariaMSV::SendAction(GetController(), ACTION_ENCOUNTER_RESET);
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_KING_STATE ? uint32(_state) : 0;
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_KING_READY:
                Wake();
                _state = KING_READY;
                break;
            case ACTION_KING_ACTIVATE:
                Wake();
                _state = KING_READY;
                me->SetInCombatWithZone();
                if (Player* player = me->SelectNearestPlayer(80.0f))
                    AttackStart(player);
                break;
            case ACTION_KING_MARK:
                me->AddAura(DCPandariaMSV::SpellFor(me, SPELL_ACTIVATION_VISUAL), me);
                break;
            case ACTION_KING_BERSERK:
                if (_state == KING_READY || _state == KING_FIGHTING)
                    me->AddAura(SPELL_KING_BERSERK, me);
                break;
            default:
                break;
        }
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (_state != KING_READY)
            return;

        _state = KING_FIGHTING;
        if (_instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        DCPandaria::SayIfText(me, TALK_AGGRO);
        _sharedEvents.ScheduleEvent(SharedEventOf(me->GetEntry()), me->GetEntry() == NPC_ZIAN ? 30s : 25s);
        switch (me->GetEntry())
        {
            case NPC_QIANG:
                _events.ScheduleEvent(EVENT_MASSIVE_ATTACK, 5s);
                _events.ScheduleEvent(EVENT_ANNIHILATE, 10s);
                if (IsHeroic())
                    _events.ScheduleEvent(EVENT_IMPERVIOUS_SHIELD, 50s);

                DCPandariaMSV::SendAction(GetController(), ACTION_ENCOUNTER_START);
                break;
            case NPC_SUBETAI:
                _events.ScheduleEvent(EVENT_VOLLEY_1, 5s);
                _events.ScheduleEvent(EVENT_RAIN_OF_ARROWS, 15s);
                if (IsHeroic())
                    _events.ScheduleEvent(EVENT_SLEIGHT_OF_HAND, 50s);
                break;
            case NPC_MENG:
                DoCastSelf(SPELL_CRAZED, true);
                _events.ScheduleEvent(EVENT_RAGE, 500ms);
                _events.ScheduleEvent(EVENT_THROW_BACK, 1s);
                _events.ScheduleEvent(EVENT_CRAZY_THOUGHT, 10s);
                if (IsHeroic())
                    _events.ScheduleEvent(EVENT_DELIRIOUS, 50s);
                break;
            case NPC_ZIAN:
                _events.ScheduleEvent(EVENT_SHADOW_BLAST, 6s);
                _events.ScheduleEvent(EVENT_CHARGED_SHADOWS, 12s);
                if (IsHeroic())
                    _events.ScheduleEvent(EVENT_SHIELD_OF_DARKNESS, 50s);
                break;
            default:
                break;
        }
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, IsMeng() ? TALK_MENG_SLAY : TALK_SLAY);
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _summons.DespawnAll();
    }

    // Annihilate has no spell script that spares bots, unlike the volleys.
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        if (type == SPELL_DIRECT_DAMAGE && me->GetEntry() == NPC_QIANG)
            damage = uint32(DCPandariaMSV::SpareBot(victim, int32(damage)));
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_state != KING_FIGHTING || _yields)
        {
            damage = 0;
            return;
        }

        if (_coward && attacker)
            if (Player* player = attacker->GetCharmerOrOwnerPlayerOrPlayerItself())
                _thrownBack[player->GetGUID()] += damage;

        // He yields, he does not die.
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;

        if (!_low && me->HealthBelowPctDamaged(30, damage))
        {
            _low = true;
            DCPandariaMSV::SendAction(GetController(), ACTION_KING_LOW);
        }

        if (me->HealthBelowPctDamaged(5, damage))
            _yields = true;
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (pointId == POINT_PILLAGE)
            DoCastSelf(SPELL_PILLAGE);
        else if (pointId == POINT_RETURN)
            me->SetFacingTo(me->GetHomePosition().GetOrientation());
    }

    void UpdateAI(uint32 diff) override
    {
        if (_state != KING_FIGHTING && _state != KING_VANQUISHED)
        {
            // Lets him look for prey; JustEngagedWith does the rest.
            UpdateVictim();
            return;
        }

        if (_yields && _state == KING_FIGHTING)
        {
            Yields();
            return;
        }

        _sharedEvents.Update(diff);
        _events.Update(diff);
        if (_aimed.IsRunning(me))
            return;

        if (_state == KING_FIGHTING)
        {
            if (!UpdateVictim())
                return;

            if (!me->IsWithinDist2d(&KingsCenter, KingsRoomRadius))
            {
                EnterEvadeMode(EVADE_REASON_BOUNDARY);
                return;
            }
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _sharedEvents.ExecuteEvent())
        {
            _sharedEvents.ScheduleEvent(eventId, UseSharedAbility(eventId));
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        // On his way with the pillage.
        if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() == POINT_MOTION_TYPE && me->isMoving())
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_state == KING_VANQUISHED)
        {
            // Back from a pillage.
            if (!me->isMoving() && me->GetExactDist2d(&me->GetHomePosition()) > 3.0f)
                me->GetMotionMaster()->MovePoint(POINT_RETURN, me->GetHomePosition());

            return;
        }

        // Qiang's blows are his Massive Attack.
        if (!_coward && me->GetEntry() != NPC_QIANG)
            DoMeleeAttackIfReady();
    }

private:
    Creature* GetController() const
    {
        return _instance ? _instance->GetCreature(DATA_SPIRIT_KINGS_CONTROL) : nullptr;
    }

    bool IsMeng() const
    {
        return me->GetEntry() == NPC_MENG;
    }

    bool IsHeroic() const
    {
        return me->GetMap()->IsHeroic();
    }

    void Freeze()
    {
        DoCastSelf(SPELL_INACTIVE, true);
        DoCastSelf(SPELL_INACTIVE_STUN, true);
    }

    void Wake()
    {
        me->RemoveAurasDueToSpell(SPELL_INACTIVE);
        me->RemoveAurasDueToSpell(SPELL_INACTIVE_STUN);
        DCPandariaMSV::RemoveAuraFor(me, SPELL_ACTIVATION_VISUAL);
        me->SetFaction(FACTION_MONSTER);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    // He goes back to his place. He stays in the fight, untouchable, with his shared ability.
    void Yields()
    {
        _state = KING_VANQUISHED;
        _events.Reset();
        _sharedEvents.Reset();
        me->InterruptNonMeleeSpells(true);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        if (_instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

        DCPandaria::SayIfText(me, _coward ? TALK_MENG_VANQUISHED_COWARD : TALK_VANQUISHED);
        for (uint32 spellId : { SPELL_CRAZED, SPELL_COWARDICE, SPELL_DELIRIOUS, SPELL_IMPERVIOUS_SHIELD,
            SPELL_SHIELD_OF_DARKNESS, SPELL_SLEIGHT_OF_HAND, SPELL_KING_BERSERK })
            DCPandariaMSV::RemoveAuraFor(me, spellId);

        _coward = false;
        _thrownBack.clear();
        // The shadows of his life go with it; new ones come later.
        _summons.DespawnEntry(NPC_UNDYING_SHADOW);
        DoCastSelf(SPELL_INACTIVE, true);
        DoCastSelf(SPELL_GHOST_VISUAL, true);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(POINT_RETURN, me->GetHomePosition());

        bool const slow = me->GetEntry() == NPC_QIANG || IsMeng();
        _sharedEvents.ScheduleEvent(SharedEventOf(me->GetEntry()), slow ? 75s : 30s);

        // Last: the fourth king's report ends the fight and with it his life.
        DCPandariaMSV::SendAction(GetController(), ACTION_KING_VANQUISHED);
    }

    // Shared abilities. They return the time until the next use.
    Milliseconds UseSharedAbility(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_FLANKING_ORDERS:
                AnnounceShared(TALK_SHARED, TALK_SHARED_EMOTE);
                DoCastSelf(SPELL_FLANKING_ORDERS, true);
                SummonFlank();
                if (IsHeroic())
                    SummonFlank();

                return _state == KING_VANQUISHED ? 75s : 40s;
            case EVENT_PILLAGE:
            {
                Player* target = PickPlayer();
                if (!target)
                    return 5s;

                AnnounceShared(TALK_SHARED, TALK_SHARED_EMOTE);
                me->GetMotionMaster()->MoveCharge(target->GetPositionX(), target->GetPositionY(),
                    target->GetPositionZ(), SPEED_CHARGE, POINT_PILLAGE);
                return 37500ms;
            }
            case EVENT_MADDENING_SHOUT:
                AnnounceShared(TALK_MENG_SHOUT, TALK_MENG_SHOUT_EMOTE);
                DoCastSelf(SPELL_MADDENING_SHOUT);
                return 47s;
            case EVENT_UNDYING_SHADOWS:
                if (_summons.GetEntryCount(NPC_UNDYING_SHADOW) < MAX_UNDYING_SHADOWS)
                    if (Player* target = PickPlayer())
                    {
                        AnnounceShared(TALK_SHARED, TALK_SHARED_EMOTE);
                        me->SummonCreature(NPC_UNDYING_SHADOW, *target, TEMPSUMMON_MANUAL_DESPAWN);
                    }

                return 45s;
            default:
                return 1min;
        }
    }

    void AnnounceShared(uint8 say, uint8 emote)
    {
        DCPandaria::SayIfText(me, say);
        DCPandaria::SayIfText(me, emote);
    }

    // Anybody in the hall, not the tank if there is a choice. Works for a king without a threat list as well.
    Player* PickPlayer() const
    {
        std::vector<Player*> players = DCPandariaMSV::GetFighters(me->GetMap(), KingsCenter, KingsRoomRadius);
        std::vector<Player*> others;
        for (Player* player : players)
            if (!player->HasTankSpec())
                others.push_back(player);

        if (!others.empty())
            players.swap(others);

        return players.empty() ? nullptr : Acore::Containers::SelectRandomContainerElement(players);
    }

    // Six mogu shoulder to shoulder at the edge of the hall. They charge across it side by side.
    void SummonFlank()
    {
        float const step = 2.0f * float(M_PI) / 48.0f;
        float const start = frand(0.0f, 2.0f * float(M_PI));
        float const direction = start + step * (MOGU_IN_A_FLANK - 1) / 2.0f + float(M_PI);
        for (uint32 i = 0; i < MOGU_IN_A_FLANK; ++i)
        {
            float const angle = start + step * i;
            Position place = { 4227.5f + 37.0f * std::cos(angle), 1595.4f + 40.0f * std::sin(angle), 438.9f,
                Position::NormalizeOrientation(direction) };
            me->SummonCreature(NPC_FLANKING_MOGU, place, TEMPSUMMON_TIMED_DESPAWN, 25 * IN_MILLISECONDS);
        }
    }

    void ExecuteEvent(uint32 eventId)
    {
        switch (eventId)
        {
            // Qiang
            case EVENT_MASSIVE_ATTACK:
                if (Unit* victim = me->GetVictim(); victim && me->IsWithinCombatRange(victim, 12.0f))
                {
                    DCPandariaMSV::FaceNow(me, victim);
                    DoCastSelf(SPELL_MASSIVE_ATTACK, true);
                }

                _events.Repeat(5s);
                break;
            case EVENT_ANNIHILATE:
                if (Unit* victim = me->GetVictim())
                    _aimed.Start(me, victim, SPELL_ANNIHILATE);

                _events.RescheduleEvent(EVENT_MASSIVE_ATTACK, 8500ms);
                _events.Repeat(15s, 20s);
                break;
            case EVENT_IMPERVIOUS_SHIELD:
                DoCastSelf(SPELL_IMPERVIOUS_SHIELD);
                _events.Repeat(45s, 50s);
                break;

            // Subetai
            case EVENT_VOLLEY_1:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true, false))
                    _volleyAngle = me->GetAngle(target);
                else if (Unit* victim = me->GetVictim())
                    _volleyAngle = me->GetAngle(victim);

                _aimed.Start(me, _volleyAngle, SPELL_VOLLEY_1);
                _events.ScheduleEvent(EVENT_VOLLEY_2, 50ms);
                _events.Repeat(41s);
                break;
            case EVENT_VOLLEY_2:
                _aimed.Start(me, _volleyAngle, SPELL_VOLLEY_2);
                _events.ScheduleEvent(EVENT_VOLLEY_3, 50ms);
                break;
            case EVENT_VOLLEY_3:
                _aimed.Start(me, _volleyAngle, SPELL_VOLLEY_3);
                break;
            case EVENT_RAIN_OF_ARROWS:
                if (Player* target = PickPlayer())
                    DoCast(target, SPELL_RAIN_OF_ARROWS);

                _events.Repeat(45s);
                break;
            case EVENT_SLEIGHT_OF_HAND:
                DoCastSelf(SPELL_SLEIGHT_OF_HAND);
                _events.Repeat(45s, 55s);
                break;

            // Meng
            case EVENT_RAGE:
                GainRage();
                _events.Repeat(500ms);
                break;
            case EVENT_THROW_BACK:
                ThrowBack();
                _events.Repeat(1s);
                break;
            case EVENT_CRAZY_THOUGHT:
                DoCastSelf(SPELL_CRAZY_THOUGHT);
                _events.Repeat(15s);
                break;
            case EVENT_DELIRIOUS:
                DoCastSelf(SPELL_DELIRIOUS, true);
                _events.Repeat(45s, 55s);
                break;
            case EVENT_WANDER:
                if (!_coward)
                    break;

                me->GetMotionMaster()->MovePoint(POINT_WANDER,
                    DCPandariaMSV::PointFrom(KingsCenter, frand(5.0f, 28.0f), frand(0.0f, 2.0f * float(M_PI))),
                    FORCED_MOVEMENT_NONE, 4.0f);
                _events.Repeat(4s);
                break;

            // Zian
            case EVENT_SHADOW_BLAST:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                    DoCast(target, SPELL_SHADOW_BLAST);

                _events.Repeat(5s, 6s);
                break;
            case EVENT_CHARGED_SHADOWS:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                    DoCast(target, SPELL_CHARGED_SHADOWS);

                _events.Repeat(12s);
                break;
            case EVENT_SHIELD_OF_DARKNESS:
                DoCastSelf(SPELL_SHIELD_OF_DARKNESS);
                _events.Repeat(45s, 55s);
                break;
            default:
                break;
        }
    }

    // Meng: crazed he hits harder the more rage he has, as a coward he throws back more. At a hundred he turns over.
    void GainRage()
    {
        uint32 const gain = DCPandariaMSV::HasAuraFor(me, SPELL_DELIRIOUS) ? 2 : 1;
        uint32 const rage = std::min<uint32>(100, me->GetPower(POWER_ENERGY) + gain);
        if (rage >= 100)
        {
            me->SetPower(POWER_ENERGY, 0);
            TurnOver();
            return;
        }

        me->SetPower(POWER_ENERGY, rage);
        if (Aura* crazed = me->GetAura(SPELL_CRAZED))
            crazed->SetStackAmount(uint8(std::max<uint32>(1, rage)));
    }

    void TurnOver()
    {
        _coward = !_coward;
        _thrownBack.clear();
        me->RemoveAurasDueToSpell(_coward ? SPELL_CRAZED : SPELL_COWARDICE);
        DoCastSelf(_coward ? SPELL_COWARDICE : SPELL_CRAZED, true);
        if (_coward)
        {
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            _events.ScheduleEvent(EVENT_WANDER, 1ms);
        }
        else
        {
            _events.CancelEvent(EVENT_WANDER);
            me->GetMotionMaster()->Clear();
            me->SetReactState(REACT_AGGRESSIVE);
        }
    }

    void ThrowBack()
    {
        if (!_coward || _thrownBack.empty())
            return;

        uint32 const rage = me->GetPower(POWER_ENERGY);
        std::unordered_map<ObjectGuid, uint64> hits;
        hits.swap(_thrownBack);
        for (auto const& [guid, damage] : hits)
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
            {
                if (!player->IsAlive())
                    continue;

                // Spread over the five ticks of the debuff, which every second of attacks renews.
                uint64 const share = damage * rage / 100 / 5;
                int32 const tick = int32(std::min<uint64>(share, player->CountPctFromMaxHealth(10)));
                if (tick > 0)
                    me->CastCustomSpell(SPELL_COWARDICE_DAMAGE, SPELLVALUE_BASE_POINT0, tick, player, true);
            }
    }

    InstanceScript* _instance;
    SummonList _summons;
    EventMap _events;
    EventMap _sharedEvents;
    DCPandariaMSV::AimedCast _aimed;
    std::unordered_map<ObjectGuid, uint64> _thrownBack;
    KingState _state = KING_WAITING;
    float _volleyAngle = 0.0f;
    bool _low = false;
    bool _yields = false;
    bool _coward = false;
};

// 60958 - Pinning Arrow
struct npc_pinning_arrow : public ScriptedAI
{
    npc_pinning_arrow(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _pinned = guid;
        me->SetFaction(FACTION_MONSTER);
        me->SetInCombatWithZone();
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _pinned))
            DCPandariaMSV::RemoveAuraFor(player, SPELL_PINNED_DOWN);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsAlive() || !_pinned)
            return;

        if (_checkTimer > diff)
        {
            _checkTimer -= diff;
            return;
        }

        _checkTimer = 1 * IN_MILLISECONDS;
        Player* player = ObjectAccessor::GetPlayer(*me, _pinned);
        if (!player || !player->IsAlive() || !DCPandariaMSV::HasAuraFor(player, SPELL_PINNED_DOWN))
            me->DespawnOrUnsummon();
        else if (++_seconds >= 30)
            Unit::Kill(me, me);
    }

private:
    ObjectGuid _pinned;
    uint32 _checkTimer = 1 * IN_MILLISECONDS;
    uint32 _seconds = 0;
};

// 60731 - Undying Shadows
struct npc_undying_shadow : public ScriptedAI
{
    npc_undying_shadow(Creature* creature) : ScriptedAI(creature), _fullScale(creature->GetObjectScale()) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        Rise();
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_pool)
            damage = 0;
        else if (damage >= me->GetHealth())
        {
            damage = 0;
            _sinks = true;
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        // It goes with the fight; the king that called it cleans up.
    }

    void UpdateAI(uint32 diff) override
    {
        if (_sinks)
        {
            _sinks = false;
            Sink();
        }

        if (_checkTimer > diff)
        {
            _checkTimer -= diff;
            return;
        }

        _checkTimer = 1 * IN_MILLISECONDS;
        if (_pool)
        {
            if (!--_pool)
                Rise();
            else
                me->SetObjectScale(_fullScale * std::max(0.1f, float(_pool) / float(PoolSeconds)));

            return;
        }

        Player* target = ObjectAccessor::GetPlayer(*me, _target);
        if (!target || !target->IsAlive() || !target->HasAura(SPELL_FIXATE, me->GetGUID()))
            Fixate();
    }

private:
    static uint32 const PoolSeconds = 30;

    void Rise()
    {
        _pool = 0;
        me->RemoveAurasDueToSpell(SPELL_COALESCING_SHADOW);
        me->SetObjectScale(_fullScale);
        me->SetHealth(me->GetMaxHealth());
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_PASSIVE);
        me->SetInCombatWithZone();
        DoCastSelf(SPELL_UNDYING_SHADOW, true);
        Fixate();
    }

    void Sink()
    {
        _pool = PoolSeconds;
        if (Player* target = ObjectAccessor::GetPlayer(*me, _target))
            target->RemoveAurasDueToSpell(SPELL_FIXATE, me->GetGUID());

        _target.Clear();
        me->RemoveAurasDueToSpell(SPELL_UNDYING_SHADOW);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->StopMoving();
        DoCastSelf(SPELL_COALESCING_SHADOW, true);
    }

    // It follows one player for twenty seconds, never a tank if there is a choice. It has no blows, only its aura.
    void Fixate()
    {
        std::vector<Player*> players = DCPandariaMSV::GetFighters(me->GetMap(), KingsCenter, KingsRoomRadius);
        if (players.empty())
            return;

        std::vector<Player*> others;
        for (Player* player : players)
            if (!player->HasTankSpec() && player->GetGUID() != _target)
                others.push_back(player);

        if (!others.empty())
            players.swap(others);

        Player* target = Acore::Containers::SelectRandomContainerElement(players);
        if (Player* before = ObjectAccessor::GetPlayer(*me, _target))
            before->RemoveAurasDueToSpell(SPELL_FIXATE, me->GetGUID());

        _target = target->GetGUID();
        if (Aura* fixate = me->AddAura(SPELL_FIXATE, target))
            fixate->SetDuration(20 * IN_MILLISECONDS);

        me->GetMotionMaster()->Clear();
        // Without a victim the core stops every chase.
        me->Attack(target, false);
        me->GetMotionMaster()->MoveChase(target);
    }

    ObjectGuid _target;
    float _fullScale;
    uint32 _checkTimer = 1 * IN_MILLISECONDS;
    uint32 _pool = 0;                               // seconds left as a pool
    bool _sinks = false;
};

// 60847 - Flanking Mogu
struct npc_flanking_mogu : public ScriptedAI
{
    npc_flanking_mogu(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        if (type == SPELL_DIRECT_DAMAGE)
            damage = uint32(DCPandariaMSV::SpareBot(victim, int32(damage)));
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_GHOST_VISUAL, true);
        me->HandleEmoteCommand(EMOTE_ONESHOT_SHOUT);
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_FLANK_END)
            me->DespawnOrUnsummon(1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_timer)
            return;

        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = 0;
        me->RemoveAurasDueToSpell(SPELL_GHOST_VISUAL);
        me->AddAura(DCPandariaMSV::SpellFor(me, SPELL_OVERHAND_STRIKE), me);
        me->GetMotionMaster()->MovePoint(POINT_FLANK_END, DCPandariaMSV::PointFrom(*me, 78.0f, me->GetOrientation()),
            FORCED_MOVEMENT_NONE, 0.0f, false);
    }

private:
    uint32 _timer = 2 * IN_MILLISECONDS;
};

// 117921 - Massive Attack: shared by everybody it hits
class spell_massive_attacks : public SpellScript
{
    PrepareSpellScript(spell_massive_attacks);

    void GatherTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target) { return !target->IsPlayer(); });

        // Bots do not line up in front of him, so the ones around him take their part wherever they stand.
        Unit* caster = GetCaster();
        for (Player* player : DCPandariaMSV::GetFighters(caster->GetMap(), *caster, 12.0f))
            if (DCPandariaMSV::IsBot(player) && std::find(targets.begin(), targets.end(), player) == targets.end())
                targets.push_back(player);

        _count = std::max<uint32>(1, uint32(targets.size()));
    }

    void Share()
    {
        SetHitDamage(GetHitDamage() / int32(_count));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_massive_attacks::GatherTargets, EFFECT_0,
            TARGET_UNIT_CONE_ENEMY_54);
        OnHit += SpellHitFn(spell_massive_attacks::Share);
    }

    uint32 _count = 1;
};

// 118094, 118105, 118106 - Volley: each one narrower and harder than the one before
class spell_volley : public SpellScript
{
    PrepareSpellScript(spell_volley);

    void KeepArc(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        uint32 baseSpellId = SPELL_VOLLEY_1;
        for (uint32 spellId : { SPELL_VOLLEY_2, SPELL_VOLLEY_3 })
            if (GetSpellInfo()->Id == DCPandariaMSV::SpellFor(caster, spellId))
                baseSpellId = spellId;

        float const arc = VolleyArc(baseSpellId);
        targets.remove_if([caster, arc](WorldObject const* target) { return !caster->HasInArc(arc, target); });
    }

    void Spare()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(DCPandariaMSV::SpareBot(target, GetHitDamage()));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_volley::KeepArc, EFFECT_0,
            TARGET_UNIT_CONE_ENEMY_104);
        OnHit += SpellHitFn(spell_volley::Spare);
    }
};

// 118135 - Pinned Down
class spell_pinned_down : public SpellScript
{
    PrepareSpellScript(spell_pinned_down);

    void Limit(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target) { return !target->IsPlayer(); });
        std::size_t const most = GetCaster()->GetMap()->Is25ManRaid() ? 8 : 3;
        if (targets.size() > most)
            Acore::Containers::RandomResize(targets, most);
    }

    // MoP made the player a vehicle for the arrow.
    void PreventVehicle(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void PlaceArrow()
    {
        Creature* caster = GetCaster() ? GetCaster()->ToCreature() : nullptr;
        Unit* target = GetHitUnit();
        if (!caster || !target || !target->HasAura(GetSpellInfo()->Id))
            return;

        if (Creature* arrow = caster->SummonCreature(NPC_PINNING_ARROW, *target, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
            2 * IN_MILLISECONDS))
            arrow->AI()->SetGUID(target->GetGUID());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_pinned_down::Limit, EFFECT_ALL,
            TARGET_UNIT_DEST_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_pinned_down::PreventVehicle, EFFECT_2, SPELL_EFFECT_FORCE_CAST);
        AfterHit += SpellHitFn(spell_pinned_down::PlaceArrow);
    }
};

// 117708 - Maddening Shout: company brings a player back to his senses
class spell_maddening_shout : public AuraScript
{
    PrepareAuraScript(spell_maddening_shout);

    // MoP's shield broke by the blows of comrades. Here it is only the picture.
    void KeepShield(AuraEffect* /*aurEff*/, DamageInfo& /*dmgInfo*/, uint32& absorbAmount)
    {
        PreventDefaultAction();
        absorbAmount = 0;
    }

    // MoP turned the raid against itself with this effect.
    void KeepFaction(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        PreventDefaultAction();
    }

    void LookAround(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        std::size_t const company = DCPandariaMSV::GetFighters(target->GetMap(), *target, 8.0f).size();
        // The player himself is in the list.
        if (++_ticks >= 7 || company > (target->GetMap()->Is25ManRaid() ? 4u : 2u))
            Remove();
    }

    void Register() override
    {
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_maddening_shout::KeepShield, EFFECT_0);
        OnEffectApply += AuraEffectApplyFn(spell_maddening_shout::KeepFaction, EFFECT_1, SPELL_AURA_ANY,
            AURA_EFFECT_HANDLE_REAL);
        OnEffectRemove += AuraEffectRemoveFn(spell_maddening_shout::KeepFaction, EFFECT_1, SPELL_AURA_ANY,
            AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_maddening_shout::LookAround, EFFECT_2,
            SPELL_AURA_PERIODIC_DAMAGE);
    }

    uint8 _ticks = 0;
};

// 118162 - Sleight of Hand: robs whoever hits him, unless he is stunned
class spell_sleight_of_hand : public AuraScript
{
    PrepareAuraScript(spell_sleight_of_hand);

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        Unit* attacker = eventInfo.GetActor();
        return attacker && attacker != GetTarget() && !GetTarget()->HasStunAura();
    }

    void Open(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_STUN, false);
    }

    void Close(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_STUN, true);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_sleight_of_hand::CheckProc);
        OnEffectApply += AuraEffectApplyFn(spell_sleight_of_hand::Open, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL,
            AURA_EFFECT_HANDLE_REAL);
        OnEffectRemove += AuraEffectRemoveFn(spell_sleight_of_hand::Close, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 117697 - Shield of Darkness: answers the blows of the players with Darkness on everybody
class spell_shield_of_darkness : public AuraScript
{
    PrepareAuraScript(spell_shield_of_darkness);

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        Unit* attacker = eventInfo.GetActor();
        if (!attacker || attacker == GetTarget())
            return false;

        // Bots do not hold back. All of them together set it off once.
        Player* player = attacker->GetCharmerOrOwnerPlayerOrPlayerItself();
        if (player && !DCPandariaMSV::IsBot(player))
            return true;

        return !std::exchange(_answeredBots, true);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_shield_of_darkness::CheckProc);
    }

    bool _answeredBots = false;
};

// 117558 - Coalescing Shadows: the pool's reach shrinks with it
class spell_coalescing_shadow : public SpellScript
{
    PrepareSpellScript(spell_coalescing_shadow);

    void KeepNear(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        float const reach = 10.0f * std::min(1.0f, caster->GetObjectScale());
        targets.remove_if([caster, reach](WorldObject const* target)
        {
            return caster->GetExactDist2d(target) > reach;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_coalescing_shadow::KeepNear, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

void AddSC_boss_spirit_kings_dc()
{
    RegisterMSVCreatureAI(boss_spirit_kings_controller);
    RegisterMSVCreatureAI(boss_spirit_kings);
    RegisterMSVCreatureAI(npc_pinning_arrow);
    RegisterMSVCreatureAI(npc_undying_shadow);
    RegisterMSVCreatureAI(npc_flanking_mogu);
    RegisterSpellScript(spell_massive_attacks);
    RegisterSpellScript(spell_volley);
    RegisterSpellScript(spell_pinned_down);
    RegisterSpellScript(spell_maddening_shout);
    RegisterSpellScript(spell_sleight_of_hand);
    RegisterSpellScript(spell_shield_of_darkness);
    RegisterSpellScript(spell_coalescing_shadow);
}
