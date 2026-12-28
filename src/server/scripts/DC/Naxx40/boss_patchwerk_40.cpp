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

#include "CreatureScript.h"
#include "ScriptedCreature.h"
#include "naxx40_instance.h"
#include "naxx40_raid_size.h"

enum Yells
{
    SAY_AGGRO                       = 0,
    SAY_SLAY                        = 1,
    SAY_DEATH                       = 2,
    EMOTE_BERSERK                   = 3,
    EMOTE_ENRAGE                    = 4,
    EMOTE_SEWING                    = 5,
    EMOTE_CLEAVER                   = 6,
    EMOTE_BILE_GLAND                = 7,
    EMOTE_HOOK                      = 8,
    EMOTE_HOOKED                    = 9
};

enum Spells
{
    SPELL_HATEFUL_STRIKE            = 947111,
    SPELL_SLIME_BOLT                = 947110,
    SPELL_FRENZY                    = 28131,
    SPELL_BERSERK                   = 26662,

    // The parts he sews on
    SPELL_MEAT_CLEAVER              = 947133,
    SPELL_BILE_PUDDLE               = 947134,
    SPELL_FLESH_HOOK                = 947135,
    SPELL_STOMP                     = 947027
};

// At 75, 50 and 25 percent he stops, sews on a part from the slabs around him and fights on with one more attack.
constexpr Milliseconds SEWING_TIME = 4s;

// The Hateful Strike before armor, for 10 and for 40 players. A small raid has one tank to take them all.
constexpr uint32 STRIKE_SMALL_RAID = 110000;
constexpr uint32 STRIKE_LARGE_RAID = 160000;

class boss_patchwerk_40 : public CreatureScript
{
public:
    boss_patchwerk_40() : CreatureScript("boss_patchwerk_40") { }

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return GetNaxxramasAI<boss_patchwerk_40AI>(pCreature);
    }

    struct boss_patchwerk_40AI : public BossAI
    {
        explicit boss_patchwerk_40AI(Creature* c) : BossAI(c, BOSS_PATCHWERK) { }

        void Reset() override
        {
            BossAI::Reset();
            _parts = 0;
            StopSewing();
            me->SetObjectScale(me->GetNativeObjectScale());
        }

        void KilledUnit(Unit* who) override
        {
            if (who->IsPlayer() && !urand(0, 3))
                Talk(SAY_SLAY);
        }

        void JustDied(Unit*  killer) override
        {
            BossAI::JustDied(killer);
            Talk(SAY_DEATH);
        }

        void JustEngagedWith(Unit* who) override
        {
            BossAI::JustEngagedWith(who);
            Talk(SAY_AGGRO);
            me->SetInCombatWithZone();

            ScheduleTimedEvent(1200ms, [&] { HatefulStrike(); }, 1200ms);

            ScheduleHealthCheckEvent({ 75, 50, 25 }, [&] { SewOnPart(); }, false);
            ScheduleHealthCheckEvent(5, [&]
            {
                Talk(EMOTE_ENRAGE);
                DoCastSelf(SPELL_FRENZY, true);
            });

            scheduler.Schedule(7min, [this](TaskContext /*context*/)
            {
                Talk(EMOTE_BERSERK);
                DoCastSelf(SPELL_BERSERK, true);
                ScheduleTimedEvent(3s, [&] { DoCastSelf(SPELL_SLIME_BOLT); }, 3s);
            });
        }

    private:
        // Strikes the healthiest tank in melee range who does not hold him. Without a second tank it is whoever has
        // more health of the two next on his threat list, and if nobody else stands there, the one who holds him.
        void HatefulStrike()
        {
            // A copy: adding threat below reorders the live list.
            auto const threatList = me->GetThreatMgr().GetModifiableThreatList();
            Unit* holder = nullptr;
            Unit* tank = nullptr;
            Unit* next = nullptr;
            uint32 inReach = 0;
            uint32 place = 0;
            for (ThreatReference const* ref : threatList)
            {
                Unit* target = ref->GetVictim();
                if (place++ < 3)
                    me->AddThreat(target, 500.0f);

                if (!me->IsWithinMeleeRange(target))
                    continue;

                if (!inReach++)
                {
                    holder = target;
                    continue;
                }

                if (inReach <= 3 && (!next || target->GetHealth() > next->GetHealth()))
                    next = target;

                Player* player = target->ToPlayer();
                if (player && player->HasTankSpec() && (!tank || target->GetHealth() > tank->GetHealth()))
                    tank = target;
            }

            Unit* target = tank ? tank : next ? next : holder;
            if (!target)
                return;

            me->CastCustomSpell(SPELL_HATEFUL_STRIKE, SPELLVALUE_BASE_POINT0,
                Naxx40::ByRaidSize(me, STRIKE_SMALL_RAID, STRIKE_LARGE_RAID), target, false);
        }

        void SewOnPart()
        {
            scheduler.DelayAll(SEWING_TIME);

            Talk(EMOTE_SEWING);
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            me->StopMoving();
            me->GetMotionMaster()->Clear();
            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_USE_STANDING);

            scheduler.Schedule(SEWING_TIME, [this](TaskContext /*context*/)
            {
                StopSewing();
                ++_parts;
                me->SetObjectScale(me->GetNativeObjectScale() * (1.0f + 0.06f * _parts));

                switch (_parts)
                {
                    case 1:
                        Talk(EMOTE_CLEAVER);
                        ScheduleTimedEvent(4s, [&] { DoCastVictim(SPELL_MEAT_CLEAVER); }, 10s);
                        break;
                    case 2:
                        Talk(EMOTE_BILE_GLAND);
                        ScheduleTimedEvent(3s, [&] { SpillBile(); }, 15s);
                        break;
                    case 3:
                        Talk(EMOTE_HOOK);
                        ScheduleTimedEvent(5s, [&] { ThrowHook(); }, 20s);
                        break;
                    default:
                        break;
                }
            });
        }

        void StopSewing()
        {
            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
            me->SetReactState(REACT_AGGRESSIVE);
        }

        // One puddle, two from 25 players.
        void SpillBile()
        {
            std::list<Unit*> targets;
            SelectTargetList(targets, Naxx40::RaidSize(me) < 25 ? 1 : 2, SelectTargetMethod::Random, 0, 60.0f, true,
                false);
            for (Unit* target : targets)
                DoCast(target, SPELL_BILE_PUDDLE, true);
        }

        // Pulls somebody who keeps away from him, then stomps: whoever is not away from his feet in time is slowed.
        void ThrowHook()
        {
            Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [this](Unit* unit)
            {
                return unit->IsPlayer() && me->IsWithinDistInMap(unit, 40.0f) && !me->IsWithinDistInMap(unit, 8.0f)
                    && me->IsWithinLOSInMap(unit);
            });
            if (!target)
                return;

            Talk(EMOTE_HOOKED, target);
            DoCast(target, SPELL_FLESH_HOOK, true);
            scheduler.Schedule(3500ms, [this](TaskContext /*context*/) { DoCastAOE(SPELL_STOMP); });
        }

        uint8 _parts{0};
    };
};

void AddSC_boss_patchwerk_40()
{
    new boss_patchwerk_40();
}
