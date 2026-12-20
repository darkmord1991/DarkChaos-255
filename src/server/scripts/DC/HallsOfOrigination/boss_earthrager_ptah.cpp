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

// DarkChaos downport of Earthrager Ptah (Halls of Origination) from CataTC 4.3.4. AC deltas vs the source:
//   * the server-side spells 75517 (Tumultuous Earthstorm, 50 s) and 75550 (Summon Quicksand, 20 s) are not in this
//     Spell.dbc: Ptah summons 40406 / 40503 himself
//   * _DespawnAtEvade -> FAIL + despawn with a 30 s respawn
//   * UNIT_FLAG_IMMUNE is not used by this core; Ptah Explosion's own school immunity covers it
//   * achievement_straw_broke_camels_back (achievement 5294, criteria 15989) -> the player rides one of the
//     instance's camels (39443, Ride Vehicle 89397) or a camel mount (the DC copies 300726 / 350202-350204, or Cata's
//     88748-88750)

#include "AchievementCriteriaScript.h"
#include "Containers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "Weather.h"
#include "halls_of_origination.h"
#include <array>

namespace HallsOfOrigination::EarthRagerPtah
{
enum Texts
{
    SAY_DEATH       = 0,
    SAY_AGGRO       = 1,
    SAY_PLAYER_KILL = 2,
    SAY_SPECIAL     = 3
};

enum Events
{
    // Earthrager Ptah
    EVENT_RAGING_SMASH = 1,
    EVENT_FLAME_BOLT,
    EVENT_EARTH_SPIKE,
    EVENT_PTAH_EXPLODE,
    EVENT_TUMULTUOUS_SAND_STORM,
    EVENT_QUICKSAND,

    // Beetle Stalker
    EVENT_SUMMON_JEWELED_SCARAB
};

enum Spells
{
    // Fight
    SPELL_RAGING_SMASH              = 83650,
    SPELL_FLAME_BOLT                = 77370,
    SPELL_EARTH_SPIKE_WARN          = 94974,

    // Disperse
    SPELL_SANDSTORM                 = 75491,
    SPELL_PTAH_EXPLOSION            = 75519,

    // Tumultuous Earthstorm
    SPELL_CONSUME                   = 89633
};

enum Phases
{
    PHASE_FIGHT                     = 1,
    PHASE_EARTHSTORM                = 2
};

enum Sounds
{
    SOUND_PTAH_EARTHQUAKE           = 18908
};

// Durations of the server-side summon spells (75517 index 245, 75550 index 18)
uint32 const TumultuousEarthstormDuration = 50 * IN_MILLISECONDS;
uint32 const QuicksandDuration            = 20 * IN_MILLISECONDS;

struct boss_earthrager_ptah : public BossAI
{
    boss_earthrager_ptah(Creature* creature) : BossAI(creature, DATA_EARTHRAGER_PTAH), _hasDispersed(false),
        _summonCount(0), _summonsDeadCount(0) { }

    void Reset() override
    {
        _Reset();
        _hasDispersed = false;
        _summonCount = 0;
        _summonsDeadCount = 0;
        _addGUIDs.clear();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        Talk(SAY_AGGRO);
        ScheduleFightEvents();
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_PLAYER_KILL);
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(SAY_DEATH);
        me->GetMap()->SetZoneWeather(AREA_TOMB_OF_THE_EARTHRAGER, WEATHER_STATE_FOG, 0.0f);
        _JustDied();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        summons.DespawnAll();
        me->GetMap()->SetZoneWeather(AREA_TOMB_OF_THE_EARTHRAGER, WEATHER_STATE_FOG, 0.0f);
        _EnterEvadeMode(why);
        instance->SetBossState(DATA_EARTHRAGER_PTAH, FAIL);
        me->DespawnOrUnsummon(0ms, 30s);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damagetype*/,
        SpellSchoolMask /*damageSchoolMask*/) override
    {
        // About to die? One-hit cases...
        if (damage >= me->GetHealth())
            return;

        // Earthquake phase happens at 50% health remaining.
        if (!_hasDispersed && me->HealthBelowPctDamaged(50, damage))
            EnterDispersePhase();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_PTAH_ADD_DIED)
            return;

        _summonsDeadCount++;
        if (_summonsDeadCount == _summonCount)
            ExitDispersePhase();
    }

    void JustSummoned(Creature* summon) override
    {
        switch (summon->GetEntry())
        {
            case NPC_DUSTBONE_HORROR:
            case NPC_JEWELED_SCARAB:
                summon->SetReactState(REACT_PASSIVE);
                if (summon->IsAIEnabled)
                    summon->AI()->DoZoneInCombat();
                _addGUIDs.push_back(summon->GetGUID());
                _summonCount++;
                break;
            case NPC_TUMULTOUS_EARTHSTORM:
                // The event lives on the summon's own event list, so it cannot outlive it
                summon->m_Events.AddEventAtOffset([summon]()
                {
                    summon->CastSpell(summon, SPELL_CONSUME);
                    summon->GetMotionMaster()->MoveRandom(30.0f);
                }, 3600ms);
                break;
            default:
                break;
        }
        summons.Summon(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim() || !CheckInRoom())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_RAGING_SMASH:
                    DoCastVictim(SPELL_RAGING_SMASH);
                    events.Repeat(19s);
                    break;
                case EVENT_FLAME_BOLT:
                    DoCastSelf(SPELL_FLAME_BOLT);
                    events.Repeat(21s);
                    break;
                case EVENT_EARTH_SPIKE:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        DoCast(target, SPELL_EARTH_SPIKE_WARN);
                    events.Repeat(15s);
                    break;
                case EVENT_PTAH_EXPLODE:
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_UPDATE_PRIORITY, me, 0);
                    Talk(SAY_SPECIAL);
                    DoCastSelf(SPELL_PTAH_EXPLOSION);

                    for (ObjectGuid const& guid : _addGUIDs)
                    {
                        if (Creature* add = ObjectAccessor::GetCreature(*me, guid))
                        {
                            add->SetReactState(REACT_AGGRESSIVE);
                            if (add->IsAIEnabled)
                                add->AI()->DoZoneInCombat();
                        }
                    }

                    if (IsHeroic())
                        events.ScheduleEvent(EVENT_TUMULTUOUS_SAND_STORM, 2500ms, 0, PHASE_EARTHSTORM);
                    break;
                case EVENT_QUICKSAND:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        me->SummonCreature(NPC_QUICKSAND, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                            QuicksandDuration);
                    events.Repeat(21s);
                    break;
                case EVENT_TUMULTUOUS_SAND_STORM:
                    me->SummonCreature(NPC_TUMULTOUS_EARTHSTORM, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
                        TumultuousEarthstormDuration);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    void ScheduleFightEvents()
    {
        events.SetPhase(PHASE_FIGHT);
        events.ScheduleEvent(EVENT_RAGING_SMASH, 7s, 0, PHASE_FIGHT);
        events.ScheduleEvent(EVENT_FLAME_BOLT, 8s, 0, PHASE_FIGHT);
        events.ScheduleEvent(EVENT_EARTH_SPIKE, 15s, 0, PHASE_FIGHT);
    }

    void EnterDispersePhase()
    {
        _hasDispersed = true;

        me->SetReactState(REACT_PASSIVE);
        me->CastStop();
        me->AttackStop();
        me->GetMap()->SetZoneWeather(AREA_TOMB_OF_THE_EARTHRAGER, WEATHER_STATE_LIGHT_SANDSTORM, 1.0f);
        DoCastSelf(SPELL_SANDSTORM);
        instance->SetData(DATA_SUMMON_SANDSTORM_ADDS, IN_PROGRESS);

        events.SetPhase(PHASE_EARTHSTORM);
        events.ScheduleEvent(EVENT_PTAH_EXPLODE, 6s, 0, PHASE_EARTHSTORM);
        events.ScheduleEvent(EVENT_QUICKSAND, 10s, 0, PHASE_EARTHSTORM);
    }

    void ExitDispersePhase()
    {
        me->RemoveAurasDueToSpell(SPELL_PTAH_EXPLOSION);
        me->GetMap()->SetZoneWeather(AREA_TOMB_OF_THE_EARTHRAGER, WEATHER_STATE_FOG, 0.0f);
        me->SetReactState(REACT_AGGRESSIVE);

        instance->SendEncounterUnit(ENCOUNTER_FRAME_UPDATE_PRIORITY, me, 2);
        ScheduleFightEvents();
    }

    bool _hasDispersed;
    uint8 _summonCount;
    uint8 _summonsDeadCount;
    GuidVector _addGUIDs;
};

struct npc_ptah_beetle_stalker : public ScriptedAI
{
    npc_ptah_beetle_stalker(Creature* creature) : ScriptedAI(creature) { }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_BEETLE_BURROW)
            _events.ScheduleEvent(EVENT_SUMMON_JEWELED_SCARAB, 5s, 6s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_SUMMON_JEWELED_SCARAB && me->HasAura(SPELL_BEETLE_BURROW))
            {
                DoCastAOE(SPELL_SUMMON_JEWELED_SCARAB);
                me->RemoveAurasDueToSpell(SPELL_BEETLE_BURROW);
            }
        }
    }

private:
    EventMap _events;
};

// 75540, 89881 - Flame Bolt
class spell_earthrager_ptah_flame_bolt : public SpellScript
{
    PrepareSpellScript(spell_earthrager_ptah_flame_bolt);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        uint32 const size = GetCaster()->GetMap()->IsHeroic() ? 3 : 2;
        if (targets.size() > size)
            Acore::Containers::RandomResize(targets, size);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_earthrager_ptah_flame_bolt::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 75491 - Sandstorm
class spell_earthrager_ptah_sandstorm : public SpellScript
{
    PrepareSpellScript(spell_earthrager_ptah_sandstorm);

    void PlaySoundID(SpellEffIndex /*effIndex*/)
    {
        if (Player* player = GetHitPlayer())
            GetCaster()->PlayDirectSound(SOUND_PTAH_EARTHQUAKE, player);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_earthrager_ptah_sandstorm::PlaySoundID, EFFECT_0,
            SPELL_EFFECT_APPLY_AURA);
    }
};

// 75519 - Ptah Explosion
class spell_earthrager_ptah_explosion : public AuraScript
{
    PrepareAuraScript(spell_earthrager_ptah_explosion);

    void SetFlags(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT);
        target->SetUnitFlag2(UNIT_FLAG2_FEIGN_DEATH);
    }

    void RemoveFlags(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT);
        target->RemoveUnitFlag2(UNIT_FLAG2_FEIGN_DEATH);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_earthrager_ptah_explosion::SetFlags, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_earthrager_ptah_explosion::RemoveFlags, EFFECT_0,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 75378 - Consume
class spell_earthrager_ptah_consume : public SpellScript
{
    PrepareSpellScript(spell_earthrager_ptah_consume);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Unit const* unit = target->ToUnit();
            return !unit || unit->GetVehicle() || !unit->movespline->Finalized();
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_earthrager_ptah_consume::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// Straw That Broke the Camel's Back (achievement 5294, criteria 15989): Ptah dies while the player rides a camel,
// one of the instance's (mounted before the pull: the instance takes their spell click away while Ptah fights) or
// his own. Heroic only, by the criteria's map difficulty row.
std::array<uint32, 7> const CamelMountSpells = { 300726, 350202, 350203, 350204, 88748, 88749, 88750 };

class achievement_straw_broke_camels_back : public AchievementCriteriaScript
{
public:
    achievement_straw_broke_camels_back() : AchievementCriteriaScript("achievement_straw_broke_camels_back") { }

    bool OnCheck(Player* source, Unit* /*target*/, uint32 /*criteriaId*/) override
    {
        if (!source)
            return false;

        if (Unit* camel = source->GetVehicleBase())
            if (camel->GetEntry() == NPC_HOO_CAMEL)
                return true;

        if (!source->IsMounted())
            return false;

        for (uint32 spellId : CamelMountSpells)
            if (source->HasAura(spellId))
                return true;

        return false;
    }
};
}

void AddSC_boss_earthrager_ptah()
{
    using namespace HallsOfOrigination;
    using namespace HallsOfOrigination::EarthRagerPtah;
    RegisterHallsOfOriginationCreatureAI(boss_earthrager_ptah);
    RegisterHallsOfOriginationCreatureAI(npc_ptah_beetle_stalker);
    RegisterSpellScript(spell_earthrager_ptah_flame_bolt);
    RegisterSpellScript(spell_earthrager_ptah_sandstorm);
    RegisterSpellScript(spell_earthrager_ptah_explosion);
    RegisterSpellScript(spell_earthrager_ptah_consume);
    new achievement_straw_broke_camels_back();
}
