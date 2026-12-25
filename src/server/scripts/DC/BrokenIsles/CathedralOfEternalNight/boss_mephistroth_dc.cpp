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
 * Cathedral of Eternal Night (map 1677): Mephistroth, last boss, on top of the tower.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/CathedralEternalNight/boss_mephistroth.cpp at d107da614).
 *
 *   boss_mephistroth                   116944
 *   npc_cen_shadow_of_mephistroth      117590
 *   npc_cen_shadow_blast               121102 (an invisible helper of this dungeon carries the orb)
 *   npc_cen_illidan_expels             117855
 *   npc_cen_aegis_of_mephistroth       118418
 *   spell_cen_demonic_upheaval         233963
 *   spell_cen_carrion_swarm            233155
 *   spell_cen_shadow_blast             236233
 *
 * What a bot has to do: kill the Shadows of Mephistroth. If it does nothing else, he comes back after a minute at the
 * latest.
 *
 * DC deltas vs LegionCore:
 *   * Illidan needs thirty quiet seconds. A Shadow Blast that reaches him costs four of them, not all; after a minute
 *     he is done in any case.
 *   * The orb of a Shadow Blast is a creature with the look of Legion's AreaTrigger. It hits nobody on its first five
 *     yards, else a playerbot that fights a Shadow in melee would take every one.
 *   * The Aegis goes to the first human who comes near it while Mephistroth is away: 3.3.5 bots do not click, and
 *     nobody has to carry it.
 *   * In the shadows he is only unselectable. LegionCore made him invisible, which takes his whole threat list away
 *     here.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../../Pandaria/pandaria_script_helpers.h"
#include "cathedral_of_eternal_night_dc.h"
#include <array>
#include <cmath>
#include <vector>

namespace CathedralOfEternalNight::Mephistroth
{
enum Texts
{
    SAY_APPEAR                      = 0,
    SAY_AGGRO                       = 1,
    SAY_DEATH                       = 2,
    SAY_SHADOW_FADE                 = 4
};

enum Spells
{
    SPELL_ARRIVES                   = 241817,
    SPELL_DEMONIC_UPHEAVAL          = 233196,   // 233201 and 233963 by spell_cen_hits_with_second_spell
    SPELL_DEMONIC_UPHEAVAL_SPIKE    = 236370,
    SPELL_DARK_SOLITUDE             = 234817,   // 234819 likewise
    SPELL_CARRION_SWARM             = 233155,
    SPELL_CARRION_SWARM_PUDDLE      = 233175,

    // In the shadows
    SPELL_SHADOW_FADE               = 233206,
    SPELL_SHADOW_FADE_RETURN        = 234705,
    SPELL_CREEPING_SHADOWS          = 234370,
    SPELL_CREEPING_SHADOWS_DAMAGE   = 234382,
    SPELL_SHADOW_BLAST              = 236233,
    SPELL_SHADOW_BLAST_AEGIS        = 234413,
    SPELL_SHADOW_BLAST_PLAYER       = 236242,
    SPELL_SHADOW_BLAST_ILLIDAN      = 234018,
    SPELL_AEGIS_OF_AGGRAMAR         = 234083,

    // Illidan
    SPELL_ILLIDAN_ARRIVES           = 239484,
    SPELL_ILLIDAN_LEAVES            = 239485,
    SPELL_EXPEL_SHADOWS             = 234875,
    SPELL_EXPEL_SHADOWS_DONE        = 234217
};

enum Events
{
    EVENT_ENERGY                    = 1,
    EVENT_DEMONIC_UPHEAVAL,
    EVENT_DARK_SOLITUDE,
    EVENT_CARRION_SWARM,

    // In the shadows
    EVENT_EXPEL_SHADOWS,
    EVENT_SHADOW
};

enum Data
{
    DATA_IS_IN_SHADOWS              = 1
};

Position const IllidanPosition = { -542.10f, 2526.12f, 533.94f, 0.0f };

Position const ShadowPositions[] =
{
    { -515.09f, 2511.28f, 533.94f, 2.64f },
    { -530.12f, 2496.94f, 533.94f, 1.95f },
    { -552.74f, 2496.88f, 533.94f, 1.24f },
    { -570.11f, 2510.35f, 533.94f, 0.50f },
    { -570.77f, 2541.98f, 533.94f, 5.77f },
    { -555.74f, 2555.67f, 533.94f, 5.11f },
    { -531.29f, 2555.90f, 533.94f, 4.36f },
    { -515.62f, 2545.86f, 533.94f, 3.79f }
};

uint32 const FullEnergy = 100;
int32 const ExpelSeconds = 30;              // Illidan needs them without being hit
int32 const ExpelSecondsLost = 4;
uint32 const LongestShadowPhase = 60;
float const OrbSpeed = 10.0f;
float const OrbRadius = 2.5f;
float const OrbHarmlessWay = 5.0f;

// 116944 - Mephistroth
struct boss_mephistroth : public BossAI
{
    boss_mephistroth(Creature* creature) : BossAI(creature, DATA_MEPHISTROTH) { }

    void Reset() override
    {
        LeaveShadows();
        _Reset();
        _energy = 0;

        if (!instance->GetData(DATA_MEPHISTROTH_READY))
            DCCathedral::Conceal(me);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_APPEAR)
            return;

        // Bots walk up to his place and strike before he is there. Then he only has to come out: hidden and passive he
        // would stay out of reach for everybody but the one who struck.
        if (me->IsInCombat())
        {
            DCCathedral::Reveal(me);
            return;
        }

        DCCathedral::Reveal(me);
        DoCastSelf(SPELL_ARRIVES, true);
        DCPandaria::SayIfText(me, SAY_APPEAR);
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_IS_IN_SHADOWS && _inShadows ? 1 : 0;
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        _energy = 50;
        ScheduleFight();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        CleanPlayers();
        _JustDied();
        DCPandaria::SayIfText(me, SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void JustSummoned(Creature* summon) override
    {
        // Illidan and the orbs take no part in the fight.
        if (summon->GetEntry() == NPC_ILLIDAN_FIGHT || summon->GetEntry() == NPC_SHADOW_BLAST)
            summons.Summon(summon);
        else
            BossAI::JustSummoned(summon);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellCast(spellInfo);
        if (spellInfo->Id == SPELL_SHADOW_FADE)
            scheduler.Schedule(50ms, [this](TaskContext const& /*context*/)
            {
                EnterShadows();
            });
    }

    // A Shadow Blast reached Illidan.
    void DisturbIllidan()
    {
        _expelled = std::max(0, _expelled - ExpelSecondsLost);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_inShadows)
        {
            UpdateInShadows(diff);
            return;
        }

        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        events.Update(diff);

        if (_inShadows || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ENERGY:
                    _energy += urand(1, 2);
                    if (_energy < FullEnergy)
                    {
                        events.Repeat(1s);
                        break;
                    }
                    DCPandaria::SayIfText(me, SAY_SHADOW_FADE);
                    DoCastSelf(SPELL_SHADOW_FADE);
                    // If something stops the cast, he tries again.
                    events.Repeat(8s);
                    break;
                case EVENT_DEMONIC_UPHEAVAL:
                    DoCastAOE(SPELL_DEMONIC_UPHEAVAL);
                    events.Repeat(27s);
                    break;
                case EVENT_DARK_SOLITUDE:
                    DoCastAOE(SPELL_DARK_SOLITUDE);
                    events.Repeat(12s);
                    break;
                case EVENT_CARRION_SWARM:
                    if (Unit* victim = me->GetVictim())
                        DCCathedral::FaceNow(me, victim);
                    DoCastVictim(SPELL_CARRION_SWARM);
                    events.Repeat(18s);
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
    void ScheduleFight()
    {
        events.Reset();
        events.ScheduleEvent(EVENT_ENERGY, 1s);
        events.ScheduleEvent(EVENT_DEMONIC_UPHEAVAL, 3200ms);
        events.ScheduleEvent(EVENT_DARK_SOLITUDE, 8s);
        events.ScheduleEvent(EVENT_CARRION_SWARM, 15s);
    }

    void EnterShadows()
    {
        if (_inShadows || !me->IsInCombat())
            return;

        _inShadows = true;
        _expelled = 0;
        _secondsInShadows = 0;
        _places.fill(ObjectGuid::Empty);

        me->AttackStop();
        me->StopMoving();
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        instance->SetData(DATA_ILLIDAN_OVERHEAD, 0);

        me->SummonCreature(NPC_ILLIDAN_FIGHT, IllidanPosition, TEMPSUMMON_MANUAL_DESPAWN);
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (DCCathedral::IsFighter(player) && player->IsWithinDist2d(&SummitCenter, SummitRadius))
                    me->AddAura(SPELL_CREEPING_SHADOWS, player);

        events.Reset();
        events.ScheduleEvent(EVENT_EXPEL_SHADOWS, 3s);
        events.ScheduleEvent(EVENT_SHADOW, 2s);
    }

    void UpdateInShadows(uint32 diff)
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_EXPEL_SHADOWS:
                    if (DCCathedral::IsWipe(me->GetMap(), SummitCenter, 2.0f * SummitRadius))
                    {
                        EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                        return;
                    }

                    ++_expelled;
                    ++_secondsInShadows;
                    if (_expelled >= ExpelSeconds || _secondsInShadows >= LongestShadowPhase)
                    {
                        Return();
                        return;
                    }
                    events.Repeat(1s);
                    break;
                case EVENT_SHADOW:
                    SummonShadow();
                    events.Repeat(GetDifficulty() == DUNGEON_DIFFICULTY_EPIC ? 4s : 5s);
                    break;
                default:
                    break;
            }
        }
    }

    void SummonShadow()
    {
        std::vector<std::size_t> free;
        for (std::size_t i = 0; i < _places.size(); ++i)
        {
            Creature const* shadow = ObjectAccessor::GetCreature(*me, _places[i]);
            if (!shadow || !shadow->IsAlive())
                free.push_back(i);
        }

        if (free.empty())
            return;

        std::size_t const place = free[urand(0, uint32(free.size() - 1))];
        if (Creature* shadow = me->SummonCreature(NPC_SHADOW_OF_MEPHISTROTH, ShadowPositions[place],
            TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3 * IN_MILLISECONDS))
            _places[place] = shadow->GetGUID();
    }

    // Illidan has found him: the fight goes on.
    void Return()
    {
        for (ObjectGuid const& guid : summons)
            if (Creature* illidan = ObjectAccessor::GetCreature(*me, guid))
                if (illidan->GetEntry() == NPC_ILLIDAN_FIGHT)
                {
                    illidan->CastSpell(illidan, SPELL_EXPEL_SHADOWS_DONE, true);
                    illidan->DespawnOrUnsummon(3s);
                }

        summons.DespawnEntry(NPC_SHADOW_OF_MEPHISTROTH);
        summons.DespawnEntry(NPC_SHADOW_BLAST);

        LeaveShadows();
        DoCastSelf(SPELL_SHADOW_FADE_RETURN, true);
        instance->SetData(DATA_ILLIDAN_OVERHEAD, 1);
        DoZoneInCombat();

        _energy = 0;
        ScheduleFight();
    }

    void LeaveShadows()
    {
        CleanPlayers();
        if (!_inShadows)
            return;

        _inShadows = false;
        me->RemoveAurasDueToSpell(SPELL_SHADOW_FADE);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void CleanPlayers()
    {
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_CREEPING_SHADOWS);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_CREEPING_SHADOWS_DAMAGE);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_AEGIS_OF_AGGRAMAR);
    }

    std::array<ObjectGuid, std::size(ShadowPositions)> _places;
    uint32 _energy = 0;
    uint32 _secondsInShadows = 0;
    int32 _expelled = 0;
    bool _inShadows = false;
};

// 117590 - A Shadow of Mephistroth sends a blast at Illidan every eight seconds.
struct npc_cen_shadow_of_mephistroth : public ScriptedAI
{
    npc_cen_shadow_of_mephistroth(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void AttackStart(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (Creature* illidan = me->FindNearestCreature(NPC_ILLIDAN_FIGHT, 60.0f))
            {
                DCCathedral::FaceNow(me, illidan);
                DoCast(illidan, SPELL_SHADOW_BLAST);
            }
            context.Repeat(8s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 121102 - The orb flies at Illidan; the first player on its way takes it.
struct npc_cen_shadow_blast : public ScriptedAI
{
    npc_cen_shadow_blast(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
    }

    void AttackStart(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _start = me->GetPosition();
        me->AddAura(SPELL_SHADOW_BLAST, me);
        me->SetWalk(false);
        me->SetSpeedRate(MOVE_RUN, OrbSpeed / baseMoveSpeed[MOVE_RUN]);
        me->GetMotionMaster()->MovePoint(0, IllidanPosition, FORCED_MOVEMENT_RUN, 0.0f, false);
        me->DespawnOrUnsummon(8s);

        scheduler.Schedule(200ms, [this](TaskContext context)
        {
            if (!Fly())
                context.Repeat(100ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    // True when it hit somebody.
    bool Fly()
    {
        Creature* boss = _instance ? _instance->GetCreature(DATA_MEPHISTROTH) : nullptr;
        if (!boss || !boss->IsAlive())
        {
            me->DespawnOrUnsummon();
            return true;
        }

        if (!me->IsWithinDist2d(&_start, OrbHarmlessWay))
            for (auto const& ref : me->GetMap()->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!DCCathedral::IsFighter(player) || player->GetExactDist2d(me) > OrbRadius)
                    continue;

                bool const blocked = player->HasAura(SPELL_AEGIS_OF_AGGRAMAR) && player->HasInArc(float(M_PI), me);
                boss->CastSpell(player, blocked ? SPELL_SHADOW_BLAST_AEGIS : SPELL_SHADOW_BLAST_PLAYER, true);
                me->DespawnOrUnsummon(100ms);
                return true;
            }

        if (me->GetExactDist2d(&IllidanPosition) > 1.5f)
            return false;

        me->CastSpell(me, SPELL_SHADOW_BLAST_ILLIDAN, true);
        if (boss_mephistroth* ai = CAST_AI(boss_mephistroth, boss->AI()))
            ai->DisturbIllidan();
        me->DespawnOrUnsummon(500ms);
        return true;
    }

    InstanceScript* _instance;
    Position _start;
};

// 117855 - Illidan looks for Mephistroth in the shadows.
struct npc_cen_illidan_expels : public ScriptedAI
{
    npc_cen_illidan_expels(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
    }

    void AttackStart(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_ILLIDAN_ARRIVES, true);

        scheduler.Schedule(2s, [this](TaskContext const& /*context*/)
        {
            DoCastSelf(SPELL_EXPEL_SHADOWS, true);
        });

        scheduler.Schedule(5s, [this](TaskContext context)
        {
            me->SetFacingTo(frand(0.0f, 2.0f * float(M_PI)));
            context.Repeat(3s, 6s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 118418 - The Aegis of Aggramar beside Illidan. Whoever carries it stops the orbs he looks at.
struct npc_cen_aegis_of_mephistroth : public ScriptedAI
{
    npc_cen_aegis_of_mephistroth(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
    }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        scheduler.CancelAll();
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            Watch();
            context.Repeat(500ms);
        });
    }

    void AttackStart(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void Watch()
    {
        Creature* boss = _instance ? _instance->GetCreature(DATA_MEPHISTROTH) : nullptr;
        bool const wanted = boss && boss->IsAlive() && boss->IsAIEnabled && boss->AI()->GetData(DATA_IS_IN_SHADOWS);

        if (!wanted)
        {
            // It lies there again when he is back. Before and after that the instance script shows or hides it.
            if (_carried)
            {
                _carried = false;
                me->SetVisible(boss && boss->IsAlive());
            }
            return;
        }

        if (_carried)
            return;

        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!DCCathedral::IsFighter(player) || DCCathedral::IsBot(player) || !player->IsWithinDist2d(me, 3.0f))
                continue;

            me->AddAura(SPELL_AEGIS_OF_AGGRAMAR, player);
            me->SetVisible(false);
            _carried = true;
            return;
        }
    }

    InstanceScript* _instance;
    bool _carried = false;
};

// 233963 - Demonic Upheaval: when the mark runs out, a fel spike comes up where the player stands.
class spell_cen_demonic_upheaval : public AuraScript
{
    PrepareAuraScript(spell_cen_demonic_upheaval);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        Unit* caster = GetCaster();
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE || !caster || !caster->IsAlive())
            return;

        caster->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
            SPELL_DEMONIC_UPHEAVAL_SPIKE, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_cen_demonic_upheaval::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 233155 - Carrion Swarm leaves three puddles in front of him.
class spell_cen_carrion_swarm : public SpellScript
{
    PrepareSpellScript(spell_cen_carrion_swarm);

    void HandleAfterCast()
    {
        Unit* caster = GetCaster();
        for (float distance : { 2.0f, 7.0f, 12.0f })
        {
            float x = caster->GetPositionX() + std::cos(caster->GetOrientation()) * distance;
            float y = caster->GetPositionY() + std::sin(caster->GetOrientation()) * distance;
            float z = caster->GetPositionZ();
            caster->UpdateAllowedPositionZ(x, y, z);
            caster->CastSpell(x, y, z, SPELL_CARRION_SWARM_PUDDLE, true);
        }
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_cen_carrion_swarm::HandleAfterCast);
    }
};

// 236233 - Shadow Blast: the Shadow only casts, the look of the orb belongs to the helper.
class spell_cen_shadow_blast : public SpellScript
{
    PrepareSpellScript(spell_cen_shadow_blast);

    void HandleAura(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void HandleAfterCast()
    {
        Unit* caster = GetCaster();
        InstanceScript* instance = caster->GetInstanceScript();
        Creature* boss = instance ? instance->GetCreature(DATA_MEPHISTROTH) : nullptr;
        if (boss && boss->IsAlive())
            boss->SummonCreature(NPC_SHADOW_BLAST, caster->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                9 * IN_MILLISECONDS);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_cen_shadow_blast::HandleAura, EFFECT_1, SPELL_EFFECT_APPLY_AURA);
        AfterCast += SpellCastFn(spell_cen_shadow_blast::HandleAfterCast);
    }
};
}

using namespace CathedralOfEternalNight;
using namespace CathedralOfEternalNight::Mephistroth;

void AddSC_boss_mephistroth_dc()
{
    RegisterCENCreatureAI(boss_mephistroth);
    RegisterCENCreatureAI(npc_cen_shadow_of_mephistroth);
    RegisterCENCreatureAI(npc_cen_shadow_blast);
    RegisterCENCreatureAI(npc_cen_illidan_expels);
    RegisterCENCreatureAI(npc_cen_aegis_of_mephistroth);
    RegisterSpellScript(spell_cen_demonic_upheaval);
    RegisterSpellScript(spell_cen_carrion_swarm);
    RegisterSpellScript(spell_cen_shadow_blast);
}
