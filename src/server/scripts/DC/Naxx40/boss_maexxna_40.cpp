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
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "naxx40_instance.h"
#include "naxx40_raid_size.h"

enum Spells
{
    SPELL_WEB_SPRAY                     = 947096,
    SPELL_POISON_SHOCK                  = 947132, // copy of 28741; the script used to cast Widow's Embrace (28732)
    SPELL_NECROTIC_POISON               = 54121,
    SPELL_FRENZY                        = 54123,
    SPELL_WEB_WRAP_STUN                 = 947076,
    SPELL_WEB_WRAP_PACIFY_5             = 28618 // 5 seconds pacify silence
};

enum Events
{
    EVENT_WEB_SPRAY                     = 1,
    EVENT_POISON_SHOCK                  = 2,
    EVENT_NECROTIC_POISON               = 3,
    EVENT_WEB_WRAP                      = 4,
    EVENT_HEALTH_CHECK                  = 5,
    EVENT_SUMMON_SPIDERLINGS            = 6,
    EVENT_WEB_WRAP_APPLY_STUN           = 7
};

enum Misc
{
    DATA_COCOON_HATCHES                 = 1
};

enum Emotes
{
    EMOTE_SPIDERS                       = 0,
    EMOTE_WEB_WRAP                      = 1,
    EMOTE_WEB_SPRAY                     = 2,
    EMOTE_COCOON_HATCHES                = 3
};

// A cocoon that nobody opens lets spiderlings out after this time, and again each time it passes.
constexpr Milliseconds COCOON_HATCH_TIME = 20s;
constexpr uint32 COCOON_SPIDERLINGS = 4;

const Position PosWrap[7] =
{
    {3496.615f,  -3834.182f,  320.7863f},
    {3509.108f,  -3833.922f,  320.4750f},
    {3523.644f,  -3838.309f,  320.5775f},
    {3538.152f,  -3846.353f,  320.5188f},
    {3546.219f,  -3856.167f,  320.9324f},
    {3555.135f,  -3869.507f,  320.8307f},
    {3560.282f,  -3886.143f,  321.2827f}
};

struct WebTargetSelector
{
    WebTargetSelector(Unit* maexxna) : _maexxna(maexxna) {}
    bool operator()(Unit const* target) const
    {
        if (!target->IsPlayer()) // never web nonplayers (pets, guardians, etc.)
            return false;
        if (_maexxna->GetVictim() == target) // never target tank
            return false;
        if (target->HasAura(SPELL_WEB_WRAP_STUN)) // never target targets that are already webbed
            return false;
        return true;
    }

    private:
        Unit const* _maexxna;
};

class boss_maexxna_40 : public CreatureScript
{
public:
    boss_maexxna_40() : CreatureScript("boss_maexxna_40") { }

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return GetNaxxramasAI<boss_maexxna_40AI>(pCreature);
    }

    struct boss_maexxna_40AI : public BossAI
    {
        explicit boss_maexxna_40AI(Creature* c) : BossAI(c, BOSS_MAEXXNA), summons(me) { }

        EventMap events;
        SummonList summons;

        GuidList wraps;

        bool IsInRoom()
        {
            if (me->GetExactDist(3486.6f, -3890.6f, 291.8f) > 100.0f)
            {
                EnterEvadeMode();
                return false;
            }
            return true;
        }

        void Reset() override
        {
            BossAI::Reset();
            events.Reset();
            summons.DespawnAll();
        }

        void JustEngagedWith(Unit* who) override
        {
            BossAI::JustEngagedWith(who);
            me->SetInCombatWithZone();
            events.ScheduleEvent(EVENT_WEB_WRAP, 20s);
            events.ScheduleEvent(EVENT_WEB_SPRAY, 40s);
            events.ScheduleEvent(EVENT_POISON_SHOCK, 10s);
            events.ScheduleEvent(EVENT_NECROTIC_POISON, 5s);
            events.ScheduleEvent(EVENT_HEALTH_CHECK, 1s);
            events.ScheduleEvent(EVENT_SUMMON_SPIDERLINGS, 30s);
        }

        void JustSummoned(Creature* cr) override
        {
            if (cr->GetEntry() == NPC_MAEXXNA_SPIDERLING_40)
            {
                cr->SetInCombatWithZone();
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0))
                {
                    cr->AI()->AttackStart(target);
                }
            }
            summons.Summon(cr);
        }

        // A cocoon hatched: the spiderlings climb down from the web to the floor in front of it.
        void SetGUID(ObjectGuid const& guid, int32 id) override
        {
            Creature* cocoon = ObjectAccessor::GetCreature(*me, guid);
            if (id != DATA_COCOON_HATCHES || !cocoon)
                return;

            Position const center(3486.6f, -3890.6f, 291.8f);
            float const angle = cocoon->GetAngle(&center);
            float const x = cocoon->GetPositionX() + 15.0f * std::cos(angle);
            float const y = cocoon->GetPositionY() + 15.0f * std::sin(angle);
            float const z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, cocoon->GetPositionZ(), true, 60.0f);
            Position const floor = z > INVALID_HEIGHT ? Position(x, y, z + 0.5f, angle) : me->GetPosition();

            for (uint32 i = 0; i < COCOON_SPIDERLINGS; ++i)
                me->SummonCreature(NPC_MAEXXNA_SPIDERLING_40, floor);
        }

        void DoCastWebWrap()
        {
            // One player in a small raid, two from 15, three from 30.
            uint32 const raidSize = Naxx40::RaidSize(me);
            uint32 const wrapCount = raidSize < 15 ? 1 : raidSize < 30 ? 2 : 3;

            std::list<Unit*> candidates;
            SelectTargetList(candidates, wrapCount, SelectTargetMethod::Random, 0, WebTargetSelector(me));

            std::vector<uint32> positions {0, 1, 2, 3, 4, 5, 6};
            Acore::Containers::RandomShuffle(positions);

            if (candidates.empty())
                return;

            for (uint32 i = 0; i < wrapCount; ++i)
            {
                if (candidates.empty())
                    break;
                Position const& randomPos = PosWrap[positions[i]];

                auto itr = candidates.begin();

                if (candidates.size() > 1)
                    std::advance(itr, urand(0, candidates.size() - 1));

                Unit *target = *itr;
                candidates.erase(itr);

                float dx = randomPos.GetPositionX() - target->GetPositionX();
                float dy = randomPos.GetPositionY() - target->GetPositionY();
                float distXY = std::hypotf(dx, dy);

                // smooth knockback arc that avoids the ceiling
                float horizontalSpeed = distXY / 1.5f;
                float verticalSpeed = 28.0f;
                if (distXY <= 10.0f)
                    verticalSpeed = 12.0f;
                else if (distXY <= 20.0f)
                    verticalSpeed = 16.0f;
                else if (distXY <= 30.0f)
                    verticalSpeed = 20.0f;
                else if (distXY <= 40.0f)
                    verticalSpeed = 24.0f;

                target->KnockbackFrom(randomPos.GetPositionX(), randomPos.GetPositionY(), -horizontalSpeed, verticalSpeed);
                me->CastSpell(target, SPELL_WEB_WRAP_PACIFY_5, true); // pacify silence for 5 seconds

                wraps.push_back(target->GetGUID());
            }
            events.ScheduleEvent(EVENT_WEB_WRAP_APPLY_STUN, 2s);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!IsInRoom())
                return;

            if (!UpdateVictim())
                return;

            events.Update(diff);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            switch (events.ExecuteEvent())
            {
                case EVENT_WEB_SPRAY:
                    Talk(EMOTE_WEB_SPRAY);
                    me->CastSpell(me, SPELL_WEB_SPRAY, true);
                    events.Repeat(40s);
                    break;
                case EVENT_POISON_SHOCK:
                    me->CastSpell(me->GetVictim(), SPELL_POISON_SHOCK, false);
                    events.Repeat(10s);
                    break;
                case EVENT_NECROTIC_POISON:
                    me->CastSpell(me->GetVictim(), SPELL_NECROTIC_POISON, false);
                    events.Repeat(30s);
                    break;
                case EVENT_SUMMON_SPIDERLINGS:
                    Talk(EMOTE_SPIDERS);
                    for (uint8 i = 0; i < 8; ++i)
                    {
                        me->SummonCreature(NPC_MAEXXNA_SPIDERLING_40, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation());
                    }
                    events.Repeat(40s);
                    break;
                case EVENT_HEALTH_CHECK:
                    if (me->GetHealthPct() < 30)
                    {
                        me->CastSpell(me, SPELL_FRENZY, true);
                        break;
                    }
                    events.Repeat(1s);
                    break;
                case EVENT_WEB_WRAP:
                    Talk(EMOTE_WEB_WRAP);
                    DoCastWebWrap();
                    events.Repeat(40s);
                    break;
                case EVENT_WEB_WRAP_APPLY_STUN:
                {
                    for (auto& p : wraps)
                    {
                        if (Player* player = ObjectAccessor::GetPlayer(*me, p))
                        {
                            player->CastSpell(player, SPELL_WEB_WRAP_STUN, true);
                        }
                    }
                    wraps.clear();
                    break;
                }
            }
            DoMeleeAttackIfReady();
        }
    };
};

class boss_maexxna_webwrap_40 : public CreatureScript
{
public:
    boss_maexxna_webwrap_40() : CreatureScript("boss_maexxna_webwrap_40") { }

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return GetNaxxramasAI<boss_maexxna_webwrap_40AI>(pCreature);
    }

    struct boss_maexxna_webwrap_40AI : public NullCreatureAI
    {
        explicit boss_maexxna_webwrap_40AI(Creature* c) : NullCreatureAI(c) { }

        void IsSummonedBy(WorldObject* summoner) override
        {
            if (!summoner)
                return;

            _victimGUID = summoner->GetGUID();

            _scheduler.Schedule(COCOON_HATCH_TIME, [this](TaskContext context)
            {
                Creature* maexxna = me->GetInstanceScript()->GetCreature(DATA_MAEXXNA_BOSS);
                Player* victim = ObjectAccessor::GetPlayer(*me, _victimGUID);
                if (!maexxna || !victim)
                    return;

                maexxna->AI()->Talk(EMOTE_COCOON_HATCHES, victim);
                maexxna->AI()->SetGUID(me->GetGUID(), DATA_COCOON_HATCHES);
                context.Repeat(COCOON_HATCH_TIME);
            });
        }

        void JustDied(Unit* /*killer*/) override
        {
            FreeVictim();
        }

        void UpdateAI(uint32 diff) override
        {
            if (!me->IsAlive() || !_victimGUID)
                return;

            // The cocoon falls apart when the player in it has died, and nobody stays wrapped once the fight is over.
            Unit* victim = ObjectAccessor::GetUnit(*me, _victimGUID);
            if (!victim || !victim->IsAlive()
                || me->GetInstanceScript()->GetBossState(BOSS_MAEXXNA) != IN_PROGRESS)
            {
                FreeVictim();
                me->DespawnOrUnsummon();
                return;
            }

            _scheduler.Update(diff);
        }

    private:
        void FreeVictim()
        {
            if (Unit* victim = ObjectAccessor::GetUnit(*me, _victimGUID))
                if (victim->IsAlive())
                {
                    victim->RemoveAurasDueToSpell(SPELL_WEB_WRAP_STUN);
                    victim->RemoveAurasDueToSpell(SPELL_WEB_WRAP_SUMMON_40);
                }
            _victimGUID.Clear();
        }

        TaskScheduler _scheduler;
        ObjectGuid _victimGUID;
    };
};

// 947076 - Web Wrap
class spell_naxx40_web_wrap_aura : public AuraScript
{
    PrepareAuraScript(spell_naxx40_web_wrap_aura);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_WEB_WRAP_SUMMON_40 });
    }

    // By then the player hangs in the web, and the cocoon others can hit appears around them.
    void OnPeriodic(AuraEffect const* aurEff)
    {
        if (aurEff->GetTickNumber() == 2)
            GetTarget()->CastSpell(GetTarget(), SPELL_WEB_WRAP_SUMMON_40, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_naxx40_web_wrap_aura::OnPeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

void AddSC_boss_maexxna_40()
{
    new boss_maexxna_40();
    new boss_maexxna_webwrap_40();
    RegisterSpellScript(spell_naxx40_web_wrap_aura);
}
