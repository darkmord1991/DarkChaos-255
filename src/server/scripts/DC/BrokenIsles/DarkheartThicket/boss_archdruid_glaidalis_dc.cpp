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
 * Darkheart Thicket: Archdruid Glaidalis (map 1466).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/DarkHeartThicket/boss_arch_druid_glaidalis.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_archdruid_glaidalis_dc        creature 96512
 *   npc_dht_nightmare_abomination      creature 102962 (Mythic)
 *   spell_dht_grievous_tear            spell 196376
 *
 * DC deltas vs LegionCore:
 *   * The druids in his grove die once per instance, not again after every server restart. Without a druid left the
 *     scene is over at once, so he can always be fought.
 *   * After the scene he belongs to the middle of the grove. He is placed in front of it, outside his own room: sent
 *     back there after a wipe, he would give up every new fight in the moment it starts.
 *   * Both leaps are followed by the script: this core's jump spells do not cast the spell of the landing. If the
 *     landing is not reported, the leap ends by itself after five seconds.
 *   * Who stands in the way of the charge is hit when it starts (Legion: an area trigger that travels with him).
 *   * Grievous Tear has no heal absorb here: it ends with the first tick that finds its victim above 90 % health.
 *
 * What a bot has to do: leave the dark pools on the floor, step out of the line he will charge along, heal whoever
 * bleeds above 90 %.
 */

#include "Containers.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "darkheart_thicket_dc.h"

using namespace DarkheartThicket;
using namespace DCLegionFight;

namespace
{
enum GlaidalisTexts
{
    SAY_EVENT                       = 0,
    SAY_AGGRO                       = 1,
    SAY_NIGHTFALL                   = 2,
    SAY_RAMPAGE                     = 3,
    SAY_LEAP                        = 4,
    SAY_LOW                         = 5,
    SAY_DEATH                       = 6,

    SAY_DRUID                       = 3             // Druidic Preserver
};

enum GlaidalisSpells
{
    // The scene before the fight
    SPELL_INTRO_LEAP                = 197709,
    SPELL_RAY_OF_PRESERVATION       = 197642,

    SPELL_GRIEVOUS_LEAP             = 196348,
    SPELL_GRIEVOUS_LEAP_HIT         = 196354,
    SPELL_GRIEVOUS_LEAP_BACK        = 198095,
    SPELL_GRIEVOUS_LEAP_BACK_HIT    = 198269,
    SPELL_GRIEVOUS_TEAR             = 196376,
    SPELL_PRIMAL_RAMPAGE            = 198360,       // the bear's shape
    SPELL_PRIMAL_RAMPAGE_BASH       = 198376,
    SPELL_PRIMAL_RAMPAGE_CHARGE     = 198379,
    SPELL_PRIMAL_RAMPAGE_HIT        = 198386,
    SPELL_NIGHTFALL                 = 198401,
    SPELL_NIGHTFALL_MYTHIC          = 212464,
    SPELL_NIGHTFALL_POOL            = 198402,
    SPELL_NIGHTFALL_SUMMON          = 198432,

    // Nightmare Abomination
    SPELL_NIGHTFALL_TRAIL           = 198464,
    SPELL_FIXATE                    = 198477,
    SPELL_NIGHTMARE_DEATH           = 210262
};

enum LeapStage
{
    LEAP_NONE,
    LEAP_OUT,
    LEAP_BACK
};

float const IntroDistance = 48.0f;
float const ChargeLength = 40.0f;
float const ChargeHalfWidth = 4.0f;
}

struct boss_archdruid_glaidalis_dc : public BossAI
{
    boss_archdruid_glaidalis_dc(Creature* creature) : BossAI(creature, DATA_GLAIDALIS) { }

    void Reset() override
    {
        _Reset();
        _leap = LEAP_NONE;
        ClearTraces();
        if (!_introStarted)
            SetOutOfReach(me, instance->GetData(DATA_GLAIDALIS_INTRO) != DONE);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        SayIfText(me, SAY_AGGRO);
    }

    void ScheduleTasks() override
    {
        ScheduleTimedEvent(6s, [this] { Leap(); }, 16s);
        ScheduleTimedEvent(14s, [this] { Rampage(); }, 16s);
        ScheduleTimedEvent(20s, [this] { Nightfall(); }, 16s);
        ScheduleHealthCheckEvent(20, [this] { SayIfText(me, SAY_LOW); });
    }

    void JustDied(Unit* /*killer*/) override
    {
        SayIfText(me, SAY_DEATH);
        _JustDied();
        ClearTraces();
    }

    void MovementInform(uint32 type, uint32 /*id*/) override
    {
        if (type == EFFECT_MOTION_TYPE && _leap != LEAP_NONE)
            scheduler.Schedule(1ms, [this](TaskContext /*context*/) { Land(); });
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if ((spell->Id == SPELL_GRIEVOUS_LEAP_HIT || spell->Id == SPELL_GRIEVOUS_LEAP_BACK_HIT) && target != me)
            me->CastSpell(target, SPELL_GRIEVOUS_TEAR, true);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        if (spell->Id != SPELL_PRIMAL_RAMPAGE_CHARGE)
            return;

        for (Player* player : PlayersAhead(me, ChargeLength, ChargeHalfWidth))
            me->CastSpell(player, SPELL_PRIMAL_RAMPAGE_HIT, true);

        scheduler.Schedule(1500ms, [this](TaskContext /*context*/)
        {
            me->RemoveAurasDueToSpell(SPELL_PRIMAL_RAMPAGE_CHARGE);
            me->RemoveAurasDueToSpell(SPELL_PRIMAL_RAMPAGE);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsEngaged())
        {
            if (!_introStarted)
                CheckIntro();
            _intro.Update(diff);
        }
        else if (!CheckInRoom())
            return;

        BossAI::UpdateAI(diff);
    }

private:
    // ---- the druids in his grove ----
    std::list<Creature*> Druids()
    {
        std::list<Creature*> druids;
        me->GetCreatureListWithEntryInGrid(druids, NPC_DRUIDIC_PRESERVER, 150.0f);
        me->GetCreatureListWithEntryInGrid(druids, NPC_DRUIDIC_PRESERVER_2, 150.0f);
        druids.remove_if([](Creature* druid) { return !druid->IsAlive(); });
        return druids;
    }

    void CheckIntro()
    {
        if (instance->GetData(DATA_GLAIDALIS_INTRO) == DONE)
        {
            _introStarted = true;
            SettleInGrove();
            return;
        }

        if (LivingPlayersNear(me, IntroDistance).empty())
            return;

        _introStarted = true;
        instance->SetData(DATA_GLAIDALIS_INTRO, IN_PROGRESS);
        std::list<Creature*> const druids = Druids();
        if (!druids.empty())
        {
            SayIfText(me, SAY_EVENT);
            for (Creature* druid : druids)
                if (Creature* stalker = druid->FindNearestCreature(NPC_RAY_STALKER, 50.0f))
                    druid->CastSpell(stalker, SPELL_RAY_OF_PRESERVATION);
            SayIfText(druids.front(), SAY_DRUID);
        }

        _intro.Schedule(3s, [this](TaskContext context)
        {
            if (Creature* prey = ObjectAccessor::GetCreature(*me, _prey))
                if (prey->IsAlive())
                    Unit::Kill(me, prey);

            std::list<Creature*> const left = Druids();
            if (left.empty())
            {
                FinishIntro();
                return;
            }

            _prey = left.front()->GetGUID();
            me->CastSpell(left.front(), SPELL_INTRO_LEAP, true);
            context.Repeat(900ms);
        });
    }

    void FinishIntro()
    {
        instance->SetData(DATA_GLAIDALIS_INTRO, DONE);
        me->RemoveAurasDueToSpell(SPELL_INTRO_LEAP);
        SetOutOfReach(me, false);
        SettleInGrove();
    }

    void SettleInGrove()
    {
        me->SetHomePosition(GlaidalisCenter);
        me->GetMotionMaster()->MoveTargetedHome();
    }

    // ---- the fight ----
    void Leap()
    {
        Unit* target = SelectTarget(SelectTargetMethod::MaxDistance, 0, 55.0f, true);
        if (!target)
            return;

        if (roll_chance_i(50))
            SayIfText(me, SAY_LEAP);

        _leap = LEAP_OUT;
        DoCast(target, SPELL_GRIEVOUS_LEAP, true);
        scheduler.Schedule(5s, [this](TaskContext /*context*/) { EndLeap(); });
    }

    void Land()
    {
        if (_leap == LEAP_OUT)
        {
            DoCastAOE(SPELL_GRIEVOUS_LEAP_HIT, true);
            _leap = LEAP_BACK;
            DoCastVictim(SPELL_GRIEVOUS_LEAP_BACK, true);
        }
        else if (_leap == LEAP_BACK)
        {
            DoCastAOE(SPELL_GRIEVOUS_LEAP_BACK_HIT, true);
            EndLeap();
        }
    }

    void EndLeap()
    {
        _leap = LEAP_NONE;
        me->RemoveAurasDueToSpell(SPELL_GRIEVOUS_LEAP);
    }

    void Rampage()
    {
        Unit* victim = me->GetVictim();
        if (!victim)
            return;

        if (roll_chance_i(50))
            SayIfText(me, SAY_RAMPAGE);

        DoCastSelf(SPELL_PRIMAL_RAMPAGE, true);
        FaceNow(me, victim);
        DoCastAOE(SPELL_PRIMAL_RAMPAGE_BASH, true);
        DoCastSelf(SPELL_PRIMAL_RAMPAGE_CHARGE);
    }

    void Nightfall()
    {
        SayIfText(me, SAY_NIGHTFALL);
        bool const mythic = IsMythic(me);
        std::list<Unit*> targets;
        SelectTargetList(targets, 2, SelectTargetMethod::Random, 0, 60.0f, true);
        for (Unit* target : targets)
        {
            me->CastSpell(target, mythic ? SPELL_NIGHTFALL_MYTHIC : SPELL_NIGHTFALL, true);
            if (mythic)
                me->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                    SPELL_NIGHTFALL_SUMMON, true);
        }
    }

    void ClearTraces()
    {
        me->RemoveDynObject(SPELL_NIGHTFALL_POOL);
        RemoveAurasFromPlayers(instance, { SPELL_NIGHTFALL_POOL, SPELL_GRIEVOUS_TEAR, SPELL_FIXATE });
    }

    TaskScheduler _intro;
    ObjectGuid _prey;
    bool _introStarted = false;
    LeapStage _leap = LEAP_NONE;
};

// Runs after one player and leaves the nightmare behind; its trail goes with it.
struct npc_dht_nightmare_abomination : public ScriptedAI
{
    npc_dht_nightmare_abomination(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);               // until it has chosen
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            Pursue();
            context.Repeat(2s);
        }).Schedule(3s, [this](TaskContext context)
        {
            me->CastSpell(me, SPELL_NIGHTFALL_TRAIL, true);
            context.Repeat(2s);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        scheduler.CancelAll();
        DoCastSelf(SPELL_NIGHTMARE_DEATH, true);
        me->RemoveDynObject(SPELL_NIGHTFALL_TRAIL);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    void Pursue()
    {
        Player* prey = ObjectAccessor::GetPlayer(*me, _prey);
        if (prey && prey->IsAlive() && prey->HasAura(SPELL_FIXATE))
            return;

        std::vector<Player*> const players = LivingPlayersNear(me, 60.0f);
        if (players.empty())
        {
            me->DespawnOrUnsummon();
            return;
        }

        prey = Acore::Containers::SelectRandomContainerElement(players);
        _prey = prey->GetGUID();
        me->AddAura(SPELL_FIXATE, prey);
        me->SetReactState(REACT_AGGRESSIVE);
        me->GetThreatMgr().AddThreat(prey, 1000.0f, nullptr, true, true);
        me->GetThreatMgr().FixateTarget(prey);
        AttackStart(prey);
    }

    ObjectGuid _prey;
};

// 196376 - Grievous Tear
class spell_dht_grievous_tear : public SpellScript
{
    PrepareSpellScript(spell_dht_grievous_tear);

    // Legion's heal absorb would swallow every heal here.
    void NoAbsorb(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dht_grievous_tear::NoAbsorb, EFFECT_1, SPELL_EFFECT_APPLY_AURA);
    }
};

class spell_dht_grievous_tear_aura : public AuraScript
{
    PrepareAuraScript(spell_dht_grievous_tear_aura);

    void Tick(AuraEffect const* /*aurEff*/)
    {
        if (!GetTarget()->HealthAbovePct(90))
            return;

        PreventDefaultAction();
        Remove();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_dht_grievous_tear_aura::Tick, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

void AddSC_boss_archdruid_glaidalis_dc()
{
    RegisterDHTCreatureAI(boss_archdruid_glaidalis_dc);
    RegisterDHTCreatureAI(npc_dht_nightmare_abomination);
    RegisterSpellAndAuraScriptPair(spell_dht_grievous_tear, spell_dht_grievous_tear_aura);
}
