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
 * Siege of Orgrimmar - Malkorok
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/boss_malkorok.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_soo_malkorok                  creature 71454
 *   npc_soo_living_corruption          creature 71644
 *   spell_soo_ancient_miasma           spell 142861
 *   spell_soo_malkorok_cone            spells 142815, 142816
 *   spell_soo_malkorok_blow            spells 142849, 142986, 142987
 *   spell_soo_blood_rage               spell 142879
 *   spell_soo_blood_rage_swing         spell 142890
 *   spell_soo_displaced_energy         spell 142913
 *   spell_soo_eradicate                spell 143916
 *
 * As long as the Ancient Miasma lies over the arena no healing gives health: it becomes a barrier that takes damage.
 * Malkorok smashes the ground three times, always another sixth of the circle, and after each smash energy implodes at
 * marked places: whoever stands there takes the blow, a place where nobody stands hits the whole raid. The Breath of
 * Y'Shaarj then burns every sixth he has smashed before. With 100 energy he swallows the miasma and falls into a Blood
 * Rage: his blows are shared by everybody in front of him, and healing works again until his energy is gone.
 *
 * DC deltas vs LoA:
 *   * The barrier grows by what the miasma has taken from the healing of the last second. How strong it is stands as a
 *     number (percent of the full health) on the icon of the weak, the normal or the strong barrier.
 *   * The miasma is held on everybody alive in the arena, also on who is brought back to life or comes late.
 *   * Whom the smashes, the slam and the energy hit is decided by the script. A sixth of the circle that is going to be
 *     smashed or burnt is shown on the ground, and so are the places of the Imploding Energy.
 *   * Imploding Energy: one free bot per place counts as standing there if no player does.
 *   * Blood Rage: every living bot counts as standing in front of him and takes its share.
 *   * Bots lose at most a part of their health to what a player has to walk out of.
 *   * Displaced Energy on a bot hurts those around it less, because the bot does not walk away.
 *   * Essence of Y'Shaarj (heroic): marks on the ground the script watches. A bot that steps into one keeps half of its
 *     barrier.
 *   * Two tanks that are bots relieve each other at eight Fatal Strikes.
 *   * No achievements (the Corrupted Skullsplitters in the arena are only there for one).
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "siege_of_orgrimmar_dc.h"
#include "../pandaria_script_helpers.h"

using namespace SiegeOfOrgrimmar;
using namespace DCPandariaSoO;

namespace
{
enum MalkorokSpells
{
    // Ancient Miasma
    SPELL_ANCIENT_MIASMA        = 142861,       // turns healing into the barrier
    SPELL_ANCIENT_MIASMA_CLOUD  = 143018,       // look, in the data as an aura of the creature
    SPELL_ANCIENT_MIASMA_DAMAGE = 142906,
    SPELL_ANCIENT_BARRIER       = 142862,
    SPELL_BARRIER_WEAK          = 142863,
    SPELL_BARRIER_NORMAL        = 142864,
    SPELL_BARRIER_STRONG        = 142865,
    SPELL_ESSENCE_OF_YSHAARJ    = 143857,       // heroic
    SPELL_ESSENCE_GROUND        = 143850,       // look

    // The first phase
    SPELL_FATAL_STRIKES         = 146254,
    SPELL_FATAL_STRIKE          = 142990,
    SPELL_SEISMIC_SLAM          = 142849,
    SPELL_SMASH_PREPARE         = 142898,
    SPELL_SMASH_CHANNEL         = 143805,
    SPELL_ARCING_SMASH          = 142815,
    SPELL_BREATH_CAST           = 142842,
    SPELL_BREATH_OF_YSHAARJ     = 142816,
    SPELL_IMPLOSION             = 142986,
    SPELL_IMPLOSION_MARK        = 144069,       // look, 4 seconds
    SPELL_IMPLOSION_RAID        = 142987,

    // Blood Rage
    SPELL_BLOOD_RAGE            = 142879,
    SPELL_BLOOD_RAGE_SWING      = 142890,
    SPELL_DISPLACED_ENERGY      = 142913,
    SPELL_DISPLACED_BURST       = 142928,
    SPELL_EXPEL_MIASMA          = 143199,
    SPELL_RELENTLESS_ASSAULT    = 143261,

    SPELL_ERADICATE             = 143916,
    SPELL_LANGUISH              = 143919        // heroic, Living Corruption
};

enum MalkorokTexts
{
    TEXT_INTRO                  = 0,
    TEXT_AGGRO                  = 1,
    TEXT_ARCING_SMASH           = 2,
    TEXT_BREATH                 = 3,
    TEXT_BLOOD_RAGE             = 4,
    TEXT_ERADICATE              = 5,
    TEXT_WIPE                   = 6,
    TEXT_DEATH                  = 7,
    TEXT_BREATH_ANNOUNCE        = 8,
    TEXT_BLOOD_RAGE_ANNOUNCE    = 9,
    TEXT_BLOOD_RAGE_OVER        = 10
};

enum MalkorokEvents
{
    EVENT_SEISMIC_SLAM          = 1,
    EVENT_SMASH_LEAP,
    EVENT_IMPLOSION,
    EVENT_BREATH,
    EVENT_BLOOD_RAGE,
    EVENT_DISPLACED_ENERGY,
    EVENT_FIRST_PHASE
};

float const ArenaRadius         = 55.0f;
float const ConeWidth           = float(M_PI) / 3.0f;
float const ConeLength          = 40.0f;
float const ImplosionRadius     = 3.5f;             // and the reach of the player: the spell has 5
float const EssenceRadius       = 3.0f;
float const LanguishRadius      = 8.0f;
float const BurstRadius         = 8.0f;
uint8 const SmashesPerBreath    = 3;
uint8 const BreathsPerRound     = 2;
uint32 const EradicateTime      = 6 * MINUTE * IN_MILLISECONDS;

Position const ArenaCenter      = { 1913.1f, -4949.8f, -198.9f };

// Everything of this fight that would stay on a player.
uint32 const FightAuras[] =
{
    SPELL_ANCIENT_MIASMA, SPELL_ANCIENT_MIASMA_DAMAGE, SPELL_ANCIENT_BARRIER, SPELL_BARRIER_WEAK, SPELL_BARRIER_NORMAL,
    SPELL_BARRIER_STRONG, SPELL_FATAL_STRIKE, SPELL_DISPLACED_ENERGY, SPELL_LANGUISH
};

bool IsFighting(Unit const* unit)
{
    InstanceScript* instance = unit->GetInstanceScript();
    return instance && instance->GetBossState(DATA_MALKOROK) == IN_PROGRESS;
}

int32 GetBarrier(Player const* player)
{
    AuraEffect const* effect = player->GetAuraEffect(SpellFor(player, SPELL_ANCIENT_BARRIER), EFFECT_0);
    return effect ? std::max<int32>(effect->GetAmount(), 0) : 0;
}

// The barrier never takes more than one full health.
void SetBarrier(Player* player, int32 amount)
{
    amount = std::min<int32>(amount, int32(player->GetMaxHealth()));
    if (amount <= 0)
    {
        RemoveAuraFor(player, SPELL_ANCIENT_BARRIER);
        return;
    }

    Aura* aura = GetAuraFor(player, SPELL_ANCIENT_BARRIER);
    if (!aura)
        aura = player->AddAura(SpellFor(player, SPELL_ANCIENT_BARRIER), player);
    if (AuraEffect* effect = aura ? aura->GetEffect(EFFECT_0) : nullptr)
        effect->SetAmount(amount);
}

// MoP has a bar for it. Here it is the number on one of three icons.
void ShowBarrier(Player* player)
{
    uint32 const percent = uint32(GetBarrier(player) * 100.0f / std::max<uint32>(player->GetMaxHealth(), 1));
    uint32 const shown = !percent ? 0 : percent >= 90 ? SPELL_BARRIER_STRONG : percent >= 20 ? SPELL_BARRIER_NORMAL
        : SPELL_BARRIER_WEAK;
    for (uint32 icon : { SPELL_BARRIER_WEAK, SPELL_BARRIER_NORMAL, SPELL_BARRIER_STRONG })
        if (icon != shown)
            RemoveAuraFor(player, icon);

    if (shown)
        SetCounter(player, shown, percent);
}
}

// 71454 - Malkorok
struct boss_soo_malkorok : public SoOBossAI
{
    boss_soo_malkorok(Creature* creature) : SoOBossAI(creature, DATA_MALKOROK, ArenaCenter, ArenaRadius)
    {
        scheduler.ClearValidator();
    }

    void Reset() override
    {
        BossAI::Reset();
        _smashed.clear();
        _essences.clear();
        _smashes = 0;
        _breaths = 0;
        _energy = 0;
        _seconds = 0;
        _secondTime = 0;
        _fightTime = 0;
        _timeLimit = 0;
        _hasMiasma = false;
        _isRaging = false;
        _isLeaping = false;
        _isSpent = false;
        SetEnergy(me, 0);
        ShowMiasma(true);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_START_INTRO || instance->GetData(DATA_KORKRON_BARRACKS_EVENT) == DONE)
            return;

        DCPandaria::SayIfText(me, TEXT_INTRO);
        instance->SetData(DATA_KORKRON_BARRACKS_EVENT, DONE);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        if (instance->GetBossState(DATA_MALKOROK) != IN_PROGRESS)
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandaria::SayIfText(me, TEXT_AGGRO);
        StartFirstPhase(5s, 10700ms);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (IsFighting(me))
            DCPandaria::SayIfText(me, TEXT_WIPE);

        EndFight();
        me->RemoveAllAuras();
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        DCPandaria::SayIfText(me, TEXT_DEATH);
        BossAI::JustDied(killer);
        EndFight();
        ShowMiasma(false);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() == NPC_LIVING_CORRUPTION)
            DoZoneInCombat(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!UpdateVictim())
            return;

        if (IsAbandoned(diff))
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        _secondTime += diff;
        if (_secondTime >= IN_MILLISECONDS)
        {
            _secondTime -= IN_MILLISECONDS;
            ++_seconds;
            UpdateMiasma();
            UpdateEnergy();
            if (!_isRaging)
                RelieveTank(me, SPELL_FATAL_STRIKE, 8, ArenaRadius);
        }

        _fightTime += diff;
        events.Update(diff);
        if (_isLeaping)
            return;

        // The channel of the smash: he looks where the ground will break, not at his victim.
        if (_smash.IsRunning(me) || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (!_timeLimit)
            _timeLimit = GetTimeLimit(me->GetMap(), EradicateTime);

        if (_fightTime >= _timeLimit)
        {
            _fightTime -= 15 * IN_MILLISECONDS;
            DCPandaria::SayIfText(me, TEXT_ERADICATE);
            DoCastSelf(SPELL_ERADICATE);
            return;
        }

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (_isLeaping || me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_isRaging)
            SwingInRage();
        else
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SEISMIC_SLAM:
                SlamTheGround();
                events.Repeat(20s);
                break;
            case EVENT_SMASH_LEAP:
                LeapForSmash();
                break;
            case EVENT_IMPLOSION:
                PlaceImplosions();
                break;
            case EVENT_BREATH:
                DCPandaria::SayIfText(me, TEXT_BREATH);
                DCPandaria::SayIfText(me, TEXT_BREATH_ANNOUNCE);
                DoCastSelf(SPELL_BREATH_CAST);
                ShowCones(_smashed, 2500ms);
                scheduler.Schedule(2500ms, [this](TaskContext /*context*/)
                {
                    Breathe();
                });
                events.ScheduleEvent(EVENT_SMASH_LEAP, 14s);
                events.RescheduleEvent(EVENT_SEISMIC_SLAM, 7500ms);
                if (_isSpent)
                    events.RescheduleEvent(EVENT_BLOOD_RAGE, 4s);
                break;
            case EVENT_BLOOD_RAGE:
                // He first breathes twice.
                if (_breaths < BreathsPerRound)
                    events.Repeat(1s);
                else
                    StartBloodRage();
                break;
            case EVENT_DISPLACED_ENERGY:
                for (Player* player : PickVictims(me, ArenaRadius, Is25ManRaid() ? 4 : 2, SPELL_DISPLACED_ENERGY))
                    me->AddAura(SpellFor(me, SPELL_DISPLACED_ENERGY), player);
                events.Repeat(8500ms);
                break;
            case EVENT_FIRST_PHASE:
                DoCastSelf(SPELL_RELENTLESS_ASSAULT, true);
                StartFirstPhase(3500ms, 10s);
                break;
            default:
                break;
        }
    }

private:
    void StartFirstPhase(Milliseconds slam, Milliseconds smash)
    {
        _isRaging = false;
        _isSpent = false;
        _energy = 0;
        _smashes = 0;
        _breaths = 0;
        _seconds = 0;
        SetEnergy(me, 0);
        _hasMiasma = true;
        ShowMiasma(true);
        DoCastSelf(SPELL_FATAL_STRIKES, true);
        events.ScheduleEvent(EVENT_SEISMIC_SLAM, slam);
        events.ScheduleEvent(EVENT_SMASH_LEAP, smash);
    }

    void StartBloodRage()
    {
        events.Reset();
        _isRaging = true;
        _seconds = 0;
        _smashed.clear();
        RemoveAuraFor(me, SPELL_FATAL_STRIKES);
        ClearMiasma();
        ShowMiasma(false);
        DCPandaria::SayIfText(me, TEXT_BLOOD_RAGE_ANNOUNCE);
        DCPandaria::SayIfText(me, TEXT_BLOOD_RAGE);
        DoCastSelf(SPELL_BLOOD_RAGE);
        events.ScheduleEvent(EVENT_DISPLACED_ENERGY, 8s);
    }

    void EndBloodRage()
    {
        _energy = 0;
        events.Reset();
        RemoveAuraFor(me, SPELL_BLOOD_RAGE);
        DCPandaria::SayIfText(me, TEXT_BLOOD_RAGE_OVER);
        DoCastSelf(SPELL_EXPEL_MIASMA);
        events.ScheduleEvent(EVENT_FIRST_PHASE, 4100ms);
    }

    // Three points in four seconds until he has a hundred; five a second in his rage.
    void UpdateEnergy()
    {
        if (_isRaging)
        {
            if (_seconds < 3 || !_energy)
                return;

            _energy = std::max(_energy - 5, 0);
            SetEnergy(me, _energy);
            if (!_energy)
                EndBloodRage();
            return;
        }

        if (_isSpent || _seconds % 4 == 0)
            return;

        SetEnergy(me, ++_energy);
        if (_energy >= 100)
        {
            _isSpent = true;
            events.ScheduleEvent(EVENT_BLOOD_RAGE, 500ms);
        }
    }

    void UpdateMiasma()
    {
        for (Player* player : GetFighters(me->GetMap(), ArenaCenter, ArenaRadius))
        {
            if (_hasMiasma)
            {
                if (!HasAuraFor(player, SPELL_ANCIENT_MIASMA))
                    me->AddAura(SpellFor(me, SPELL_ANCIENT_MIASMA), player);
                if (_seconds > 5 && !HasAuraFor(player, SPELL_ANCIENT_MIASMA_DAMAGE))
                    me->AddAura(SpellFor(me, SPELL_ANCIENT_MIASMA_DAMAGE), player);
            }
            ShowBarrier(player);
        }

        if (!_hasMiasma || !IsHeroic())
            return;

        if (_seconds % 6 == 0)
            for (uint8 i = 0; i < (Is25ManRaid() ? 4 : 1); ++i)
                if (Creature* essence = PlaceMark(me, PointFrom(ArenaCenter, frand(12.0f, 38.0f), RandomAngle()), 10min,
                    SPELL_ESSENCE_GROUND))
                    _essences.push_back(essence->GetGUID());

        std::erase_if(_essences, [this](ObjectGuid const& guid)
        {
            Creature* essence = me->GetMap()->GetCreature(guid);
            return !essence || ReachEssence(essence);
        });
    }

    // The first to come close takes it: his barrier is gone.
    bool ReachEssence(Creature* essence)
    {
        std::vector<Player*> const players = GetFighters(me->GetMap(), essence->GetPosition(), EssenceRadius);
        if (players.empty())
            return false;

        Player* player = players.front();
        SetBarrier(player, IsBot(player) ? GetBarrier(player) / 2 : 0);
        StrikeSparing(me, player, SPELL_ESSENCE_OF_YSHAARJ, 20);
        essence->DespawnOrUnsummon();
        return true;
    }

    void ClearMiasma()
    {
        _hasMiasma = false;
        for (uint32 aura : { SPELL_ANCIENT_MIASMA, SPELL_ANCIENT_MIASMA_DAMAGE })
            RemoveAuraFromPlayers(me, aura);
        for (ObjectGuid const& guid : _essences)
            if (Creature* essence = me->GetMap()->GetCreature(guid))
                essence->DespawnOrUnsummon();
        _essences.clear();
    }

    void ShowMiasma(bool isThere)
    {
        Creature* miasma = FindCreature(instance, DATA_ANCIENT_MIASMA);
        if (!miasma)
            return;

        if (!isThere)
            HideLook(miasma, SPELL_ANCIENT_MIASMA_CLOUD);
        else if (!HasAuraFor(miasma, SPELL_ANCIENT_MIASMA_CLOUD))
            ShowLook(miasma, SPELL_ANCIENT_MIASMA_CLOUD);
    }

    // Far fighters first, never the tank; heroic: something crawls out of the crack.
    void SlamTheGround()
    {
        std::vector<Player*> victims = PickVictims(me, ArenaRadius, 25);
        std::stable_partition(victims.begin(), victims.end(), [this](Player* player)
        {
            return !IsTank(player) && !me->IsWithinMeleeRange(player);
        });
        victims.resize(std::min<std::size_t>(victims.size(), Is25ManRaid() ? 3 : 1));
        for (Player* player : victims)
        {
            Position const place = player->GetPosition();
            me->CastSpell(player, SPELL_SEISMIC_SLAM, true);
            if (IsHeroic())
                me->SummonCreature(NPC_LIVING_CORRUPTION, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5 * IN_MILLISECONDS);
        }
    }

    void LeapForSmash()
    {
        if (_smashes >= SmashesPerBreath)
        {
            _smashes = 0;
            events.ScheduleEvent(EVENT_BREATH, 500ms);
            return;
        }

        if (!_smashes++)
            DCPandaria::SayIfText(me, TEXT_ARCING_SMASH);

        DoCastSelf(SPELL_SMASH_PREPARE, true);
        float const distance = me->GetExactDist2d(ArenaCenter);
        if (distance > 1.0f)
            me->GetMotionMaster()->MoveJump(ArenaCenter, 20.0f, 20.0f);
        _isLeaping = true;
        scheduler.Schedule(Milliseconds(300 + uint32(distance * 50.0f)), [this](TaskContext /*context*/)
        {
            Smash();
        });
        events.ScheduleEvent(EVENT_SMASH_LEAP, 19s);
    }

    // One of the six parts of the circle he has not smashed since the last breath, if possible one with somebody in it.
    void Smash()
    {
        _isLeaping = false;
        std::vector<Creature*> parts;
        std::list<Creature*> triggers;
        me->GetCreatureListWithEntryInGrid(triggers, NPC_ARCING_SMASH, 2.0f * ArenaRadius);
        for (Creature* trigger : triggers)
            if (std::find(_smashed.begin(), _smashed.end(), trigger->GetGUID()) == _smashed.end())
                parts.push_back(trigger);
        if (parts.empty())
            return;

        std::vector<Player*> const players = GetFighters(me->GetMap(), ArenaCenter, ArenaRadius);
        auto const manned = std::partition(parts.begin(), parts.end(), [&players](Creature* trigger)
        {
            return std::any_of(players.begin(), players.end(), [trigger](Player* player)
            {
                return trigger->HasInArc(ConeWidth, player);
            });
        });
        std::size_t const count = manned == parts.begin() ? parts.size() : std::size_t(manned - parts.begin());
        Creature* part = parts[urand(0, uint32(count) - 1)];
        _smashed.push_back(part->GetGUID());
        MakeProp(part);
        part->CastSpell(part, SPELL_ARCING_SMASH, false);
        _smash.Start(me, part->GetOrientation(), SPELL_SMASH_CHANNEL);
        events.RescheduleEvent(EVENT_IMPLOSION, 5500ms);
    }

    void ShowCones(GuidVector const& parts, Milliseconds time)
    {
        for (ObjectGuid const& guid : parts)
            if (Creature* part = me->GetMap()->GetCreature(guid))
                for (float distance : { 8.0f, 18.0f, 30.0f })
                    PlaceMark(me, PointFrom(part->GetPosition(), distance, part->GetOrientation()), time,
                        VISUAL_DARK_ZONE);
    }

    void Breathe()
    {
        for (ObjectGuid const& guid : _smashed)
            if (Creature* part = me->GetMap()->GetCreature(guid))
                part->CastSpell(part, SPELL_BREATH_OF_YSHAARJ, true);
        _smashed.clear();
        ++_breaths;
    }

    void PlaceImplosions()
    {
        uint8 const count = Is25ManRaid() ? 7 : 3;
        float const step = 2.0f * float(M_PI) / count;
        float const first = RandomAngle();
        GuidVector places;
        for (uint8 i = 0; i < count; ++i)
        {
            Position const place = PointFrom(ArenaCenter, frand(10.0f, 36.0f), first + step * i + frand(-0.3f, 0.3f));
            if (Creature* implosion = me->SummonCreature(NPC_IMPLOSION, place, TEMPSUMMON_TIMED_DESPAWN,
                6 * IN_MILLISECONDS))
            {
                MakeProp(implosion);
                ShowLook(implosion, SPELL_IMPLOSION_MARK);
                places.push_back(implosion->GetGUID());
            }
        }

        scheduler.Schedule(4s, [this, places](TaskContext /*context*/)
        {
            Implode(places);
        });
    }

    // Whoever stands at the place takes the blow alone. Players come first, then the nearest bot that has nothing else
    // to do; it does not walk there, it only counts.
    void Implode(GuidVector const& places)
    {
        std::vector<Player*> bots = GetFighters(me->GetMap(), ArenaCenter, ArenaRadius);
        std::erase_if(bots, [this](Player* player) { return !IsBot(player) || player == me->GetVictim(); });
        for (ObjectGuid const& guid : places)
        {
            Creature* implosion = me->GetMap()->GetCreature(guid);
            if (!implosion)
                continue;

            HideLook(implosion, SPELL_IMPLOSION_MARK);
            std::vector<Player*> const here = GetFighters(me->GetMap(), implosion->GetPosition(), ImplosionRadius);
            if (!here.empty())
            {
                implosion->CastSpell(implosion, SPELL_IMPLOSION, true);
                std::erase_if(bots, [&here](Player* bot)
                {
                    return std::find(here.begin(), here.end(), bot) != here.end();
                });
                continue;
            }

            auto const nearest = std::min_element(bots.begin(), bots.end(), [implosion](Player* left, Player* right)
            {
                return implosion->GetExactDist2d(left) < implosion->GetExactDist2d(right);
            });
            if (nearest == bots.end())
                implosion->CastSpell(implosion, SPELL_IMPLOSION_RAID, true);
            else
            {
                StrikeSparing(me, *nearest, SPELL_IMPLOSION, 30);
                bots.erase(nearest);
            }
        }
    }

    // His blows in the rage are a spell that everybody in front of him shares.
    void SwingInRage()
    {
        if (!me->isAttackReady() || !me->IsWithinMeleeRange(me->GetVictim()))
            return;

        DoCastVictim(SPELL_BLOOD_RAGE_SWING, true);
        me->resetAttackTimer();
    }

    void EndFight()
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _hasMiasma = false;
        for (uint32 aura : FightAuras)
            RemoveAuraFromPlayers(me, aura);

        for (ObjectGuid const& guid : _smashed)
            if (Creature* part = me->GetMap()->GetCreature(guid))
                part->InterruptNonMeleeSpells(true);
    }

    static float RandomAngle() { return frand(0.0f, 2.0f * float(M_PI)); }

    AimedCast _smash;
    GuidVector _smashed;
    GuidVector _essences;
    uint8 _smashes = 0;
    uint8 _breaths = 0;
    int32 _energy = 0;
    uint32 _seconds = 0;
    uint32 _secondTime = 0;
    uint32 _fightTime = 0;
    uint32 _timeLimit = 0;                          // worked out once, so that it does not jump when players leave
    bool _hasMiasma = false;
    bool _isRaging = false;
    bool _isLeaping = false;
    bool _isSpent = false;          // the hundred points are full, the rage is due
};

// 71644 - Living Corruption (heroic): whoever is near it is slow at everything
struct npc_soo_living_corruption : public ScriptedAI
{
    npc_soo_living_corruption(Creature* creature) : ScriptedAI(creature)
    {
        MakeSteadfast(me);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _languishTime += diff;
        if (_languishTime >= IN_MILLISECONDS)
        {
            _languishTime = 0;
            // A bot that heals would not walk out of it.
            for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), LanguishRadius))
                if (!IsBot(player) || !IsHealer(player))
                    HoldAura(me, player, SPELL_LANGUISH, 2s);
        }

        DoMeleeAttackIfReady();
    }

private:
    uint32 _languishTime = 0;
};

// 142861 - Ancient Miasma: what it takes of the healing becomes the barrier
class spell_soo_ancient_miasma : public AuraScript
{
    PrepareAuraScript(spell_soo_ancient_miasma);

    void Remember(AuraEffect const* effect, AuraEffectHandleModes /*mode*/)
    {
        _left = effect->GetAmount();
    }

    void Grow(AuraEffect const* /*effect*/)
    {
        AuraEffect const* absorb = GetEffect(EFFECT_0);
        Player* player = GetTarget()->ToPlayer();
        if (!absorb || !player || absorb->GetAmount() >= _left)
            return;

        int32 const healing = _left - absorb->GetAmount();
        _left = absorb->GetAmount();
        if (IsBot(player))
            player = PickWeakest(player);
        SetBarrier(player, GetBarrier(player) + healing);
    }

    // Bots heal whoever has the least health, and here that is the same player all the time: what they give to a bot
    // goes to the one with the smallest barrier.
    static Player* PickWeakest(Player* healed)
    {
        Player* weakest = healed;
        for (Player* player : GetFighters(healed->GetMap(), ArenaCenter, ArenaRadius))
            if (HasAuraFor(player, SPELL_ANCIENT_MIASMA) && GetBarrier(player) < GetBarrier(weakest))
                weakest = player;

        return weakest;
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_soo_ancient_miasma::Remember, EFFECT_0,
            SPELL_AURA_SCHOOL_HEAL_ABSORB, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_soo_ancient_miasma::Grow, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }

    int32 _left = 0;
};

// 142815 - Arcing Smash, 142816 - Breath of Y'Shaarj: a sixth of the circle
class spell_soo_malkorok_cone : public SpellScript
{
    PrepareSpellScript(spell_soo_malkorok_cone);

    void KeepInCone(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject* target)
        {
            return !target->IsPlayer() || !caster->HasInArc(ConeWidth, target)
                || caster->GetExactDist2d(target) > ConeLength;
        });
    }

    void Spare()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), 30));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_malkorok_cone::KeepInCone, EFFECT_0,
            TARGET_UNIT_CONE_ENEMY_104);
        OnHit += SpellHitFn(spell_soo_malkorok_cone::Spare);
    }
};

// 142849 - Seismic Slam, 142986, 142987 - Imploding Energy
class spell_soo_malkorok_blow : public SpellScript
{
    PrepareSpellScript(spell_soo_malkorok_blow);

    void Spare()
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), 30));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_soo_malkorok_blow::Spare);
    }
};

// 142879 - Blood Rage: the boss script counts the energy down
class spell_soo_blood_rage : public AuraScript
{
    PrepareAuraScript(spell_soo_blood_rage);

    void Hold(AuraEffect const* /*effect*/)
    {
        PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_soo_blood_rage::Hold, EFFECT_0, SPELL_AURA_POWER_BURN);
    }
};

// 142890 - Blood Rage: shared by all in front of him, and by the bots, which do not gather there
class spell_soo_blood_rage_swing : public SpellScript
{
    PrepareSpellScript(spell_soo_blood_rage_swing);

    void Gather(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
        for (Player* player : GetFighters(GetCaster()->GetMap(), ArenaCenter, ArenaRadius))
            if (IsBot(player) && std::find(targets.begin(), targets.end(), player) == targets.end())
                targets.push_back(player);
        _count = std::max<int32>(int32(targets.size()), 1);
    }

    void Share()
    {
        // Up to 13 blows in a row
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage() / _count, IsTank(target) ? 20 : 5));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_blood_rage_swing::Gather, EFFECT_0,
            TARGET_UNIT_CONE_ENEMY_54);
        OnHit += SpellHitFn(spell_soo_blood_rage_swing::Share);
    }

    int32 _count = 1;
};

// 142913 - Displaced Energy: bursts when it ends or is dispelled
class spell_soo_displaced_energy : public AuraScript
{
    PrepareAuraScript(spell_soo_displaced_energy);

    void Spare(AuraEffect const* /*effect*/, int32& amount, bool& canBeRecalculated)
    {
        amount = SpareBot(GetUnitOwner(), amount, 12);
        canBeRecalculated = false;
    }

    void Burst(AuraEffect const* /*effect*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* carrier = GetTarget();
        Unit* caster = GetCaster();
        if (!caster || !caster->IsAlive() || !IsFighting(caster)
            || GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_DEATH)
            return;

        // A player walks away from the others with it, a bot does not.
        float const factor = IsBot(carrier) ? 0.2f : 1.0f;
        for (Player* player : GetFighters(caster->GetMap(), carrier->GetPosition(), BurstRadius))
            if (player != carrier && !HasAuraFor(player, SPELL_DISPLACED_ENERGY))
                StrikeSparing(caster, player, SPELL_DISPLACED_BURST, 20, factor);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_soo_displaced_energy::Spare, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
        AfterEffectRemove += AuraEffectRemoveFn(spell_soo_displaced_energy::Burst, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE,
            AURA_EFFECT_HANDLE_REAL);
    }
};

// 143916 - Eradicate: only who fights here
class spell_soo_eradicate : public SpellScript
{
    PrepareSpellScript(spell_soo_eradicate);

    void KeepFighters(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            return !target->IsPlayer() || target->GetExactDist2d(ArenaCenter) > ArenaRadius;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_eradicate::KeepFighters, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

void AddSC_boss_soo_malkorok_dc()
{
    RegisterSoOCreatureAI(boss_soo_malkorok);
    RegisterSoOCreatureAI(npc_soo_living_corruption);
    RegisterSpellScript(spell_soo_ancient_miasma);
    RegisterSpellScript(spell_soo_malkorok_cone);
    RegisterSpellScript(spell_soo_malkorok_blow);
    RegisterSpellScript(spell_soo_blood_rage);
    RegisterSpellScript(spell_soo_blood_rage_swing);
    RegisterSpellScript(spell_soo_displaced_energy);
    RegisterSpellScript(spell_soo_eradicate);
}
