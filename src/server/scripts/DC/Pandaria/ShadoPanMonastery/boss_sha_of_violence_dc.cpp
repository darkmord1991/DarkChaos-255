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
 * Shado-Pan Monastery (map 959): the Sha of Violence, his prisoners and the Containment Override.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/ShadopanMonastery/boss_sha_of_violence.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_sha_of_violence               creature 56719
 *   npc_sv_lesser                      creature 66652
 *   npc_achiev_prisoned_sha            creatures 56766, 58201
 *   go_containment_override            gameobject 213457
 *   spell_sv_smoke_blades              106827
 *
 * DC deltas vs LoA:
 *   * Until the Containment Override opens their cells the five prisoned sha neither fight nor can be fought. In LoA
 *     they could be pulled through the cell doors.
 *   * The Lesser Volatile Energy a Sha Spike leaves behind joins the fight at once; it explodes when it dies, by
 *     itself after 30 seconds. LoA cancelled the deadly blow and killed it from the script.
 *   * The Ice Trap (110610) and the achievement "The Obvious Solution" are not ported.
 */

#include "Containers.h"
#include "GameObjectAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "shadopan_monastery_dc.h"

namespace ShadoPanMonastery::ShaOfViolence
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_DEATH                       = 1,
    SAY_SLAY                        = 2
};

enum Spells
{
    SPELL_SMOKE_BLADES              = 106826,
    SPELL_SMOKE_BLADES_BLIND        = 106827,
    SPELL_PARTING_SMOKE             = 127576,
    SPELL_SHA_SPIKE                 = 106871,
    SPELL_DISORIENTING_SMASH        = 106872,
    SPELL_ENRAGE                    = 130196,

    SPELL_SHA_BLAST                 = 110117,
    SPELL_SHA_FLAY                  = 110119
};

enum Events
{
    EVENT_SMOKE_BLADES              = 1,
    EVENT_SHA_SPIKE,
    EVENT_DISORIENTING_SMASH,

    EVENT_EXPLODE,
    EVENT_SHA_BLAST,
    EVENT_SHA_FLAY
};

int32 const SmokeBladesProcStep = 5000;

struct PrisonedSha
{
    uint32 Entry;
    Position Pos;
};

std::array<PrisonedSha, 5> const PrisonedShaSpawns =
{{
    { NPC_VOLATILE_ENERGY,   { 3977.97f, 2980.77f, 780.09f, 0.0f  } },
    { NPC_VOLATILE_ENERGY,   { 3980.21f, 2981.08f, 780.00f, 0.15f } },
    { NPC_DESTROYING_SHA,    { 4069.58f, 2925.11f, 780.00f, 2.43f } },
    { NPC_DESTROYING_SHA,    { 4071.90f, 2925.00f, 780.00f, 3.25f } },
    { NPC_SHA_MANIFESTATION, { 4015.65f, 2829.41f, 780.09f, 0.0f  } }
}};

std::array<uint32, 3> const ShaPrisons = {{ DATA_SHA_PRISON_1, DATA_SHA_PRISON_2, DATA_SHA_PRISON_3 }};

struct boss_sha_of_violence : public BossAI
{
    boss_sha_of_violence(Creature* creature) : BossAI(creature, DATA_SHA_OF_VIOLENCE) { }

    void InitializeAI() override
    {
        me->setActive(true);
        // He fights from the middle of his chamber.
        me->SetCombatMovement(false);
        BossAI::InitializeAI();
    }

    void Reset() override
    {
        _Reset();
        _enraged = false;
        CloseThePrisons();

        for (PrisonedSha const& sha : PrisonedShaSpawns)
            if (Creature* prisoner = me->SummonCreature(sha.Entry, sha.Pos, TEMPSUMMON_MANUAL_DESPAWN))
            {
                prisoner->SetReactState(REACT_PASSIVE);
                prisoner->SetImmuneToPC(true);
            }
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_SMOKE_BLADES, 25s, 35s);
        events.ScheduleEvent(EVENT_SHA_SPIKE, 10s, 20s);
        events.ScheduleEvent(EVENT_DISORIENTING_SMASH, 13s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustSummoned(Creature* summon) override
    {
        // The prisoners stay in their cells, only the energies of the spikes join the fight.
        if (summon->GetEntry() == NPC_LESSER_VOLATILE_ENERGY)
            BossAI::JustSummoned(summon);
        else
            summons.Summon(summon);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        DCPandaria::SayIfText(me, SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damagetype,
        SpellSchoolMask damageSchoolMask) override
    {
        BossAI::DamageTaken(attacker, damage, damagetype, damageSchoolMask);

        if (!_enraged && me->IsInCombat() && me->HealthBelowPctDamaged(20, damage))
        {
            _enraged = true;
            DoCastSelf(SPELL_ENRAGE, true);
        }
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_PRISONED_SHA_RELEASED)
            return;

        for (ObjectGuid const& guid : summons)
        {
            Creature* prisoner = ObjectAccessor::GetCreature(*me, guid);
            if (!prisoner || !prisoner->IsAlive() || !prisoner->IsAIEnabled ||
                prisoner->GetEntry() == NPC_LESSER_VOLATILE_ENERGY)
                continue;

            prisoner->SetImmuneToPC(false);
            prisoner->SetReactState(REACT_AGGRESSIVE);
            prisoner->AI()->DoZoneInCombat();
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SMOKE_BLADES:
                    DoCastSelf(SPELL_SMOKE_BLADES);
                    events.Repeat(25s, 35s);
                    break;
                case EVENT_SHA_SPIKE:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                        DoCast(target, SPELL_SHA_SPIKE);
                    events.Repeat(10s, 20s);
                    break;
                case EVENT_DISORIENTING_SMASH:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                        DoCast(target, SPELL_DISORIENTING_SMASH);
                    events.Repeat(13s);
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
    void CloseThePrisons()
    {
        for (uint32 type : ShaPrisons)
            if (GameObject* prison = instance->GetGameObject(type))
                prison->SetGoState(GO_STATE_READY);

        if (GameObject* button = instance->GetGameObject(DATA_CONTAINMENT_OVERRIDE))
        {
            button->SetGoState(GO_STATE_READY);
            button->RemoveGameObjectFlag(GO_FLAG_IN_USE);
            button->SetLootState(GO_READY);
        }
    }

    bool _enraged = false;
};

// 66652 - a Lesser Volatile Energy: explodes when it is killed, or after 30 seconds.
struct npc_sv_lesser : public ScriptedAI
{
    npc_sv_lesser(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        _script.ScheduleEvent(EVENT_EXPLODE, 30s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastSelf(SPELL_EXPLOSION, true);
        me->DespawnOrUnsummon(2s);
    }

    void UpdateAI(uint32 diff) override
    {
        _script.Update(diff);
        if (_script.ExecuteEvent() == EVENT_EXPLODE)
        {
            me->KillSelf();
            return;
        }

        if (UpdateVictim())
            DoMeleeAttackIfReady();
    }

private:
    EventMap _script;
};

// 56766 (Volatile Energy), 58201 (Sha Manifestation): two of the prisoners, and trash elsewhere in the monastery.
struct npc_achiev_prisoned_sha : public ScriptedAI
{
    npc_achiev_prisoned_sha(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (me->GetEntry() != NPC_SHA_MANIFESTATION)
            return;

        events.ScheduleEvent(EVENT_SHA_BLAST, 4s, 8s);
        events.ScheduleEvent(EVENT_SHA_FLAY, 6s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SHA_BLAST:
                    DoCastVictim(SPELL_SHA_BLAST);
                    events.Repeat(6s, 8s);
                    break;
                case EVENT_SHA_FLAY:
                    DoCastSelf(SPELL_SHA_FLAY);
                    events.Repeat(15500ms);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }
};

// 213457 - the Containment Override opens the three cells.
struct go_containment_override : public GameObjectAI
{
    go_containment_override(GameObject* go) : GameObjectAI(go), _instance(go->GetInstanceScript()) { }

    bool GossipHello(Player* /*player*/, bool reportUse) override
    {
        if (reportUse || !_instance || me->GetGoState() != GO_STATE_READY)
            return false;

        for (uint32 type : ShaPrisons)
            if (GameObject* prison = _instance->GetGameObject(type))
                prison->SetGoState(GO_STATE_ACTIVE);

        DCPandariaSPM::SendAction(_instance, DATA_SHA_OF_VIOLENCE, ACTION_PRISONED_SHA_RELEASED);
        return false;
    }

private:
    InstanceScript* _instance;
};

// 106827 - Smoke Blades: blinds who is not blinded yet; every hit of the blinded player takes five seconds off it, and
// the smoke leaves a boon when it goes (127576).
class spell_sv_smoke_blades : public SpellScript
{
    PrepareSpellScript(spell_sv_smoke_blades);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Player const* player = target->ToPlayer();
            return !player || player->HasAura(SPELL_SMOKE_BLADES_BLIND);
        });
    }

    void Register() override
    {
        // The first effect is the damage: that one hits everybody.
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sv_smoke_blades::FilterTargets, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

class spell_sv_smoke_blades_aura : public AuraScript
{
    PrepareAuraScript(spell_sv_smoke_blades_aura);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_PARTING_SMOKE });
    }

    void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
    {
        PreventDefaultAction();

        if (GetDuration() > SmokeBladesProcStep)
            SetDuration(GetDuration() - SmokeBladesProcStep);
        else
            Remove();
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        if (target->IsAlive())
            target->CastSpell(target, SPELL_PARTING_SMOKE, true);
    }

    void Register() override
    {
        // Aura 52 is no proc aura for the core: the spell_proc row of 106827 makes it one.
        OnEffectProc += AuraEffectProcFn(spell_sv_smoke_blades_aura::HandleProc, EFFECT_1,
            SPELL_AURA_MOD_WEAPON_CRIT_PERCENT);
        AfterEffectRemove += AuraEffectRemoveFn(spell_sv_smoke_blades_aura::HandleRemove, EFFECT_1,
            SPELL_AURA_MOD_WEAPON_CRIT_PERCENT, AURA_EFFECT_HANDLE_REAL);
    }
};
}

void AddSC_boss_sha_of_violence_dc()
{
    using namespace ShadoPanMonastery;
    using namespace ShadoPanMonastery::ShaOfViolence;
    RegisterSPMCreatureAI(boss_sha_of_violence);
    RegisterSPMCreatureAI(npc_sv_lesser);
    RegisterSPMCreatureAI(npc_achiev_prisoned_sha);
    RegisterGameObjectAI(go_containment_override);
    RegisterSpellAndAuraScriptPair(spell_sv_smoke_blades, spell_sv_smoke_blades_aura);
}
