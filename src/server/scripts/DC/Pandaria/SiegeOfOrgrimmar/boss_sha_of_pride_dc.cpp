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
 * Siege of Orgrimmar - Sha of Pride
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/boss_sha_of_pride.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_soo_sha_of_pride              creature 71734
 *   npc_soo_norushen_sha_room          creature 71967
 *   npc_soo_manifestation_of_pride     creature 71946
 *   npc_soo_reflection                 creature 72172
 *   npc_soo_rift_of_corruption         creature 72846
 *   spell_soo_mark_of_arrogance        spell 144351
 *   spell_soo_aura_of_pride            spell 146817
 *
 * The Sha rests until the Lingering Corruptions of its room are dead. In the fight everybody gathers pride, five at a
 * time, from nearly everything it does. Every 75 seconds Swelling Pride hits the raid and asks for it: from 25 on
 * something bursts at the player's feet, from 50 on he has to stand at a mark, from 75 on he hurts all around him, and
 * with 100 the Sha takes him. The Gift of the Titans keeps pride away for a while. Below 30 % Norushen gives his life
 * and takes all pride with him.
 *
 * DC deltas vs LoA:
 *   * Pride is a number on an aura (its charges) instead of the alternate power bar.
 *   * A bot stops at 90 pride: it can play neither the way there nor the way back from serving the Sha.
 *   * Who is hit by Imprison, the Gift, the Reflections and the bolts is chosen by the script.
 *   * Corrupted Prison: the script puts the prisoner into the middle (no row in spell_target_position needed). Players
 *     open it by standing on the lit parts. From the 4th second on a free bot counts for one part more every second.
 *   * Gift of the Titans: players who have it must stand together as in MoP. Bots with the gift count as being there.
 *   * Projection: a player has to stand at the mark within 6 seconds. A bot is counted as standing there.
 *   * Bursting Pride, Projection and the bolts of the rifts: a mark on the ground and a blow of the script when its
 *     time is over, instead of the missiles.
 *   * Swelling Pride and Unleashed never take more than three quarters of anybody's full health at once.
 *   * Reaching Attack only if nobody at all stands within its reach.
 *   * Heroic: at most eight rifts at once. If no player closes one for 12 seconds, a bot does. Banishment is left out:
 *     LoA never casts it.
 *   * The four Shadow Prisons (72017) need no script.
 *   * No achievements.
 */

#include "Containers.h"
#include "CreatureTextMgr.h"
#include "Group.h"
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
enum PrideSpells
{
    // The state of the players
    SPELL_PRIDE                 = 144343,       // its charges are the number
    SPELL_OVERCOME              = 144843,       // 100 pride: stronger, and the next Swelling Pride takes him
    SPELL_OVERCOME_CHARMED      = 144863,
    SPELL_WEAKENED_RESOLVE      = 147207,

    // Norushen
    SPELL_GIFT_HEALER           = 144359,
    SPELL_GIFT_DAMAGE           = 146594,
    SPELL_POWER_OF_THE_TITANS   = 144364,

    // Sha of Pride
    SPELL_SUBMERGED             = 139832,
    SPELL_SHA_VORTEX            = 146024,
    SPELL_MARK_OF_ARROGANCE     = 144351,
    SPELL_WOUNDED_PRIDE         = 144358,
    SPELL_REACHING_ATTACK       = 144774,
    SPELL_IMPRISON              = 144563,
    SPELL_PRISON_BURST          = 144615,
    SPELL_SELF_REFLECTION       = 144800,
    SPELL_SWELLING_PRIDE        = 144400,
    SPELL_BURSTING_PRIDE_MARK   = 144910,       // look
    SPELL_BURSTING_PRIDE        = 144911,
    SPELL_PROJECTION            = 146822,
    SPELL_PROJECTION_MARK       = 145066,       // look
    SPELL_PROJECTION_BURST      = 145320,
    SPELL_AURA_OF_PRIDE         = 146817,
    SPELL_AURA_OF_PRIDE_DAMAGE  = 146818,
    SPELL_UNLEASHED             = 144832,
    SPELL_UNLEASHED_DAMAGE      = 144836,
    SPELL_BERSERK               = 47008,

    // Manifestation of Pride, Reflection, Rift of Corruption
    SPELL_EMERGE                = 144778,
    SPELL_MOCKING_BLAST         = 144379,
    SPELL_REFLECTION_VISUAL     = 144784,
    SPELL_REFLECTION_BURST      = 144788,
    SPELL_RIFT_VISUAL           = 147186,
    SPELL_BOLT_OF_CORRUPTION_MARK = 147391,     // look, with a ball that comes down
    SPELL_BOLT_OF_CORRUPTION    = 147198,
    SPELL_COLLAPSING_RIFT       = 147388
};

enum PrideTexts
{
    SHA_INTRO               = 0,
    SHA_AGGRO               = 1,
    SHA_UNLEASHED           = 2,
    SHA_IMPRISON            = 3,
    SHA_SELF_REFLECTION     = 4,
    SHA_SWELLING_PRIDE      = 5,
    SHA_KILL                = 6,
    SHA_SWELLING_ANNOUNCE   = 7,

    NORUSHEN_WORTHY         = 0,
    NORUSHEN_THERE          = 1,
    NORUSHEN_IT_COMES       = 2,
    NORUSHEN_DEATH          = 3,

    CHO_OUTRO               = 18
};

enum PrideEvents
{
    EVENT_MARK              = 1,
    EVENT_WOUNDED_PRIDE,
    EVENT_REACHING_ATTACK,
    EVENT_IMPRISON,
    EVENT_SELF_REFLECTION,
    EVENT_MANIFESTATION,
    EVENT_SWELLING_PRIDE,
    EVENT_RIFT
};

float const RoomRadius          = 68.0f;
uint32 const PridePerHit        = 5;
uint32 const MostPride          = 100;
uint32 const MostPrideOfBots    = 90;
uint32 const MaxRifts           = 8;
uint32 const RiftPatience       = 12;           // seconds
uint32 const MaxReflections     = 5;
uint32 const BerserkTime        = 10 * MINUTE * IN_MILLISECONDS;
uint32 const ChestTime          = 7 * DAY;
float const PrisonPartArc       = float(M_PI) / 6.0f;       // to both sides
float const PrisonPartInner     = 7.15f;
float const PrisonPartOuter     = 10.0f;
float const TogetherRadius      = 8.0f;
float const ProjectionRadius    = 4.0f;
float const BurstingRadius      = 4.0f;
float const AuraOfPrideRadius   = 4.5f;
float const RiftRadius          = 2.5f;
float const BoltRadius          = 2.0f;

struct PrisonInfo
{
    uint32 Spell;
    Position Middle;
    std::array<float, 3> Parts;                 // where the parts A, B and C lie, seen from the middle
};

// In the order of SoOPrisons.
PrisonInfo const Prisons[PRISON_COUNT] =
{
    { 144636, { 722.94f, 1129.06f, 356.07f, 5.23f }, { 5.69f, 3.58f, 1.50f } },
    { 144574, { 764.13f, 1137.86f, 356.07f, 4.10f }, { 4.11f, 6.20f, 2.03f } },
    { 144684, { 773.06f, 1096.81f, 356.07f, 2.57f }, { 2.55f, 4.62f, 0.42f } },
    { 144683, { 731.49f, 1087.53f, 356.07f, 0.99f }, { 5.19f, 0.99f, 3.04f } }
};

// Two of them are used with 10 players, all four with 25.
uint8 const PrisonOrder[] = { PRISON_WEST, PRISON_EAST, PRISON_SOUTH, PRISON_NORTH };

Position const ManifestationPlaces[] =
{
    { 735.08f, 1173.70f, 356.07f, 4.87f },      // 10 players
    { 687.02f, 1099.83f, 356.07f, 0.15f },      // 25 players: both sides
    { 809.14f, 1125.79f, 356.07f, 3.30f }
};

// Everything of this fight that would stay on a player.
uint32 const FightAuras[] =
{
    SPELL_PRIDE, SPELL_OVERCOME, SPELL_OVERCOME_CHARMED, SPELL_WEAKENED_RESOLVE, SPELL_GIFT_HEALER, SPELL_GIFT_DAMAGE,
    SPELL_POWER_OF_THE_TITANS, SPELL_MARK_OF_ARROGANCE, SPELL_WOUNDED_PRIDE, SPELL_REACHING_ATTACK, SPELL_PROJECTION,
    SPELL_AURA_OF_PRIDE, 144636, 144574, 144684, 144683
};

bool HasGift(Unit const* unit)
{
    return HasAuraFor(unit, SPELL_GIFT_HEALER) || HasAuraFor(unit, SPELL_GIFT_DAMAGE);
}

// Whoever has no counter does not take part, and the gift keeps pride away.
void AddPride(Unit* unit, uint32 amount = PridePerHit)
{
    Player* player = unit->ToPlayer();
    if (!player || !player->IsAlive() || player->IsCharmed() || !HasAuraFor(player, SPELL_PRIDE) || HasGift(player))
        return;

    uint32 const most = IsBot(player) ? MostPrideOfBots : MostPride;
    uint32 const pride = std::min(GetCounter(player, SPELL_PRIDE) + amount, most);
    SetCounter(player, SPELL_PRIDE, pride);
    if (pride == MostPride && !HasAuraFor(player, SPELL_OVERCOME))
        player->CastSpell(player, SPELL_OVERCOME, true);
}

bool IsFighting(Creature const* creature)
{
    InstanceScript const* instance = creature->GetInstanceScript();
    return instance && instance->GetBossState(DATA_SHA_OF_PRIDE) == IN_PROGRESS;
}
}

// 71734 - Sha of Pride
struct boss_soo_sha_of_pride : public SoOBossAI
{
    boss_soo_sha_of_pride(Creature* creature) : SoOBossAI(creature, DATA_SHA_OF_PRIDE, PrideCenter, RoomRadius)
    {
        me->SetCombatMovement(false);
        MakeSteadfast(me);
        scheduler.ClearValidator();
    }

    void Reset() override
    {
        BossAI::Reset();
        ClearPrisons();
        _isFighting = false;
        _isUnleashing = false;
        _isUnleashed = false;
        _isHardHit = false;
        _isCastingSwell = false;
        _isBerserk = false;
        _isSwelling = false;
        _fightTime = 0;
        _timeLimit = 0;
        _energy = 0;
        _energyStep = 0;
        SetEnergy(me, 0);

        if (instance->GetData(DATA_SHA_OF_PRIDE_PRE_EVENT) == DONE)
            Emerge();
        else
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            DoCastSelf(SPELL_SUBMERGED, true);
            DoCastSelf(SPELL_SHA_VORTEX, true);
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        if (_isFighting)
            return;

        // Sends it home if the Amalgam still lives.
        BossAI::JustEngagedWith(who);
        if (instance->GetBossState(DATA_SHA_OF_PRIDE) != IN_PROGRESS)
            return;

        _isFighting = true;
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandaria::SayIfText(me, SHA_AGGRO);
        for (Player* player : GetFighters(me->GetMap(), PrideCenter, RoomRadius))
            SetCounter(player, SPELL_PRIDE, 0);

        events.ScheduleEvent(EVENT_WOUNDED_PRIDE, 10s);
        events.ScheduleEvent(EVENT_MARK, 33s);
        events.ScheduleEvent(EVENT_REACHING_ATTACK, 2s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_RIFT, 10s);
        ScheduleRound(51s, 25s, 60s);
        SendAction(FindCreature(instance, DATA_NORUSHEN_SHA_ROOM), ACTION_ENCOUNTER_START);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        bool const wasFighting = _isFighting;
        _isFighting = false;
        if (wasFighting)
        {
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            ClearPrisons();
            ClearPlayers();
            SendAction(FindCreature(instance, DATA_NORUSHEN_SHA_ROOM), ACTION_ENCOUNTER_RESET);
        }

        me->RemoveAllAuras();
        BossAI::EnterEvadeMode(why);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SHA_KILL);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        if (type == DIRECT_DAMAGE)
        {
            if (HasAuraFor(victim, SPELL_WOUNDED_PRIDE))
                AddPride(victim);
        }
        else if (_isHardHit && type == SPELL_DIRECT_DAMAGE)
        {
            damage = std::min<uint32>(damage, victim->CountPctFromMaxHealth(75));
            // Unleashed he goes on hitting everybody until the end
            if (_isUnleashed && !_isCastingSwell)
                damage = uint32(SpareBot(victim, int32(damage), 20));
        }
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SpellFor(me, SPELL_UNLEASHED_DAMAGE))
            AddPride(target);
    }

    void OnSpellStart(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SpellFor(me, SPELL_SWELLING_PRIDE))
            _isHardHit = _isCastingSwell = true;
    }

    void OnSpellFailed(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellFailed(spellInfo);
        if (spellInfo->Id == SpellFor(me, SPELL_SWELLING_PRIDE) && _isFighting)
        {
            _isHardHit = _isUnleashed;
            _isCastingSwell = false;
            events.RescheduleEvent(EVENT_SWELLING_PRIDE, 1s);
        }
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        BossAI::OnSpellCast(spellInfo);
        if (!_isFighting)
            return;

        if (spellInfo->Id == SpellFor(me, SPELL_SWELLING_PRIDE))
        {
            _isHardHit = _isUnleashed;
            _isCastingSwell = false;
            Swell();
        }
        else if (spellInfo->Id == SpellFor(me, SPELL_IMPRISON))
            Imprison();
        else if (spellInfo->Id == SpellFor(me, SPELL_UNLEASHED))
            Unleash();
    }

    void JustDied(Unit* killer) override
    {
        _isFighting = false;
        ClearPrisons();
        ClearPlayers();
        BossAI::JustDied(killer);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        instance->DoRespawnGameObject(instance->GetGuidData(DATA_CHEST_SHA_OF_PRIDE), ChestTime);
        me->DespawnOrUnsummon(5s, Seconds(ChestTime));
        StartOutro();
    }

    void UpdateAI(uint32 diff) override
    {
        _secondTime += diff;
        bool const isSecond = _secondTime >= IN_MILLISECONDS;
        if (isSecond)
            _secondTime = 0;

        scheduler.Update(diff);
        if (!_isFighting)
        {
            if (isSecond)
                UpdateRest();
            if (!UpdateVictim() || !_isFighting)
                return;
        }

        if (IsAbandoned(diff))
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        if (isSecond)
        {
            UpdateEnergy();
            UpdatePrisons();
        }

        _fightTime += diff;
        if (!_timeLimit)
            _timeLimit = GetTimeLimit(me->GetMap(), BerserkTime);

        if (!_isBerserk && _fightTime >= _timeLimit)
        {
            _isBerserk = true;
            DoCastSelf(SPELL_BERSERK, true);
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (!_isUnleashing && me->HealthBelowPct(30))
        {
            _isUnleashing = true;
            DCPandaria::SayIfText(me, SHA_UNLEASHED);
            // Without Norushen the spell has no target.
            if (DoCastSelf(SPELL_UNLEASHED) != SPELL_CAST_OK)
                Unleash();
            return;
        }

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_MARK:
                DoCastSelf(SPELL_MARK_OF_ARROGANCE);
                events.Repeat(20500ms);
                break;
            case EVENT_WOUNDED_PRIDE:
                DoCastVictim(SPELL_WOUNDED_PRIDE);
                RelieveTank(me, SPELL_WOUNDED_PRIDE, 1, RoomRadius);
                events.Repeat(16s, 18s);
                break;
            case EVENT_REACHING_ATTACK:
                if (!me->IsWithinMeleeRange(me->GetVictim()) && !TurnToSomebodyInReach(me, PrideCenter, RoomRadius))
                    DoCastVictim(SPELL_REACHING_ATTACK);
                events.Repeat(2s);
                break;
            case EVENT_IMPRISON:
                DCPandaria::SayIfText(me, SHA_IMPRISON);
                // The targets are the script's own, so a cast that fails is made up for.
                if (DoCastSelf(SPELL_IMPRISON) != SPELL_CAST_OK)
                    Imprison();
                break;
            case EVENT_SELF_REFLECTION:
                DCPandaria::SayIfText(me, SHA_SELF_REFLECTION);
                DoCastSelf(SPELL_SELF_REFLECTION);
                SummonReflections();
                break;
            case EVENT_MANIFESTATION:
                if (Is25ManRaid())
                {
                    me->SummonCreature(NPC_MANIFESTATION_OF_PRIDE, ManifestationPlaces[1], TEMPSUMMON_MANUAL_DESPAWN);
                    me->SummonCreature(NPC_MANIFESTATION_OF_PRIDE, ManifestationPlaces[2], TEMPSUMMON_MANUAL_DESPAWN);
                }
                else
                    me->SummonCreature(NPC_MANIFESTATION_OF_PRIDE, ManifestationPlaces[0], TEMPSUMMON_MANUAL_DESPAWN);
                break;
            case EVENT_SWELLING_PRIDE:
                // The bar stands still until this has been cast.
                if (DoCastSelf(SPELL_SWELLING_PRIDE) != SPELL_CAST_OK)
                {
                    events.RescheduleEvent(EVENT_SWELLING_PRIDE, 1s);
                    break;
                }
                DCPandaria::SayIfText(me, SHA_SWELLING_PRIDE);
                DCPandaria::SayIfText(me, SHA_SWELLING_ANNOUNCE);
                break;
            case EVENT_RIFT:
                TearRift();
                events.Repeat(Is25ManRaid() ? 4s : 8s);
                break;
            default:
                break;
        }
    }

private:
    struct Prison
    {
        ObjectGuid Prisoner;
        uint32 Seconds = 0;
    };

    void ScheduleRound(Milliseconds imprison, Milliseconds reflection, Milliseconds manifestation)
    {
        events.RescheduleEvent(EVENT_IMPRISON, imprison);
        events.RescheduleEvent(EVENT_SELF_REFLECTION, reflection);
        events.RescheduleEvent(EVENT_MANIFESTATION, manifestation);
    }

    // Before the fight: the corruption of the room, and Norushen, who has to stand there.
    void UpdateRest()
    {
        if (!me->IsAlive() || !instance->IsBossDone(DATA_NORUSHEN) || me->IsInEvadeMode())
            return;

        Creature* norushen = FindCreature(instance, DATA_NORUSHEN_SHA_ROOM);
        if (!norushen || !norushen->IsAlive())
        {
            // Not before his other self has had the time to send him over.
            if (norushen)
                norushen->DespawnOrUnsummon();
            else if (++_missingSeconds < 15)
                return;

            _missingSeconds = 0;
            me->GetMap()->SummonCreature(NPC_NORUSHEN_SHA_ROOM, NorushenShaRoom);
            return;
        }

        if (instance->GetData(DATA_SHA_OF_PRIDE_PRE_EVENT) == DONE)
            return;

        if (_corruptions.empty())
        {
            std::list<Creature*> corruptions;
            me->GetCreatureListWithEntryInGrid(corruptions, NPC_LINGERING_CORRUPTION, 100.0f);
            for (Creature* corruption : corruptions)
                _corruptions.push_back(corruption->GetGUID());
        }

        // None at all: the grid is not there yet, or the data has none. Nobody has to wait for ever.
        if (_corruptions.empty() && ++_emptySeconds < 30)
            return;

        for (ObjectGuid const& guid : _corruptions)
            if (Creature* corruption = me->GetMap()->GetCreature(guid))
                if (corruption->IsAlive())
                    return;

        instance->SetData(DATA_SHA_OF_PRIDE_PRE_EVENT, DONE);
        DCPandaria::SayIfText(norushen, NORUSHEN_IT_COMES);
        scheduler.Schedule(4s, [this](TaskContext const& /*context*/)
        {
            DCPandaria::SayIfText(me, SHA_INTRO);
            Emerge();
        });
    }

    void Emerge()
    {
        me->RemoveAurasDueToSpell(SPELL_SUBMERGED);
        me->RemoveAurasDueToSpell(SPELL_SHA_VORTEX);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_DEFENSIVE);
    }

    // 75 seconds to a full bar: one, one and two a second.
    void UpdateEnergy()
    {
        for (Player* player : GetFighters(me->GetMap(), PrideCenter, RoomRadius))
            if (!HasAuraFor(player, SPELL_PRIDE))
                SetCounter(player, SPELL_PRIDE, 0);

        if (_isSwelling || me->HasUnitState(UNIT_STATE_CASTING) || (_isUnleashing && !_isUnleashed))
            return;

        _energy += ++_energyStep % 3 == 0 ? 2 : 1;
        SetEnergy(me, int32(_energy));
        if (_energy < 100)
            return;

        _isSwelling = true;
        events.RescheduleEvent(EVENT_SWELLING_PRIDE, 500ms);
    }

    void ClearEnergy()
    {
        _energy = 0;
        _isSwelling = false;
        SetEnergy(me, 0);
        events.CancelEvent(EVENT_SWELLING_PRIDE);
    }

    void Swell()
    {
        ClearEnergy();
        ScheduleRound(51s, 25s, 60s);

        for (Player* player : GetFighters(me->GetMap(), PrideCenter, RoomRadius))
        {
            if (player->IsCharmed())
                continue;

            uint32 const pride = GetCounter(player, SPELL_PRIDE) + PridePerHit;
            if (pride >= MostPride && !IsBot(player))
            {
                me->AddAura(SpellFor(me, SPELL_OVERCOME_CHARMED), player);
                continue;
            }

            if (pride >= 75)
                HoldAura(me, player, SPELL_AURA_OF_PRIDE, 25s);
            else if (pride >= 50)
                Project(player);
            else if (pride >= 25)
                Burst(player);

            AddPride(player);
        }
    }

    // Something bursts where he stands now.
    void Burst(Player* player)
    {
        Position const place = player->GetPosition();
        MarkTarget(me, place, 3s, SPELL_BURSTING_PRIDE_MARK);
        scheduler.Schedule(3s, [this, place](TaskContext const& /*context*/)
        {
            for (Player* victim : GetFighters(me->GetMap(), place, BurstingRadius))
                StrikeSparing(me, victim, SPELL_BURSTING_PRIDE, 10);
        });
    }

    // He has to be at the mark in time, or everybody pays for it.
    void Project(Player* player)
    {
        HoldAura(me, player, SPELL_PROJECTION, 6s);
        if (IsBot(player))
            return;

        Position const place = PointFrom({ player->GetPositionX(), player->GetPositionY(), PrideCenter.GetPositionZ() },
            frand(5.0f, 10.0f), frand(0.0f, 2.0f * float(M_PI)));
        MarkTarget(me, place, 6s, SPELL_PROJECTION_MARK);
        scheduler.Schedule(6s, [this, place, guid = player->GetGUID()](TaskContext const& /*context*/)
        {
            Player* target = ObjectAccessor::GetPlayer(*me, guid);
            if (!target || !target->IsAlive() || target->IsWithinDist2d(&place, ProjectionRadius))
                return;

            for (Player* victim : GetFighters(me->GetMap(), PrideCenter, RoomRadius))
            {
                StrikeFor(me, victim, SPELL_PROJECTION_BURST, ValueOf(me, SPELL_PROJECTION_BURST));
                AddPride(victim);
            }
        });
    }

    void Imprison()
    {
        std::vector<Player*> victims = PickVictims(me, RoomRadius, MAXRAIDSIZE);
        std::erase_if(victims, [this](Player* player)
        {
            return player->IsCharmed() || HasGift(player) || player == me->GetVictim() || IsPrisoner(player);
        });
        // Healers after the damage dealers, tanks last.
        std::stable_partition(victims.begin(), victims.end(), [](Player* player)
        {
            return !IsTank(player) && !IsHealer(player);
        });

        std::size_t next = 0;
        for (std::size_t i = 0; i < std::size_t(Is25ManRaid() ? 4 : 2) && next < victims.size(); ++i)
            if (!_prisons[PrisonOrder[i]].Prisoner)
                Imprison(PrisonOrder[i], victims[next++]);
    }

    void Imprison(uint8 index, Player* player)
    {
        PrisonInfo const& info = Prisons[index];
        _prisons[index] = { player->GetGUID(), 0 };

        // The prison bursts open under those who stand there.
        for (Player* victim : GetFighters(me->GetMap(), info.Middle, PrisonPartOuter))
        {
            if (victim == player)
                continue;

            StrikeFor(me, victim, SPELL_PRISON_BURST, SpareBot(victim, ValueOf(me, SPELL_PRISON_BURST, EFFECT_1)));
            AddPride(victim);
            victim->KnockbackFrom(info.Middle.GetPositionX(), info.Middle.GetPositionY(), 15.0f, 6.5f);
        }

        player->NearTeleportTo(info.Middle.GetPositionX(), info.Middle.GetPositionY(),
            info.Middle.GetPositionZ() + 0.2f, info.Middle.GetOrientation());
        me->AddAura(SpellFor(me, info.Spell), player);
        AddPride(player);

        SetObject(DATA_PRISON_FLOOR_FIRST + index, GO_STATE_ACTIVE);
        for (uint8 part = 0; part < CountParts(); ++part)
            SetObject(GetPartData(index, part), GO_STATE_READY);
    }

    bool IsPrisoner(Player const* player) const
    {
        return std::any_of(_prisons.begin(), _prisons.end(), [player](Prison const& prison)
        {
            return prison.Prisoner == player->GetGUID();
        });
    }

    uint8 CountParts() const { return Is25ManRaid() ? 3 : 2; }

    static uint32 GetPartData(uint8 prison, uint8 part) { return DATA_PRISON_PART_FIRST + 3 * prison + part; }

    void SetObject(uint32 type, GOState state)
    {
        if (GameObject* go = FindObject(instance, type))
            if (go->GetGoState() != state)
                go->SetGoState(state);
    }

    void UpdatePrisons()
    {
        if (std::none_of(_prisons.begin(), _prisons.end(), [](Prison const& prison) { return bool(prison.Prisoner); }))
            return;

        std::vector<Player*> const fighters = GetFighters(me->GetMap(), PrideCenter, RoomRadius);
        uint32 freeBots = uint32(std::count_if(fighters.begin(), fighters.end(), [this](Player* player)
        {
            return IsBot(player) && !player->IsCharmed() && !IsPrisoner(player) && player != me->GetVictim();
        }));

        for (uint8 index = 0; index < PRISON_COUNT; ++index)
        {
            Prison& prison = _prisons[index];
            if (!prison.Prisoner)
                continue;

            Player* prisoner = ObjectAccessor::GetPlayer(*me, prison.Prisoner);
            if (!prisoner || !prisoner->IsAlive() || !HasAuraFor(prisoner, Prisons[index].Spell))
            {
                Open(index);
                continue;
            }

            ++prison.Seconds;
            uint32 helpers = prison.Seconds > 3 ? std::min(prison.Seconds - 3, freeBots) : 0;
            uint8 taken = 0;
            for (uint8 part = 0; part < CountParts(); ++part)
            {
                bool isTaken = std::any_of(fighters.begin(), fighters.end(), [&](Player* player)
                {
                    return player != prisoner && !player->IsCharmed() && StandsOn(player, Prisons[index], part);
                });
                if (!isTaken && helpers)
                {
                    --helpers;
                    --freeBots;
                    isTaken = true;
                }

                if (isTaken)
                    ++taken;
                SetObject(GetPartData(index, part), isTaken ? GO_STATE_ACTIVE_ALTERNATIVE : GO_STATE_READY);
            }

            if (taken == CountParts())
                Open(index);
        }
    }

    static bool StandsOn(Player const* player, PrisonInfo const& info, uint8 part)
    {
        float const distance = player->GetExactDist2d(&info.Middle);
        if (distance < PrisonPartInner || distance > PrisonPartOuter)
            return false;

        float const off = Position::NormalizeOrientation(info.Middle.GetAngle(player) - info.Parts[part]);
        return off <= PrisonPartArc || off >= 2.0f * float(M_PI) - PrisonPartArc;
    }

    void Open(uint8 index)
    {
        if (Player* prisoner = ObjectAccessor::GetPlayer(*me, _prisons[index].Prisoner))
            RemoveAuraFor(prisoner, Prisons[index].Spell);

        _prisons[index] = Prison();
        SetObject(DATA_PRISON_FLOOR_FIRST + index, GO_STATE_READY);
        for (uint8 part = 0; part < 3; ++part)
            SetObject(GetPartData(index, part), GO_STATE_ACTIVE);
    }

    void ClearPrisons()
    {
        for (uint8 index = 0; index < PRISON_COUNT; ++index)
            Open(index);
    }

    // Those with the most pride see themselves.
    void SummonReflections()
    {
        std::vector<Player*> players = GetFighters(me->GetMap(), PrideCenter, RoomRadius);
        std::erase_if(players, [](Player* player) { return player->IsCharmed(); });
        Acore::Containers::RandomShuffle(players);
        std::stable_sort(players.begin(), players.end(), [](Player* left, Player* right)
        {
            return GetCounter(left, SPELL_PRIDE) > GetCounter(right, SPELL_PRIDE);
        });
        if (players.size() > MaxReflections)
            players.resize(MaxReflections);

        for (Player* player : players)
            me->SummonCreature(NPC_REFLECTION, player->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                3 * IN_MILLISECONDS);
    }

    // Norushen dies for the raid, and all pride with him. From now on everybody is hit every ten seconds.
    void Unleash()
    {
        if (_isUnleashed)
            return;

        _isUnleashed = true;
        _isHardHit = true;
        if (!HasAuraFor(me, SPELL_UNLEASHED))
            me->AddAura(SpellFor(me, SPELL_UNLEASHED), me);

        if (Creature* norushen = FindCreature(instance, DATA_NORUSHEN_SHA_ROOM))
            if (norushen->IsAlive())
                Unit::Kill(me, norushen);

        for (Player* player : GetFighters(me->GetMap(), PrideCenter, RoomRadius))
            if (!player->IsCharmed())
            {
                RemoveAuraFor(player, SPELL_OVERCOME);
                SetCounter(player, SPELL_PRIDE, 0);
            }

        ClearEnergy();
        ScheduleRound(42s, 16s, 51s);
    }

    void TearRift()
    {
        if (CountAlive(NPC_RIFT_OF_CORRUPTION) >= MaxRifts)
            return;

        for (uint8 attempt = 0; attempt < 6; ++attempt)
        {
            Position place = PointFrom(PrideCenter, frand(45.0f, 62.0f), frand(0.0f, 2.0f * float(M_PI)));
            float const ground = me->GetMapHeight(place.GetPositionX(), place.GetPositionY(),
                PrideCenter.GetPositionZ() + 3.0f);
            if (std::abs(ground - PrideCenter.GetPositionZ()) > 3.0f
                || !me->IsWithinLOS(place.GetPositionX(), place.GetPositionY(), ground + 2.0f))
                continue;

            place.m_positionZ = ground;
            me->SummonCreature(NPC_RIFT_OF_CORRUPTION, place, TEMPSUMMON_MANUAL_DESPAWN);
            return;
        }
    }

    void ClearPlayers()
    {
        for (uint32 spellId : FightAuras)
            RemoveAuraFromPlayers(me, spellId);
    }

    // The Vale is free. Jaina and Lor'themar come for the raid, and the portals open behind their scene
    // (siege_of_orgrimmar_dc.cpp).
    void StartOutro()
    {
        if (instance->GetData(DATA_SHA_OF_PRIDE_PAST_EVENT) == DONE)
            return;

        Creature* jaina = FindCreature(instance, DATA_JAINA_SHA_ROOM);
        instance->SetData(DATA_SHA_OF_PRIDE_PAST_EVENT, jaina ? IN_PROGRESS : DONE);
        SendAction(jaina, ACTION_START_INTRO);

        if (Creature* cho = me->GetMap()->SummonCreature(NPC_CHO_SHA_ROOM, NorushenShaRoom, nullptr,
            2 * MINUTE * IN_MILLISECONDS))
        {
            cho->SetReactState(REACT_PASSIVE);
            cho->ReplaceAllNpcFlags(UNIT_NPC_FLAG_NONE);
            DCPandaria::SayIfText(cho, CHO_OUTRO, nullptr, 3s);
        }
    }

    std::array<Prison, PRISON_COUNT> _prisons;
    GuidVector _corruptions;
    uint32 _emptySeconds = 0;
    uint32 _missingSeconds = 0;
    uint32 _secondTime = 0;
    uint32 _fightTime = 0;
    uint32 _timeLimit = 0;                          // worked out once, so that it does not jump when players leave
    uint32 _energy = 0;
    uint32 _energyStep = 0;
    bool _isFighting = false;
    bool _isSwelling = false;
    bool _isUnleashing = false;
    bool _isUnleashed = false;
    bool _isHardHit = false;
    bool _isCastingSwell = false;
    bool _isBerserk = false;
};

// 71967 - Norushen, in the room of the Sha: gives the raid the Gift of the Titans
struct npc_soo_norushen_sha_room : public ScriptedAI
{
    npc_soo_norushen_sha_room(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_ENCOUNTER_START:
                _isHelping = true;
                _giftTimer = 8;
                break;
            case ACTION_ENCOUNTER_RESET:
                _isHelping = false;
                _gifted.clear();
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == POINT_MOTION_TYPE && pointId == PointThere)
            DCPandaria::SayIfText(me, NORUSHEN_THERE);
    }

    void JustDied(Unit* /*killer*/) override
    {
        DCPandaria::SayIfText(me, NORUSHEN_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!_isThere)
        {
            _isThere = true;
            if (me->GetExactDist2d(&NorushenShaRoom) > 10.0f)
                GoAhead();
        }

        _secondTime += diff;
        if (_secondTime < IN_MILLISECONDS)
            return;

        _secondTime = 0;
        if (!_isHelping)
            return;

        if (--_giftTimer == 0)
            Give();
        else if (!_gifted.empty())
            Watch();
    }

private:
    // He has just come from the other room.
    void GoAhead()
    {
        scheduler.Schedule(2s, [this](TaskContext const& /*context*/)
        {
            DCPandaria::SayIfText(me, NORUSHEN_WORTHY);
        }).Schedule(4s, [this](TaskContext const& /*context*/)
        {
            me->GetMotionMaster()->MovePoint(PointThere, NorushenShaRoom, FORCED_MOVEMENT_WALK);
        }).Schedule(90s, [this](TaskContext const& /*context*/)
        {
            // If the way is blocked.
            if (me->GetExactDist2d(&NorushenShaRoom) > 10.0f)
                me->NearTeleportTo(NorushenShaRoom.GetPositionX(), NorushenShaRoom.GetPositionY(),
                    NorushenShaRoom.GetPositionZ(), NorushenShaRoom.GetOrientation());
        });
    }

    void Give()
    {
        _giftTimer = 25;
        _gifted.clear();

        bool const is25 = me->GetMap()->Is25ManRaid();
        uint32 healers = is25 ? 2 : 1;
        uint32 others = is25 ? 6 : 2;
        for (Player* player : PickVictims(me, RoomRadius, MAXRAIDSIZE))
        {
            if (player->IsCharmed())
                continue;

            bool const isHealer = IsHealer(player);
            uint32& left = isHealer ? healers : others;
            if (!left || (!isHealer && IsTank(player)))
                continue;

            --left;
            HoldAura(me, player, isHealer ? SPELL_GIFT_HEALER : SPELL_GIFT_DAMAGE, 20s);
            _gifted.push_back(player->GetGUID());
        }
    }

    // Who has the gift and stands with all the others who have it gets the Power of the Titans as well.
    void Watch()
    {
        std::vector<Player*> gifted;
        for (ObjectGuid const& guid : _gifted)
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                if (player->IsAlive() && HasGift(player))
                    gifted.push_back(player);

        if (gifted.size() != _gifted.size() || gifted.size() < 2)
            return;

        for (Player* player : gifted)
            for (Player* other : gifted)
                if (!IsBot(player) && !IsBot(other) && !player->IsWithinDist2d(other, TogetherRadius))
                    return;

        for (Player* player : gifted)
            player->CastSpell(player, SPELL_POWER_OF_THE_TITANS, true);
        _gifted.clear();
    }

    static constexpr uint32 PointThere = 1;

    GuidVector _gifted;
    uint32 _secondTime = 0;
    uint32 _giftTimer = 0;
    bool _isHelping = false;
    bool _isThere = false;
};

// 71946 - Manifestation of Pride
struct npc_soo_manifestation_of_pride : public ScriptedAI
{
    npc_soo_manifestation_of_pride(Creature* creature) : ScriptedAI(creature)
    {
        MakeSteadfast(me);
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_EMERGE, true);
        scheduler.Schedule(2s, [this](TaskContext const& /*context*/)
        {
            me->RemoveAurasDueToSpell(SPELL_EMERGE);
            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat();
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SpellFor(me, SPELL_MOCKING_BLAST))
            AddPride(target);
    }

    void OnSpellFailed(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SpellFor(me, SPELL_MOCKING_BLAST) || !me->IsAlive())
            return;

        // Interrupted: it comes for its victim until it can cast again.
        _blastTimer = 6 * IN_MILLISECONDS;
        me->SetCombatMovement(true);
        if (Unit* victim = me->GetVictim())
            me->GetMotionMaster()->MoveChase(victim);
    }

    // Last Word: more pride for the two nearest, tanks apart.
    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(3s);
        if (!IsFighting(me))
            return;

        std::vector<Player*> players = GetFighters(me->GetMap(), PrideCenter, RoomRadius);
        std::erase_if(players, [](Player* player) { return player->IsCharmed() || IsTank(player); });
        std::sort(players.begin(), players.end(), [this](Player* left, Player* right)
        {
            return me->GetExactDist2dSq(left) < me->GetExactDist2dSq(right);
        });
        for (std::size_t i = 0; i < std::min<std::size_t>(players.size(), 2); ++i)
            AddPride(players[i]);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!UpdateVictim())
        {
            if (!me->IsInCombat() && me->HasReactState(REACT_AGGRESSIVE))
                DoZoneInCombat();
            return;
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_blastTimer > diff)
        {
            _blastTimer -= diff;
            DoMeleeAttackIfReady();
            return;
        }

        _blastTimer = urand(1000, 2000);        // and the cast of three seconds
        me->SetCombatMovement(false);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->StopMoving();
        DoCastSelf(SPELL_MOCKING_BLAST);
    }

private:
    uint32 _blastTimer = 500;
};

// 72172 - Reflection: rises under a player and bursts out three seconds later
struct npc_soo_reflection : public ScriptedAI
{
    npc_soo_reflection(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_REFLECTION_VISUAL, true);
        scheduler.Schedule(3s, [this](TaskContext const& /*context*/)
        {
            me->RemoveAurasDueToSpell(SPELL_REFLECTION_VISUAL);
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            me->SetCombatMovement(true);
            me->SetReactState(REACT_AGGRESSIVE);
            DoCastSelf(SPELL_REFLECTION_BURST, true);
            DoZoneInCombat();
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SpellFor(me, SPELL_REFLECTION_BURST))
            AddPride(target);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        if (type == SPELL_DIRECT_DAMAGE)
            damage = uint32(SpareBot(victim, int32(damage)));
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (me->HasReactState(REACT_PASSIVE))
            return;

        if (UpdateVictim())
            DoMeleeAttackIfReady();
        else if (!me->IsInCombat())
            DoZoneInCombat();
    }
};

// 72846 - Rift of Corruption, heroic: throws bolts until somebody closes it with his own body
struct npc_soo_rift_of_corruption : public ScriptedAI
{
    npc_soo_rift_of_corruption(Creature* creature) : ScriptedAI(creature)
    {
        MakeProp(me);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_RIFT_VISUAL, true);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        _touchTimer += diff;
        if (_touchTimer < 500)
            return;

        _touchTimer = 0;
        if (!IsFighting(me))
            return;

        if (Player* player = FindCloser())
        {
            Close(player);
            return;
        }

        if (++_halfSeconds % 10 == 0)
            ThrowBolt();
    }

private:
    Player* FindCloser() const
    {
        Player* bot = nullptr;
        for (Player* player : GetFighters(me->GetMap(), PrideCenter, RoomRadius))
        {
            if (player->IsCharmed() || HasAuraFor(player, SPELL_WEAKENED_RESOLVE)
                || GetCounter(player, SPELL_PRIDE) >= MostPride)
                continue;

            if (player->IsWithinDist2d(me, RiftRadius))
                return player;

            if (_halfSeconds >= 2 * RiftPatience && IsBot(player) && !IsTank(player) && !IsHealer(player)
                && (!bot || me->GetExactDist2dSq(player) < me->GetExactDist2dSq(bot)))
                bot = player;
        }

        return bot;
    }

    void Close(Player* closer)
    {
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 8.0f))
            StrikeSparing(me, player, SPELL_COLLAPSING_RIFT);

        me->CastSpell(closer, SPELL_WEAKENED_RESOLVE, true);
        AddPride(closer);
        me->DespawnOrUnsummon();
    }

    void ThrowBolt()
    {
        for (Player* player : PickVictims(me, 2.0f * RoomRadius, MAXRAIDSIZE))
        {
            if (player->IsCharmed() || HasGift(player) || IsTank(player))
                continue;

            Position const place = player->GetPosition();
            MarkTarget(me, place, 3s, SPELL_BOLT_OF_CORRUPTION_MARK);
            scheduler.Schedule(3s, [this, place](TaskContext const& /*context*/)
            {
                for (Player* victim : GetFighters(me->GetMap(), place, BoltRadius))
                {
                    StrikeSparing(me, victim, SPELL_BOLT_OF_CORRUPTION);
                    AddPride(victim);
                }
            });
            return;
        }
    }

    uint32 _touchTimer = 0;
    uint32 _halfSeconds = 0;
};

// 144351 - Mark of Arrogance: whoever takes it off somebody is proud of it
class spell_soo_mark_of_arrogance : public AuraScript
{
    PrepareAuraScript(spell_soo_mark_of_arrogance);

    void HandleDispel(DispelInfo* dispelInfo)
    {
        if (Unit* dispeller = dispelInfo->GetDispeller())
            AddPride(dispeller);
    }

    void Register() override
    {
        AfterDispel += AuraDispelFn(spell_soo_mark_of_arrogance::HandleDispel);
    }
};

// 146817 - Aura of Pride: hurts all around the player, in the name of the Sha. MoP lets the player cast the damage.
class spell_soo_aura_of_pride : public AuraScript
{
    PrepareAuraScript(spell_soo_aura_of_pride);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Player* carrier = GetTarget()->ToPlayer();
        Creature* sha = GetCaster() ? GetCaster()->ToCreature() : nullptr;
        if (!carrier || !sha || !IsFighting(sha))
            return;

        for (Player* player : GetFighters(carrier->GetMap(), carrier->GetPosition(), AuraOfPrideRadius))
        {
            if (player == carrier || player->IsCharmed())
                continue;

            StrikeSparing(sha, player, SPELL_AURA_OF_PRIDE_DAMAGE, 5);
            // Bots do not step aside; for them it is the hurt only.
            if (!IsBot(player))
                AddPride(player);
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_soo_aura_of_pride::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

void AddSC_boss_soo_sha_of_pride_dc()
{
    RegisterSoOCreatureAI(boss_soo_sha_of_pride);
    RegisterSoOCreatureAI(npc_soo_norushen_sha_room);
    RegisterSoOCreatureAI(npc_soo_manifestation_of_pride);
    RegisterSoOCreatureAI(npc_soo_reflection);
    RegisterSoOCreatureAI(npc_soo_rift_of_corruption);
    RegisterSpellScript(spell_soo_mark_of_arrogance);
    RegisterSpellScript(spell_soo_aura_of_pride);
}
