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
#include "Player.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include "naxx40_instance.h"
#include "naxx40_raid_size.h"

enum Says
{
    SAY_AGGRO                       = 0,
    SAY_GREET                       = 1,
    SAY_SLAY                        = 2,
    EMOTE_LOCUST                    = 3,
    EMOTE_BURROW                    = 4,
    EMOTE_EMERGE                    = 5,
    EMOTE_PURSUE                    = 6
};

enum GuardSays
{
    EMOTE_SPAWN                     = 1,
    EMOTE_SCARAB                    = 2
};

enum Spells
{
    SPELL_IMPALE                    = 947077,
    SPELL_LOCUST_SWARM              = 947078,
    SPELL_BERSERK                   = 26662,

    SPELL_SUBMERGE                  = 53421,
    SPELL_EMERGE                    = 53500,
    SPELL_SPIKE_TRAIL               = 65921
};

enum Misc
{
    DATA_SPIKE_TARGET               = 1
};

Position const cryptguardPositions[] = {
    { 3299.732f, -3502.489f, 287.077f, 2.378f },
    { 3299.086f, -3450.929f, 287.077f, 3.999f },
    { 3331.217f, -3476.607f, 287.074f, 3.269f }
};

// He stays below ground this long; the spikes change their prey once in that time.
constexpr Milliseconds BURROW_TIME = 20s;

class boss_anubrekhan_40 : public CreatureScript
{
public:
    boss_anubrekhan_40() : CreatureScript("boss_anubrekhan_40") { }

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return GetNaxxramasAI<boss_anubrekhan_40AI>(pCreature);
    }

    struct boss_anubrekhan_40AI : public BossAI
    {
        explicit boss_anubrekhan_40AI(Creature* c) : BossAI(c, BOSS_ANUB) { }

        void SummonCryptGuards_40()
        {
            me->SummonCreature(NPC_CRYPT_GUARD_40, cryptguardPositions[0], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000);
            me->SummonCreature(NPC_CRYPT_GUARD_40, cryptguardPositions[1], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000);
        }

        void Reset() override
        {
            BossAI::Reset();
            ShowAgain();
            SummonCryptGuards_40();
        }

        void JustSummoned(Creature* cr) override
        {
            summons.Summon(cr);
            if (!me->IsInCombat())
                return;

            if (cr->GetEntry() == NPC_CRYPT_GUARD_40)
            {
                Naxx40::ScaleHelperHealth(cr);
                cr->AI()->Talk(EMOTE_SPAWN, me);
            }

            if (cr->GetEntry() != NPC_PURSUING_SPIKES_40)
                cr->SetInCombatWithZone();
        }

        void SummonedCreatureDies(Creature* cr, Unit*) override
        {
            if (cr->GetEntry() == NPC_CRYPT_GUARD_40)
            {
                cr->CastSpell(cr, SPELL_SUMMON_CORPSE_SCRABS_10, true, nullptr, nullptr, me->GetGUID());
                cr->AI()->Talk(EMOTE_SCARAB);
            }
        }

        void KilledUnit(Unit* victim) override
        {
            if (!victim->IsPlayer())
                return;

            Talk(SAY_SLAY);
            victim->CastSpell(victim, SPELL_SUMMON_CORPSE_SCRABS_5, true, nullptr, nullptr, me->GetGUID());
        }

        void JustEngagedWith(Unit* who) override
        {
            BossAI::JustEngagedWith(who);
            me->CallForHelp(30.0f);
            Talk(SAY_AGGRO);

            // The two guards of the room stand there since the reset, before anyone could count the raid.
            for (ObjectGuid const& guid : summons)
                if (Creature* guard = ObjectAccessor::GetCreature(*me, guid))
                    if (guard->GetEntry() == NPC_CRYPT_GUARD_40 && guard->IsAlive())
                        Naxx40::ScaleHelperHealth(guard);

            if (!summons.HasEntry(NPC_CRYPT_GUARD_40))
                SummonCryptGuards_40();

            me->m_Events.AddEventAtOffset([this] {
                me->SummonCreature(NPC_CRYPT_GUARD_40, cryptguardPositions[2], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000);
            }, Milliseconds(urand(15000, 20000)));

            ScheduleTimedEvent(15s, [&] {
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true, true))
                    DoCast(target, SPELL_IMPALE);
            }, 20s);

            ScheduleTimedEvent(70s, 2min, [&] {
                Talk(EMOTE_LOCUST);
                DoCastSelf(SPELL_LOCUST_SWARM);

                scheduler.Schedule(3s, [this](TaskContext /*context*/) {
                    me->SummonCreature(NPC_CRYPT_GUARD_40, cryptguardPositions[2], TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                        60000);
                });

            }, 90s);

            ScheduleHealthCheckEvent({ 66, 33 }, [&] { Burrow(); }, false);

            ScheduleEnrageTimer(SPELL_BERSERK, 10min);
        }

        void MoveInLineOfSight(Unit* who) override
        {
            if (!_sayGreet && who->IsPlayer())
            {
                Talk(SAY_GREET);
                _sayGreet = true;
            }
            ScriptedAI::MoveInLineOfSight(who);
        }

    private:
        // He dives below the floor; spikes hunt one player (two in a large raid) and scarabs crawl out behind him.
        void Burrow()
        {
            // The swarm would stay with him under the floor: let it end first.
            if (me->HasAura(SPELL_LOCUST_SWARM))
            {
                scheduler.Schedule(1s, [this](TaskContext /*context*/) { Burrow(); });
                return;
            }

            // Everything else waits until he is back.
            scheduler.DelayAll(BURROW_TIME + 2s);

            Talk(EMOTE_BURROW);
            me->SetReactState(REACT_PASSIVE);
            me->AttackStop();
            me->StopMoving();
            me->GetMotionMaster()->Clear();
            me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            DoCastSelf(SPELL_SUBMERGE, true);

            scheduler.Schedule(2s, [this](TaskContext /*context*/) { ReleaseSpikes(); });
            scheduler.Schedule(5s, [this](TaskContext context)
            {
                for (uint32 i = Naxx40::ByRaidSize(me, 2, 6); i > 0; --i)
                    me->SummonCreature(NPC_CORPSE_SCARAB_40, me->GetRandomNearPosition(8.0f),
                        TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);

                if (context.GetRepeatCounter() < 2)
                    context.Repeat(5s);
            });
            scheduler.Schedule(BURROW_TIME, [this](TaskContext /*context*/) { Emerge(); });
        }

        void ReleaseSpikes()
        {
            std::list<Unit*> targets;
            SelectTargetList(targets, Naxx40::ByRaidSize(me, 1, 2), SelectTargetMethod::Random, 0, 0.0f, true, false);
            // A raid that is down to its tank is hunted all the same.
            if (targets.empty())
                SelectTargetList(targets, 1, SelectTargetMethod::Random, 0, 0.0f, true);

            for (Unit* target : targets)
                if (Creature* spikes = me->SummonCreature(NPC_PURSUING_SPIKES_40, *me, TEMPSUMMON_TIMED_DESPAWN,
                    uint32((BURROW_TIME - 2s).count())))
                    spikes->AI()->SetGUID(target->GetGUID(), DATA_SPIKE_TARGET);
        }

        void Emerge()
        {
            summons.DespawnEntry(NPC_PURSUING_SPIKES_40);
            Talk(EMOTE_EMERGE);
            ShowAgain();
            DoCastSelf(SPELL_EMERGE, true);
        }

        void ShowAgain()
        {
            me->RemoveAurasDueToSpell(SPELL_SUBMERGE);
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_AGGRESSIVE);
        }

        bool _sayGreet{false};
    };
};

// 351108 - The spikes that follow one player while Anub'Rekhan is below the floor. They start slower than a player runs
// and get faster; halfway they look for somebody else and start slowly again. Whoever is struck gets a moment to leave.
class npc_anubrekhan_spikes_40 : public CreatureScript
{
public:
    npc_anubrekhan_spikes_40() : CreatureScript("npc_anubrekhan_spikes_40") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetNaxxramasAI<npc_anubrekhan_spikes_40AI>(creature);
    }

    struct npc_anubrekhan_spikes_40AI : public ScriptedAI
    {
        explicit npc_anubrekhan_spikes_40AI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
        }

        void SetGUID(ObjectGuid const& guid, int32 id) override
        {
            if (id != DATA_SPIKE_TARGET)
                return;

            DoCastSelf(SPELL_SPIKE_TRAIL, true);
            Pursue(guid);

            _scheduler.Schedule(1s, [this](TaskContext context)
            {
                if (_paused)
                    _paused = false;
                else
                    DoCastSelf(SPELL_PURSUING_IMPALE_40, true);
                context.Repeat(_paused ? 2500ms : 1s);
            });
            _scheduler.Schedule(9s, [this](TaskContext /*context*/) { NextPrey(); });
        }

        void SpellHitTarget(Unit* target, SpellInfo const* spell) override
        {
            if (spell->Id == SPELL_PURSUING_IMPALE_40 && target->IsPlayer())
                _paused = true;
        }

        void JustReachedHome() override { }
        void EnterEvadeMode(EvadeReason /*why*/) override { }

        void DamageTaken(Unit*, uint32& damage, DamageEffectType, SpellSchoolMask) override
        {
            damage = 0;
        }

        void UpdateAI(uint32 diff) override
        {
            _scheduler.Update(diff);

            Player* prey = ObjectAccessor::GetPlayer(*me, _prey);
            if (_prey && (!prey || !prey->IsAlive()))
                NextPrey();
        }

    private:
        Creature* GetBoss() const
        {
            TempSummon* spikes = me->ToTempSummon();
            return spikes ? spikes->GetSummonerCreatureBase() : nullptr;
        }

        void NextPrey()
        {
            Unit* next = nullptr;
            if (Creature* boss = GetBoss())
                next = boss->AI()->SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true, true,
                    -int32(SPELL_PURSUED_BY_ANUBREKHAN_40));

            Pursue(next ? next->GetGUID() : ObjectGuid::Empty);
        }

        void Pursue(ObjectGuid const& guid)
        {
            if (Player* old = ObjectAccessor::GetPlayer(*me, _prey))
                old->RemoveAurasDueToSpell(SPELL_PURSUED_BY_ANUBREKHAN_40);

            _prey.Clear();
            _scheduler.CancelGroup(GROUP_SPEED);
            me->SetSpeedRate(MOVE_RUN, 0.65f);

            Player* prey = ObjectAccessor::GetPlayer(*me, guid);
            if (!prey)
            {
                me->GetMotionMaster()->Clear();
                me->StopMoving();
                return;
            }

            _prey = guid;
            DoCast(prey, SPELL_PURSUED_BY_ANUBREKHAN_40, true);
            if (Creature* boss = GetBoss())
                boss->AI()->Talk(EMOTE_PURSUE, prey);

            // Following does not need a fight of its own, so the spikes never join the threat lists.
            me->GetMotionMaster()->MoveFollow(prey, 0.0f, 0.0f, MOTION_SLOT_ACTIVE, false, false);
            _scheduler.Schedule(4s, GROUP_SPEED, [this](TaskContext /*context*/)
            {
                me->SetSpeedRate(MOVE_RUN, 1.05f);
            });
        }

        enum Groups
        {
            GROUP_SPEED = 1
        };

        TaskScheduler _scheduler;
        ObjectGuid _prey;
        bool _paused{false};
    };
};

void AddSC_boss_anubrekhan_40()
{
    new boss_anubrekhan_40();
    new npc_anubrekhan_spikes_40();
}
