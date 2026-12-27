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
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "naxx40_instance.h"

enum Says
{
    SAY_AGGRO                       = 0,
    SAY_SLAY                        = 1,
    SAY_TAUNT                       = 2,
    EMOTE_DEATH                     = 3,
    EMOTE_DANCE                     = 4,
    EMOTE_DANCE_END                 = 5,
    SAY_DANCE                       = 6
};

enum Spells
{
    SPELL_DISRUPTION                = 947112,
    SPELL_DECREPIT_FEVER            = 947099,
    SPELL_PLAGUE_CLOUD              = 947093,
    SPELL_TELEPORT_SELF             = 30211,  // see NOTE below: cast replaced by NearTeleportTo
    SPELL_SUMMON_PLAYER             = 25104
};

// [DC] These self-teleports used to be `me->CastSpell(me, SPELL_TELEPORT*, ...)`.
// The destination lives in `spell_target_position`, which stores an ABSOLUTE map
// id and has exactly one row per spell -- and that row says map 533, because the
// spell is shared with core's Naxxramas. On map 2921 SpellEffects.cpp:1240 hits
//     "attempted to teleport creature to a different map"
// and the boss never moves, stalling the encounter.
// Maps 533 and 2921 share one coordinate space (identical WMO origin), so only
// the map id was ever wrong: teleport directly, using the exact coordinates the
// spell_target_position rows already hold. Repointing those rows instead would
// break stock Naxxramas on 533.
// spell_target_position 30211 -- Heigan down to the dance platform
constexpr float HEIGAN_PLATFORM_X = 2793.86f, HEIGAN_PLATFORM_Y = -3707.38f, HEIGAN_PLATFORM_Z = 276.64f, HEIGAN_PLATFORM_O = 2.32f;

enum Events
{
    EVENT_DISRUPTION                = 1,
    EVENT_DECEPIT_FEVER             = 2,
    EVENT_ERUPT_SECTION             = 3,
    EVENT_SWITCH_PHASE              = 4,
    EVENT_SAFETY_DANCE              = 5,
    EVENT_PLAGUE_CLOUD              = 6
};

enum Misc
{
    PHASE_SLOW_DANCE                = 0,
    PHASE_FAST_DANCE                = 1
};

// The old script also sent three players into the tunnel behind the closed door, where they died: that is gone.
class boss_heigan_40 : public CreatureScript
{
public:
    boss_heigan_40() : CreatureScript("boss_heigan_40") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetNaxxramasAI<boss_heigan_40AI>(creature);
    }

    struct boss_heigan_40AI : public BossAI
    {
        explicit boss_heigan_40AI(Creature* c) : BossAI(c, BOSS_HEIGAN) {}

        uint8 _currentPhase{};
        uint8 _currentSection{};
        bool _moveRight{true};
        TaskScheduler _eruptionScheduler;

        void Reset() override
        {
            BossAI::Reset();
            _currentPhase = 0;
            _currentSection = 3;
            _moveRight = true;
            _eruptionScheduler.CancelAll();
        }

        void KilledUnit(Unit* who) override
        {
            if (!who->IsPlayer())
                return;

            Talk(SAY_SLAY);
        }

        void JustDied(Unit*  killer) override
        {
            _eruptionScheduler.CancelAll();
            BossAI::JustDied(killer);
            Talk(EMOTE_DEATH);
        }

        void JustEngagedWith(Unit* who) override
        {
            BossAI::JustEngagedWith(who);
            me->SetInCombatWithZone();
            Talk(SAY_AGGRO);
            StartFightPhase(PHASE_SLOW_DANCE);
        }

        void StartFightPhase(uint8 phase)
        {
            _currentSection = 3;
            _currentPhase = phase;
            scheduler.CancelAll();
            _eruptionScheduler.CancelAll();

            if (phase == PHASE_SLOW_DANCE)
            {
                me->CastStop();
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat();

                ScheduleTimedEvent(12s, 15s, [&] { DoCastSelf(SPELL_DISRUPTION); }, 10s);
                ScheduleTimedEvent(17s, [&] { DoCastSelf(SPELL_DECREPIT_FEVER); }, 22s, 25s);

                _eruptionScheduler.Schedule(15s, [this](TaskContext context){
                    instance->SetData(DATA_HEIGAN_ERUPTION, _currentSection);
                    if (_currentSection == 3)
                        _moveRight = false;
                    else if (_currentSection == 0)
                        _moveRight = true;

                    _moveRight ? _currentSection++ : _currentSection--;
                    Talk(SAY_TAUNT);
                    context.Repeat(10s);
                }).Schedule(90s, [this](TaskContext /*context*/) {
                    StartFightPhase(PHASE_FAST_DANCE);
                });
            }
            else // if (phase == PHASE_FAST_DANCE)
            {
                Talk(EMOTE_DANCE);
                Talk(SAY_DANCE);
                me->AttackStop();
                me->StopMoving();
                me->SetReactState(REACT_PASSIVE);
                me->NearTeleportTo(HEIGAN_PLATFORM_X, HEIGAN_PLATFORM_Y, HEIGAN_PLATFORM_Z, HEIGAN_PLATFORM_O, true);
                me->SetFacingTo(2.40f);

                scheduler.Schedule(1s, [this](TaskContext /*context*/) {
                    DoCastSelf(SPELL_PLAGUE_CLOUD);
                });

                _eruptionScheduler.Schedule(7s, [this](TaskContext context){
                    instance->SetData(DATA_HEIGAN_ERUPTION, _currentSection);
                    if (_currentSection == 3)
                        _moveRight = false;
                    else if (_currentSection == 0)
                        _moveRight = true;

                    _moveRight ? _currentSection++ : _currentSection--;
                    context.Repeat(4s);
                }).Schedule(45s, [this](TaskContext /*context*/) {
                    StartFightPhase(PHASE_SLOW_DANCE);
                    Talk(EMOTE_DANCE_END); // avoid play the emote on aggro
                });
            }
        }

        bool IsInRoom(Unit* who)
        {
            if (who->GetPositionX() > 2826 || who->GetPositionX() < 2723 || who->GetPositionY() > -3641 || who->GetPositionY() < -3736)
            {
                if (who->GetGUID() == me->GetGUID())
                    EnterEvadeMode();

                return false;
            }
            return true;
        }

        void UpdateAI(uint32 diff) override
        {
            if (!IsInRoom(me))
                return;

            if (!UpdateVictim())
                return;

            if (Unit* victim = me->GetVictim())
            {
                if (!me->IsWithinDistInMap(victim, VISIBILITY_DISTANCE_NORMAL))
                    me->CastSpell(victim, SPELL_SUMMON_PLAYER, true);
            }

            _eruptionScheduler.Update(diff);

            // Both lines were missing: he never swung at anybody, and Decrepit Fever, Disruption and the Plague Cloud
            // of the fast dance never came.
            scheduler.Update(diff);
            DoMeleeAttackIfReady();
        }
    };
};

void AddSC_boss_heigan_40()
{
    new boss_heigan_40();
}
