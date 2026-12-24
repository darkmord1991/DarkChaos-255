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
 * Scholomance of Pandaria (map 1007): Rattlegore and the Boneweavers who put him together.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/Scholomance/boss_rattlegore.cpp at 02665d9f; the Boneweavers from scholomance.cpp
 * beside it). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_rattlegore_mop_dc                  creature 59153
 *   npc_rattlegore_bone_pile_mop_dc         creature 59304
 *   npc_rattlegore_boneweaver_mop_dc        creature 59193
 *   spell_rattlegore_bone_spike_mop_dc      113999
 *   spell_rattlegore_soulflame_mop_dc       114009
 *
 * The fight: he rises when the six Boneweavers are dead and Darkmaster Gandling has left the hall with Lilian Voss. A
 * bone pile gives Bone Armor, which takes one Bone Spike. Two of the six Soulflames burn at a time and grow. With every
 * blow of his he rusts (113763, an aura of his template).
 *
 * DC deltas vs LoA:
 *   * A bone pile is used up for 20 seconds. The boss hands one to a bot from time to time, because it does not click.
 *   * The Soulflames shrink again when they go out, and their range follows their size.
 *   * The Boneweavers attack who comes near and have two guards each at most; LoA had them wait to be attacked, and
 *     their guards added up.
 */

#include "Containers.h"
#include "ObjectAccessor.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "scholomance_mop_dc.h"
#include <algorithm>
#include <list>
#include <vector>

namespace ScholomanceMoP::Rattlegore
{
enum Texts
{
    SAY_RATTLEGORE                  = 0,
    EMOTE_BONE_PILE                 = 1
};

enum Spells
{
    // Rattlegore
    SPELL_BONE_SPIKE                = 113999,
    SPELL_BONE_ARMOR                = 113996,
    SPELL_BONE_WHIRLWIND            = 114079,
    SPELL_BONES_FLY                 = 114076,
    SPELL_SOULFLAME                 = 114007,
    SPELL_SOULFLAME_DAMAGE          = 114009,

    // Boneweaver
    SPELL_BONEWEAVING               = 113647,
    SPELL_BONE_SHARDS               = 113629
};

uint32 const DisplayInvisible = 11686;
uint32 const FlagsOut = UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE;

Position const HallPos = { 261.4f, 88.0f, 113.6f, 1.57f };
float const HallRadius = 60.0f;

std::size_t const SoulflamesAtOnce = 2;
float const SoulflameRange = 2.7f;              // and the size of the flame on top
uint32 const PilePause = 20000;                 // milliseconds

std::size_t const GuardsPerWeaver = 2;

// 59153 - Rattlegore
struct boss_rattlegore_mop_dc : public BossAI
{
    enum Events
    {
        EVENT_SOULFLAME             = 1,
        EVENT_SOULFLAME_OUT,
        EVENT_BONE_SPIKE,
        EVENT_BOTS_ARMOR,
        EVENT_WIPE_CHECK,

        EVENT_LOOK,
        EVENT_RISEN
    };

    boss_rattlegore_mop_dc(Creature* creature) : BossAI(creature, DATA_RATTLEGORE)
    {
        DCPandariaSMC::MakeSteadfast(me);
    }

    void Reset() override
    {
        _Reset();
        EndMechanics();
        if (_risen)
        {
            ShowUp();
            return;
        }

        me->SetDisplayId(DisplayInvisible);
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UnitFlags(FlagsOut));
        _script.Reset();
        _script.ScheduleEvent(EVENT_LOOK, 2s);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        DCPandaria::SayIfText(me, EMOTE_BONE_PILE);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandariaSMC::GatherBots(me->GetMap(), HallPos, 45.0f, 60.0f, 136.0f);

        events.ScheduleEvent(EVENT_SOULFLAME, 3500ms, 6s);
        events.ScheduleEvent(EVENT_BONE_SPIKE, 10s);
        events.ScheduleEvent(EVENT_BOTS_ARMOR, 5s);
        events.ScheduleEvent(EVENT_WIPE_CHECK, 5s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        EndMechanics();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void UpdateAI(uint32 diff) override
    {
        _script.Update(diff);
        switch (_script.ExecuteEvent())
        {
            case EVENT_LOOK:
                if (!CanRise())
                {
                    _script.Repeat(1s);
                    break;
                }
                DoCastSelf(SPELL_BONE_WHIRLWIND, true);
                DoCastSelf(SPELL_BONES_FLY, true);
                _script.ScheduleEvent(EVENT_RISEN, 5s);
                break;
            case EVENT_RISEN:
                _risen = true;
                me->RemoveAurasDueToSpell(SPELL_BONE_WHIRLWIND);
                me->RemoveAurasDueToSpell(SPELL_BONES_FLY);
                ShowUp();
                DCPandaria::SayIfText(me, SAY_RATTLEGORE);
                break;
            default:
                break;
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SOULFLAME:
                    LightSoulflames();
                    events.ScheduleEvent(EVENT_SOULFLAME_OUT, 15s);
                    events.Repeat(18s, 22s);
                    break;
                case EVENT_SOULFLAME_OUT:
                    PutSoulflamesOut();
                    break;
                case EVENT_BONE_SPIKE:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        DoCast(target, SPELL_BONE_SPIKE);
                    events.Repeat(15s);
                    break;
                case EVENT_BOTS_ARMOR:
                    ArmBot();
                    events.Repeat(5s);
                    break;
                case EVENT_WIPE_CHECK:
                    if (IsWipe())
                    {
                        EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                        return;
                    }
                    events.Repeat(3s);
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
    bool CanRise()
    {
        if (!instance || !instance->GetData(DATA_HALL_FREE))
            return false;

        std::list<Creature*> weavers;
        me->GetCreatureListWithEntryInGrid(weavers, NPC_BONEWEAVER, 60.0f);
        return std::none_of(weavers.begin(), weavers.end(), [](Creature const* weaver) { return weaver->IsAlive(); });
    }

    void ShowUp()
    {
        me->SetDisplayId(me->GetNativeDisplayId());
        me->RemoveUnitFlag(UnitFlags(FlagsOut));
        me->SetReactState(REACT_AGGRESSIVE);
    }

    // The hall lies between the two doors
    bool IsWipe()
    {
        for (Player const* player : DCPandariaSMC::GetFighters(me->GetMap(), HallPos, HallRadius))
            if (player->GetPositionY() > 60.0f && player->GetPositionY() < 136.0f)
                return false;

        return true;
    }

    std::vector<Creature*> GetAround(uint32 entry)
    {
        std::list<Creature*> found;
        me->GetCreatureListWithEntryInGrid(found, entry, 80.0f);
        return { found.begin(), found.end() };
    }

    void LightSoulflames()
    {
        PutSoulflamesOut();
        std::vector<Creature*> flames = GetAround(NPC_SOULFLAME);
        Acore::Containers::RandomShuffle(flames);
        for (std::size_t i = 0; i < flames.size() && i < SoulflamesAtOnce; ++i)
            flames[i]->CastSpell(flames[i], SPELL_SOULFLAME, true);
    }

    void PutSoulflamesOut()
    {
        for (Creature* flame : GetAround(NPC_SOULFLAME))
        {
            flame->RemoveAurasDueToSpell(SPELL_SOULFLAME);
            flame->RemoveAurasDueToSpell(SPELL_SOULFLAME_DAMAGE);       // its size
        }
    }

    void ArmBot()
    {
        std::vector<Player*> bots;
        for (Player* player : DCPandariaSMC::GetFighters(me->GetMap(), HallPos, HallRadius))
            if (DCPandariaSMC::IsBot(player) && !player->HasAura(SPELL_BONE_ARMOR))
                bots.push_back(player);

        if (bots.empty())
            return;

        Player* bot = bots[urand(0, uint32(bots.size()) - 1)];
        for (Creature* pile : GetAround(NPC_BONE_PILE))
            if (pile->IsVisible() && pile->IsAIEnabled)
            {
                pile->AI()->SetGUID(bot->GetGUID());
                return;
            }
    }

    void EndMechanics()
    {
        PutSoulflamesOut();
        if (instance)
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BONE_ARMOR);
    }

    EventMap _script;
    bool _risen = false;
};

// 59304 - Bone Pile: there only while he fights
struct npc_rattlegore_bone_pile_mop_dc : public ScriptedAI
{
    npc_rattlegore_bone_pile_mop_dc(Creature* creature) : ScriptedAI(creature),
        _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        me->SetVisible(false);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        damage = 0;
    }

    bool BeforeSpellClick(Unit* clicker) override
    {
        return me->IsVisible() && !clicker->HasAura(SPELL_BONE_ARMOR);
    }

    // npc_spellclick_spells has given the armor
    void OnSpellClick(Unit* /*clicker*/, bool& result) override
    {
        if (result)
            UseUp();
    }

    // For a bot
    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        Player* player = ObjectAccessor::GetPlayer(*me, guid);
        if (!player || !player->IsAlive())
            return;

        player->CastSpell(player, SPELL_BONE_ARMOR, true);
        UseUp();
    }

    void UpdateAI(uint32 diff) override
    {
        _pause = _pause > diff ? _pause - diff : 0;
        _check += diff;
        if (_check < 1000)
            return;

        _check = 0;
        bool const fight = _instance && _instance->GetBossState(DATA_RATTLEGORE) == IN_PROGRESS;
        if (!fight)
            _pause = 0;

        bool const there = fight && !_pause;
        if (there != me->IsVisible())
            me->SetVisible(there);
    }

private:
    void UseUp()
    {
        _pause = PilePause;
        me->SetVisible(false);
    }

    InstanceScript* _instance;
    uint32 _pause = 0;
    uint32 _check = 0;
};

// 59193 - Boneweaver
struct npc_rattlegore_boneweaver_mop_dc : public ScriptedAI
{
    enum Events
    {
        EVENT_BONE_SHARDS           = 1,
        EVENT_GUARD,

        EVENT_GUARD_FOR_LILIAN
    };

    npc_rattlegore_boneweaver_mop_dc(Creature* creature) : ScriptedAI(creature), _guards(creature),
        _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        _events.Reset();
        _idle.Reset();
        _idle.ScheduleEvent(EVENT_GUARD_FOR_LILIAN, 3s, 9s);
        _guards.DespawnAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _idle.Reset();
        me->RemoveAurasDueToSpell(SPELL_BONEWEAVING);
        me->InterruptNonMeleeSpells(true);
        _events.ScheduleEvent(EVENT_BONE_SHARDS, 3s);
        _events.ScheduleEvent(EVENT_GUARD, 8s, 9s);
    }

    void JustSummoned(Creature* summon) override
    {
        _guards.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _guards.Despawn(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        _guards.Despawn(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        _idle.Update(diff);
        if (_idle.ExecuteEvent() == EVENT_GUARD_FOR_LILIAN)
        {
            SendGuardToLilian();
            _idle.Repeat(9s, 14s);
        }

        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (_events.ExecuteEvent())
        {
            case EVENT_BONE_SHARDS:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                    DoCast(target, SPELL_BONE_SHARDS);
                _events.Repeat(3s, 4s);
                break;
            case EVENT_GUARD:
                if (_guards.size() < GuardsPerWeaver)
                    if (Creature* guard = me->SummonCreature(NPC_WOVEN_BONEGUARD, me->GetRandomNearPosition(5.0f),
                        TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 15000))
                        if (Unit* victim = me->GetVictim())
                            guard->AI()->AttackStart(victim);
                _events.Repeat(8s, 16s);
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    // While she talks to Darkmaster Gandling she has her hands full with them
    void SendGuardToLilian()
    {
        if (!_instance || !_instance->IsBossDone(DATA_JANDICE) || _instance->GetData(DATA_HALL_FREE) || _guards.size())
            return;

        Creature* lilian = _instance->GetCreature(DATA_LILIAN);
        if (!lilian || !lilian->IsWithinDistInMap(me, 60.0f))
            return;

        if (Creature* guard = me->SummonCreature(NPC_WOVEN_BONEGUARD, me->GetRandomNearPosition(5.0f),
            TEMPSUMMON_TIMED_DESPAWN, 7000))
        {
            guard->SetReactState(REACT_PASSIVE);
            guard->GetMotionMaster()->MovePoint(0, lilian->GetNearPosition(2.0f, frand(0.0f, 2.0f * float(M_PI))));
        }
    }

    EventMap _events;
    EventMap _idle;
    SummonList _guards;
    InstanceScript* _instance;
};

// 113999 - Bone Spike: Bone Armor takes it and is gone
class spell_rattlegore_bone_spike_mop_dc : public SpellScript
{
    PrepareSpellScript(spell_rattlegore_bone_spike_mop_dc);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_BONE_ARMOR });
    }

    void HandleHit(SpellEffIndex effIndex)
    {
        if (!GetHitUnit()->HasAura(SPELL_BONE_ARMOR))
            return;

        PreventHitDefaultEffect(effIndex);
        PreventHitDamage();
    }

    void HandleAfterHit()
    {
        if (Unit* target = GetHitUnit())
            target->RemoveAurasDueToSpell(SPELL_BONE_ARMOR);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_rattlegore_bone_spike_mop_dc::HandleHit, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
        OnEffectHitTarget += SpellEffectFn(spell_rattlegore_bone_spike_mop_dc::HandleHit, EFFECT_1,
            SPELL_EFFECT_KNOCK_BACK);
        AfterHit += SpellHitFn(spell_rattlegore_bone_spike_mop_dc::HandleAfterHit);
    }
};

// 114009 - Soulflame: reaches as far as the flame has grown
class spell_rattlegore_soulflame_mop_dc : public SpellScript
{
    PrepareSpellScript(spell_rattlegore_soulflame_mop_dc);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        float const range = SoulflameRange + GetCaster()->GetObjectScale();
        Unit const* caster = GetCaster();
        targets.remove_if([caster, range](WorldObject const* target)
        {
            return caster->GetExactDist2d(target) > range
                || std::fabs(caster->GetPositionZ() - target->GetPositionZ()) > 8.0f;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_rattlegore_soulflame_mop_dc::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};
}

void AddSC_boss_rattlegore_mop_dc()
{
    using namespace ScholomanceMoP;
    using namespace ScholomanceMoP::Rattlegore;

    RegisterSMCCreatureAI(boss_rattlegore_mop_dc);
    RegisterSMCCreatureAI(npc_rattlegore_bone_pile_mop_dc);
    RegisterSMCCreatureAI(npc_rattlegore_boneweaver_mop_dc);
    RegisterSpellScript(spell_rattlegore_bone_spike_mop_dc);
    RegisterSpellScript(spell_rattlegore_soulflame_mop_dc);
}
