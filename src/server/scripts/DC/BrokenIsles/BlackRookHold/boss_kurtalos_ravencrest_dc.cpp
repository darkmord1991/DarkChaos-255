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
 * Black Rook Hold: Lord Kur'talos Ravencrest, Latosius and Dantalionax (map 1501).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/BlackRookHoldDungeon/boss_lord_kurtalos_ravencrest.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_latosius_dc                   creature 98970, in the second half 99611 Dantalionax
 *   npc_brh_kurtalos                   creature 98965
 *   npc_brh_soul_of_ravencrest         creature 101054
 *   npc_brh_image_of_latosius          creature 101028
 *   npc_brh_cloud_of_hypnosis          creature 100994
 *   npc_brh_stinging_swarm             creature 101008
 *   spell_brh_dark_strip               spells 198820, 199567
 *   spell_brh_stinging_swarm           spell 201733
 *
 * DC deltas vs LegionCore:
 *   * Latosius holds the fight from the pull to the end. He and Kur'talos always start and leave it together; if
 *     Kur'talos should die by any other way than his own surrender, Latosius steps in all the same.
 *   * The Legacy of the Ravencrest is given by the clock, and again to whoever is raised later: Dantalionax' health
 *     is made for it. The soul that speaks the words is only there to be seen.
 *   * Dreadlord's Guile sends seven images on Normal, eleven above it. Nobody waits longer than that for him.
 *   * The Cloud of Hypnosis puts everybody to sleep once, for four seconds at most.
 *   * The Stinging Swarm flies beside its victim instead of riding on it, bites every two seconds and is gone after
 *     twelve. It comes after the Legacy.
 *   * Dark Blast and Dark Obliteration hit whoever stands in the strip when the cast ends.
 *   * Left out: the Christmas hat, and the aura of the artifact's hidden look.
 *
 * What a bot has to do: leave the strip when the floor shows it, stay out of the clouds, kill the swarm on a friend.
 */

#include "Containers.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "black_rook_hold_dc.h"

using namespace BlackRookHold;
using namespace DCLegionFight;

namespace
{
enum KurtalosTexts
{
    // Kur'talos
    SAY_KURTALOS_AGGRO              = 0,
    SAY_KURTALOS_SHEAR              = 1,
    SAY_KURTALOS_YIELDS             = 2,
    SAY_KURTALOS_DIES               = 3,

    // Latosius
    SAY_LATOSIUS_BLAST              = 0,
    SAY_LATOSIUS_AGGRO              = 1,
    SAY_LATOSIUS_ENOUGH             = 2,
    SAY_LATOSIUS_HUSK               = 3,

    // Dantalionax
    SAY_DANTALIONAX_NOW_YOU         = 0,
    SAY_DANTALIONAX_GUILE           = 1,
    SAY_DANTALIONAX_CLOUD           = 2,
    SAY_DANTALIONAX_SWARM           = 3,
    SAY_DANTALIONAX_MOCKS           = 4,
    SAY_DANTALIONAX_DIES            = 5,

    // Soul of Ravencrest
    SAY_SOUL_HEROES                 = 0,
    SAY_SOUL_LEGACY                 = 1,
    SAY_SOUL_FAREWELL               = 2,
    SAY_SOUL_THANKS                 = 3
};

enum KurtalosSpells
{
    // Kur'talos
    SPELL_UNERRING_SHEAR            = 198635,
    SPELL_WHIRLING_BLADE            = 198641,
    SPELL_WHIRLING_BLADE_LOOK       = 198782,
    SPELL_WHIRLING_BLADE_HIT        = 198781,
    SPELL_GHOST_VISUAL              = 199243,
    SPELL_LEGACY_OF_THE_RAVENCREST  = 199368,

    // Latosius
    SPELL_SHADOW_BOLT               = 198833,
    SPELL_DARK_BLAST                = 198820,
    SPELL_DARK_MARK                 = 241672,       // the strip on the floor
    SPELL_SAP_SOUL                  = 198961,

    // Dantalionax
    SPELL_TRANSFORM                 = 199064,
    SPELL_SHADOW_BOLT_VOLLEY        = 202019,
    SPELL_CLOUD_OF_HYPNOSIS         = 199143,
    SPELL_CLOUD_OF_HYPNOSIS_LOOK    = 199092,
    SPELL_CLOUD_OF_HYPNOSIS_SLEEP   = 199097,
    SPELL_DREADLORDS_GUILE          = 199193,
    SPELL_DARK_OBLITERATION         = 199567,
    SPELL_STINGING_SWARM            = 201733,
    SPELL_ITCHY                     = 199168
};

uint32 const DisplayInvisible = 11686;
uint32 const POINT_BLADE = 1;
float const StripLength = 100.0f;
float const StripHalfWidth = 6.0f;
float const CloudRadius = 3.0f;
Seconds const LegacyTime = 24s;

Position const KurtalosPos = { 3191.72f, 7423.69f, 270.46f, 0.57f };

// Round the hall, a step above its floor.
Position const perches[] =
{
    { 3169.09f, 7432.38f, 271.60f, 5.42f },
    { 3165.53f, 7421.75f, 271.60f, 5.85f },
    { 3158.29f, 7414.00f, 271.60f, 0.00f },
    { 3164.16f, 7395.63f, 271.60f, 0.62f },
    { 3173.76f, 7387.44f, 271.60f, 1.08f },
    { 3184.47f, 7383.66f, 271.60f, 1.49f },
    { 3200.61f, 7390.41f, 271.60f, 2.14f },
    { 3205.70f, 7400.89f, 271.60f, 2.61f },
    { 3210.50f, 7409.22f, 271.60f, 3.02f },
    { 3204.84f, 7427.28f, 271.60f, 3.84f },
    { 3195.91f, 7430.39f, 271.60f, 4.24f },
    { 3186.87f, 7436.26f, 271.60f, 4.70f }
};
}

struct boss_latosius_dc : public BossAI
{
    boss_latosius_dc(Creature* creature) : BossAI(creature, DATA_KURTALOS) { }

    void Reset() override
    {
        _Reset();
        _scene.CancelAll();
        TakeOffMask(false);
        _steppedIn = false;
        _kurtalosPlaced = false;
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        ClearTraces();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_KURTALOS_YIELDS && me->IsEngaged())
            StepIn();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        SayIfText(me, SAY_LATOSIUS_AGGRO);
        if (Creature* kurtalos = ObjectAccessor::GetCreature(*me, _kurtalos))
            DoZoneInCombat(kurtalos);
    }

    void ScheduleTasks() override
    {
        ScheduleTimedEvent(1s, [this]
        {
            Position const& perch = Acore::Containers::SelectRandomContainerElement(perches);
            me->NearTeleportTo(perch.GetPositionX(), perch.GetPositionY(), perch.GetPositionZ(),
                perch.GetOrientation());
        }, 18s);
        ScheduleTimedEvent(2s, [this] { DoCastAOE(SPELL_SHADOW_BOLT); }, 3s);
        ScheduleTimedEvent(10s, [this]
        {
            Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true);
            if (!target)
                return;

            SayIfText(me, SAY_LATOSIUS_BLAST);
            FaceNow(me, target);
            DoCastSelf(SPELL_DARK_MARK, true);
            DoCastAOE(SPELL_DARK_BLAST);
        }, 18s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        BossAI::OnSpellCast(spell);
        if (spell->Id == SPELL_DARK_BLAST)
            me->RemoveAurasDueToSpell(SPELL_DARK_MARK);
        else if (spell->Id == SPELL_DREADLORDS_GUILE)
            Hide();
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_CLOUD_OF_HYPNOSIS)
            me->SummonCreature(NPC_CLOUD_OF_HYPNOSIS, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 45000);
        else if (spell->Id == SPELL_STINGING_SWARM)
        {
            if (Creature* swarm = me->SummonCreature(NPC_STINGING_SWARM, target->GetNearPosition(2.0f, float(M_PI)),
                TEMPSUMMON_TIMED_DESPAWN, 12500))
                if (swarm->IsAIEnabled)
                    swarm->AI()->SetGUID(target->GetGUID());
        }
    }

    void JustSummoned(Creature* summon) override
    {
        BossAI::JustSummoned(summon);
        if (summon->GetEntry() == NPC_KURTALOS)
            _kurtalos = summon->GetGUID();
        else if (summon->GetEntry() == NPC_STINGING_SWARM)
            DoZoneInCombat(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_KURTALOS && me->IsEngaged() && !_steppedIn)
            StepIn();
    }

    void JustDied(Unit* /*killer*/) override
    {
        SayIfText(me, SAY_DANTALIONAX_DIES);
        _scene.CancelAll();

        // The soul stays for its last words when the other summons go.
        Creature* soul = ObjectAccessor::GetCreature(*me, _soul);
        if (soul)
            summons.Despawn(soul);
        _JustDied();
        ClearTraces();
        SendAction(soul, ACTION_FAREWELL);
    }

    // Nobody can hurt Latosius; only Dantalionax.
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*schoolMask*/) override
    {
        if (!_unmasked)
            damage = 0;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_kurtalosPlaced && !me->IsInEvadeMode())
        {
            _kurtalosPlaced = true;
            me->SummonCreature(NPC_KURTALOS, KurtalosPos);
        }

        if (me->IsEngaged())
        {
            if (!CheckInRoom())
                return;

            _scene.Update(diff);
        }

        BossAI::UpdateAI(diff);
    }

private:
    // ---- between the two halves ----
    void StepIn()
    {
        if (_steppedIn)
            return;

        _steppedIn = true;
        scheduler.CancelAll();
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_DARK_MARK);

        Creature* kurtalos = ObjectAccessor::GetCreature(*me, _kurtalos);
        Position place = KurtalosCenter;
        if (kurtalos)
            place = kurtalos->GetNearPosition(5.0f, 0.0f);
        me->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
            kurtalos ? place.GetAngle(kurtalos) : me->GetOrientation());
        SayIfText(me, SAY_LATOSIUS_ENOUGH);

        _scene.Schedule(2s, [this](TaskContext /*context*/)
        {
            SayIfText(me, SAY_LATOSIUS_HUSK);
            if (Creature* victim = ObjectAccessor::GetCreature(*me, _kurtalos))
                if (victim->IsAlive())
                    DoCast(victim, SPELL_SAP_SOUL);
        }).Schedule(6s, [this](TaskContext /*context*/)
        {
            SayIfText(ObjectAccessor::GetCreature(*me, _kurtalos), SAY_KURTALOS_DIES);
        }).Schedule(10s, [this](TaskContext /*context*/) { TakeOffMask(true); });
    }

    void TakeOffMask(bool apply)
    {
        if (_unmasked == apply)
            return;

        _unmasked = apply;
        me->UpdateEntry(apply ? NPC_DANTALIONAX : NPC_LATOSIUS);
        me->SetFullHealth();
        me->ResetPlayerDamageReq();
        if (!apply)
        {
            me->RemoveAurasDueToSpell(SPELL_TRANSFORM);
            me->RemoveAurasDueToSpell(SPELL_DREADLORDS_GUILE);
            return;
        }

        me->InterruptNonMeleeSpells(false);
        if (Creature* kurtalos = ObjectAccessor::GetCreature(*me, _kurtalos))
        {
            if (Creature* soul = me->SummonCreature(NPC_SOUL_OF_RAVENCREST, kurtalos->GetPosition()))
                _soul = soul->GetGUID();
            if (kurtalos->IsAlive())
                kurtalos->KillSelf();
        }

        DoCastSelf(SPELL_TRANSFORM, true);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetCombatMovement(true);
        SayIfText(me, SAY_DANTALIONAX_NOW_YOU);
        DoZoneInCombat();

        ScheduleTimedEvent(14500ms, [this] { DoCastVictim(SPELL_SHADOW_BOLT_VOLLEY); }, 8500ms);
        ScheduleTimedEvent(26s, [this]
        {
            SayIfText(me, SAY_DANTALIONAX_CLOUD);
            DoCastRandomTarget(SPELL_CLOUD_OF_HYPNOSIS, 0, 50.0f);
        }, 32s);
        if (IsHeroic())
            ScheduleTimedEvent(30s, [this]
            {
                SayIfText(me, SAY_DANTALIONAX_SWARM);
                DoCastRandomTarget(SPELL_STINGING_SWARM, 0, 90.0f);
            }, 17s);
        ScheduleTimedEvent(35s, [this]
        {
            SayIfText(me, SAY_DANTALIONAX_GUILE);
            DoCastSelf(SPELL_DREADLORDS_GUILE);
        }, 60s);

        _scene.Schedule(5s, [this](TaskContext /*context*/) { SayIfText(me, SAY_DANTALIONAX_MOCKS); });
        _scene.Schedule(LegacyTime, [this](TaskContext context)
        {
            for (Player* player : LivingPlayers(me->GetMap()))
                if (!player->HasAura(SPELL_LEGACY_OF_THE_RAVENCREST))
                    if (me->AddAura(SPELL_LEGACY_OF_THE_RAVENCREST, player))
                        player->SetFullHealth();
            context.Repeat(3s);
        });
    }

    // ---- Dreadlord's Guile: he is gone, his images cast one after the other ----
    void Hide()
    {
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetDisplayId(DisplayInvisible);

        uint32 const images = IsHeroic() ? 11 : 7;
        uint32 const first = urand(0, std::size(perches) - 1);
        for (uint32 i = 0; i < images; ++i)
        {
            uint32 const place = (first + i * 5) % std::size(perches);
            _scene.Schedule(500ms + 1600ms * i, [this, place](TaskContext /*context*/)
            {
                me->SummonCreature(NPC_IMAGE_OF_LATOSIUS, perches[place], TEMPSUMMON_TIMED_DESPAWN, 4000);
            });
        }

        // His other abilities wait until he is back.
        scheduler.DelayAll(3500ms + 1600ms * images);
        _scene.Schedule(3500ms + 1600ms * images, [this](TaskContext /*context*/)
        {
            me->RemoveAurasDueToSpell(SPELL_DREADLORDS_GUILE);
            me->SetDisplayId(me->GetNativeDisplayId());
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
            me->SetReactState(REACT_AGGRESSIVE);
        });
    }

    void ClearTraces()
    {
        RemoveAurasFromPlayers(instance, { SPELL_UNERRING_SHEAR, SPELL_LEGACY_OF_THE_RAVENCREST, SPELL_STINGING_SWARM,
            SPELL_CLOUD_OF_HYPNOSIS_SLEEP });
    }

    TaskScheduler _scene;                           // runs beside his casts
    ObjectGuid _kurtalos;
    ObjectGuid _soul;
    bool _kurtalosPlaced = false;
    bool _steppedIn = false;
    bool _unmasked = false;
};

// The first half. He yields at a fifth of his health.
struct npc_brh_kurtalos : public ScriptedAI
{
    npc_brh_kurtalos(Creature* creature) : ScriptedAI(creature), _blades(creature) { }

    void Reset() override
    {
        scheduler.CancelAll();
        _blades.DespawnAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        SayIfText(me, SAY_KURTALOS_AGGRO);
        if (Creature* latosius = Latosius())
            if (!latosius->IsEngaged() && latosius->IsAIEnabled)
                latosius->AI()->DoZoneInCombat();

        scheduler.Schedule(6s, [this](TaskContext context)
        {
            if (roll_chance_i(50))
                SayIfText(me, SAY_KURTALOS_SHEAR);
            DoCastVictim(SPELL_UNERRING_SHEAR);
            context.Repeat(13s);
        }).Schedule(10s, [this](TaskContext context)
        {
            DoCastRandomTarget(SPELL_WHIRLING_BLADE, 0, 40.0f);
            context.Repeat(10s);
        });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_yielded)
            return;

        ScriptedAI::EnterEvadeMode(why);
        if (Creature* latosius = Latosius())
            if (latosius->IsEngaged() && latosius->IsAIEnabled && !latosius->IsInEvadeMode())
                latosius->AI()->EnterEvadeMode(why);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_WHIRLING_BLADE || target == me)
            return;

        Creature* blade = me->SummonCreature(NPC_FLYING_BLADE, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 30000);
        if (!blade || !blade->IsAIEnabled)
            return;

        blade->AI()->SetData(BLADE_LOOK, SPELL_WHIRLING_BLADE_LOOK);
        blade->AI()->SetData(BLADE_HIT, SPELL_WHIRLING_BLADE_HIT);
        blade->AI()->SetData(BLADE_RETURNS, 1);
        blade->GetMotionMaster()->MovePoint(POINT_BLADE, target->GetPosition(), FORCED_MOVEMENT_NONE, 14.0f, false);
    }

    void JustSummoned(Creature* summon) override
    {
        _blades.Summon(summon);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*schoolMask*/) override
    {
        if (attacker == me)
            return;

        if (_yielded)
            damage = 0;
        else if (me->HealthBelowPctDamaged(20, damage))
        {
            damage = 0;
            Surrender();
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        _blades.DespawnAll();
    }

    void UpdateAI(uint32 diff) override
    {
        if (_yielded || !UpdateVictim())
            return;

        scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }

private:
    Creature* Latosius()
    {
        InstanceScript* instance = me->GetInstanceScript();
        return instance ? instance->GetCreature(DATA_KURTALOS) : nullptr;
    }

    void Surrender()
    {
        _yielded = true;
        scheduler.CancelAll();
        _blades.DespawnAll();
        // Out of the damage of this very moment: the threat list is being walked.
        me->m_Events.AddEventAtOffset([this]
        {
            me->InterruptNonMeleeSpells(false);
            me->GetMotionMaster()->Clear();
            me->StopMoving();
            SetOutOfReach(me, true);
            SayIfText(me, SAY_KURTALOS_YIELDS);
            SendAction(Latosius(), ACTION_KURTALOS_YIELDS);
        }, 1ms);
    }

    SummonList _blades;
    bool _yielded = false;
};

// Speaks for Kur'talos when his body is dead. What it gives is given by the boss's own clock.
struct npc_brh_soul_of_ravencrest : public ScriptedAI
{
    npc_brh_soul_of_ravencrest(Creature* creature) : ScriptedAI(creature)
    {
        SetOutOfReach(me, true);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_GHOST_VISUAL, true);
        SayIfText(me, SAY_SOUL_HEROES, nullptr, 2s);
        SayIfText(me, SAY_SOUL_LEGACY, nullptr, LegacyTime - 1s);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_FAREWELL)
            return;

        SayIfText(me, SAY_SOUL_FAREWELL, nullptr, 3s);
        SayIfText(me, SAY_SOUL_THANKS, nullptr, 9s);
        me->DespawnOrUnsummon(16s);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

struct npc_brh_image_of_latosius : public ScriptedAI
{
    npc_brh_image_of_latosius(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_DARK_MARK, true);
        scheduler.Schedule(200ms, [this](TaskContext /*context*/) { DoCastAOE(SPELL_DARK_OBLITERATION); });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// Everybody falls asleep in it once.
struct npc_brh_cloud_of_hypnosis : public ScriptedAI
{
    npc_brh_cloud_of_hypnosis(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_CLOUD_OF_HYPNOSIS_LOOK, true);
        scheduler.Schedule(1500ms, [this](TaskContext context)
        {
            for (Player* player : LivingPlayersNear(me, CloudRadius + 0.5f))
                if (_slept.insert(player->GetGUID()).second)
                    DoCast(player, SPELL_CLOUD_OF_HYPNOSIS_SLEEP, true);
            context.Repeat(500ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    GuidSet _slept;
};

// Keeps beside its victim. Killing it ends the bites.
struct npc_brh_stinging_swarm : public ScriptedAI
{
    npc_brh_stinging_swarm(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _victim = guid;
        scheduler.Schedule(500ms, [this](TaskContext context)
        {
            Player* victim = ObjectAccessor::GetPlayer(*me, _victim);
            if (!victim || !victim->IsAlive() || !victim->HasAura(SPELL_STINGING_SWARM))
            {
                me->DespawnOrUnsummon(100ms);
                return;
            }

            if (me->GetExactDist2d(victim) > 4.0f)
                me->GetMotionMaster()->MoveFollow(victim, 1.0f, float(M_PI));
            context.Repeat(500ms);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Player* victim = ObjectAccessor::GetPlayer(*me, _victim))
            victim->RemoveAurasDueToSpell(SPELL_STINGING_SWARM);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    ObjectGuid _victim;
};

// 198820 - Dark Blast, 199567 - Dark Obliteration: a strip twelve yards wide before the caster.
class spell_brh_dark_strip : public SpellScript
{
    PrepareSpellScript(spell_brh_dark_strip);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        std::vector<Player*> const players = PlayersAhead(GetCaster(), StripLength, StripHalfWidth);
        targets.remove_if([&players](WorldObject* target)
        {
            return std::find(players.begin(), players.end(), target->ToPlayer()) == players.end();
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_brh_dark_strip::FilterTargets, EFFECT_ALL,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 201733 - Stinging Swarm: a bite may stun for half a second.
class spell_brh_stinging_swarm : public AuraScript
{
    PrepareAuraScript(spell_brh_stinging_swarm);

    void Tick(AuraEffect const* /*aurEff*/)
    {
        if (roll_chance_i(30))
            GetTarget()->CastSpell(GetTarget(), SPELL_ITCHY, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_brh_stinging_swarm::Tick, EFFECT_1, SPELL_AURA_PERIODIC_DAMAGE);
    }
};

void AddSC_boss_kurtalos_ravencrest_dc()
{
    RegisterBRHCreatureAI(boss_latosius_dc);
    RegisterBRHCreatureAI(npc_brh_kurtalos);
    RegisterBRHCreatureAI(npc_brh_soul_of_ravencrest);
    RegisterBRHCreatureAI(npc_brh_image_of_latosius);
    RegisterBRHCreatureAI(npc_brh_cloud_of_hypnosis);
    RegisterBRHCreatureAI(npc_brh_stinging_swarm);
    RegisterSpellScript(spell_brh_dark_strip);
    RegisterSpellScript(spell_brh_stinging_swarm);
}
