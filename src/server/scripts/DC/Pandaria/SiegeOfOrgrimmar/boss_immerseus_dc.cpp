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
 * Siege of Orgrimmar: Immerseus and his puddles.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/boss_immerseus.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_soo_immerseus                 creature 71543
 *   npc_soo_split_puddle               creatures 71603 (Sha Puddle), 71604 (Contaminated Puddle)
 *   spell_soo_immerseus_stacks         spells 143579, 143460
 *   spell_soo_immerseus_blast          spells 143436, 143437
 *
 * The fight: he has no health to lose for good. At zero he splits into puddles that creep back to him: the damage
 * dealers kill those of the sha, the healers heal the contaminated ones full, and each of them takes one from his
 * corruption (the energy bar). He comes back with as much health as there is corruption left and yields without any.
 *
 * DC deltas vs LoA:
 *   * He never dies: credit, lockout and chest come from the script once the corruption is gone.
 *   * Splashes, spray, swirl and the heroic pool were area triggers. He looks once or twice a second who stands where.
 *   * Bots do not heal a creature. While he is split, every healer among the bots works on one contaminated puddle,
 *     the one nearest to him first, at a fifth of its health per second.
 *   * Bots do not step out of water or away from the swirl: it takes a tenth of their health at a time.
 *   * Puddles creep at 60 % of LoA's pace, so that there is time to deal with twenty of them.
 *   * Swelling Corruption (heroic): a bot gets three stacks of Sha Corruption at most, and only a limited number of
 *     Congealed Sha are up at the same time.
 *   * Tears of the Vale and "Cry! Cry! Cry!" belong to an achievement and are not here.
 */

#include "Containers.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "siege_of_orgrimmar_dc.h"
#include "../pandaria_script_helpers.h"
#include <utility>

using namespace SiegeOfOrgrimmar;
using namespace DCPandariaSoO;

namespace
{
enum ImmerseusTexts
{
    ANN_SPLIT                   = 0,
    ANN_REFORM                  = 1,
    ANN_SWIRL                   = 2,
    ANN_DEFENDERS               = 3
};

enum ImmerseusSpells
{
    SPELL_SHA_BOLT              = 143293,       // missile, 143295: damage and a splash (71544) where it lands
    SPELL_SHA_SPLASH            = 143298,
    SPELL_SHA_SPLASH_DAMAGE     = 143297,
    SPELL_SWIRL                 = 143309,
    SPELL_SWIRL_DAMAGE          = 143412,
    SPELL_SWIRL_SPRAY           = 143410,
    SPELL_SWIRL_SPRAY_DAMAGE    = 143413,
    SPELL_CORROSIVE_BLAST       = 143436,
    SPELL_SEEPING_SHA           = 143286,
    SPELL_SPLIT                 = 143020,
    SPELL_REFORM                = 143469,
    SPELL_SUBMERGE              = 121541,
    SPELL_ERUPTING_SHA          = 143498,
    SPELL_ERUPTING_WATER        = 145377,
    SPELL_BERSERK               = 64238,        // stock

    // Heroic
    SPELL_SWELLING_CORRUPTION   = 143574,
    SPELL_SHA_CORRUPTION        = 143579,
    SPELL_SHA_CORRUPTION_SUMMON = 143580,       // missile, 143581: a Congealed Sha (71642)
    SPELL_SHA_POOL              = 143460,

    // Puddles
    SPELL_SHA_SLIME             = 143458,
    SPELL_SHA_RESIDUE           = 143459,
    SPELL_CONGEALING_AURA       = 143538,
    SPELL_CONGEALING            = 143540,
    SPELL_PURIFIED              = 143523,
    SPELL_PURIFIED_RESIDUE      = 143524
};

enum ImmerseusEvents
{
    EVENT_SHA_BOLT              = 1,
    EVENT_CORROSIVE_BLAST,
    EVENT_SWIRL,
    EVENT_SWELLING_CORRUPTION
};

enum ImmerseusActions
{
    ACTION_PUDDLE_DONE          = 50            // one from the corruption
};

enum class ImmerseusPhase : uint8
{
    Sealed,         // the Aqueous Defenders stand
    Ready,
    Fight,
    Split,
    Gone
};

float const ArenaRadius         = 100.0f;
float const PoolRadius          = 72.0f;        // where the puddles come up
float const PoolHeight          = 246.8f;
float const PuddleReach         = 20.0f;
float const PuddlePace          = 0.5f;         // of a player's run
float const SplashRadius        = 5.0f;
float const SeepingRadius       = 10.0f;
float const SprayRadius         = 2.5f;
float const SwirlHalfWidth      = 4.0f;
float const SwirlMarkerRadius   = 65.0f;
float const SwirlMarkerSpeed    = 17.5f;
float const HeroicPoolRadius    = 15.5f;        // at scale 1
int32 const LastCorruption      = 10;           // what is left at the end does not split him again
uint32 const SwirlCastTime      = 3 * IN_MILLISECONDS;
uint32 const SwirlTime          = 13 * IN_MILLISECONDS;
uint32 const SplitTime          = 60 * IN_MILLISECONDS;
uint32 const BerserkTime        = 605 * IN_MILLISECONDS;
uint32 const SplashTime         = 45 * IN_MILLISECONDS;
uint32 const ChestTime          = 7 * DAY;
}

// 71543 - Immerseus
struct boss_soo_immerseus : public SoOBossAI
{
    boss_soo_immerseus(Creature* creature) :
        SoOBossAI(creature, DATA_IMMERSEUS, ImmerseusCenter, ArenaRadius) { }

    void InitializeAI() override
    {
        me->SetCombatMovement(false);
        // Sha Residue raises the damage against units in this state.
        me->ModifyAuraState(AURA_STATE_UNKNOWN22, true);

        if (instance->IsBossDone(DATA_IMMERSEUS))
        {
            _phase = ImmerseusPhase::Gone;
            MakeProp(me);
            SetShown(me, false);
            return;
        }

        if (instance->GetData(DATA_AQUEOUS_DEFENDERS) == DONE)
            _phase = ImmerseusPhase::Ready;
        else
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);

        BossAI::InitializeAI();
        me->SetReactState(_phase == ImmerseusPhase::Ready ? REACT_AGGRESSIVE : REACT_PASSIVE);
    }

    void Reset() override
    {
        if (_phase == ImmerseusPhase::Gone)
            return;

        BossAI::Reset();
        if (_phase != ImmerseusPhase::Sealed)
            MakeReady();
        SetCorruption(100);
        ClearPlayers();
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_START_INTRO:
                if (_phase != ImmerseusPhase::Sealed)
                    return;
                DCPandaria::SayIfText(me, ANN_DEFENDERS);
                MakeReady();
                break;
            case ACTION_PUDDLE_DONE:
                ++_puddlesDone;
                break;
            default:
                break;
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        if (_phase != ImmerseusPhase::Ready)
            return;

        BossAI::JustEngagedWith(who);
        if (instance->GetBossState(DATA_IMMERSEUS) != IN_PROGRESS)
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        me->SetRegeneratingHealth(false);
        SetCorruption(100);
        _fightTime = 0;
        _isBerserk = false;
        _isAtZero = false;
        StartFight();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_phase == ImmerseusPhase::Gone)
            return;

        if (_phase == ImmerseusPhase::Fight || _phase == ImmerseusPhase::Split)
        {
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            _phase = ImmerseusPhase::Ready;
            events.Reset();
            summons.DespawnAll();
            ClearPlayers();
            StopSpray();
            me->RemoveAllAuras();
            me->SetRegeneratingHealth(true);
        }

        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        // Only by a game master's hand.
        if (_phase != ImmerseusPhase::Gone)
            Finish();
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);

        switch (summon->GetEntry())
        {
            case NPC_SHA_BOLT:
                if (_phase != ImmerseusPhase::Fight)
                {
                    summon->DespawnOrUnsummon(1ms);
                    break;
                }

                MakeProp(summon);
                summon->CastSpell(summon, SPELL_SHA_SPLASH, true);
                summon->DespawnOrUnsummon(Milliseconds(SplashTime));
                _splashes.push_back(summon->GetGUID());
                if (_splashes.size() > MaxSplashes())
                {
                    if (Creature* oldest = me->GetMap()->GetCreature(_splashes.front()))
                        oldest->DespawnOrUnsummon(1ms);
                    _splashes.erase(_splashes.begin());
                }
                break;
            case NPC_SWIRL_TARGET:
            case NPC_SHA_POOL:
                MakeProp(summon);
                break;
            case NPC_CONGEALED_SHA:
                if (_phase == ImmerseusPhase::Fight)
                    summon->SetInCombatWithZone();
                else
                    summon->DespawnOrUnsummon(1ms);
                break;
            default:
                break;
        }
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        BossAI::SummonedCreatureDespawn(summon);
        std::erase(_splashes, summon->GetGUID());
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        // While he is split, all that comes from him are the puddles nobody has stopped: up to ten at a time.
        if (_phase == ImmerseusPhase::Split && type == SPELL_DIRECT_DAMAGE)
            damage = uint32(SpareBot(victim, int32(damage), 2));
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        if (_phase != ImmerseusPhase::Fight)
        {
            damage = 0;
            return;
        }

        if (damage && attacker && type != DOT && _swellHits.size() < 5 && HasAuraFor(me, SPELL_SWELLING_CORRUPTION))
            if (Player* player = attacker->GetCharmerOrOwnerPlayerOrPlayerItself())
                _swellHits.push_back(player->GetGUID());

        if (me->GetHealth() > damage)
            return;

        // He never falls. What it means is worked out in the next update, out of the reach of the spell.
        damage = me->GetHealth() - 1;
        _isAtZero = true;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_phase != ImmerseusPhase::Fight && _phase != ImmerseusPhase::Split)
            return;

        if (IsAbandoned(diff))
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        UpdateClock(diff);
        if (_phase == ImmerseusPhase::Split)
        {
            UpdateSplit(diff);
            return;
        }

        if (_isAtZero)
        {
            _isAtZero = false;
            if (_corruption > LastCorruption)
                StartSplit();
            else
                Finish();
            return;
        }

        // Neither the swirl nor the blast turns with his victim.
        bool const isAiming = _swirlTime || _blast.IsRunning(me);
        if (!isAiming && !UpdateVictim())
            return;

        SpendSwellHits();
        UpdateSwirl(diff);
        UpdateGround(diff);
        events.Update(diff);
        if (isAiming || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (_swirlTime || me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHA_BOLT:
                for (Player* player : PickVictims(me, ArenaRadius, 20))
                    DoCast(player, SPELL_SHA_BOLT, true);
                events.ScheduleEvent(EVENT_SHA_BOLT, 11s, 15s);
                break;
            case EVENT_CORROSIVE_BLAST:
                if (Unit* victim = me->GetVictim())
                    _blast.Start(me, victim, SPELL_CORROSIVE_BLAST);
                events.ScheduleEvent(EVENT_CORROSIVE_BLAST, 33s, 37s);
                break;
            case EVENT_SWIRL:
                StartSwirl();
                events.ScheduleEvent(EVENT_SWIRL, 46500ms, 50500ms);
                break;
            case EVENT_SWELLING_CORRUPTION:
                if (Aura* aura = me->AddAura(SPELL_SWELLING_CORRUPTION, me))
                    aura->SetStackAmount(uint8(std::max(_corruption / 2, 1)));
                events.ScheduleEvent(EVENT_SWELLING_CORRUPTION, 75s);
                break;
            default:
                break;
        }
    }

private:
    std::size_t MaxSplashes() const
    {
        return Is25ManRaid() ? 60 : 30;
    }

    uint8 MaxPuddles() const
    {
        return Is25ManRaid() ? 25 : 20;
    }

    void MakeReady()
    {
        _phase = ImmerseusPhase::Ready;
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void SetCorruption(int32 corruption)
    {
        _corruption = corruption;
        SetEnergy(me, corruption);
    }

    void ClearPlayers()
    {
        _splashes.clear();
        _swellHits.clear();
        _swirlTime = 0;
        for (uint32 spellId : { SPELL_SHA_SPLASH_DAMAGE, SPELL_SWIRL_DAMAGE, SPELL_SWIRL_SPRAY_DAMAGE,
            SPELL_SEEPING_SHA, SPELL_SHA_CORRUPTION, SPELL_SHA_POOL })
            RemoveAuraFromPlayers(me, spellId);
    }

    void StartFight()
    {
        _phase = ImmerseusPhase::Fight;
        _groundTime = 0;
        _farTime = 0;
        events.Reset();
        events.ScheduleEvent(EVENT_SHA_BOLT, 5s);
        events.ScheduleEvent(EVENT_CORROSIVE_BLAST, 10s);
        events.ScheduleEvent(EVENT_SWIRL, 20s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_SWELLING_CORRUPTION, 9900ms);
    }

    void UpdateClock(uint32 diff)
    {
        _fightTime += diff;
        if (_fightTime < BerserkTime || _isBerserk)
            return;

        _isBerserk = true;
        DoCastSelf(SPELL_BERSERK, true);
    }

    // Two looks a second at who stands where he should not.
    void UpdateGround(uint32 diff)
    {
        _groundTime += diff;
        if (_groundTime < 500)
            return;

        _groundTime = 0;
        _isFullSecond = !_isFullSecond;

        std::vector<Player*> const fighters = GetFighters(me->GetMap(), ImmerseusCenter, ArenaRadius);
        if (_swirlTime > SwirlCastTime)
        {
            for (Player* player : fighters)
                if (DistanceToRay(me->GetPosition(), me->GetOrientation(), player->GetPosition()) < SwirlHalfWidth)
                    Wash(player, SPELL_SWIRL_DAMAGE, 15);
                else if (IsNearAny(player, _spray, SprayRadius))
                    Wash(player, SPELL_SWIRL_SPRAY_DAMAGE, 5);
        }

        if (!_isFullSecond)
            return;

        for (Player* player : fighters)
        {
            if (IsNearAny(player, _splashes, SplashRadius))
                HoldDamage(me, player, SPELL_SHA_SPLASH_DAMAGE, 1500ms);
            if (player->IsWithinDist2d(&ImmerseusCenter, SeepingRadius) && !IsBot(player))
                Wash(player, SPELL_SEEPING_SHA, 10);
        }

        CheckTank();
    }

    // Water that throws whoever it catches: the first touch is the whole spell, after that only the aura is kept.
    void Wash(Player* player, uint32 spellId, int32 botHealthPct)
    {
        if (!IsBot(player) && !HasAuraFor(player, spellId))
        {
            // The spray falls on whoever casts it.
            if (spellId == SPELL_SWIRL_SPRAY_DAMAGE)
                player->CastSpell(player, SpellFor(me, spellId), true);
            else
                DoCast(player, spellId, true);
        }

        HoldDamage(me, player, spellId, 750ms, botHealthPct);
    }

    // Whoever holds him from too far away gets the blast at once.
    void CheckTank()
    {
        if (++_farTime % 2 || _swirlTime || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        Unit* victim = me->GetVictim();
        // His melee reach ends at 51.6 yd.
        if (!victim || victim->IsWithinDist2d(&ImmerseusCenter, 54.0f))
            return;

        FaceNow(me, victim);
        DoCast(victim, SPELL_CORROSIVE_BLAST, true);
    }

    void StartSwirl()
    {
        DCPandaria::SayIfText(me, ANN_SWIRL);
        float const angle = frand(0.0f, 2.0f * float(M_PI));
        Position spot = PointFrom(ImmerseusCenter, SwirlMarkerRadius, angle);
        spot.m_positionZ = PoolHeight;
        Creature* marker = me->SummonCreature(NPC_SWIRL_TARGET, spot, TEMPSUMMON_TIMED_DESPAWN, SwirlTime + 500);
        if (!marker)
            return;

        // He turns with the marker, and it goes around him.
        _marker = marker->GetGUID();
        _swirlTime = 1;
        FaceNow(me, angle);
        me->SetTarget();
        DoCastSelf(SPELL_SWIRL);

        // Some of the cracks in the ground around him spray at the same time.
        if (_cracks.empty())
        {
            std::list<Creature*> cracks;
            me->GetCreatureListWithEntryInGrid(cracks, NPC_SWIRL, ArenaRadius);
            for (Creature* crack : cracks)
                _cracks.push_back(crack->GetGUID());
        }

        _spray = _cracks;
        Acore::Containers::RandomResize(_spray, Is25ManRaid() ? 24 : 16);
        for (ObjectGuid const& guid : _spray)
            if (Creature* crack = me->GetMap()->GetCreature(guid))
                crack->CastSpell(crack, SPELL_SWIRL_SPRAY, false);
    }

    void UpdateSwirl(uint32 diff)
    {
        if (!_swirlTime)
            return;

        uint32 const before = _swirlTime;
        _swirlTime += diff;
        Creature* marker = me->GetMap()->GetCreature(_marker);
        if (!marker || _swirlTime >= SwirlTime)
        {
            StopSwirl();
            return;
        }

        if (before <= SwirlCastTime && _swirlTime > SwirlCastTime)
            marker->GetMotionMaster()->MoveCirclePath(ImmerseusCenter.GetPositionX(), ImmerseusCenter.GetPositionY(),
                PoolHeight, SwirlMarkerRadius, IsHeroic() || roll_chance_i(50), 40, FORCED_MOVEMENT_RUN,
                SwirlMarkerSpeed);

        if (_swirlTime > SwirlCastTime)
            FaceNow(me, marker);
    }

    void StopSwirl()
    {
        _swirlTime = 0;
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_SWIRL);
        if (Unit* victim = me->GetVictim())
            me->SetTarget(victim->GetGUID());
        StopSpray();
    }

    void StopSpray()
    {
        for (ObjectGuid const& guid : std::exchange(_spray, { }))
            if (Creature* crack = me->GetMap()->GetCreature(guid))
            {
                crack->InterruptNonMeleeSpells(true);
                crack->RemoveAurasDueToSpell(SPELL_SWIRL_SPRAY);
            }
    }

    // Heroic: every blow on the swollen Immerseus costs a stack, infects who dealt it and frees a Congealed Sha.
    void SpendSwellHits()
    {
        for (ObjectGuid const& guid : std::exchange(_swellHits, { }))
        {
            Aura* swelling = GetAuraFor(me, SPELL_SWELLING_CORRUPTION);
            if (!swelling)
                return;

            swelling->ModStackAmount(-1);
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (!player || !player->IsAlive())
                continue;

            Aura const* corruption = GetAuraFor(player, SPELL_SHA_CORRUPTION);
            if (!corruption || corruption->GetStackAmount() < 3 || !IsBot(player))
                DoCast(player, SPELL_SHA_CORRUPTION, true);
            if (CountAlive(NPC_CONGEALED_SHA) < (Is25ManRaid() ? 16u : 8u))
                DoCastSelf(SPELL_SHA_CORRUPTION_SUMMON, true);
        }
    }

    void StartSplit()
    {
        if (_swirlTime)
            StopSwirl();

        _phase = ImmerseusPhase::Split;
        _splitTime = 0;
        _secondTime = 0;
        _puddlesDone = 0;
        _poolScale = 1.0f;
        events.Reset();
        summons.DespawnEntry(NPC_SHA_BOLT);
        ClearPlayers();
        me->InterruptNonMeleeSpells(false);
        RemoveAuraFor(me, SPELL_SWELLING_CORRUPTION);
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);

        DCPandaria::SayIfText(me, ANN_SPLIT);
        DoCastSelf(SPELL_SPLIT);
        if (IsHeroic())
            me->SummonCreature(NPC_SHA_POOL, ImmerseusCenter, TEMPSUMMON_MANUAL_DESPAWN);
    }

    void UpdateSplit(uint32 diff)
    {
        uint32 const before = _splitTime;
        _splitTime += diff;
        // The puddles come at the end of the cast.
        if (before < 3500 && _splitTime >= 3500)
        {
            DoCastSelf(SPELL_SUBMERGE, true);
            SummonPuddles();
        }

        _secondTime += diff;
        if (_secondTime < IN_MILLISECONDS)
            return;

        _secondTime = 0;
        if (IsHeroic())
            UpdateHeroicPool();
        if (_splitTime < 5000)
            return;

        BotsHeal();
        if (_splitTime >= SplitTime || (!CountAlive(NPC_SHA_PUDDLE) && !CountAlive(NPC_CONTAMINATED_PUDDLE)))
            Reform();
    }

    // The more corruption is left, the more of them belong to the sha.
    void SummonPuddles()
    {
        int32 const total = MaxPuddles();
        int32 const contaminated = std::clamp<int32>((100 - _corruption) * total / 100, total / 5, total - total / 5);
        std::vector<uint32> entries(total, NPC_SHA_PUDDLE);
        std::fill_n(entries.begin(), contaminated, NPC_CONTAMINATED_PUDDLE);
        Acore::Containers::RandomShuffle(entries);

        float const step = 2.0f * float(M_PI) / float(total);
        float angle = frand(0.0f, step);
        for (uint32 entry : entries)
        {
            Position spot = PointFrom(ImmerseusCenter, frand(PoolRadius - 8.0f, PoolRadius), angle);
            spot.m_positionZ = PoolHeight;
            me->SummonCreature(entry, spot, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 1000);
            angle += step;
        }
    }

    // One contaminated puddle for each healer among the bots, those nearest to him first.
    void BotsHeal()
    {
        std::size_t healers = 0;
        for (Player* player : GetFighters(me->GetMap(), ImmerseusCenter, ArenaRadius))
            if (IsBot(player) && IsHealer(player))
                ++healers;
        if (!healers)
            return;

        std::vector<Creature*> puddles;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == NPC_CONTAMINATED_PUDDLE)
                if (Creature* puddle = me->GetMap()->GetCreature(guid))
                    if (puddle->IsAlive() && !puddle->IsFullHealth())
                        puddles.push_back(puddle);

        std::sort(puddles.begin(), puddles.end(), [this](Creature const* left, Creature const* right)
        {
            return left->GetExactDist2dSq(me) < right->GetExactDist2dSq(me);
        });
        if (puddles.size() > healers)
            puddles.resize(healers);
        for (Creature* puddle : puddles)
            puddle->ModifyHealth(int32(puddle->CountPctFromMaxHealth(20)));
    }

    // Heroic: the pool he leaves behind grows until somebody stands in it, and it hurts more with each time.
    void UpdateHeroicPool()
    {
        _poolScale = std::min(_poolScale + 0.12f, 4.0f);
        if (Player* player = PickFighter(me->GetMap(), ImmerseusCenter, HeroicPoolRadius * _poolScale))
        {
            _poolScale = 1.0f;
            if (IsBot(player))
                StrikeSparing(me, player, SPELL_SHA_POOL, 15);
            else
                me->AddAura(SpellFor(me, SPELL_SHA_POOL), player);
        }

        if (Creature* pool = me->FindNearestCreature(NPC_SHA_POOL, 30.0f))
            pool->SetObjectScale(_poolScale);
    }

    void Reform()
    {
        SetCorruption(_corruption - _puddlesDone);
        _puddlesDone = 0;
        summons.DespawnAll();
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_SPLIT);
        me->RemoveAurasDueToSpell(SPELL_SUBMERGE);
        DCPandaria::SayIfText(me, ANN_REFORM);
        DoCastSelf(SPELL_REFORM, true);
        if (_corruption < LastCorruption)
        {
            Finish();
            return;
        }

        me->SetHealth(std::max<uint32>(me->CountPctFromMaxHealth(_corruption), 1));
        MakeReady();
        StartFight();
        DoZoneInCombat();
    }

    void Finish()
    {
        _phase = ImmerseusPhase::Gone;
        events.Reset();
        summons.DespawnAll();
        ClearPlayers();
        StopSpray();
        SetCorruption(0);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        if (me->IsAlive())
        {
            ReportKill(me);
            YieldFight(me);
            MakeProp(me);
            DoCastSelf(SPELL_SUBMERGE, true);
        }

        instance->SetBossState(DATA_IMMERSEUS, DONE);
        CreditEncounter(me, NPC_IMMERSEUS);
        instance->DoRespawnGameObject(instance->GetGuidData(DATA_CHEST_IMMERSEUS), ChestTime);

        SendCho(me->GetMap(), ACTION_CHO_PAST_IMMERSEUS);
        if (me->IsAlive())
            me->DespawnOrUnsummon(4s, Seconds(ChestTime));
    }

    ImmerseusPhase _phase = ImmerseusPhase::Sealed;
    AimedCast _blast;
    int32 _corruption = 100;
    int32 _puddlesDone = 0;
    uint32 _fightTime = 0;
    uint32 _groundTime = 0;
    uint32 _farTime = 0;
    uint32 _swirlTime = 0;                      // since the start of the cast, 0 = no swirl
    uint32 _splitTime = 0;
    uint32 _secondTime = 0;
    float _poolScale = 1.0f;
    bool _isBerserk = false;
    bool _isAtZero = false;
    bool _isFullSecond = false;
    ObjectGuid _marker;
    GuidVector _splashes;
    GuidVector _cracks;                         // all of them around the pool
    GuidVector _spray;                          // those that spray now
    GuidVector _swellHits;
};

// 71603 - Sha Puddle, 71604 - Contaminated Puddle: creep back to Immerseus, and burst when they get there.
struct npc_soo_split_puddle : public ScriptedAI
{
    npc_soo_split_puddle(Creature* creature) : ScriptedAI(creature),
        _isSha(creature->GetEntry() == NPC_SHA_PUDDLE) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        me->SetReactState(REACT_PASSIVE);
        me->SetRegeneratingHealth(false);
        MakeSteadfast(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetWalk(false);
        me->SetSpeed(MOVE_RUN, PuddlePace);
        if (_isSha)
        {
            DoCastSelf(SPELL_SHA_SLIME, true);
            me->SetInCombatWithZone();
        }
        else
        {
            me->SetHealth(std::max<uint32>(me->CountPctFromMaxHealth(1), 1));
            DoCastSelf(SPELL_CONGEALING_AURA, true);
        }
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void AttackStart(Unit* /*who*/) override { }

    void JustDied(Unit* /*killer*/) override
    {
        if (!_isSha)
            return;

        DoCastSelf(SPELL_SHA_RESIDUE, true);
        Report();
    }

    void UpdateAI(uint32 diff) override
    {
        _time += diff;
        if (_isSpent || _time < 500)
            return;

        _time = 0;
        if (!_isSha && !_isPure)
            CheckHealth();

        if (!_isMoving)
        {
            if (++_waited < 4)
                return;

            _isMoving = true;
            me->GetMotionMaster()->MovePoint(1, ImmerseusCenter.GetPositionX(), ImmerseusCenter.GetPositionY(),
                PoolHeight, FORCED_MOVEMENT_RUN, 0.0f, 0.0f, false);
        }

        if (me->IsWithinDist2d(&ImmerseusCenter, PuddleReach))
            Burst();
    }

private:
    void CheckHealth()
    {
        uint8 const stacks = uint8(std::min(me->GetHealthPct() / 10.0f, 7.0f));
        if (stacks)
        {
            Aura* congealing = me->GetAura(SPELL_CONGEALING);
            if (!congealing)
                congealing = me->AddAura(SPELL_CONGEALING, me);
            if (congealing && congealing->GetStackAmount() != stacks)
                congealing->SetStackAmount(stacks);
        }

        if (!me->IsFullHealth())
            return;

        _isPure = true;
        me->RemoveAurasDueToSpell(SPELL_CONGEALING_AURA);
        me->RemoveAurasDueToSpell(SPELL_CONGEALING);
        DoCastSelf(SPELL_PURIFIED, true);
        DoCastSelf(SPELL_PURIFIED_RESIDUE, true);
        Report();
    }

    void Report()
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            SendAction(FindCreature(instance, DATA_IMMERSEUS), ACTION_PUDDLE_DONE);
    }

    void Burst()
    {
        _isSpent = true;
        me->StopMoving();
        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* immerseus = FindCreature(instance, DATA_IMMERSEUS))
                immerseus->CastSpell(immerseus, _isPure ? SPELL_ERUPTING_WATER : SPELL_ERUPTING_SHA, true);
        me->DespawnOrUnsummon(200ms);
    }

    bool const _isSha;
    bool _isPure = false;
    bool _isMoving = false;
    bool _isSpent = false;
    uint8 _waited = 0;
    uint32 _time = 0;
};

// 143579 - Sha Corruption, 143460 - Sha Pool: each stack multiplies the damage by three or by six.
class spell_soo_immerseus_stacks : public AuraScript
{
    PrepareAuraScript(spell_soo_immerseus_stacks);

    void CalcAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& canBeRecalculated)
    {
        canBeRecalculated = true;
        uint8 const stacks = GetStackAmount();
        if (stacks < 2)
            return;

        // The core multiplies with the number of stacks after this.
        bool const isPool = GetId() != SPELL_SHA_CORRUPTION;
        float const factor = std::pow(isPool ? 6.0f : 3.0f, float(std::min<uint8>(stacks, 8) - 1));
        amount = int32(std::min(float(amount) * factor, 100000000.0f) / float(stacks));
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_soo_immerseus_stacks::CalcAmount, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 143436, 143437 - Corrosive Blast: a cone of 30 degrees.
class spell_soo_immerseus_blast : public SpellScript
{
    PrepareSpellScript(spell_soo_immerseus_blast);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject const* target)
        {
            return !target->IsPlayer() || !caster->HasInArc(float(M_PI) / 6.0f, target);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_immerseus_blast::FilterTargets, EFFECT_ALL,
            TARGET_UNIT_CONE_ENEMY_104);
    }
};

void AddSC_boss_soo_immerseus_dc()
{
    RegisterSoOCreatureAI(boss_soo_immerseus);
    RegisterSoOCreatureAI(npc_soo_split_puddle);
    RegisterSpellScript(spell_soo_immerseus_stacks);
    RegisterSpellScript(spell_soo_immerseus_blast);
}
