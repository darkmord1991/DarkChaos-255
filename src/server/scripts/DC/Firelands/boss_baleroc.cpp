/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Ported from CataTC 4.3.4 (Kalimdor/Firelands/boss_baleroc.cpp); Vital Spark, Vital Flame, the choice of the shards'
// places and the spread of Tormented from ArgusCore (same path). Timers: BigWigs_Cataclysm / DBM-Cataclysm. AC deltas:
//   * Aura 361 (a spell instead of the swing) does not exist here. While a blade is drawn the AI swings: Decimating
//     Strike every 6 s (10 players) or 3 s (25), Inferno Strike every 2.5 s, and no other melee attack.
//   * Aura 359 (more healing on targets with an aura state) does not exist here: Vital Flame is a mark on the healer,
//     and the proc on Blaze of Glory adds the extra healing. The number of sparks behind it is kept in the boss AI.
//   * The shards look for the nearest player in their AI (every 0.5 s) instead of the script of 99253, and do not jump
//     between two players who stand equally close.
//   * Torment: CataTC's fixed 4000 / 5000 per stack are gone, the damage is the spell's own amount per stack.
//   * SpellDifficulty swaps the ids of Torment, Tormented and Wave of Torment by itself.
// spell_proc rows are needed for 99256, 100230, 100231, 100232 and 99252 (single direct heals taken).

#include "AchievementCriteriaScript.h"
#include "Containers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "firelands.h"

namespace Firelands::Baleroc
{
// Numbers to calibrate
// Read from the spells: Decimating Strike (99353) takes effect 0 percent of the maximum health (90), but at least
// effect 2 (125,000; Cata 250,000); each Vital Spark (99262) is worth effect 0 percent more healing (5).
uint32 constexpr TormentPerSpark            = 3;        // one Vital Spark per this many stacks of Torment, rounded up
uint32 constexpr TormentPerSpark25Heroic    = 5;
uint32 constexpr MaxVitalSparks             = 255;
uint32 constexpr ShareThePainLimit          = 3;        // achievement: nobody is taken by Torment more often
float constexpr TormentRange                = 15.0f;
float constexpr TormentSwitchYards          = 1.5f;     // so much closer must another player be to take Torment over

Milliseconds constexpr ShardAwakensAfter    = 4500ms;
Milliseconds constexpr ShardLooksEvery      = 500ms;
Milliseconds constexpr WaveOfTormentEvery   = 1s;
Milliseconds constexpr BladeDuration        = 15s;
Milliseconds constexpr InfernoStrikeEvery   = 2500ms;
Milliseconds constexpr DecimatingStrikeEvery10 = 6s;
Milliseconds constexpr DecimatingStrikeEvery25 = 3s;
Milliseconds constexpr FirstStrikeAfter     = 1500ms;
Milliseconds constexpr VitalFlameLooksEvery = 500ms;

enum Spells
{
    SPELL_INFERNO_BLADE             = 99350,
    SPELL_INFERNO_STRIKE            = 99351,
    SPELL_DECIMATION_BLADE          = 99352,
    SPELL_DECIMATION_BLADE_25       = 99405,
    SPELL_DECIMATING_STRIKE         = 99353,

    SPELL_BLAZE_OF_GLORY            = 99252,
    SPELL_INCENDIARY_SOUL           = 99369,

    SPELL_SHARDS_OF_TORMENT         = 99259,
    SPELL_SHARDS_OF_TORMENT_SUMMON  = 99260,
    SPELL_TORMENT_PRE_VISUAL        = 99258,
    SPELL_TORMENT_ACTIVE            = 99254,
    SPELL_TORMENT_CHANNEL           = 99255,
    SPELL_TORMENT                   = 99256,
    SPELL_WAVE_OF_TORMENT           = 99261,
    SPELL_TORMENTED                 = 99257,

    SPELL_VITAL_SPARK               = 99262,
    SPELL_VITAL_FLAME               = 99263,

    SPELL_COUNTDOWN                 = 99515,
    SPELL_COUNTDOWN_AURA            = 99516,
    SPELL_COUNTDOWN_EXPLOSION       = 99518,
    SPELL_COUNTDOWN_LINK            = 99519
};

enum Events
{
    EVENT_BLADE                     = 1,
    EVENT_STRIKE                    = 2,
    EVENT_RESTORE_WEAPONS           = 3,
    EVENT_INCENDIARY_SOUL           = 4,
    EVENT_SHARDS_OF_TORMENT         = 5,
    EVENT_COUNTDOWN                 = 6,
    EVENT_BERSERK                   = 7,
    EVENT_CHECK_VITAL_FLAMES        = 8
};

enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_SHARDS_OF_TORMENT           = 1,
    SAY_INFERNO_BLADE               = 2,
    SAY_DECIMATION_BLADE            = 3,
    SAY_KILL                        = 4,
    SAY_ENRAGE                      = 5,
    EMOTE_ENRAGE                    = 6,
    SAY_DEATH                       = 7,
    EMOTE_INFERNO_BLADE             = 8,
    EMOTE_DECIMATION_BLADE          = 9
};

enum Misc
{
    EQUIP_DECIMATION_BLADE          = 71082,
    EQUIP_INFERNO_BLADE             = 71138,

    GUID_TORMENTED                  = 1,
    DATA_SHARE_THE_PAIN             = 5830
};

enum class Blade : uint8
{
    None,
    Inferno,
    Decimation
};

struct boss_baleroc : public FirelandsBossAI
{
    boss_baleroc(Creature* creature) : FirelandsBossAI(creature, DATA_BALEROC) { }

    void Reset() override
    {
        _Reset();
        SheatheBlade();
        _tormented.clear();
        _vitalFlames.clear();
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        // Not in Reset: a late Torment may still arrive after it
        _tormented.clear();
        _vitalFlames.clear();

        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_SHARDS_OF_TORMENT, 5s);
        events.ScheduleEvent(EVENT_INCENDIARY_SOUL, 8500ms);
        events.ScheduleEvent(EVENT_BLADE, 30s);
        events.ScheduleEvent(EVENT_BERSERK, 6min);
        events.ScheduleEvent(EVENT_CHECK_VITAL_FLAMES, VitalFlameLooksEvery);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_COUNTDOWN, 25s);
    }

    void KilledUnit(Unit* who) override
    {
        if (who->IsPlayer() && roll_chance_i(20))
            Talk(SAY_KILL);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        FirelandsBossAI::EnterEvadeMode(why);
        if (me->IsAlive())
            RemoveAurasFromPlayers();
    }

    void JustDied(Unit* killer) override
    {
        FirelandsBossAI::JustDied(killer);
        Talk(SAY_DEATH);
        SheatheBlade();
        RemoveAurasFromPlayers();
    }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spellInfo) override
    {
        switch (spellInfo->Id)
        {
            case SPELL_INFERNO_BLADE:
                DrawBlade(Blade::Inferno);
                break;
            case SPELL_DECIMATION_BLADE:
            case SPELL_DECIMATION_BLADE_25:
                DrawBlade(Blade::Decimation);
                break;
            default:
                break;
        }
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id == GUID_TORMENTED)
            ++_tormented[guid];
    }

    uint32 GetData(uint32 type) const override
    {
        if (type != DATA_SHARE_THE_PAIN)
            return 0;

        for (auto const& [guid, times] : _tormented)
            if (times > ShareThePainLimit)
                return 0;

        return 1;
    }

    // A single direct heal has landed on a player with Torment
    void GiveVitalSparks(Player* healer, uint32 tormentStacks)
    {
        if (healer->HasAura(SPELL_VITAL_FLAME))
            return;

        uint32 const perSpark = IsHeroic() && Is25ManRaid() ? TormentPerSpark25Heroic : TormentPerSpark;
        uint32 const sparks = (tormentStacks + perSpark - 1) / perSpark;
        SetVitalSparks(healer, healer->GetAuraCount(SPELL_VITAL_SPARK) + sparks);
    }

    // A single direct heal has landed on a player with Blaze of Glory: returns how much more it is to heal, in percent
    uint32 UseVitalSparks(Player* healer)
    {
        if (!healer->HasAura(SPELL_VITAL_FLAME))
        {
            uint32 const sparks = healer->GetAuraCount(SPELL_VITAL_SPARK);
            if (!sparks)
                return 0;

            healer->RemoveAurasDueToSpell(SPELL_VITAL_SPARK);
            healer->CastSpell(healer, SPELL_VITAL_FLAME, true);
            _vitalFlames[healer->GetGUID()] = sparks;
        }

        auto const itr = _vitalFlames.find(healer->GetGUID());
        SpellInfo const* vitalSpark = sSpellMgr->GetSpellInfo(SPELL_VITAL_SPARK);
        if (itr == _vitalFlames.end() || !vitalSpark)
            return 0;

        return itr->second * static_cast<uint32>(std::max(vitalSpark->Effects[EFFECT_0].CalcValue(), 0));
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
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_blade == Blade::None)
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BLADE:
                if (roll_chance_i(50))
                {
                    DoCastSelf(SPELL_INFERNO_BLADE);
                    Talk(SAY_INFERNO_BLADE);
                    Talk(EMOTE_INFERNO_BLADE);
                }
                else
                {
                    DoCastSelf(SPELL_DECIMATION_BLADE);
                    Talk(SAY_DECIMATION_BLADE);
                    Talk(EMOTE_DECIMATION_BLADE);
                }
                events.ScheduleEvent(EVENT_BLADE, 47s);
                break;
            case EVENT_STRIKE:
                Strike();
                break;
            case EVENT_RESTORE_WEAPONS:
                SheatheBlade();
                me->resetAttackTimer();
                break;
            case EVENT_INCENDIARY_SOUL:
                if (Unit* victim = me->GetVictim())
                    DoCast(victim, SPELL_BLAZE_OF_GLORY, true);
                DoCastSelf(SPELL_INCENDIARY_SOUL, true);
                events.ScheduleEvent(EVENT_INCENDIARY_SOUL, 11500ms);
                break;
            case EVENT_SHARDS_OF_TORMENT:
                Talk(SAY_SHARDS_OF_TORMENT);
                DoCastAOE(SPELL_SHARDS_OF_TORMENT);
                events.ScheduleEvent(EVENT_SHARDS_OF_TORMENT, 34s);
                break;
            case EVENT_COUNTDOWN:
                DoCastAOE(SPELL_COUNTDOWN);
                events.ScheduleEvent(EVENT_COUNTDOWN, 47600ms);
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                Talk(SAY_ENRAGE);
                Talk(EMOTE_ENRAGE);
                break;
            case EVENT_CHECK_VITAL_FLAMES:
                CheckVitalFlames();
                events.ScheduleEvent(EVENT_CHECK_VITAL_FLAMES, VitalFlameLooksEvery);
                break;
            default:
                break;
        }
    }

private:
    void DrawBlade(Blade blade)
    {
        _blade = blade;
        SetEquipmentSlots(false, blade == Blade::Inferno ? EQUIP_INFERNO_BLADE : EQUIP_DECIMATION_BLADE,
            EQUIP_UNEQUIP);
        me->SetCanDualWield(false);
        events.RescheduleEvent(EVENT_STRIKE, FirstStrikeAfter);
        events.RescheduleEvent(EVENT_RESTORE_WEAPONS, BladeDuration);
    }

    void SheatheBlade()
    {
        _blade = Blade::None;
        events.CancelEvent(EVENT_STRIKE);
        SetEquipmentSlots(true);
        me->SetCanDualWield(true);
    }

    void Strike()
    {
        if (_blade == Blade::None)
            return;

        Unit* victim = me->GetVictim();
        if (!victim || !me->IsWithinMeleeRange(victim))
        {
            events.ScheduleEvent(EVENT_STRIKE, 500ms);
            return;
        }

        me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK2HTIGHT);
        if (_blade == Blade::Inferno)
        {
            DoCast(victim, SPELL_INFERNO_STRIKE, true);
            events.ScheduleEvent(EVENT_STRIKE, InfernoStrikeEvery);
        }
        else
        {
            DoCast(victim, SPELL_DECIMATING_STRIKE, true);
            events.ScheduleEvent(EVENT_STRIKE, Is25ManRaid() ? DecimatingStrikeEvery25 : DecimatingStrikeEvery10);
        }
    }

    void SetVitalSparks(Player* healer, uint32 sparks)
    {
        healer->SetAuraStack(SPELL_VITAL_SPARK, healer, std::min(sparks, MaxVitalSparks));
        if (Aura* aura = healer->GetAura(SPELL_VITAL_SPARK))
            aura->RefreshDuration();
    }

    // The sparks come back when the flame has burnt down
    void CheckVitalFlames()
    {
        for (auto itr = _vitalFlames.begin(); itr != _vitalFlames.end();)
        {
            Player* healer = ObjectAccessor::GetPlayer(*me, itr->first);
            if (healer && healer->HasAura(SPELL_VITAL_FLAME))
            {
                ++itr;
                continue;
            }

            if (healer && healer->IsAlive())
                SetVitalSparks(healer, healer->GetAuraCount(SPELL_VITAL_SPARK) + itr->second);

            itr = _vitalFlames.erase(itr);
        }
    }

    void RemoveAurasFromPlayers()
    {
        _vitalFlames.clear();
        for (uint32 const spellId : { SPELL_BLAZE_OF_GLORY, SPELL_TORMENT, SPELL_TORMENTED, SPELL_VITAL_SPARK,
            SPELL_VITAL_FLAME, SPELL_COUNTDOWN_AURA, SPELL_COUNTDOWN_LINK })
            instance->DoRemoveAurasDueToSpellOnPlayers(GetDifficultySpell(spellId, me));
    }

    std::unordered_map<ObjectGuid, uint32> _tormented;      // how often Torment has taken each player
    std::unordered_map<ObjectGuid, uint32> _vitalFlames;    // healers with Vital Flame, and the sparks they gave for it
    Blade _blade = Blade::None;
};

boss_baleroc* GetBalerocInCombat(Unit const* unit)
{
    InstanceScript* instance = unit->GetInstanceScript();
    if (!instance || instance->GetBossState(DATA_BALEROC) != IN_PROGRESS)
        return nullptr;

    Creature* baleroc = instance->GetCreature(DATA_BALEROC);
    return baleroc && baleroc->IsAIEnabled ? dynamic_cast<boss_baleroc*>(baleroc->AI()) : nullptr;
}

// 53495 - Shard of Torment
struct npc_shard_of_torment : public ScriptedAI
{
    npc_shard_of_torment(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        // Nobody can hit it, so it must not hold anybody in combat either
        me->SetReactState(REACT_PASSIVE);
        me->SetIsCombatDisallowed(true);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        if (!_instance || _instance->GetBossState(DATA_BALEROC) != IN_PROGRESS)
        {
            me->DespawnOrUnsummon();
            return;
        }

        DoCastSelf(SPELL_TORMENT_PRE_VISUAL, true);
        scheduler.Schedule(ShardAwakensAfter, [this](TaskContext context)
        {
            if (!context.GetRepeatCounter())
            {
                me->RemoveAurasDueToSpell(SPELL_TORMENT_PRE_VISUAL);
                DoCastSelf(SPELL_TORMENT_ACTIVE, true);
            }

            LookForVictim();
            context.Repeat(ShardLooksEvery);
        });
    }

    void KilledUnit(Unit* who) override
    {
        if (Creature* baleroc = _instance ? _instance->GetCreature(DATA_BALEROC) : nullptr)
            if (baleroc->IsAlive() && baleroc->IsAIEnabled)
                baleroc->AI()->KilledUnit(who);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void LookForVictim()
    {
        Player* nearest = nullptr;
        Player* current = nullptr;
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || !player->IsAlive() || player->IsGameMaster() || !me->IsWithinDist(player, TormentRange))
                continue;

            if (player->GetGUID() == _victimGUID)
                current = player;

            if (!nearest || me->GetDistance(player) < me->GetDistance(nearest))
                nearest = player;
        }

        if (!nearest)
        {
            if (me->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                me->InterruptNonMeleeSpells(true);
            _victimGUID.Clear();

            _sinceWave += ShardLooksEvery;
            if (_sinceWave >= WaveOfTormentEvery)
            {
                _sinceWave = 0ms;
                DoCastAOE(SPELL_WAVE_OF_TORMENT, true);
            }
            return;
        }

        _sinceWave = 0ms;
        if (current && me->GetCurrentSpell(CURRENT_CHANNELED_SPELL) &&
            me->GetDistance(current) < me->GetDistance(nearest) + TormentSwitchYards)
            return;

        me->InterruptNonMeleeSpells(true);
        _victimGUID = nearest->GetGUID();
        DoCast(nearest, SPELL_TORMENT_CHANNEL);
    }

    InstanceScript* _instance;
    ObjectGuid _victimGUID;
    Milliseconds _sinceWave = 0ms;
};

bool IsNoLivingPlayer(WorldObject* object)
{
    Player* player = object->ToPlayer();
    return !player || !player->IsAlive() || player->IsGameMaster();
}

// 99259 - Shards of Torment: one shard among the melee, in 25-man raids another one among the ranged
class spell_baleroc_shards_of_torment : public SpellScript
{
    PrepareSpellScript(spell_baleroc_shards_of_torment);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SHARDS_OF_TORMENT_SUMMON });
    }

    static WorldObject* TakeOne(std::list<WorldObject*>& first, std::list<WorldObject*>& second)
    {
        std::list<WorldObject*>& list = first.empty() ? second : first;
        if (list.empty())
            return nullptr;

        WorldObject* target = Acore::Containers::SelectRandomContainerElement(list);
        list.remove(target);
        return target;
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if(IsNoLivingPlayer);

        // The tanks only if there is nobody else
        Unit* caster = GetCaster();
        std::list<WorldObject*> others = targets;
        others.remove_if([caster](WorldObject* target)
        {
            return target == caster->GetVictim() || target->ToUnit()->HasAura(SPELL_BLAZE_OF_GLORY);
        });
        if (others.empty())
            others = targets;

        std::list<WorldObject*> melee, ranged;
        for (WorldObject* target : others)
            (caster->IsWithinMeleeRange(target->ToUnit()) ? melee : ranged).push_back(target);

        targets.clear();
        if (WorldObject* target = TakeOne(melee, ranged))
            targets.push_back(target);

        if (caster->GetMap()->Is25ManRaid())
            if (WorldObject* target = TakeOne(ranged, melee))
                targets.push_back(target);
    }

    void HandleDummy(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        GetCaster()->CastSpell(GetHitUnit(), SPELL_SHARDS_OF_TORMENT_SUMMON, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_baleroc_shards_of_torment::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_baleroc_shards_of_torment::HandleDummy, EFFECT_0,
            SPELL_EFFECT_DUMMY);
    }
};

// 99256, 100230, 100231, 100232 - Torment: the damage grows with every stack
class spell_baleroc_torment : public SpellScript
{
    PrepareSpellScript(spell_baleroc_torment);

    void MultiplyDamage()
    {
        SetHitDamage(GetHitDamage() * std::max<int32>(GetHitUnit()->GetAuraCount(GetSpellInfo()->Id), 1));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_baleroc_torment::MultiplyDamage);
    }
};

class spell_baleroc_torment_aura : public AuraScript
{
    PrepareAuraScript(spell_baleroc_torment_aura);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_TORMENTED, SPELL_VITAL_SPARK });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (boss_baleroc* baleroc = GetBalerocInCombat(GetTarget()))
            baleroc->SetGUID(GetTarget()->GetGUID(), GUID_TORMENTED);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_DEATH || !GetBalerocInCombat(GetTarget()))
            return;

        GetTarget()->CastSpell(GetTarget(), SPELL_TORMENTED, true);
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        HealInfo const* heal = eventInfo.GetHealInfo();
        return heal && heal->GetHealer() && heal->GetHealer()->IsPlayer() && heal->GetSpellInfo() &&
            !heal->GetSpellInfo()->IsAffectingArea();
    }

    void HandleProc(ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        if (boss_baleroc* baleroc = GetBalerocInCombat(GetTarget()))
            baleroc->GiveVitalSparks(eventInfo.GetHealInfo()->GetHealer()->ToPlayer(), GetStackAmount());
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_baleroc_torment_aura::HandleApply, EFFECT_1, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_baleroc_torment_aura::HandleRemove, EFFECT_1, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
        DoCheckProc += AuraCheckProcFn(spell_baleroc_torment_aura::CheckProc);
        OnProc += AuraProcFn(spell_baleroc_torment_aura::HandleProc);
    }
};

// 99252 - Blaze of Glory: heals on this player light the Vital Flame of their healer, and are stronger while it burns
class spell_baleroc_blaze_of_glory : public AuraScript
{
    PrepareAuraScript(spell_baleroc_blaze_of_glory);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_VITAL_SPARK, SPELL_VITAL_FLAME });
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        HealInfo const* heal = eventInfo.GetHealInfo();
        return heal && heal->GetHealer() && heal->GetHealer()->IsPlayer() && heal->GetSpellInfo() &&
            !heal->GetSpellInfo()->IsAffectingArea();
    }

    void HandleProc(ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        Unit* target = GetTarget();
        boss_baleroc* baleroc = GetBalerocInCombat(target);
        if (!baleroc)
            return;

        HealInfo const* heal = eventInfo.GetHealInfo();
        Player* healer = heal->GetHealer()->ToPlayer();
        uint32 const percent = baleroc->UseVitalSparks(healer);
        SpellInfo const* vitalFlame = sSpellMgr->GetSpellInfo(SPELL_VITAL_FLAME);
        if (!percent || !heal->GetHeal() || !target->IsAlive() || !vitalFlame)
            return;

        HealInfo extra(healer, target, CalculatePct(heal->GetHeal(), percent), vitalFlame,
            vitalFlame->GetSchoolMask());
        healer->HealBySpell(extra);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(spell_baleroc_blaze_of_glory::CheckProc);
        OnProc += AuraProcFn(spell_baleroc_blaze_of_glory::HandleProc);
    }
};

// 99489 - Tormented (heroic): goes over to everybody who stands too close
class spell_baleroc_tormented_heroic : public SpellScript
{
    PrepareSpellScript(spell_baleroc_tormented_heroic);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        // Not on somebody who has it already: two players side by side would renew it for ever
        targets.remove_if([](WorldObject* target)
        {
            return IsNoLivingPlayer(target) || HasDifficultyAura(target->ToUnit(), SPELL_TORMENTED);
        });
    }

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        GetHitUnit()->CastSpell(GetHitUnit(), SPELL_TORMENTED, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_baleroc_tormented_heroic::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
        OnEffectHitTarget += SpellEffectFn(spell_baleroc_tormented_heroic::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 99353 - Decimating Strike
class spell_baleroc_decimating_strike : public SpellScript
{
    PrepareSpellScript(spell_baleroc_decimating_strike);

    void ChangeDamage()
    {
        // Not reduced by anything
        int32 const share = static_cast<int32>(CalculatePct(GetHitUnit()->GetMaxHealth(),
            GetSpellInfo()->Effects[EFFECT_0].CalcValue()));
        SetHitDamage(std::max(share, GetSpellInfo()->Effects[EFFECT_2].CalcValue()));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_baleroc_decimating_strike::ChangeDamage);
    }
};

// 99515 - Countdown (heroic): links two players
class spell_baleroc_countdown : public SpellScript
{
    PrepareSpellScript(spell_baleroc_countdown);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_COUNTDOWN_AURA, SPELL_COUNTDOWN_LINK });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if(IsNoLivingPlayer);
        if (Unit* victim = GetCaster()->GetVictim())
            targets.remove(victim);

        if (targets.size() < 2)
        {
            targets.clear();
            return;
        }

        Acore::Containers::RandomResize(targets, 2);
        _first = targets.front()->GetGUID();
        _second = targets.back()->GetGUID();
    }

    void HandleDummy(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        GetCaster()->CastSpell(GetHitUnit(), SPELL_COUNTDOWN_AURA, true);
    }

    void CastLink()
    {
        Unit* first = ObjectAccessor::GetUnit(*GetCaster(), _first);
        Unit* second = ObjectAccessor::GetUnit(*GetCaster(), _second);
        if (first && second)
            first->CastSpell(second, SPELL_COUNTDOWN_LINK, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_baleroc_countdown::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_baleroc_countdown::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        AfterCast += SpellCastFn(spell_baleroc_countdown::CastLink);
    }

    ObjectGuid _first;
    ObjectGuid _second;
};

// 99516 - Countdown: explodes if the two have not met
class spell_baleroc_countdown_aura : public AuraScript
{
    PrepareAuraScript(spell_baleroc_countdown_aura);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_COUNTDOWN_LINK, SPELL_COUNTDOWN_EXPLOSION });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_COUNTDOWN_LINK);
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE && GetBalerocInCombat(GetTarget()))
            GetTarget()->CastSpell(static_cast<Unit*>(nullptr), SPELL_COUNTDOWN_EXPLOSION, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_baleroc_countdown_aura::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 99517 - Countdown: five times a second each of the two looks for the other one
class spell_baleroc_countdown_proximity : public SpellScript
{
    PrepareSpellScript(spell_baleroc_countdown_proximity);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove(GetCaster());
        targets.remove_if([](WorldObject* target)
        {
            return !target->ToUnit() || !target->ToUnit()->HasAura(SPELL_COUNTDOWN_AURA);
        });
    }

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        for (Unit* unit : { GetHitUnit(), GetCaster() })
        {
            unit->RemoveAurasDueToSpell(SPELL_COUNTDOWN_LINK);
            unit->RemoveAurasDueToSpell(SPELL_COUNTDOWN_AURA);
        }
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_baleroc_countdown_proximity::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
        OnEffectHitTarget += SpellEffectFn(spell_baleroc_countdown_proximity::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

class achievement_share_the_pain : public AchievementCriteriaScript
{
public:
    achievement_share_the_pain() : AchievementCriteriaScript("achievement_share_the_pain") { }

    bool OnCheck(Player* /*source*/, Unit* target, uint32 /*criteriaId*/) override
    {
        Creature* baleroc = target ? target->ToCreature() : nullptr;
        return baleroc && baleroc->IsAIEnabled && baleroc->AI()->GetData(DATA_SHARE_THE_PAIN) != 0;
    }
};
}

void AddSC_boss_baleroc()
{
    using namespace Firelands;
    using namespace Firelands::Baleroc;
    RegisterFirelandsCreatureAI(boss_baleroc);
    RegisterFirelandsCreatureAI(npc_shard_of_torment);

    RegisterSpellScript(spell_baleroc_shards_of_torment);
    RegisterSpellAndAuraScriptPair(spell_baleroc_torment, spell_baleroc_torment_aura);
    RegisterSpellScript(spell_baleroc_blaze_of_glory);
    RegisterSpellScript(spell_baleroc_tormented_heroic);
    RegisterSpellScript(spell_baleroc_decimating_strike);
    RegisterSpellScript(spell_baleroc_countdown);
    RegisterSpellScript(spell_baleroc_countdown_aura);
    RegisterSpellScript(spell_baleroc_countdown_proximity);

    new achievement_share_the_pain();
}
