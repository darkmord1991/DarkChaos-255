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
 * Siege of Orgrimmar - Kor'kron Dark Shamans
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/SiegeOfOrgrimmar/boss_korkron_dark_shamans.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_soo_haromm                    creature 71859
 *   boss_soo_kardris                   creature 71858
 *   npc_soo_shaman_wolf                creatures 71921, 71923
 *   npc_soo_foul_slime                 creature 71825
 *   npc_soo_ashen_elemental            creature 71827
 *   spell_soo_toxic_mist               spell 144089
 *   spell_soo_foul_stream              spell 144090
 *   spell_soo_foul_geyser              spell 143993
 *   spell_soo_iron_prison              spell 144330 (spell script and aura script)
 *
 * Earthbreaker Haromm and Wavebinder Kardris share one life. Each comes with a wolf. At 85, 65 and 50 percent (heroic:
 * 95 percent as well) both drop a totem, and with every totem each of them gets one more spell.
 *
 * DC deltas vs LoA:
 *   * The life is shared by the script. The spell for it (144224) is not needed.
 *   * Storm, tornado, falling ash and iron tomb look themselves who stands in them.
 *   * Foulness: at most three slimes hurt one player at the same time (LoA: all of them, sixteen per geyser).
 *   * An iron tomb breaks after one minute (LoA: it stands until the end of the fight).
 *   * Bots lose only a share of their health to what a player walks out of.
 *   * If the raid is made of bots alone, the shamans attack by themselves after 30 seconds.
 *   * No achievement.
 */

#include "Containers.h"
#include "CreatureScript.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "siege_of_orgrimmar_dc.h"
#include "../pandaria_script_helpers.h"

using namespace SiegeOfOrgrimmar;
using namespace DCPandariaSoO;

namespace
{
enum DarkShamanSpells : uint32
{
    // Haromm
    SPELL_FROSTSTORM_STRIKE         = 144215,
    SPELL_TOXIC_MIST                = 144089,       // 144107 every 3 seconds
    SPELL_TOXICITY                  = 144107,
    SPELL_FOUL_STREAM               = 144090,
    SPELL_ASHEN_WALL                = 144070,
    SPELL_IRON_TOMB                 = 144328,
    SPELL_IRON_TOMB_DAMAGE          = 144334,

    // Kardris
    SPELL_FROSTSTORM_BOLT           = 144214,
    SPELL_TOXIC_STORM               = 144005,       // creature 71801
    SPELL_TOXIC_STORM_CLOUD         = 144006,       // look
    SPELL_TOXIC_STORM_DAMAGE        = 144017,
    SPELL_TOXIC_TORNADO             = 144029,       // look
    SPELL_TOXIC_TORNADO_DAMAGE      = 144030,
    SPELL_FOUL_GEYSER               = 143990,       // channel
    SPELL_FOUL_GEYSER_MISSILE       = 143992,       // 143993 where it lands, with a slime
    SPELL_FOULNESS_DAMAGE           = 144066,
    SPELL_FALLING_ASH               = 143973,       // creature 71789
    SPELL_FALLING_ASH_COSMETIC      = 143986,       // look
    SPELL_FALLING_ASH_DAMAGE        = 143987,
    SPELL_IRON_PRISON               = 144330,
    SPELL_IRON_PRISON_DAMAGE        = 144331,

    // Both
    SPELL_POISONMIST_TOTEM          = 144288,
    SPELL_FOULSTREAM_TOTEM          = 144289,
    SPELL_ASHFLARE_TOTEM            = 144290,
    SPELL_RUSTED_IRON_TOTEM         = 144291,
    SPELL_BLOODLUST                 = 144302,
    SPELL_BERSERK                   = 47008,        // stock

    // Wolves
    SPELL_SWIPE                     = 144303,
    SPELL_REND                      = 144304,

    // Stock pictures. MoP draws the dust and the explosion only by the spells that hit, and rock and mark by one aura:
    // the mark on the ground wears it here.
    VISUAL_FLYING_FIRE              = 55928,        // Flame Sphere
    VISUAL_DUST                     = 43258,        // Dust Cloud, 5 seconds
    VISUAL_EXPLOSION                = 34602
};

enum DarkShamanCreatures : uint32
{
    NPC_POISONMIST_TOTEM            = 71915
};

enum HarommTexts
{
    HAROMM_AGGRO                    = 0,
    HAROMM_POISONMIST_ANNOUNCE      = 1,
    HAROMM_FOULSTREAM_ANNOUNCE      = 2,
    HAROMM_FOULSTREAM               = 3,
    HAROMM_ASHFLARE_ANNOUNCE        = 4,
    HAROMM_BLOODLUST                = 5,
    HAROMM_BLOODLUST_ANNOUNCE       = 6,
    HAROMM_DEATH                    = 7,
    HAROMM_RUSTED_IRON_ANNOUNCE     = 8,
    HAROMM_RUSTED_IRON              = 9
};

enum KardrisTexts
{
    KARDRIS_AGGRO                   = 0,
    KARDRIS_POISONMIST_ANNOUNCE     = 1,
    KARDRIS_POISONMIST              = 2,
    KARDRIS_FOULSTREAM_ANNOUNCE     = 3,
    KARDRIS_ASHFLARE_ANNOUNCE       = 4,
    KARDRIS_ASHFLARE                = 5,
    KARDRIS_BLOODLUST               = 6,
    KARDRIS_BLOODLUST_ANNOUNCE      = 7,
    KARDRIS_DEATH                   = 8
};

enum DarkShamanEvents
{
    EVENT_FROSTSTORM                = 1,            // strike and bolt
    EVENT_TOXIC_MIST,
    EVENT_FOUL_STREAM,
    EVENT_ASHEN_WALL,
    EVENT_IRON_TOMB,
    EVENT_TOXIC_STORM,
    EVENT_FOUL_GEYSER,
    EVENT_FALLING_ASH,
    EVENT_IRON_PRISON,
    EVENT_SWIPE,
    EVENT_REND
};

enum class TotemPhase : uint8
{
    RustedIron,
    Poisonmist,
    Foulstream,
    Ashflare,
    Bloodlust,
    End
};

struct TotemRow
{
    float Health;
    uint32 Spell;
};

TotemRow const TotemRows[] =
{
    { 95.0f, SPELL_RUSTED_IRON_TOTEM },             // heroic
    { 85.0f, SPELL_POISONMIST_TOTEM  },
    { 65.0f, SPELL_FOULSTREAM_TOTEM  },
    { 50.0f, SPELL_ASHFLARE_TOTEM    },
    { 25.0f, SPELL_BLOODLUST         }
};

// The Valley of Strength between the two gates.
Position const ShamansCenter        = { 1625.0f, -4375.0f, 27.0f, 0.0f };
float const ShamansRadius           = 160.0f;

float const StormRadius             = 9.0f;
float const TornadoRadius           = 5.0f;
float const SlimeRadius             = 3.0f;
float const AshHeight               = 75.0f;
float const AshSpeed                = 5.25f;
float const AshRadius               = 18.0f;
float const TombRadius              = 3.0f;
float const StreamHalfWidth         = 5.0f;

// Those who stand off first, then the others, tanks last.
std::vector<Player*> PickCasters(Creature* boss, std::size_t count)
{
    std::vector<Player*> players = PickVictims(boss, 80.0f, 40);
    std::stable_partition(players.begin(), players.end(), [boss](Player* player)
    {
        return !IsTank(player) && boss->GetDistance2d(player) > 8.0f;
    });
    if (players.size() > count)
        players.resize(count);

    return players;
}

// The players of an area spell: without its aura, tanks only if there are not enough others.
void PickCursed(Unit* caster, uint32 spellId, std::size_t count, std::list<WorldObject*>& targets)
{
    std::vector<WorldObject*> players;
    for (WorldObject* target : targets)
        if (Player* player = target->ToPlayer())
            if (!HasAuraFor(player, spellId))
                players.push_back(player);

    Acore::Containers::RandomShuffle(players);
    std::stable_partition(players.begin(), players.end(), [caster](WorldObject* target)
    {
        return target->ToPlayer() != caster->GetVictim() && !IsTank(target->ToPlayer());
    });
    if (players.size() > count)
        players.resize(count);

    targets.assign(players.begin(), players.end());
}
}

// What the two share: one life, the totems, the end.
struct SoODarkShamanAI : public SoOBossAI
{
    SoODarkShamanAI(Creature* creature, uint32 partner, uint32 wolf) :
        SoOBossAI(creature, DATA_KORKRON_DARK_SHAMANS, ShamansCenter, ShamansRadius), _partner(partner), _wolf(wolf)
    {
        scheduler.ClearValidator();
        MakeSteadfast(me);
    }

    void Reset() override
    {
        BossAI::Reset();
        _isFighting = false;
        _phase = 0;
        _waitTime = 0;
        me->SetReactState(REACT_DEFENSIVE);

        scheduler.Schedule(2s, [this](TaskContext context)
        {
            if (me->IsInEvadeMode())
            {
                context.Repeat(1s);
                return;
            }

            Creature* wolf = me->SummonCreature(_wolf, me->GetPosition());
            if (!wolf)
                return;

            if (me->IsEngaged())
                wolf->SetInCombatWithZone();
            else
                me->EnterVehicle(wolf, 0);
        });
    }

    void JustEngagedWith(Unit* who) override
    {
        if (_isFighting)
            return;

        // Sends them home if the Juggernaut still stands. A rider gets no way home and would evade for ever.
        me->ExitVehicle();
        BossAI::JustEngagedWith(who);
        if (instance->GetBossState(DATA_KORKRON_DARK_SHAMANS) != IN_PROGRESS)
            return;

        _isFighting = true;
        me->SetReactState(REACT_AGGRESSIVE);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_FROSTSTORM, 5500ms);
        Milliseconds const limit = Milliseconds(GetTimeLimit(me->GetMap(), 9 * MINUTE * IN_MILLISECONDS));
        scheduler.Schedule(limit, [this](TaskContext /*context*/)
        {
            me->CastSpell(me, SPELL_BERSERK, true);
        });
        OnFightStart();

        if (Creature* partner = FindCreature(instance, _partner))
            if (partner->IsAlive() && !partner->IsEngaged())
                partner->AI()->DoZoneInCombat();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        bool const wasFighting = _isFighting;
        _isFighting = false;
        if (wasFighting)
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

        BossAI::EnterEvadeMode(why);
        if (!wasFighting)
            return;

        CleanUp();
        if (Creature* partner = FindCreature(instance, _partner))
        {
            if (!partner->IsAlive())
                partner->Respawn();
            else if (partner->IsEngaged())
                partner->AI()->EnterEvadeMode(EVADE_REASON_OTHER);
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (Creature* partner = FindCreature(instance, _partner))
            if (partner->IsAlive())
                ShareDamage(partner, damage);
    }

    // A player walks out of most of it, a bot does not.
    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*schoolMask*/) override
    {
        if (type == SPELL_DIRECT_DAMAGE)
            damage = uint32(SpareBot(victim, int32(damage), victim == me->GetVictim() ? 60 : 30));
    }

    void JustDied(Unit* /*killer*/) override
    {
        _isFighting = false;
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        CleanUp();
        SayDeath();

        Creature* partner = FindCreature(instance, _partner);
        if (!partner || !partner->IsAlive())
            return;

        // Haromm's corpse has the loot, Kardris' has none.
        if (partner->GetEntry() == NPC_EARTHBREAKER_HAROMM)
            KillForPlayers(partner, &ShamansCenter, ShamansRadius);
        else
            KillForPlayers(partner);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!UpdateVictim())
        {
            WaitForBots(diff);
            return;
        }

        if (IsAbandoned(diff))
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        for (; _phase < uint8(TotemPhase::End) && me->HealthBelowPct(TotemRows[_phase].Health); ++_phase)
            if (_phase != uint8(TotemPhase::RustedIron) || IsHeroic())
                StartPhase(TotemPhase(_phase), TotemRows[_phase].Spell);

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

protected:
    virtual void OnFightStart() = 0;
    virtual void StartPhase(TotemPhase phase, uint32 spellId) = 0;
    virtual void SayDeath() = 0;
    virtual void CleanUp()
    {
        for (uint32 spellId : { SPELL_FROSTSTORM_STRIKE, SPELL_TOXIC_MIST, SPELL_TOXICITY, SPELL_IRON_PRISON })
            RemoveAuraFromPlayers(me, spellId);
    }

    bool IsFighting() const { return _isFighting; }

private:
    // They wait to be attacked. Nobody in a raid of bots takes the first step.
    void WaitForBots(uint32 diff)
    {
        _waitTime += diff;
        if (_waitTime < 30 * IN_MILLISECONDS)
            return;

        _waitTime = 0;
        if (!me->IsAlive() || me->IsInEvadeMode() || !IsRaidOfBots(me->GetMap())
            || !instance->CheckRequiredBosses(DATA_KORKRON_DARK_SHAMANS))
            return;

        if (Player* player = PickFighter(me->GetMap(), me->GetPosition(), 60.0f))
            AttackStart(player);
    }

    uint32 const _partner;
    uint32 const _wolf;
    bool _isFighting = false;
    uint8 _phase = 0;
    uint32 _waitTime = 0;
};

struct boss_soo_haromm : public SoODarkShamanAI
{
    boss_soo_haromm(Creature* creature) : SoODarkShamanAI(creature, DATA_KARDRIS, NPC_DARKFANG) { }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() != NPC_DARKFANG && summon->GetEntry() != NPC_ASHEN_ELEMENTAL)
            MakeProp(summon);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SpellFor(me, SPELL_ASHEN_WALL))
            RaiseWall();
        else if (spellInfo->Id == SpellFor(me, SPELL_IRON_TOMB))
            for (Player* player : PickCasters(me, Is25ManRaid() ? 3 : 2))
                BuildTomb(player->GetPosition());
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FROSTSTORM:
                DoCastVictim(SPELL_FROSTSTORM_STRIKE);
                RelieveTank(me, SPELL_FROSTSTORM_STRIKE, 3, 60.0f);
                events.ScheduleEvent(EVENT_FROSTSTORM, 6s, 7s);
                break;
            case EVENT_TOXIC_MIST:
                DoCastSelf(SPELL_TOXIC_MIST);
                events.ScheduleEvent(EVENT_TOXIC_MIST, 32500ms);
                break;
            case EVENT_FOUL_STREAM:
            {
                // Those who breathe the mist have enough of it.
                std::vector<Player*> players = PickVictims(me, 50.0f, 1, SPELL_TOXIC_MIST);
                if (players.empty())
                    players = PickVictims(me, 50.0f, 1);
                if (!players.empty())
                    DoCast(players.front(), SPELL_FOUL_STREAM);
                events.ScheduleEvent(EVENT_FOUL_STREAM, 32500ms);
                break;
            }
            case EVENT_ASHEN_WALL:
                DoCastVictim(SPELL_ASHEN_WALL);
                events.ScheduleEvent(EVENT_ASHEN_WALL, 31500ms);
                break;
            case EVENT_IRON_TOMB:
                DoCastSelf(SPELL_IRON_TOMB);
                events.ScheduleEvent(EVENT_IRON_TOMB, 31500ms);
                break;
            default:
                break;
        }
    }

protected:
    void OnFightStart() override
    {
        DCPandaria::SayIfText(me, HAROMM_AGGRO);
    }

    void SayDeath() override
    {
        DCPandaria::SayIfText(me, HAROMM_DEATH);
    }

    void StartPhase(TotemPhase phase, uint32 spellId) override
    {
        DoCastSelf(spellId, true);
        switch (phase)
        {
            case TotemPhase::RustedIron:
                DCPandaria::SayIfText(me, HAROMM_RUSTED_IRON_ANNOUNCE);
                DCPandaria::SayIfText(me, HAROMM_RUSTED_IRON);
                events.ScheduleEvent(EVENT_IRON_TOMB, 1s);
                break;
            case TotemPhase::Poisonmist:
                DCPandaria::SayIfText(me, HAROMM_POISONMIST_ANNOUNCE);
                events.ScheduleEvent(EVENT_TOXIC_MIST, 1s);
                break;
            case TotemPhase::Foulstream:
                DCPandaria::SayIfText(me, HAROMM_FOULSTREAM_ANNOUNCE);
                DCPandaria::SayIfText(me, HAROMM_FOULSTREAM);
                events.ScheduleEvent(EVENT_FOUL_STREAM, 1s);
                break;
            case TotemPhase::Ashflare:
                DCPandaria::SayIfText(me, HAROMM_ASHFLARE_ANNOUNCE);
                events.ScheduleEvent(EVENT_ASHEN_WALL, 1s);
                break;
            case TotemPhase::Bloodlust:
                DCPandaria::SayIfText(me, HAROMM_BLOODLUST);
                DCPandaria::SayIfText(me, HAROMM_BLOODLUST_ANNOUNCE);
                break;
            default:
                break;
        }
    }

    void CleanUp() override
    {
        SoODarkShamanAI::CleanUp();
        for (ObjectGuid const& guid : _tombs)
            if (GameObject* tomb = me->GetMap()->GetGameObject(guid))
                tomb->Delete();
        _tombs.clear();
    }

private:
    // Nine elementals side by side across the way of the tank.
    void RaiseWall()
    {
        Unit* victim = me->GetVictim();
        if (!victim)
            return;

        Position const center = victim->GetPosition();
        float const across = me->GetAngle(victim) + float(M_PI) / 2.0f;
        for (int32 i = -4; i <= 4; ++i)
        {
            Position place = PointFrom(center, 3.0f * std::abs(i), i < 0 ? across + float(M_PI) : across);
            place.SetOrientation(me->GetAngle(victim) + float(M_PI));
            me->UpdateAllowedPositionZ(place.GetPositionX(), place.GetPositionY(), place.m_positionZ);
            me->SummonCreature(NPC_ASHEN_ELEMENTAL, place, TEMPSUMMON_TIMED_DESPAWN,
                (IsHeroic() ? 120 : 60) * IN_MILLISECONDS);
        }
    }

    void BuildTomb(Position const& place)
    {
        PlaceMark(me, place, 2500ms, VISUAL_DUST);
        scheduler.Schedule(2500ms, [this, place](TaskContext /*context*/)
        {
            if (!IsFighting())
                return;

            for (Player* player : GetFighters(me->GetMap(), place, TombRadius))
            {
                StrikeFor(me, player, SPELL_IRON_TOMB_DAMAGE,
                    SpareBot(player, ValueOf(me, SPELL_IRON_TOMB_DAMAGE, EFFECT_1), 40));
                if (!IsBot(player))
                    player->KnockbackFrom(place.GetPositionX(), place.GetPositionY(), 10.0f, 10.0f);
            }

            if (GameObject* tomb = me->SummonGameObject(GO_IRON_TOMB, place.GetPositionX(), place.GetPositionY(),
                place.GetPositionZ(), place.GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, 60))
                _tombs.push_back(tomb->GetGUID());
        });
    }

    std::vector<ObjectGuid> _tombs;
};

struct boss_soo_kardris : public SoODarkShamanAI
{
    boss_soo_kardris(Creature* creature) : SoODarkShamanAI(creature, DATA_KORKRON_DARK_SHAMANS, NPC_BLOODCLAW) { }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() == NPC_BLOODCLAW)
            return;

        if (summon->GetEntry() == NPC_FOUL_SLIME)
        {
            if (IsFighting())
                summon->SetInCombatWithZone();
            else
                summon->DespawnOrUnsummon(1ms);
            return;
        }

        MakeProp(summon);
        if (summon->GetEntry() == NPC_TOXIC_STORM)
            StartStorm(summon);
        else if (summon->GetEntry() == NPC_FALLING_ASH)
            DropAsh(summon);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SpellFor(me, SPELL_FOUL_GEYSER))
            return;

        scheduler.Schedule(500ms, [this](TaskContext context)
        {
            Unit* target = ObjectAccessor::GetUnit(*me, _geyserTarget);
            if (!target || !target->IsAlive() || !me->HasUnitState(UNIT_STATE_CASTING))
                return;

            me->CastSpell(target, SPELL_FOUL_GEYSER_MISSILE, true);
            if (context.GetRepeatCounter() < 15)
                context.Repeat(500ms);
        });
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FROSTSTORM:
                DoCastVictim(SPELL_FROSTSTORM_BOLT);
                events.ScheduleEvent(EVENT_FROSTSTORM, 7500ms, 8s);
                break;
            case EVENT_TOXIC_STORM:
                for (Player* player : PickCasters(me, 1))
                    DoCast(player, SPELL_TOXIC_STORM);
                events.ScheduleEvent(EVENT_TOXIC_STORM, 31s);
                break;
            case EVENT_FOUL_GEYSER:
                if (Unit* victim = me->GetVictim())
                {
                    _geyserTarget = victim->GetGUID();
                    DoCast(victim, SPELL_FOUL_GEYSER);
                }
                events.ScheduleEvent(EVENT_FOUL_GEYSER, 32500ms);
                break;
            case EVENT_FALLING_ASH:
                DoCastSelf(SPELL_FALLING_ASH);
                events.ScheduleEvent(EVENT_FALLING_ASH, 32500ms);
                break;
            case EVENT_IRON_PRISON:
                DoCastSelf(SPELL_IRON_PRISON);
                events.ScheduleEvent(EVENT_IRON_PRISON, 31500ms);
                break;
            default:
                break;
        }
    }

protected:
    void OnFightStart() override
    {
        scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            DCPandaria::SayIfText(me, KARDRIS_AGGRO);
        });
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            SpreadFoulness();
            context.Repeat(1s);
        });
    }

    void SayDeath() override
    {
        DCPandaria::SayIfText(me, KARDRIS_DEATH);
    }

    void StartPhase(TotemPhase phase, uint32 spellId) override
    {
        // Haromm's cast reaches both of them.
        if (phase != TotemPhase::Bloodlust)
            DoCastSelf(spellId, true);

        switch (phase)
        {
            case TotemPhase::RustedIron:
                events.ScheduleEvent(EVENT_IRON_PRISON, 1s);
                break;
            case TotemPhase::Poisonmist:
                Announce(KARDRIS_POISONMIST_ANNOUNCE);
                DCPandaria::SayIfText(me, KARDRIS_POISONMIST);
                events.ScheduleEvent(EVENT_TOXIC_STORM, 1s);
                break;
            case TotemPhase::Foulstream:
                Announce(KARDRIS_FOULSTREAM_ANNOUNCE);
                events.ScheduleEvent(EVENT_FOUL_GEYSER, 1s);
                break;
            case TotemPhase::Ashflare:
                Announce(KARDRIS_ASHFLARE_ANNOUNCE);
                DCPandaria::SayIfText(me, KARDRIS_ASHFLARE);
                events.ScheduleEvent(EVENT_FALLING_ASH, 1s);
                break;
            case TotemPhase::Bloodlust:
                DCPandaria::SayIfText(me, KARDRIS_BLOODLUST);
                Announce(KARDRIS_BLOODLUST_ANNOUNCE);
                break;
            default:
                break;
        }
    }

private:
    // The same line comes from Haromm. Whoever is near him has read it already.
    void Announce(uint8 group)
    {
        Creature* haromm = FindCreature(instance, DATA_KORKRON_DARK_SHAMANS);
        if (!haromm || me->GetExactDist2d(haromm) > 40.0f)
            DCPandaria::SayIfText(me, group);
    }

    void SpreadFoulness()
    {
        std::vector<Position> slimes;
        for (ObjectGuid const& guid : summons)
            if (guid.GetEntry() == NPC_FOUL_SLIME)
                if (Creature* slime = me->GetMap()->GetCreature(guid))
                    if (slime->IsAlive())
                        slimes.push_back(slime->GetPosition());
        if (slimes.empty())
            return;

        for (Player* player : GetFighters(me->GetMap(), ShamansCenter, ShamansRadius))
        {
            int32 const touching = std::min<int32>(3, std::count_if(slimes.begin(), slimes.end(),
                [player](Position const& slime) { return player->GetExactDist2d(&slime) < SlimeRadius; }));
            if (touching)
                StrikeSparing(me, player, SPELL_FOULNESS_DAMAGE, 2 * touching, float(touching));
        }
    }

    // A cloud that stands for a minute. After 11 seconds a tornado leaves it.
    void StartStorm(Creature* storm)
    {
        ShowLook(storm, SPELL_TOXIC_STORM_CLOUD);
        Pulse(storm, 2s, [](Unit* source)
        {
            for (Player* player : GetFighters(source->GetMap(), source->GetPosition(), StormRadius))
                StrikeSparing(source, player, SPELL_TOXIC_STORM_DAMAGE, 8);
            return true;
        });

        scheduler.Schedule(11s, [this, place = storm->GetPosition()](TaskContext /*context*/)
        {
            if (!IsFighting())
                return;

            Creature* tornado = me->SummonCreature(NPC_TOXIC_TORNADO, place, TEMPSUMMON_TIMED_DESPAWN,
                MINUTE * IN_MILLISECONDS);
            if (!tornado)
                return;

            ShowLook(tornado, SPELL_TOXIC_TORNADO);
            Pulse(tornado, 1s, [place, ticks = 0u](Unit* source) mutable
            {
                if (ticks++ % 4 == 0)
                {
                    Position goal = PointFrom(place, frand(5.0f, 20.0f), frand(0.0f, 2.0f * float(M_PI)));
                    source->UpdateAllowedPositionZ(goal.GetPositionX(), goal.GetPositionY(), goal.m_positionZ);
                    source->GetMotionMaster()->MovePoint(0, goal);
                }

                for (Player* player : GetFighters(source->GetMap(), source->GetPosition(), TornadoRadius))
                {
                    StrikeSparing(source, player, SPELL_TOXIC_TORNADO_DAMAGE, 5);
                    if (!IsBot(player))
                        player->KnockbackFrom(source->GetPositionX(), source->GetPositionY(), 10.0f, 10.0f);
                }
                return true;
            });
        });
    }

    // A burning rock comes down for 14 seconds.
    void DropAsh(Creature* ash)
    {
        Position const place = ash->GetPosition();
        ash->SetDisableGravity(true);
        ash->SetCanFly(true);
        ash->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ() + AshHeight, 0.0f);
        ash->SetObjectScale(3.0f);
        ash->AddAura(VISUAL_FLYING_FIRE, ash);
        PlaceMark(me, place, 15s, SPELL_FALLING_ASH_COSMETIC);

        ObjectGuid const guid = ash->GetGUID();
        scheduler.Schedule(500ms, [this, guid, place](TaskContext /*context*/)
        {
            if (Creature* rock = me->GetMap()->GetCreature(guid))
                rock->GetMotionMaster()->MovePoint(0, place, FORCED_MOVEMENT_NONE, AshSpeed, false);
        });
        scheduler.Schedule(Milliseconds(uint32(AshHeight / AshSpeed * 1000.0f) + 600),
            [this, guid, place](TaskContext /*context*/)
        {
            Creature* rock = me->GetMap()->GetCreature(guid);
            if (!rock || !IsFighting())
                return;

            rock->CastSpell(rock, VISUAL_EXPLOSION, true);
            rock->DespawnOrUnsummon(1s);
            for (Player* player : GetFighters(me->GetMap(), place, 50.0f))
            {
                bool const isUnder = player->GetExactDist2d(&place) < AshRadius;
                int32 const damage = ValueOf(me, SPELL_FALLING_ASH_DAMAGE, EFFECT_1)
                    + (isUnder ? ValueOf(me, SPELL_FALLING_ASH_DAMAGE, EFFECT_0) : 0);
                StrikeFor(me, player, SPELL_FALLING_ASH_DAMAGE, SpareBot(player, damage, 30));
            }
        });
    }

    ObjectGuid _geyserTarget;
};

// What comes in a fight stays in it. The boss takes it away at the end.
struct SoOShamanAddAI : public ScriptedAI
{
    SoOShamanAddAI(Creature* creature) : ScriptedAI(creature) { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

protected:
    // Calls the raid back every two seconds.
    void UpdateCombat(uint32 diff)
    {
        _combatTimer += diff;
        if (_combatTimer < 2 * IN_MILLISECONDS)
            return;

        _combatTimer = 0;
        InstanceScript* instance = me->GetInstanceScript();
        if (!me->GetVehicleKit() || !me->GetVehicleKit()->IsVehicleInUse())
            if (instance && instance->GetBossState(DATA_KORKRON_DARK_SHAMANS) == IN_PROGRESS)
                me->SetInCombatWithZone();
    }

private:
    uint32 _combatTimer = 0;
};

// Darkfang and Bloodclaw
struct npc_soo_shaman_wolf : public SoOShamanAddAI
{
    npc_soo_shaman_wolf(Creature* creature) : SoOShamanAddAI(creature) { }

    void Reset() override
    {
        events.Reset();
        me->SetReactState(REACT_DEFENSIVE);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->SetReactState(REACT_AGGRESSIVE);
        events.ScheduleEvent(EVENT_REND, 5s);
        events.ScheduleEvent(EVENT_SWIPE, 6500ms);

        if (TempSummon* summon = me->ToTempSummon())
            if (Unit* master = summon->GetSummonerUnit())
                if (master->IsAlive() && !master->IsEngaged())
                    master->ToCreature()->AI()->DoZoneInCombat();
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*schoolMask*/) override
    {
        if (type == SPELL_DIRECT_DAMAGE)
            damage = uint32(SpareBot(victim, int32(damage), victim == me->GetVictim() ? 40 : 15));
        // Rend has no end while the wolf lives, and it grows with every bite
        else if (type == DOT)
            damage = uint32(SpareBot(victim, int32(damage), 7));
    }

    void UpdateAI(uint32 diff) override
    {
        UpdateCombat(diff);
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 const eventId = events.ExecuteEvent())
        {
            if (eventId == EVENT_REND)
            {
                DoCastVictim(SPELL_REND);
                events.ScheduleEvent(EVENT_REND, 9500ms);
            }
            else if (eventId == EVENT_SWIPE)
            {
                DoCastVictim(SPELL_SWIPE);
                events.ScheduleEvent(EVENT_SWIPE, 7s);
            }
        }

        DoMeleeAttackIfReady();
    }
};

struct npc_soo_foul_slime : public SoOShamanAddAI
{
    npc_soo_foul_slime(Creature* creature) : SoOShamanAddAI(creature) { }

    void UpdateAI(uint32 diff) override
    {
        UpdateCombat(diff);
        if (UpdateVictim())
            DoMeleeAttackIfReady();
    }
};

// Stands in its place and strikes at whoever comes too close.
struct npc_soo_ashen_elemental : public SoOShamanAddAI
{
    npc_soo_ashen_elemental(Creature* creature) : SoOShamanAddAI(creature)
    {
        me->SetCombatMovement(false);
        me->SetReactState(REACT_PASSIVE);
    }

    void UpdateAI(uint32 diff) override
    {
        UpdateCombat(diff);
        _lookTimer += diff;
        if (_lookTimer >= IN_MILLISECONDS)
        {
            _lookTimer = 0;
            Unit* victim = me->GetVictim();
            if (!victim || !victim->IsAlive() || !me->IsWithinMeleeRange(victim))
            {
                me->AttackStop();
                if (Player* player = PickFighter(me->GetMap(), me->GetPosition(), 3.5f))
                    AttackStart(player);
            }
        }

        if (me->GetVictim())
            DoMeleeAttackIfReady();
    }

private:
    uint32 _lookTimer = 0;
};

// 144089 - Toxic Mist
class spell_soo_toxic_mist : public SpellScript
{
    PrepareSpellScript(spell_soo_toxic_mist);

    void PickTargets(std::list<WorldObject*>& targets)
    {
        PickCursed(GetCaster(), SPELL_TOXIC_MIST, GetCaster()->GetMap()->Is25ManRaid() ? 5 : 2, targets);
        _targets = targets;
    }

    void CopyTargets(std::list<WorldObject*>& targets)
    {
        targets = _targets;
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_toxic_mist::PickTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_toxic_mist::CopyTargets, EFFECT_1,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }

    std::list<WorldObject*> _targets;
};

// 144090 - Foul Stream: a stripe of ten yards, not a cone.
class spell_soo_foul_stream : public SpellScript
{
    PrepareSpellScript(spell_soo_foul_stream);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        float const angle = GetExplTargetUnit() ? caster->GetAngle(GetExplTargetUnit()) : caster->GetOrientation();
        targets.remove_if([caster, angle](WorldObject* target)
        {
            return !target->IsPlayer()
                || DistanceToRay(caster->GetPosition(), angle, target->GetPosition()) > StreamHalfWidth;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_foul_stream::FilterTargets, EFFECT_0,
            TARGET_UNIT_CONE_ENEMY_24);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_foul_stream::FilterTargets, EFFECT_1,
            TARGET_UNIT_CONE_ENEMY_24);
    }
};

// 143993 - Foul Geyser: sixteen of them come down around the tank.
class spell_soo_foul_geyser : public SpellScript
{
    PrepareSpellScript(spell_soo_foul_geyser);

    void SpareBots()
    {
        if (GetHitUnit())
            SetHitDamage(SpareBot(GetHitUnit(), GetHitDamage(), 4));
    }

    void Register() override
    {
        OnHit += SpellHitFn(spell_soo_foul_geyser::SpareBots);
    }
};

// 144330 - Iron Prison
class spell_soo_iron_prison : public SpellScript
{
    PrepareSpellScript(spell_soo_iron_prison);

    void PickTargets(std::list<WorldObject*>& targets)
    {
        PickCursed(GetCaster(), SPELL_IRON_PRISON, 2, targets);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_soo_iron_prison::PickTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// A minute later the prison bursts and takes the whole health of its prisoner, less the armour. Half of it from a bot.
class spell_soo_iron_prison_aura : public AuraScript
{
    PrepareAuraScript(spell_soo_iron_prison_aura);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        Unit* caster = GetCaster();
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE || !caster || !caster->IsEngaged())
            return;

        StrikeFor(caster, target, SPELL_IRON_PRISON_DAMAGE,
            int32(target->CountPctFromMaxHealth(IsBot(target) ? 50 : 100)));
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_soo_iron_prison_aura::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_soo_korkron_dark_shamans_dc()
{
    RegisterSoOCreatureAI(boss_soo_haromm);
    RegisterSoOCreatureAI(boss_soo_kardris);
    RegisterSoOCreatureAI(npc_soo_shaman_wolf);
    RegisterSoOCreatureAI(npc_soo_foul_slime);
    RegisterSoOCreatureAI(npc_soo_ashen_elemental);
    RegisterSpellScript(spell_soo_toxic_mist);
    RegisterSpellScript(spell_soo_foul_stream);
    RegisterSpellScript(spell_soo_foul_geyser);
    RegisterSpellAndAuraScriptPair(spell_soo_iron_prison, spell_soo_iron_prison_aura);
}
