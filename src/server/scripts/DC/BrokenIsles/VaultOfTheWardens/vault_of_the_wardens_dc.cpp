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
 * Vault of the Wardens (map 1493): what stands on the way, Elune's Light, the lesser area helpers.
 *
 * The timers come from the SmartAI of the Legion world databases, Elune's Light from LegionCore 7.3.5
 * (src/server/scripts/Legion/VaultoftheWardens/boss_cordana.cpp, GPL-2.0-or-later). The rest is DC's own work.
 *
 *   npc_votw_glayvianna                creature 98177
 *   npc_votw_glaive                    creature 5900001
 *   npc_votw_fel_seed                  creature 5900002
 *   npc_votw_veiled                    creature 97677, 97678, 100364
 *   npc_votw_razors                    creature 5900004
 *   npc_votw_foul_mother               creature 98533
 *   npc_votw_shadow_hunter             creature 98926
 *   npc_votw_fel_infused_fury          creature 99956
 *   npc_votw_immoliant_fury            creature 96584
 *   npc_votw_nightmare                 creature 5900003
 *   npc_votw_sentry                    creature 100525, 120300
 *   npc_votw_elunes_light              creature 103342
 *   spell_votw_nightmares              spell 193069, 191639
 *   spell_votw_deafening_screech       spell 191743
 *
 * DC deltas vs the live game:
 *   * Veiled enemies can be seen as shadows. They take a quarter of the damage until Elune's Light is within 15 yards
 *     or three seconds of the fight are over.
 *   * Nobody has to click for the light. In a group of bots it goes to one of them after a few seconds; with people in
 *     the group a bot takes it only in Cordana's fight, when it has lain there for a while.
 *   * The gaze of the Fel-Infused Fury strikes a bot no more than twice, because bots do not walk out of it.
 *
 * What a bot has to do: fight, and step out of webs and clouds.
 */

#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "vault_of_the_wardens_dc.h"
#include <map>
#include <set>

using namespace VaultOfTheWardens;
using namespace DCLegionFight;

namespace
{
enum WaySpells
{
    // Glayvianna Soulrender
    SPELL_DEMON_HUNTER_WINGS        = 200888,
    SPELL_INFUSION                  = 204879,
    SPELL_DOUBLE_STRIKE             = 193607,
    SPELL_GLAIVE_FAR                = 193559,
    SPELL_GLAIVE_NEAR               = 193578,
    SPELL_GLAIVE_BLEED              = 193565,
    SPELL_GLAYVIANNA_METAMORPHOSIS  = 193502,
    SPELL_GLAYVIANNA_IMMOLATION     = 193609,
    SPELL_FEL_SEED_MISSILE          = 193613,
    SPELL_FEL_SEED                  = 193612,
    SPELL_FEL_DETONATION            = 193610,

    // Veiled in shadow
    SPELL_BARBED_WEB                = 193953,
    SPELL_RAZORS                    = 193973,
    SPELL_RAZORS_AREA               = 193968,
    SPELL_RAZORS_HIT                = 193969,
    SPELL_SPIRIT_THROW              = 214988,
    SPELL_SPIRIT_TURN_KICK          = 189469,

    // Foul Mother
    SPELL_IMP_MOTHER                = 194806,
    SPELL_FOUL_STENCH               = 210202,
    SPELL_GRAVITY                   = 194074,
    SPELL_A_MOTHERS_LOVE            = 194064,
    SPELL_A_MOTHERS_LOVE_AREA       = 194070,
    SPELL_IMP_MORTAR                = 194035,
    SPELL_IMP_MORTAR_MISSILE        = 194036,

    // Shadow Hunter
    SPELL_HUNTER_CHARGE             = 194591,
    SPELL_HUNTER_CHARGE_HIT         = 194592,
    SPELL_VITAL_STRIKE              = 194588,
    SPELL_HUNTER_METAMORPHOSIS      = 194611,

    // Fel-Infused Fury
    SPELL_FEL_GAZE                  = 196796,
    SPELL_FEL_GAZE_HIT              = 196797,
    SPELL_FURY_METAMORPHOSIS        = 196787,

    // Immoliant Fury
    SPELL_FURY_CHARGE               = 191531,
    SPELL_FURY_SMASH                = 191534,
    SPELL_FURY_CLEAVE               = 191538,

    // Felsworn Infester
    SPELL_NIGHTMARES_AREA           = 191641,
    SPELL_NIGHTMARES_HIT            = 191642
};

enum WayMisc
{
    DATA_WAY                        = 1,            // SetData of a glaive: how many yards it flies
    POINT_LANDED                    = 1
};

float const GlaiveSpeed = 15.0f;
float const GlaiveRadius = 2.0f;
float const NightmareSpeed = 5.0f;
float const NightmareWay = 30.0f;
float const NightmareRadius = 1.2f;
float const SeedRadius = 3.0f;
float const RazorsRadius = 4.0f;
float const StenchRadius = 4.0f;

Position const TirathonLedge = { 4324.0f, -451.0f, 280.0f, 0.0f };

// An AI whose clock stands still while the creature casts.
struct WayAI : public ScriptedAI
{
    WayAI(Creature* creature) : ScriptedAI(creature)
    {
        scheduler.SetValidator([this] { return !me->HasUnitState(UNIT_STATE_CASTING | UNIT_STATE_STUNNED); });
    }

    // Timers and what else begins with a fight.
    virtual void Begin() { }

    void Reset() override
    {
        scheduler.CancelAll();
        _changed = false;
    }

    void JustEngagedWith(Unit* /*who*/) override { Begin(); }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        DoMeleeAttackIfReady();
    }

protected:
    // True once in a fight: when health has sunk to this.
    bool HasFallenTo(uint8 percent)
    {
        if (_changed || !HealthBelowPct(percent))
            return false;

        _changed = true;
        return true;
    }

    bool _changed = false;
};
}

// ---- Glayvianna Soulrender -----------------------------------------------------------------------------------------
struct npc_votw_glayvianna : public WayAI
{
    npc_votw_glayvianna(Creature* creature) : WayAI(creature), _summons(creature)
    {
        _idle.Schedule(1s, [this](TaskContext context)
        {
            if (LivingPlayersNear(me, 75.0f).empty())
                context.Repeat(1s);
            else
                SayInHall(DATA_TIRATHON, SAY_TIRATHON_POOL);
        });
    }

    void Reset() override
    {
        WayAI::Reset();
        _summons.DespawnAll();
        _burning = false;
        me->RemoveAurasDueToSpell(SPELL_GLAYVIANNA_METAMORPHOSIS);
        me->RemoveAurasDueToSpell(SPELL_GLAYVIANNA_IMMOLATION);
        DoCastSelf(SPELL_DEMON_HUNTER_WINGS, true);
        DoCastSelf(SPELL_DUAL_WIELD, true);
        if (me->GetExactDist2d(&me->GetHomePosition()) < 3.0f)
            DoCastSelf(SPELL_INFUSION, true);
    }

    void JustReachedHome() override
    {
        DoCastSelf(SPELL_INFUSION, true);
    }

    void Begin() override
    {
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_INFUSION);
        ScheduleTimedEvent(5s, [this] { DoCastVictim(SPELL_DOUBLE_STRIKE); }, 12s);
        ScheduleTimedEvent(8s, [this] { ThrowGlaives(); }, 14s);
    }

    void JustSummoned(Creature* summon) override { _summons.Summon(summon); }
    void SummonedCreatureDespawn(Creature* summon) override { _summons.Despawn(summon); }

    void JustDied(Unit* /*killer*/) override
    {
        _summons.DespawnAll();
        SayInHall(DATA_TIRATHON, SAY_TIRATHON_SACRIFICE);
    }

    void UpdateAI(uint32 diff) override
    {
        _idle.Update(diff);
        if (me->IsEngaged() && !me->HasUnitState(UNIT_STATE_CASTING))
        {
            if (HasFallenTo(60))
            {
                DoCastSelf(SPELL_GLAYVIANNA_METAMORPHOSIS);
                SayInHall(DATA_DRELANIM, SAY_DRELANIM_NO_CRIME);
            }
            else if (!_burning && HealthBelowPct(50))
            {
                _burning = true;
                DoCastSelf(SPELL_GLAYVIANNA_IMMOLATION, true);
                ScheduleTimedEvent(2s, [this] { SowSeeds(); }, 12s);
            }
        }

        WayAI::UpdateAI(diff);
    }

private:
    void ThrowGlaives()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true);
        if (!target)
            return;

        FaceNow(me, target);
        ThrowGlaive(0.0f, SPELL_GLAIVE_FAR, 50);
        ThrowGlaive(roll_chance_i(50) ? 0.5f : -0.5f, SPELL_GLAIVE_NEAR, 28);
    }

    void ThrowGlaive(float aside, uint32 look, uint32 yards)
    {
        Position place = me->GetPosition();
        place.SetOrientation(Position::NormalizeOrientation(me->GetOrientation() + aside));
        if (Creature* glaive = me->SummonCreature(NPC_AREA_GLAIVE, place, TEMPSUMMON_TIMED_DESPAWN, 8000))
        {
            glaive->CastSpell(glaive, look, true);
            glaive->AI()->SetData(DATA_WAY, yards);
        }
    }

    void SowSeeds()
    {
        std::vector<Player*> players = LivingPlayersNear(me, 40.0f);
        Acore::Containers::RandomResize(players, 3);
        for (Player* player : players)
        {
            Position const place = player->GetPosition();
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_FEL_SEED_MISSILE,
                true);
            scheduler.Schedule(2s, [this, place](TaskContext /*context*/)
            {
                me->SummonCreature(NPC_AREA_FEL_SEED, place, TEMPSUMMON_TIMED_DESPAWN, 35000);
            });
        }
    }

    // Tirathon and Drelanim talk with each other in the hall behind her door.
    void SayInHall(uint32 speaker, uint8 group)
    {
        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || instance->GetBossState(DATA_TIRATHON) != NOT_STARTED)
            return;

        me->GetMap()->LoadGrid(TirathonLedge.GetPositionX(), TirathonLedge.GetPositionY());
        SayIfText(instance->GetCreature(speaker), group);
    }

    SummonList _summons;
    TaskScheduler _idle;                            // runs without a fight
    bool _burning = false;
};

struct npc_votw_glaive : public FlyingAreaAI
{
    npc_votw_glaive(Creature* creature) : FlyingAreaAI(creature, GlaiveRadius, GlaiveSpeed) { }

    void IsSummonedBy(WorldObject* summoner) override { _owner = summoner->GetGUID(); }

    void SetData(uint32 type, uint32 yards) override
    {
        if (type == DATA_WAY)
            Fly(Ahead(float(yards), me->GetOrientation()));
    }

    void OnEnter(Player* player) override
    {
        if (Creature* owner = ObjectAccessor::GetCreature(*me, _owner))
            owner->CastSpell(player, SPELL_GLAIVE_BLEED, true);
    }

    void OnArrived() override { me->DespawnOrUnsummon(); }

private:
    ObjectGuid _owner;
};

struct npc_votw_fel_seed : public AreaHelperAI
{
    npc_votw_fel_seed(Creature* creature) : AreaHelperAI(creature, SeedRadius)
    {
        scheduler.Schedule(30s, [this](TaskContext /*context*/) { Detonate(); });
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _owner = summoner->GetGUID();
        DoCastSelf(SPELL_FEL_SEED, true);
    }

    void OnEnter(Player* /*player*/) override { Detonate(); }

private:
    void Detonate()
    {
        if (_gone)
            return;

        _gone = true;
        if (Creature* owner = ObjectAccessor::GetCreature(*me, _owner))
            owner->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), SPELL_FEL_DETONATION, true);
        me->DespawnOrUnsummon(100ms);
    }

    ObjectGuid _owner;
    bool _gone = false;
};

// ---- veiled in shadow: spiderlings, broodmothers, Spirits of Vengeance ---------------------------------------------
struct npc_votw_veiled : public WayAI
{
    npc_votw_veiled(Creature* creature) : WayAI(creature) { }

    void Reset() override
    {
        WayAI::Reset();
        _look.CancelAll();
        _veiled = true;
        me->RemoveAurasDueToSpell(SPELL_REVEALED);
        me->AddAura(SPELL_VEILED_IN_SHADOW, me);
    }

    void Begin() override
    {
        _look.Schedule(500ms, [this](TaskContext context)
        {
            bool const lit = IsLightNear(me);
            if (!lit && context.GetRepeatCounter() < 5)
            {
                context.Repeat(500ms);
                return;
            }

            _veiled = false;
            me->RemoveAurasDueToSpell(SPELL_VEILED_IN_SHADOW);
            if (lit)
                me->AddAura(SPELL_REVEALED, me);
        });

        switch (me->GetEntry())
        {
            case NPC_ARANASI_BROODMOTHER:
                ScheduleTimedEvent(5s, [this] { ThrowRazors(); }, 11s);
                break;
            case NPC_SPIRIT_OF_VENGEANCE:
                ScheduleTimedEvent(3s, [this]
                {
                    if (!me->IsWithinMeleeRange(me->GetVictim()))
                        DoCastVictim(SPELL_SPIRIT_THROW);
                }, 4s);
                ScheduleTimedEvent(6s, [this] { DoCastVictim(SPELL_SPIRIT_TURN_KICK); }, 13s);
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_RAZORS)
            return;

        Position const place = _razors;
        scheduler.Schedule(2s, [this, place](TaskContext /*context*/)
        {
            me->SummonCreature(NPC_AREA_RAZORS, place, TEMPSUMMON_TIMED_DESPAWN, 15000);
        });
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        if (_veiled)
            damage /= 4;

        WayAI::DamageTaken(attacker, damage, type, school);
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsEngaged())
        {
            _look.Update(diff);
            if (me->GetEntry() == NPC_BARBED_SPIDERLING && HasFallenTo(60))
                DoCastSelf(SPELL_BARBED_WEB, true);
        }

        WayAI::UpdateAI(diff);
    }

private:
    void ThrowRazors()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true);
        if (!target)
            return;

        _razors = target->GetPosition();
        me->CastSpell(_razors.GetPositionX(), _razors.GetPositionY(), _razors.GetPositionZ(), SPELL_RAZORS, false);
    }

    TaskScheduler _look;
    Position _razors;
    bool _veiled = true;
};

struct npc_votw_razors : public AreaHelperAI
{
    npc_votw_razors(Creature* creature) : AreaHelperAI(creature, RazorsRadius) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _owner = summoner->GetGUID();
        DoCastSelf(SPELL_RAZORS_AREA, true);
    }

    void OnEnter(Player* player) override
    {
        Creature* owner = ObjectAccessor::GetCreature(*me, _owner);
        if (owner && owner->IsAlive() && _caught.insert(player->GetGUID()).second)
            owner->CastSpell(player, SPELL_RAZORS_HIT, true);
    }

private:
    ObjectGuid _owner;
    std::set<ObjectGuid> _caught;                   // nobody twice
};

// ---- Foul Mother ---------------------------------------------------------------------------------------------------
struct npc_votw_foul_mother : public WayAI
{
    npc_votw_foul_mother(Creature* creature) : WayAI(creature), _summons(creature) { }

    void Reset() override
    {
        WayAI::Reset();
        _beside.CancelAll();
        _summons.DespawnAll();
        ClearTraces();
        me->AddAura(SPELL_IMP_MOTHER, me);
    }

    // She is far too heavy to walk.
    void AttackStart(Unit* target) override { AttackStartNoMove(target); }

    void Begin() override
    {
        ScheduleTimedEvent(5s, [this] { DoCastAOE(SPELL_IMP_MORTAR); }, 9s);
        ScheduleTimedEvent(8s, [this] { DoCastAOE(SPELL_GRAVITY); }, 25s);
        ScheduleTimedEvent(14s, [this] { DoCastAOE(SPELL_A_MOTHERS_LOVE); }, 21s);
        _beside.Schedule(6s, [this](TaskContext context)
        {
            BearImps();
            context.Repeat(10s);
        });
        _beside.Schedule(1s, [this](TaskContext context)
        {
            Stink();
            context.Repeat(1s);
        });
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        switch (spell->Id)
        {
            case SPELL_GRAVITY:
                PullIn(target);
                break;
            case SPELL_A_MOTHERS_LOVE:
                me->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                    SPELL_A_MOTHERS_LOVE_AREA, true);
                break;
            case SPELL_IMP_MORTAR:
                for (uint8 shot = 0; shot < 3; ++shot)
                {
                    Position const place = target->GetNearPosition(frand(0.0f, 5.0f), frand(0.0f, 2.0f * float(M_PI)));
                    me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                        SPELL_IMP_MORTAR_MISSILE, true);
                }
                break;
            default:
                break;
        }
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
        if (me->IsEngaged())
            DoZoneInCombat(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override { _summons.Despawn(summon); }

    void JustDied(Unit* /*killer*/) override
    {
        ClearTraces();
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsEngaged())
            _beside.Update(diff);

        WayAI::UpdateAI(diff);
    }

private:
    void BearImps()
    {
        if (_summons.size() < 6)
            for (float side : { 1.0f, -1.0f })
                me->SummonCreature(NPC_BLAZING_IMP, me->GetNearPosition(6.0f, side), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                    5000);
    }

    void PullIn(Unit* target)
    {
        // Bots would stay in the stench: they are drawn to its edge.
        float const distance = IsBot(target) ? StenchRadius + 2.5f : StenchRadius - 1.0f;
        if (target->GetExactDist2d(me) <= distance)
            return;

        target->GetMotionMaster()->MoveJump(me->GetNearPosition(distance, me->GetRelativeAngle(target)), 25.0f, 8.0f);
    }

    void Stink()
    {
        for (Player* player : LivingPlayers(me->GetMap()))
        {
            bool const close = player->GetExactDist(me) <= StenchRadius;
            if (close && !player->HasAura(SPELL_FOUL_STENCH))
                me->CastSpell(player, SPELL_FOUL_STENCH, true);
            else if (!close)
                player->RemoveAurasDueToSpell(SPELL_FOUL_STENCH);
        }
    }

    void ClearTraces()
    {
        me->RemoveDynObject(SPELL_A_MOTHERS_LOVE_AREA);
        RemoveAurasFromPlayers(me->GetInstanceScript(), { SPELL_FOUL_STENCH, SPELL_A_MOTHERS_LOVE_AREA });
    }

    SummonList _summons;
    TaskScheduler _beside;                          // runs beside her casts
};

// ---- the demon hunters in the halls --------------------------------------------------------------------------------
struct npc_votw_shadow_hunter : public WayAI
{
    npc_votw_shadow_hunter(Creature* creature) : WayAI(creature) { }

    void Reset() override
    {
        WayAI::Reset();
        me->RemoveAurasDueToSpell(SPELL_HUNTER_METAMORPHOSIS);
        DoCastSelf(SPELL_DUAL_WIELD, true);
    }

    void Begin() override
    {
        scheduler.Schedule(500ms, [this](TaskContext /*context*/)
        {
            Unit* victim = me->GetVictim();
            if (!victim || me->IsWithinMeleeRange(victim))
                return;

            DoCastSelf(SPELL_HUNTER_CHARGE, true);
            me->GetMotionMaster()->MoveJump(victim->GetPosition(), 25.0f, 10.0f, POINT_LANDED);
        });
        ScheduleTimedEvent(7s, [this] { DoCastVictim(SPELL_VITAL_STRIKE); }, 13s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_LANDED && me->IsEngaged())
            me->CastSpell(me, SPELL_HUNTER_CHARGE_HIT, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsEngaged() && HasFallenTo(40))
            DoCastSelf(SPELL_HUNTER_METAMORPHOSIS, true);

        WayAI::UpdateAI(diff);
    }
};

struct npc_votw_fel_infused_fury : public WayAI
{
    npc_votw_fel_infused_fury(Creature* creature) : WayAI(creature) { }

    void Reset() override
    {
        WayAI::Reset();
        _gaze.CancelAll();
        me->SetControlled(false, UNIT_STATE_ROOT);
        me->RemoveAurasDueToSpell(SPELL_FURY_METAMORPHOSIS);
        DoCastSelf(SPELL_DUAL_WIELD, true);
    }

    void Begin() override
    {
        ScheduleTimedEvent(6s, [this]
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                FaceNow(me, target);
            DoCastSelf(SPELL_FEL_GAZE);
        }, 14s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_FEL_GAZE)
            return;

        _hits.clear();
        me->SetControlled(true, UNIT_STATE_ROOT);
        _gaze.Schedule(500ms, [this](TaskContext context)
        {
            if (context.GetRepeatCounter() >= 5 || !me->HasAura(SPELL_FEL_GAZE))
            {
                me->SetControlled(false, UNIT_STATE_ROOT);
                return;
            }

            for (Player* player : PlayersAhead(me, 40.0f, 2.0f))
                if (_hits[player->GetGUID()]++ < 2 || !IsBot(player))
                {
                    me->CastSpell(player, SPELL_FEL_GAZE_HIT, true);
                    player->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), 8.0f, 5.0f);
                }
            context.Repeat(1s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsEngaged())
        {
            _gaze.Update(diff);
            if (!me->HasUnitState(UNIT_STATE_CASTING) && HasFallenTo(40))
                DoCastSelf(SPELL_FURY_METAMORPHOSIS);
        }

        WayAI::UpdateAI(diff);
    }

private:
    TaskScheduler _gaze;                            // runs beside the channel
    std::map<ObjectGuid, uint8> _hits;
};

struct npc_votw_immoliant_fury : public WayAI
{
    npc_votw_immoliant_fury(Creature* creature) : WayAI(creature) { }

    void Begin() override
    {
        DoCastSelf(SPELL_DUAL_WIELD, true);
        ScheduleTimedEvent(4s, [this] { DoCastVictim(SPELL_FURY_CLEAVE); }, 6s);
        ScheduleTimedEvent(8s, [this]
        {
            Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true);
            if (target && !me->IsWithinMeleeRange(target))
                DoCast(target, SPELL_FURY_CHARGE);
        }, 13s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == EVENT_CHARGE && me->IsEngaged())
            DoCastAOE(SPELL_FURY_SMASH, true);
    }
};

// ---- Felsworn Infester: what leaves the victim when the nightmares are over ----------------------------------------
struct npc_votw_nightmare : public FlyingAreaAI
{
    npc_votw_nightmare(Creature* creature) : FlyingAreaAI(creature, NightmareRadius, NightmareSpeed) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _owner = summoner->GetGUID();
        DoCastSelf(SPELL_NIGHTMARES_AREA, true);
        Fly(Ahead(NightmareWay, me->GetOrientation()));
    }

    void OnEnter(Player* player) override
    {
        if (_gone)
            return;

        _gone = true;
        if (Creature* owner = ObjectAccessor::GetCreature(*me, _owner))
            owner->CastSpell(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
                SPELL_NIGHTMARES_HIT, true);
        me->DespawnOrUnsummon(100ms);
    }

    void OnArrived() override { me->DespawnOrUnsummon(); }

private:
    ObjectGuid _owner;
    bool _gone = false;
};

// ---- Elune's Light -------------------------------------------------------------------------------------------------
// A statue with the light in its hands. Two stand on the lowest floor and always have it, four round Cordana get it in
// her fight.
struct npc_votw_sentry : public ScriptedAI
{
    npc_votw_sentry(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        _cordana = me->GetExactDist2d(&CordanaCenter) < 60.0f;
        SetLight(!_cordana);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            LookRound();
            context.Repeat(1s);
        });
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_LIGHT_ON || action == ACTION_LIGHT_OFF)
            SetLight(action == ACTION_LIGHT_ON);
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        Player* player = id == ACTION_CLICKED ? ObjectAccessor::GetPlayer(*me, guid) : nullptr;
        if (player && player->IsAlive() && _lit)
            Give(player);
    }

    void AttackStart(Unit* /*target*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void SetLight(bool lit)
    {
        _lit = lit;
        _seconds = 0;
        if (lit)
        {
            me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
            me->AddAura(SPELL_ELUNES_LIGHT_SENTRY, me);
            me->AddAura(SPELL_ELUNES_LIGHT_SENTRY_2, me);
        }
        else
        {
            me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
            me->RemoveAurasDueToSpell(SPELL_ELUNES_LIGHT_SENTRY);
            me->RemoveAurasDueToSpell(SPELL_ELUNES_LIGHT_SENTRY_2);
        }
    }

    void Give(Player* player)
    {
        GiveLight(player);
        SetLight(false);
    }

    void LookRound()
    {
        ++_seconds;
        if (_cordana)
        {
            InstanceScript* instance = me->GetInstanceScript();
            Creature* boss = instance ? instance->GetCreature(DATA_CORDANA) : nullptr;
            if (_lit && boss && boss->IsEngaged() && _seconds >= (HasPerson(me->GetMap()) ? 20u : 5u))
                if (Player* bot = PickBot(boss))
                    Give(bot);
            return;
        }

        if (!_lit)
        {
            // Back on when it is lost, so that nobody has to go on in the dark.
            if (_seconds >= 5 && !LightCarrier(me->GetMap()))
                SetLight(true);
            return;
        }

        if (HasPerson(me->GetMap()))
            return;

        for (Player* player : LivingPlayersNear(me, 25.0f))
            if (!player->IsInCombat() && !CarriesLight(player))
            {
                Give(player);
                return;
            }
    }

    uint32 _seconds = 0;                            // since it was lit or darkened
    bool _cordana = false;
    bool _lit = false;
};

// The light that lies on the ground when an avatar of shadow has died
struct npc_votw_elunes_light : public ScriptedAI
{
    npc_votw_elunes_light(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        scheduler.Schedule(HasPerson(me->GetMap()) ? 15s : 3s, [this](TaskContext context)
        {
            InstanceScript* instance = me->GetInstanceScript();
            Creature* boss = instance ? instance->GetCreature(DATA_CORDANA) : nullptr;
            if (Player* bot = boss && boss->IsEngaged() ? PickBot(boss) : nullptr)
                Give(bot);
            else
                context.Repeat(1s);
        });
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->AddAura(SPELL_ELUNES_LIGHT_SENTRY, me);
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        Player* player = id == ACTION_CLICKED ? ObjectAccessor::GetPlayer(*me, guid) : nullptr;
        if (player && player->IsAlive())
            Give(player);
    }

    void AttackStart(Unit* /*target*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void Give(Player* player)
    {
        if (_taken)
            return;

        _taken = true;
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        GiveLight(player);
        me->DespawnOrUnsummon(200ms);
    }

    bool _taken = false;
};

// ---- spells --------------------------------------------------------------------------------------------------------
// 193069, 191639 - Nightmares, Infest: they fly off in four directions when nobody has dispelled them
class spell_votw_nightmares : public AuraScript
{
    PrepareAuraScript(spell_votw_nightmares);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* caster = GetCaster();
        if (!caster || !caster->IsAlive() || GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Unit* victim = GetTarget();
        float const turn = frand(0.0f, 0.5f * float(M_PI));
        for (uint8 side = 0; side < 4; ++side)
        {
            // They start beside the victim, who would be struck by all four otherwise.
            float const angle = Position::NormalizeOrientation(turn + 0.5f * float(M_PI) * side);
            caster->SummonCreature(NPC_AREA_NIGHTMARE, victim->GetPositionX() + 3.0f * std::cos(angle),
                victim->GetPositionY() + 3.0f * std::sin(angle), victim->GetPositionZ(), angle,
                TEMPSUMMON_TIMED_DESPAWN, 8000);
        }
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_votw_nightmares::HandleRemove, EFFECT_0, SPELL_AURA_ANY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 191743 - Deafening Screech: a strip ahead of the caster, not a circle
class spell_votw_deafening_screech : public SpellScript
{
    PrepareSpellScript(spell_votw_deafening_screech);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject* target)
        {
            float const x = target->GetPositionX() - caster->GetPositionX();
            float const y = target->GetPositionY() - caster->GetPositionY();
            float const along = x * std::cos(caster->GetOrientation()) + y * std::sin(caster->GetOrientation());
            float const aside = y * std::cos(caster->GetOrientation()) - x * std::sin(caster->GetOrientation());
            return along < 0.0f || std::fabs(aside) > 2.5f;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_votw_deafening_screech::FilterTargets,
            EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

void AddSC_vault_of_the_wardens_dc()
{
    RegisterVOTWCreatureAI(npc_votw_glayvianna);
    RegisterVOTWCreatureAI(npc_votw_glaive);
    RegisterVOTWCreatureAI(npc_votw_fel_seed);
    RegisterVOTWCreatureAI(npc_votw_veiled);
    RegisterVOTWCreatureAI(npc_votw_razors);
    RegisterVOTWCreatureAI(npc_votw_foul_mother);
    RegisterVOTWCreatureAI(npc_votw_shadow_hunter);
    RegisterVOTWCreatureAI(npc_votw_fel_infused_fury);
    RegisterVOTWCreatureAI(npc_votw_immoliant_fury);
    RegisterVOTWCreatureAI(npc_votw_nightmare);
    new npc_votw_clickable<npc_votw_sentry>("npc_votw_sentry");
    new npc_votw_clickable<npc_votw_elunes_light>("npc_votw_elunes_light");
    RegisterSpellScript(spell_votw_nightmares);
    RegisterSpellScript(spell_votw_deafening_screech);
}
