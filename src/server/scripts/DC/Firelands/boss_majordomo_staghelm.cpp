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

// Ported from CataTC 4.3.4 (Kalimdor/Firelands/boss_majordomo_staghelm.cpp); number and places of the Burning Orbs from
// the Legends-of-Azeroth family (same path). Timers: BigWigs_Cataclysm / DBM-Cataclysm. AC deltas against CataTC:
//   * The form controller (98386, 98399) is an event of the AI: every 0.8 s it looks whether enough players stand
//     together, and three equal looks in a row change the form.
//   * Energy is a timer per number of Adrenaline stacks (SpecialTimers); the energy bar only shows it. Adrenaline
//     itself is set by the AI, because the triggered effects of Flame Scythe and Leaping Flames have no target here.
//   * Leaping Flames: the AI takes the target instead of 101165 and lights the ground where the jump ends.
//   * Aura 276 (more damage for a mechanic, Fury) is not implemented in this core: the spell scripts add it.
//   * Flame Scythe is divided among the targets by its script.
//   * Concentration (heroic) needs alternate power: here a hidden counter per player in the AI, plus the four auras
//     of the original (25, 50, 75, 100). It is lost to every fire spell of this fight, as in Cata.
//   * After a wipe he comes back at the place he fights at (FirelandsBossAI), without his speech and his druids.

#include "Containers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "firelands.h"

namespace Firelands::MajordomoStaghelm
{
// Numbers to calibrate
uint32 constexpr ClusteredPlayers10         = 7;
uint32 constexpr ClusteredPlayers25         = 18;
float constexpr ClusterRadius               = 8.0f;
uint8 constexpr TicksToChangeForm           = 3;
uint8 constexpr FormsBeforeDruid            = 2;        // the third change brings the druid back
int32 constexpr FuryPctPerStack             = 8;
uint32 constexpr BurningOrbs10              = 2;
uint32 constexpr BurningOrbs25              = 5;
Milliseconds constexpr FirstSeedAfter       = 10s;      // and one more every SeedStep
Milliseconds constexpr SeedStep10           = 5s;
Milliseconds constexpr SeedStep25           = 2s;
uint32 constexpr ConcentrationPerSecond     = 5;
uint32 constexpr ConcentrationMax           = 100;
float constexpr LeapingFlamesRange          = 80.0f;
float constexpr FightRange                  = 150.0f;

Milliseconds constexpr ClumpCheckEvery      = 800ms;
Milliseconds constexpr EnergyShownEvery     = 500ms;
Milliseconds constexpr LeapLandsAtLatest    = 3s;

// Time to the next Flame Scythe / Leaping Flames, by stacks of Adrenaline (DBM); the last one goes on for ever
Milliseconds constexpr SpecialTimers[] =
{
    17300ms, 14400ms, 12000ms, 10900ms, 9600ms, 8400ms, 8400ms, 7200ms, 7200ms, 6000ms, 6000ms, 6000ms, 6000ms,
    4900ms, 4900ms, 4900ms, 4900ms, 4900ms, 3700ms
};

enum Spells
{
    SPELL_ZERO_ENERGY_ZERO_REGEN    = 72242,
    SPELL_SCORPION_FORM             = 98379,
    SPELL_CAT_FORM                  = 98374,
    SPELL_FURY                      = 97235,
    SPELL_ADRENALINE                = 97238,
    SPELL_FLAME_SCYTHE              = 98474,
    SPELL_LEAPING_FLAMES            = 98476,
    SPELL_LEAPING_FLAMES_SUMMON     = 101222,
    SPELL_LEAPING_FLAMES_GROUND     = 98535,
    SPELL_FIERY_CYCLONE             = 98443,
    SPELL_SEARING_SEEDS             = 98450,
    SPELL_SEARING_SEED              = 98620,
    SPELL_BURNING_ORBS              = 98451,
    SPELL_BURNING_ORB               = 98583,

    // Spirit of the Flame
    SPELL_STUN_AND_HATE             = 101224,

    // Players, heroic
    SPELL_UNCOMMON_CONCENTRATION    = 98254,
    SPELL_RARE_CONCENTRATION        = 98253,
    SPELL_EPIC_CONCENTRATION        = 98252,
    SPELL_LEGENDARY_CONCENTRATION   = 98245
};

uint32 const ConcentrationAuras[] =
{
    0, SPELL_UNCOMMON_CONCENTRATION, SPELL_RARE_CONCENTRATION, SPELL_EPIC_CONCENTRATION, SPELL_LEGENDARY_CONCENTRATION
};

enum Events
{
    EVENT_CLUMP_CHECK               = 1,
    EVENT_SPECIAL                   = 2,
    EVENT_SHOW_ENERGY               = 3,
    EVENT_SHOW_ADRENALINE           = 4,
    EVENT_LEAP_LANDED               = 5,
    EVENT_CONCENTRATION             = 6,
    EVENT_BERSERK                   = 7
};

enum Texts
{
    SAY_INTRO                       = 0,
    SAY_SCORPION_FORM               = 1,
    EMOTE_SCORPION_FORM             = 2,
    SAY_CAT_FORM                    = 3,
    EMOTE_CAT_FORM                  = 4,
    SAY_SEARING_SEEDS               = 5,
    EMOTE_SEARING_SEEDS             = 6,
    SAY_BURNING_ORBS                = 7,
    EMOTE_BURNING_ORBS              = 8,
    SAY_SLAY                        = 9,
    SAY_DEATH                       = 10,
    SAY_BALEROC_DIED_1              = 11,
    SAY_BALEROC_DIED_2              = 12,
    SAY_BALEROC_DIED_3              = 13
};

enum Misc
{
    POINT_INTRO                     = 1,
    GUID_BURNED                     = 1     // SetGUID: this player loses the concentration
};

enum class Form : uint8
{
    Druid,
    Cat,
    Scorpion
};

// Around the middle of his platform
Position const BurningOrbPositions[] =
{
    { 468.600f,  -20.167f, 78.950f, 0.0f },
    { 434.693f,  -14.543f, 79.000f, 0.0f },
    { 384.831f,  -64.045f, 79.000f, 0.0f },
    { 411.289f, -101.455f, 79.000f, 0.0f },
    { 451.879f, -104.702f, 79.000f, 0.0f }
};

float constexpr DruidsRange                 = 250.0f;
float constexpr IntroSpeed                  = 5.0f;
Milliseconds constexpr IntroAtLatest        = 20s;

struct boss_majordomo_staghelm : public FirelandsBossAI
{
    boss_majordomo_staghelm(Creature* creature) : FirelandsBossAI(creature, DATA_MAJORDOMO_STAGHELM)
    {
        // Summoned on his balcony far away from everybody, and he has to be there when Baleroc dies
        me->setActive(true);
    }

    void Reset() override
    {
        _Reset();
        _form = Form::Druid;
        _firstForm = true;
        _formsSinceDruid = 0;
        _clusteredTicks = 0;
        _splitTicks = 0;
        _adrenaline = 0;
        _leaping = false;
        _concentration.clear();

        me->setPowerType(POWER_ENERGY);
        me->SetMaxPower(POWER_ENERGY, 100);
        me->SetPower(POWER_ENERGY, 0);
        DoCastSelf(SPELL_ZERO_ENERGY_ZERO_REGEN, true);

        // On the balcony he cannot be attacked; the instance summons him below if his druids are dead already
        _onBalcony = me->GetExactDist2d(MajordomoFightPosition) > 10.0f;
        me->SetImmuneToAll(_onBalcony);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        events.ScheduleEvent(EVENT_CLUMP_CHECK, ClumpCheckEvery);
        events.ScheduleEvent(EVENT_SHOW_ENERGY, EnergyShownEvery);
        events.ScheduleEvent(EVENT_BERSERK, 10min);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_CONCENTRATION, 1s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        FirelandsBossAI::EnterEvadeMode(why);
        if (me->IsAlive())
            CleanUp();
    }

    void JustDied(Unit* killer) override
    {
        FirelandsBossAI::JustDied(killer);
        CleanUp();
        Talk(SAY_DEATH);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY, victim);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        summon->SetCorpseDelay(0);

        if (summon->GetEntry() == NPC_SPIRIT_OF_THE_FLAME)
        {
            summon->CastSpell(summon, SPELL_STUN_AND_HATE, true);
            summon->m_Events.AddEventAtOffset([summon]
            {
                if (summon->IsAlive() && summon->IsAIEnabled)
                    summon->AI()->DoZoneInCombat();
            }, 1500ms);
        }
        else
            DoZoneInCombat(summon);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_BALEROC_DIED:
                if (!_onBalcony)
                    break;

                _intro.Schedule(10s, [this](TaskContext context)
                {
                    Talk(SAY_BALEROC_DIED_1 + context.GetRepeatCounter());
                    if (context.GetRepeatCounter() < SAY_BALEROC_DIED_3 - SAY_BALEROC_DIED_1)
                        context.Repeat(11s);
                });
                break;
            case ACTION_DRUID_OF_THE_FLAME_DIED:
            {
                if (_druidsDead || !_onBalcony)
                    break;

                std::list<Creature*> druids;
                me->GetCreatureListWithEntryInGrid(druids, NPC_DRUID_OF_THE_FLAME, DruidsRange);
                for (Creature* druid : druids)
                    if (druid->IsAlive())
                        return;

                _druidsDead = true;
                _intro.CancelAll();
                Talk(SAY_INTRO);
                me->GetMotionMaster()->MovePoint(POINT_INTRO, MajordomoFightPosition, FORCED_MOVEMENT_NONE, IntroSpeed);
                _intro.Schedule(IntroAtLatest, [this](TaskContext /*context*/)
                {
                    if (!_onBalcony)
                        return;

                    me->GetMotionMaster()->Clear();
                    me->NearTeleportTo(MajordomoFightPosition.GetPositionX(), MajordomoFightPosition.GetPositionY(),
                        MajordomoFightPosition.GetPositionZ(), MajordomoFightPosition.GetOrientation());
                    AllowCombat();
                });
                break;
            }
            default:
                break;
        }
    }

    // For the instance: 1 as soon as all his druids are dead
    uint32 GetData(uint32 type) const override
    {
        return type == DATA_MAJORDOMO_STAGHELM && _druidsDead ? 1 : 0;
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != GUID_BURNED)
            return;

        auto const itr = _concentration.find(guid);
        if (itr == _concentration.end())
            return;

        if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
            player->RemoveAurasDueToSpell(ConcentrationAuras[ConcentrationLevel(itr->second)]);
        itr->second = 0;
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == POINT_INTRO && _onBalcony)
            _intro.Schedule(1s, [this](TaskContext /*context*/) { AllowCombat(); });
        else if (type == EFFECT_MOTION_TYPE && _leaping)
            events.RescheduleEvent(EVENT_LEAP_LANDED, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _intro.Update(diff);
        FirelandsBossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CLUMP_CHECK:
                CheckForm();
                events.ScheduleEvent(EVENT_CLUMP_CHECK, ClumpCheckEvery);
                break;
            case EVENT_SPECIAL:
                if (_form == Form::Scorpion)
                    DoCastVictim(SPELL_FLAME_SCYTHE, true);
                else if (_form == Form::Cat)
                    LeapingFlames();
                else
                    break;

                ++_adrenaline;
                events.ScheduleEvent(EVENT_SHOW_ADRENALINE, 500ms);
                events.ScheduleEvent(EVENT_SPECIAL, GetSpecialTimer());
                break;
            case EVENT_SHOW_ENERGY:
                ShowEnergy();
                events.ScheduleEvent(EVENT_SHOW_ENERGY, EnergyShownEvery);
                break;
            case EVENT_SHOW_ADRENALINE:
                if (_adrenaline)
                    me->SetAuraStack(SPELL_ADRENALINE, me, std::min<uint32>(_adrenaline, 255));
                break;
            case EVENT_LEAP_LANDED:
                if (!_leaping)
                    break;

                _leaping = false;
                me->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(),
                    SPELL_LEAPING_FLAMES_GROUND, true);
                break;
            case EVENT_CONCENTRATION:
                GiveConcentration();
                events.ScheduleEvent(EVENT_CONCENTRATION, 1s);
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_BERSERK, true);
                break;
            default:
                break;
        }
    }

private:
    static uint32 ConcentrationLevel(uint32 concentration)
    {
        return std::min(concentration, ConcentrationMax) * 4 / ConcentrationMax;
    }

    Milliseconds GetSpecialTimer() const
    {
        return SpecialTimers[std::min<std::size_t>(_adrenaline, std::size(SpecialTimers) - 1)];
    }

    void AllowCombat()
    {
        _onBalcony = false;
        _intro.CancelAll();
        // He comes back here after a wipe
        me->SetHomePosition(MajordomoFightPosition);
        me->SetImmuneToAll(false);
    }

    bool ArePlayersClustered() const
    {
        std::vector<Player const*> players;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player const* player = ref.GetSource())
                if (player->IsAlive() && !player->IsGameMaster() && me->IsWithinDist(player, FightRange))
                    players.push_back(player);

        std::size_t const needed = Is25ManRaid() ? ClusteredPlayers25 : ClusteredPlayers10;
        if (players.size() < needed)
            return false;

        for (Player const* player : players)
        {
            // The player in the middle counts as well
            auto const close = std::count_if(players.begin(), players.end(), [player](Player const* other)
            {
                return player->GetExactDist2d(other) <= ClusterRadius;
            });
            if (static_cast<std::size_t>(close) >= needed)
                return true;
        }

        return false;
    }

    void CheckForm()
    {
        if (ArePlayersClustered())
        {
            _clusteredTicks = std::min<uint8>(_clusteredTicks + 1, TicksToChangeForm);
            _splitTicks = 0;
        }
        else
        {
            _splitTicks = std::min<uint8>(_splitTicks + 1, TicksToChangeForm);
            _clusteredTicks = 0;
        }

        if (_leaping)
            return;

        if (_clusteredTicks >= TicksToChangeForm && _form != Form::Scorpion)
            ChangeForm(Form::Scorpion);
        else if (_splitTicks >= TicksToChangeForm && _form != Form::Cat)
            ChangeForm(Form::Cat);
    }

    void ChangeForm(Form next)
    {
        Form const last = _form;
        if (_formsSinceDruid >= FormsBeforeDruid)
            next = Form::Druid;

        _form = next;
        _adrenaline = 0;
        events.CancelEvent(EVENT_SPECIAL);
        events.CancelEvent(EVENT_SHOW_ADRENALINE);
        me->RemoveAurasDueToSpell(SPELL_ADRENALINE);
        me->RemoveAurasDueToSpell(SPELL_SCORPION_FORM);
        me->RemoveAurasDueToSpell(SPELL_CAT_FORM);
        ShowEnergy();

        if (next == Form::Druid)
        {
            _formsSinceDruid = 0;
            DoCastAOE(SPELL_FIERY_CYCLONE, true);
            if (last == Form::Cat)
            {
                Talk(SAY_SEARING_SEEDS);
                Talk(EMOTE_SEARING_SEEDS);
                DoCastAOE(SPELL_SEARING_SEEDS);
            }
            else
            {
                Talk(SAY_BURNING_ORBS);
                Talk(EMOTE_BURNING_ORBS);
                DoCastSelf(SPELL_BURNING_ORBS);
            }
            return;
        }

        ++_formsSinceDruid;
        bool const scorpion = next == Form::Scorpion;
        Talk(scorpion ? SAY_SCORPION_FORM : SAY_CAT_FORM);
        Talk(scorpion ? EMOTE_SCORPION_FORM : EMOTE_CAT_FORM);
        DoCastSelf(scorpion ? SPELL_SCORPION_FORM : SPELL_CAT_FORM, true);
        if (!_firstForm)
            DoCastSelf(SPELL_FURY, true);
        _firstForm = false;
        events.ScheduleEvent(EVENT_SPECIAL, GetSpecialTimer());
    }

    // The bar is only for the eye
    void ShowEnergy()
    {
        uint32 energy = 0;
        Milliseconds const left = events.GetTimeUntilEvent(EVENT_SPECIAL);
        Milliseconds const whole = GetSpecialTimer();
        if (_form != Form::Druid && left <= whole)
            energy = 100 - static_cast<uint32>(100 * left.count() / whole.count());

        me->SetPower(POWER_ENERGY, energy);
    }

    void LeapingFlames()
    {
        // Somebody who fights from afar, then anybody but the tank, then the tank
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [this](Unit* unit)
        {
            Player* player = unit->ToPlayer();
            return player && player != me->GetVictim() && me->IsWithinDist(player, LeapingFlamesRange) &&
                (player->HasCasterSpec() || player->HasHealSpec());
        });
        if (!target)
            target = SelectTarget(SelectTargetMethod::Random, 0, LeapingFlamesRange, true, false);
        if (!target)
            target = me->GetVictim();
        if (!target)
            return;

        // The spirit stays where he jumps off
        DoCastSelf(SPELL_LEAPING_FLAMES_SUMMON, true);
        _leaping = true;
        events.RescheduleEvent(EVENT_LEAP_LANDED, LeapLandsAtLatest);
        DoCast(target, SPELL_LEAPING_FLAMES, true);
    }

    void GiveConcentration()
    {
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || player->IsGameMaster())
                continue;

            uint32& concentration = _concentration[player->GetGUID()];
            uint32 const before = ConcentrationLevel(concentration);
            concentration = player->IsAlive() ? std::min(concentration + ConcentrationPerSecond, ConcentrationMax) : 0;
            uint32 const now = ConcentrationLevel(concentration);
            if (before == now)
                continue;

            if (before)
                player->RemoveAurasDueToSpell(ConcentrationAuras[before]);
            if (now)
                player->CastSpell(player, ConcentrationAuras[now], true);
        }
    }

    void CleanUp()
    {
        _concentration.clear();
        me->RemoveAllDynObjects();
        for (uint32 const spellId : { SPELL_SEARING_SEEDS, SPELL_FIERY_CYCLONE, SPELL_UNCOMMON_CONCENTRATION,
            SPELL_RARE_CONCENTRATION, SPELL_EPIC_CONCENTRATION, SPELL_LEGENDARY_CONCENTRATION })
            instance->DoRemoveAurasDueToSpellOnPlayers(spellId);
    }

    TaskScheduler _intro;   // runs outside of the fight as well
    std::unordered_map<ObjectGuid, uint32> _concentration;
    Form _form = Form::Druid;
    uint32 _adrenaline = 0;
    uint8 _formsSinceDruid = 0;
    uint8 _clusteredTicks = 0;
    uint8 _splitTicks = 0;
    bool _firstForm = true;
    bool _leaping = false;
    bool _onBalcony = true;
    bool _druidsDead = false;
};

// 53216 - Burning Orb: stays where it is and burns the nearest player (98583, every 2 s)
struct npc_majordomo_burning_orb : public ScriptedAI
{
    npc_majordomo_burning_orb(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        if (!me->HasAura(SPELL_BURNING_ORB))
            DoCastSelf(SPELL_BURNING_ORB, true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

void LoseConcentration(Unit* target)
{
    if (!target || !target->IsPlayer() || !target->GetMap()->IsHeroic())
        return;

    if (InstanceScript* instance = target->GetInstanceScript())
        if (Creature* majordomo = instance->GetCreature(DATA_MAJORDOMO_STAGHELM))
            if (majordomo->IsAIEnabled)
                majordomo->AI()->SetGUID(target->GetGUID(), GUID_BURNED);
}

int32 GetFuryPct(Unit const* caster)
{
    return caster ? static_cast<int32>(caster->GetAuraCount(SPELL_FURY)) * FuryPctPerStack : 0;
}

// 98474, 100212, 100213, 100214 - Flame Scythe. One amount for all together: the core divides it, because of
// SPELL_ATTR0_CU_SHARE_DAMAGE in `spell_custom_attr`.
class spell_majordomo_flame_scythe : public SpellScript
{
    PrepareSpellScript(spell_majordomo_flame_scythe);

    void AddFury()
    {
        int32 const damage = GetHitDamage();
        SetHitDamage(damage + CalculatePct(damage, GetFuryPct(GetCaster())));
        LoseConcentration(GetHitUnit());
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_majordomo_flame_scythe::AddFury);
    }
};

// 98535, 100206, 100207, 100208 - Leaping Flames: the burning ground
class spell_majordomo_leaping_flames : public AuraScript
{
    PrepareAuraScript(spell_majordomo_leaping_flames);

    void CalcAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
    {
        AddPct(amount, GetFuryPct(GetCaster()));
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        LoseConcentration(GetTarget());
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_majordomo_leaping_flames::CalcAmount, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_majordomo_leaping_flames::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 98584, 100209, 100210, 100211 - Burning Orb
class spell_majordomo_burning_orb : public AuraScript
{
    PrepareAuraScript(spell_majordomo_burning_orb);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        LoseConcentration(GetTarget());
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_majordomo_burning_orb::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 98450 - Searing Seeds: every seed grows for another time
class spell_majordomo_searing_seeds : public SpellScript
{
    PrepareSpellScript(spell_majordomo_searing_seeds);

    void SetSeedDuration()
    {
        Aura* aura = GetHitAura();
        if (!aura)
            return;

        Milliseconds const step = GetCaster()->GetMap()->Is25ManRaid() ? SeedStep25 : SeedStep10;
        int32 const duration = static_cast<int32>((FirstSeedAfter + step * ++_seeds).count());
        aura->SetMaxDuration(duration);
        aura->SetDuration(duration);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_majordomo_searing_seeds::SetSeedDuration);
    }

    uint32 _seeds = 0;
};

class spell_majordomo_searing_seeds_aura : public AuraScript
{
    PrepareAuraScript(spell_majordomo_searing_seeds_aura);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SEARING_SEED });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            GetTarget()->CastSpell(static_cast<Unit*>(nullptr), SPELL_SEARING_SEED, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_majordomo_searing_seeds_aura::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 98620, 100215, 100216, 100217 - Searing Seed: the explosion
class spell_majordomo_searing_seed : public SpellScript
{
    PrepareSpellScript(spell_majordomo_searing_seed);

    void HandleHit()
    {
        LoseConcentration(GetHitUnit());
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_majordomo_searing_seed::HandleHit);
    }
};

// 98451 - Burning Orbs. Summoned by the script: the summoning spell (98565) takes any place within 60 yards of him,
// also outside of his platform.
class spell_majordomo_burning_orbs : public SpellScript
{
    PrepareSpellScript(spell_majordomo_burning_orbs);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        std::vector<Position> places(std::begin(BurningOrbPositions), std::end(BurningOrbPositions));
        Acore::Containers::RandomResize(places, caster->GetMap()->Is25ManRaid() ? BurningOrbs25 : BurningOrbs10);
        for (Position const& place : places)
            caster->SummonCreature(NPC_BURNING_ORB, place, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 60000);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_majordomo_burning_orbs::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};
}

void AddSC_boss_majordomo_staghelm()
{
    using namespace Firelands;
    using namespace Firelands::MajordomoStaghelm;
    RegisterFirelandsCreatureAI(boss_majordomo_staghelm);
    RegisterFirelandsCreatureAI(npc_majordomo_burning_orb);

    RegisterSpellScript(spell_majordomo_flame_scythe);
    RegisterSpellScript(spell_majordomo_leaping_flames);
    RegisterSpellScript(spell_majordomo_burning_orb);
    RegisterSpellAndAuraScriptPair(spell_majordomo_searing_seeds, spell_majordomo_searing_seeds_aura);
    RegisterSpellScript(spell_majordomo_searing_seed);
    RegisterSpellScript(spell_majordomo_burning_orbs);
}
