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
 * Throne of Thunder (map 1098): Ji-Kun.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8 (src/server/scripts/Pandaria/ThroneOfThunder/boss_jikun.cpp at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_ji_kun                        creature 69712
 *   npc_ji_kun_egg                     creatures 68194, 68202, 69628
 *   npc_ji_kun_nestling                creatures 68192, 70134
 *   npc_ji_kun_juvenile                creature 70095
 *   npc_ji_kun_feed                    creatures 68178, 70130
 *   npc_ji_kun_feed_pool               creature 68188
 *   go_ji_kun_nest_feather             object 216453
 *   spell_ji_kun_regurgitate           spell 134385
 *   spell_ji_kun_caw                   spell 138923
 *   spell_ji_kun_splash                spells 134375, 140129
 *   spell_ji_kun_daedalian_wings       spell 134339
 *   spell_ji_kun_flight                spell 133755
 *
 * The fight: Ji-Kun stands in the middle of a platform with ten nests around it, five below and five above. Every 40
 * (25 players: 30) seconds the eggs of one nest begin to hatch. Below, hatchlings come out of them that grow with her
 * feed and lay more eggs; above, juveniles that circle over the raid. A few players jump into the nest and kill the
 * brood; what dies there drops a feather that carries them on and back up. Meanwhile she throws quills and sound waves
 * at the platform, spits feed on it and blows everybody towards its edge.
 *
 * DC deltas vs LoA:
 *   * No bot flies to a nest. With fewer than three players who are no bots (25 players: six) the nests send one
 *     juvenile (25 players: two) down to the platform instead, where everybody can fight it, and a nest guardian
 *     (heroic) comes down as well. In a raid without bots the juveniles circle low enough for ranged attacks.
 *   * The down draft was a movement force, which this client does not have. It pushes players in small steps, and it
 *     leaves bots where they are.
 *   * Whoever falls lands softly, and whoever falls to the bottom of the pit is brought back: instance script.
 *   * At most 15 juveniles, as in LoA, and at most 15 pools of feed, which dry up after a time.
 *   * Primal Nutriment doubles the damage its owner does in this fight: the auras of MoP have no counterpart here.
 *   * No golden egg (it was there for an achievement only), and the quills fly without their picture.
 */

#include "Creature.h"
#include "EventMap.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "throne_of_thunder_dc.h"
#include <algorithm>
#include <array>
#include <list>
#include <map>
#include <vector>

using namespace ThroneOfThunder;
using namespace DCPandariaToT;

namespace
{
enum JiKunSpells
{
    SPELL_INFECTED_TALONS           = 140092,
    SPELL_TALON_RAKE                = 134366,
    SPELL_QUILLS                    = 134380,
    SPELL_DOWN_DRAFT                = 134370,
    SPELL_CAW                       = 138923,
    SPELL_CAW_MISSILE               = 138926,
    SPELL_CAW_DAMAGE                = 134375,
    SPELL_FEED_YOUNG                = 137528,       // triggers 134385 twice
    SPELL_REGURGITATE               = 134385,

    // Feed
    SPELL_FEED_POOL                 = 138319,
    SPELL_FEED_POOL_VISUAL          = 138854,
    SPELL_SLIMED                    = 134256,
    SPELL_SLIMED_VULNERABLE         = 138309,
    SPELL_PRIMAL_NUTRIMENT          = 140741,

    // Nests
    SPELL_INCUBATED_LOW             = 134347,
    SPELL_INCUBATED_HIGH            = 134335,
    SPELL_EVOLUTION                 = 134322,       // hatchling to fledgling
    SPELL_CHEEP_HATCHLING           = 139296,
    SPELL_CHEEP_FLEDGLING           = 140570,
    SPELL_CHEEP_JUVENILE            = 140129,
    SPELL_TALON_STRIKE              = 139100,       // heroic
    SPELL_SCREECH                   = 140640,       // heroic

    // Feathers
    SPELL_DROP_FEATHER              = 140016,       // object 216453
    SPELL_DAEDALIAN_WINGS           = 134339,
    SPELL_LESSON_OF_ICARUS          = 140571,
    SPELL_FLIGHT                    = 133755
};

enum JiKunTexts
{
    EMOTE_UPPER_NEST,
    EMOTE_LOWER_NEST,
    EMOTE_QUILLS,
    EMOTE_DOWN_DRAFT,
    EMOTE_CAW
};

enum JiKunActions
{
    ACTION_REGURGITATE              = 50,
    ACTION_EAT                                      // to a hatchling: feed has come
};

enum JiKunData
{
    DATA_COMES_DOWN                 = 1             // SetData of a juvenile and a guardian: fight on the platform
};

enum JiKunMisc
{
    POINT_PLATFORM                  = 1,
    POINT_CIRCLE,
    POINT_FEED,

    LOWER_NESTS                     = 5,
    MAX_JUVENILES                   = 15,
    MAX_FEED_POOLS                  = 15,
    TICKS_TO_DRY_POOL               = 3
};

Position const PlatformCenter       = { 6147.18f, 4318.77f, -31.86f, 0.23f };
float const PlatformRadius          = 48.0f;
float const NestRadius              = 14.0f;

// The first five lie below the platform.
std::array<Position, 10> const Nests =
{{
    { 6193.02f, 4267.89f, -70.78f },
    { 6070.89f, 4284.81f, -101.57f },
    { 6095.59f, 4339.13f, -93.75f },
    { 6159.08f, 4371.62f, -70.70f },
    { 6219.98f, 4333.65f, -59.11f },
    { 6078.04f, 4270.80f, 37.65f },
    { 6081.88f, 4372.10f, 43.42f },
    { 6218.20f, 4352.41f, 65.96f },
    { 6173.31f, 4238.68f, 41.00f },
    { 6152.42f, 4330.48f, 69.82f }
}};

struct NestWave
{
    uint8 First;
    uint8 Second;                                   // 0 = none
};

// Numbers of the nests, counted from 1. After the last wave it goes on with the third.
std::array<NestWave, 9> const Waves =
{{
    { 1, 0 }, { 2, 0 }, { 3, 0 }, { 4, 0 }, { 5, 9 }, { 6, 0 }, { 10, 0 }, { 7, 1 }, { 8, 2 }
}};

Creature* GetJiKun(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance ? instance->GetCreature(DATA_JI_KUN) : nullptr;
}

bool IsFightOn(WorldObject const* object)
{
    InstanceScript* instance = object->GetInstanceScript();
    return instance && instance->GetBossState(DATA_JI_KUN) == IN_PROGRESS;
}

bool IsInNest(WorldObject const* object, Position const& nest)
{
    return object->IsWithinDist2d(&nest, NestRadius)
        && std::abs(object->GetPositionZ() - nest.GetPositionZ()) < 12.0f;
}

bool IsOnPlatform(WorldObject const* object)
{
    return object->IsWithinDist2d(&PlatformCenter, PlatformRadius)
        && std::abs(object->GetPositionZ() - PlatformCenter.GetPositionZ()) < 8.0f;
}

// Somebody on the platform, no tank if there is anybody else.
Player* PickOnPlatform(Creature* creature)
{
    Map* map = creature->GetMap();
    if (Player* player = PickFighter(map, PlatformCenter, PlatformRadius, [](Player* fighter)
        { return !IsTank(fighter) && IsOnPlatform(fighter); }))
        return player;

    return PickFighter(map, PlatformCenter, PlatformRadius, [](Player* fighter) { return IsOnPlatform(fighter); });
}

// MoP: +100 % damage done
void AddNutriment(Unit* attacker, uint32& damage)
{
    if (attacker && attacker->HasAura(SPELL_PRIMAL_NUTRIMENT))
        damage *= 2;
}
}

// 69712
struct boss_ji_kun : public BossAI
{
    boss_ji_kun(Creature* creature) : BossAI(creature, DATA_JI_KUN) { }

    enum Events
    {
        EVENT_TALON_RAKE = 1,
        EVENT_QUILLS,
        EVENT_DOWN_DRAFT,
        EVENT_CAW,
        EVENT_FEED_YOUNG,

        // Go on while she casts
        EVENT_NEST,
        EVENT_PUSH,
        EVENT_CHECK_ROOM
    };

    void Reset() override
    {
        _Reset();
        _roomEvents.Reset();
        _wave = 0;
        _waveCount = 0;
        _pushes = 0;
        _feedingNest = 0;
        _isFeedForNest = true;
        me->SetReactState(REACT_DEFENSIVE);
        me->SetCombatMovement(false);
        ClearPlayers();
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        events.ScheduleEvent(EVENT_TALON_RAKE, 5s);
        events.ScheduleEvent(EVENT_CAW, 16s);
        events.ScheduleEvent(EVENT_QUILLS, 40s);
        events.ScheduleEvent(EVENT_DOWN_DRAFT, 90s);
        _roomEvents.ScheduleEvent(EVENT_NEST, 1s);
        _roomEvents.ScheduleEvent(EVENT_CHECK_ROOM, 2s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        _roomEvents.Reset();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        ClearPlayers();
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        AddNutriment(attacker, damage);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*school*/) override
    {
        // Every blow of hers infects.
        if (type == DIRECT_DAMAGE && damage && victim->IsPlayer())
            DoCast(victim, SPELL_INFECTED_TALONS, true);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_REGURGITATE)
            Regurgitate();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_isInPlace)
        {
            // The data has her in one of the nests; she fights in the middle of the platform.
            _isInPlace = true;
            me->SetHomePosition(PlatformCenter);
            me->NearTeleportTo(PlatformCenter.GetPositionX(), PlatformCenter.GetPositionY(),
                PlatformCenter.GetPositionZ(), PlatformCenter.GetOrientation());
        }

        if (!UpdateVictim())
            return;

        _roomEvents.Update(diff);
        while (uint32 eventId = _roomEvents.ExecuteEvent())
        {
            ExecuteRoomEvent(eventId);
            if (!me->IsEngaged())
                return;
        }

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_TALON_RAKE:
                DoCastVictim(SPELL_TALON_RAKE);
                events.Repeat(20s);
                break;
            case EVENT_QUILLS:
                DCPandaria::SayIfText(me, EMOTE_QUILLS);
                DoCastSelf(SPELL_QUILLS);
                events.Repeat(60s);
                break;
            case EVENT_DOWN_DRAFT:
                DCPandaria::SayIfText(me, EMOTE_DOWN_DRAFT);
                DoCastSelf(SPELL_DOWN_DRAFT);
                // Two seconds of cast, then eight of wind
                _pushes = 16;
                _roomEvents.RescheduleEvent(EVENT_PUSH, 2s);
                events.Repeat(90s);
                break;
            case EVENT_CAW:
                DCPandaria::SayIfText(me, EMOTE_CAW);
                DoCastSelf(SPELL_CAW);
                events.Repeat(16s);
                break;
            case EVENT_FEED_YOUNG:
                DoCastSelf(SPELL_FEED_YOUNG);
                break;
            default:
                break;
        }
    }

    void ExecuteRoomEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_NEST:
                WakeNests();
                _roomEvents.Repeat(Is25ManRaid() ? 30s : 40s);
                break;
            case EVENT_PUSH:
                PushAway();
                if (--_pushes)
                    _roomEvents.Repeat(500ms);
                break;
            case EVENT_CHECK_ROOM:
                // Those in the nests count, those on the way to her do not.
                if (IsWipe(me->GetMap(), PlatformCenter, 100.0f))
                {
                    EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                    return;
                }

                _roomEvents.Repeat(2s);
                break;
            default:
                break;
        }
    }

    // Nests

    // Enough players for the nests? Bots do not count, they do not fly.
    bool AreNestsServed() const
    {
        uint32 humans = 0;
        for (Player* player : GetFighters(me->GetMap(), PlatformCenter, 100.0f))
            if (!IsBot(player))
                ++humans;

        return humans >= (Is25ManRaid() ? 6u : 3u);
    }

    void WakeNests()
    {
        NestWave const& wave = Waves[_wave];
        ++_waveCount;
        _wave = _wave + 1 < Waves.size() ? _wave + 1 : 2;
        _feedingNest = 0;

        bool const isServed = AreNestsServed();
        WakeNest(wave.First, isServed);
        if (wave.Second)
            WakeNest(wave.Second, isServed);

        // Heroic: a guardian in every second nest with 25 players, in the second, fifth, eighth... with 10
        if (IsHeroic() && (Is25ManRaid() ? _waveCount % 2 == 0 : _waveCount % 3 == 2))
            if (Creature* guardian = me->SummonCreature(NPC_NEST_GUARDIAN, Nests[wave.First - 1],
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                if (!isServed)
                    guardian->AI()->SetData(DATA_COMES_DOWN, 1);

        events.RescheduleEvent(EVENT_FEED_YOUNG, 12s);
    }

    void WakeNest(uint8 number, bool isServed)
    {
        bool const isLow = number <= LOWER_NESTS;
        DCPandaria::SayIfText(me, isLow ? EMOTE_LOWER_NEST : EMOTE_UPPER_NEST);

        Position const& nest = Nests[number - 1];
        if (!isServed)
        {
            for (uint8 i = 0; i < (Is25ManRaid() ? 2 : 1); ++i)
                if (Creature* juvenile = me->SummonCreature(NPC_JUVENILE, PointFrom(nest, 3.0f * i, 0.0f),
                    TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                    juvenile->AI()->SetData(DATA_COMES_DOWN, 1);
            return;
        }

        if (isLow)
            _feedingNest = number;

        uint32 const eggs = isLow && Is25ManRaid() ? 5 : 3;
        for (uint32 i = 0; i < eggs; ++i)
            me->SummonCreature(isLow ? NPC_YOUNG_EGG : NPC_MATURE_EGG,
                PointFrom(nest, frand(3.0f, 6.5f), 2.0f * float(M_PI) * i / eggs), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                3000);
    }

    // The first of the two times she feeds the nest that hatches, if it lies below; everything else lands on the
    // platform.
    void Regurgitate()
    {
        if (!me->IsEngaged())
            return;

        uint8 const nest = _isFeedForNest ? _feedingNest : 0;
        _isFeedForNest = !_isFeedForNest;
        Position source = me->GetPosition();
        source.m_positionZ += 6.0f;
        for (uint8 i = 0; i < 3; ++i)
        {
            Creature* feed = me->SummonCreature(nest ? NPC_FEED_HATCHLING : NPC_FEED, source, TEMPSUMMON_TIMED_DESPAWN,
                12000);
            if (!feed)
                continue;

            float const angle = frand(0.0f, 2.0f * float(M_PI));
            Position const goal = nest ? PointFrom(Nests[nest - 1], frand(1.0f, 5.5f), angle)
                : PointFrom(PlatformCenter, frand(12.0f, 36.0f), angle);
            feed->GetMotionMaster()->MoveJump(goal, 14.0f, 22.0f, POINT_FEED);
        }
    }

    // The down draft: half a step more than somebody who runs against it makes good
    void PushAway()
    {
        for (Player* player : GetFighters(me->GetMap(), PlatformCenter, PlatformRadius))
            if (!IsBot(player) && IsOnPlatform(player) && !player->HasAura(SPELL_FLIGHT))
                player->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), IsHeroic() ? 14.0f : 12.0f, 2.5f);
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_INFECTED_TALONS, SPELL_TALON_RAKE, SPELL_SLIMED, SPELL_SLIMED_VULNERABLE,
            SPELL_PRIMAL_NUTRIMENT, SPELL_DAEDALIAN_WINGS, SPELL_LESSON_OF_ICARUS })
            RemoveAuraFromPlayers(me, spellId);
    }

    EventMap _roomEvents;
    bool _isInPlace = false;
    std::size_t _wave = 0;                          // index of the next one
    uint32 _waveCount = 0;
    uint32 _pushes = 0;
    uint8 _feedingNest = 0;                         // number of the lower nest that hatches now, 0 = none
    bool _isFeedForNest = true;
};

// 68194, 68202, 69628 - an egg. Those of the data are only scenery.
struct npc_ji_kun_egg : public ScriptedAI
{
    npc_ji_kun_egg(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        me->SetRegeneratingHealth(false);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetFaction(FACTION_MONSTER);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetImmuneToPC(false);
        bool const isYoung = me->GetEntry() == NPC_YOUNG_EGG;
        DoCastSelf(isYoung ? SPELL_INCUBATED_LOW : SPELL_INCUBATED_HIGH, true);
        _hatch = isYoung ? 5000 : 20000;
    }

    void AttackStart(Unit* /*victim*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        AddNutriment(attacker, damage);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _hatch = 0;
        DoCastSelf(SPELL_DROP_FEATHER, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_hatch)
            return;

        if (_hatch > diff)
        {
            _hatch -= diff;
            return;
        }

        _hatch = 0;
        Creature* jiKun = GetJiKun(me);
        if (!jiKun || !IsFightOn(me))
            return;

        // The brood is as wounded as its egg.
        uint32 const entry = me->GetEntry() == NPC_YOUNG_EGG ? NPC_HATCHLING : NPC_JUVENILE;
        if (Creature* brood = jiKun->SummonCreature(entry, me->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
            brood->SetHealth(std::max<uint32>(1, uint32(brood->CountPctFromMaxHealth(int32(me->GetHealthPct())))));

        me->DespawnOrUnsummon();
    }

private:
    uint32 _hatch = 0;
};

// 68192, 70134 - a hatchling and a nest guardian: they fight whoever is in their nest and never leave it
struct npc_ji_kun_nestling : public ScriptedAI
{
    npc_ji_kun_nestling(Creature* creature) : ScriptedAI(creature), _nest(creature->GetPosition()) { }

    enum Events
    {
        EVENT_CHECK_NEST = 1,
        EVENT_CHEEP,
        EVENT_GROWN_UP,
        EVENT_LAY_EGG,
        EVENT_TALON_STRIKE,
        EVENT_SCREECH
    };

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetRegeneratingHealth(false);
        _events.Reset();
        _events.ScheduleEvent(EVENT_CHECK_NEST, 500ms);
        if (IsGuardian())
        {
            _events.ScheduleEvent(EVENT_TALON_STRIKE, 3s, 8s);
            // Time for somebody to come.
            _events.ScheduleEvent(EVENT_SCREECH, 15s);
        }
        else
            _events.ScheduleEvent(EVENT_CHEEP, 3s, 8s);
    }

    // They stay when nobody is in the nest any more.
    void EnterEvadeMode(EvadeReason why) override
    {
        if (!_isDown)
            return;

        if (IsFightOn(me) && PickOnPlatform(me))
            DoZoneInCombat();
        else
            ScriptedAI::EnterEvadeMode(why);
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type != DATA_COMES_DOWN || !data)
            return;

        // Nobody is there to fly to it.
        _nest = PointFrom(PlatformCenter, 22.0f, frand(0.0f, 2.0f * float(M_PI)));
        _isDown = true;
        me->NearTeleportTo(_nest.GetPositionX(), _nest.GetPositionY(), _nest.GetPositionZ() + 0.5f,
            _nest.GetOrientation());
        me->SetHomePosition(_nest);
        me->SetReactState(REACT_AGGRESSIVE);
        _events.CancelEvent(EVENT_CHECK_NEST);
        _events.CancelEvent(EVENT_SCREECH);
        DoZoneInCombat();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_EAT || _isGrown)
            return;

        _isGrown = true;
        me->GetMotionMaster()->Clear();
        me->SetControlled(true, UNIT_STATE_ROOT);
        _events.ScheduleEvent(EVENT_GROWN_UP, 5s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        AddNutriment(attacker, damage);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _events.Reset();
        if (!IsGuardian())
            DoCastSelf(SPELL_DROP_FEATHER, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_aimed.IsRunning(me))
            return;

        if (_isDown && !UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            HandleEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (me->GetVictim())
            DoMeleeAttackIfReady();
    }

private:
    bool IsGuardian() const { return me->GetEntry() == NPC_NEST_GUARDIAN; }

    void HandleEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CHECK_NEST:
                CheckNest();
                _events.Repeat(500ms);
                break;
            case EVENT_CHEEP:
                if (me->GetVictim())
                {
                    if (me->HasAura(SPELL_EVOLUTION))
                        DoCastSelf(SPELL_CHEEP_FLEDGLING);
                    else
                        DoCastVictim(SPELL_CHEEP_HATCHLING);
                }

                _events.Repeat(5s, 15s);
                break;
            case EVENT_GROWN_UP:
                me->SetControlled(false, UNIT_STATE_ROOT);
                if (Unit* victim = me->GetVictim())
                    me->GetMotionMaster()->MoveChase(victim);

                DoCastSelf(SPELL_EVOLUTION, true);
                _events.ScheduleEvent(EVENT_LAY_EGG, 15s, 25s);
                break;
            case EVENT_LAY_EGG:
                // MoP: 134367. The egg comes from Ji-Kun, so that it is on her list.
                if (Creature* jiKun = GetJiKun(me))
                    if (IsFightOn(me))
                        jiKun->SummonCreature(NPC_FLEDGLING_EGG, me->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                            3000);

                _events.Repeat(40s, 50s);
                break;
            case EVENT_TALON_STRIKE:
                if (Unit* victim = me->GetVictim())
                    _aimed.Start(me, victim, SPELL_TALON_STRIKE);

                _events.Repeat(8s, 16s);
                break;
            case EVENT_SCREECH:
                // Nobody holds it.
                if (!me->GetVictim())
                    DoCastSelf(SPELL_SCREECH);

                _events.Repeat(2500ms);
                break;
            default:
                break;
        }
    }

    void CheckNest()
    {
        if (Unit* victim = me->GetVictim())
            if (victim->IsAlive() && IsInNest(victim, _nest))
                return;

        Position const nest = _nest;
        if (Player* player = PickFighter(me->GetMap(), nest, NestRadius, [nest](Player* fighter)
            { return IsInNest(fighter, nest); }))
        {
            AttackStart(player);
            return;
        }

        if (me->GetVictim())
        {
            me->AttackStop();
            me->GetMotionMaster()->MovePoint(0, _nest, FORCED_MOVEMENT_NONE, 0.0f, false);
        }
    }

    EventMap _events;
    AimedCast _aimed;
    Position _nest;
    bool _isGrown = false;
    bool _isDown = false;                           // fights on the platform
};

// 70095 - a juvenile: circles over the raid, or comes down to it if there are bots
struct npc_ji_kun_juvenile : public ScriptedAI
{
    npc_ji_kun_juvenile(Creature* creature) : ScriptedAI(creature) { }

    enum Events
    {
        EVENT_START = 1,
        EVENT_LAND,
        EVENT_CIRCLE,
        EVENT_CHEEP
    };

    void Reset() override
    {
        me->SetRegeneratingHealth(false);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        // More than that would only cost the server's time.
        Creature* jiKun = summoner ? summoner->ToCreature() : nullptr;
        if (jiKun && CountJuveniles(jiKun) > MAX_JUVENILES)
        {
            me->DespawnOrUnsummon(1ms);
            return;
        }

        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
        for (Player* player : GetFighters(me->GetMap(), PlatformCenter, 100.0f))
            if (IsBot(player))
                _comesDown = true;

        _events.ScheduleEvent(EVENT_START, 2500ms);
        _events.ScheduleEvent(EVENT_CHEEP, 9s, 18s);
        // Nobody can reach it on its way down.
        if (_comesDown)
            me->SetImmuneToPC(true);
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type == DATA_COMES_DOWN && data)
        {
            _comesDown = true;
            me->SetImmuneToPC(true);
        }
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!IsFightOn(me))
            ScriptedAI::EnterEvadeMode(why);
        else if (_isDown)
            DoZoneInCombat();
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        AddNutriment(attacker, damage);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_PLATFORM)
            _events.RescheduleEvent(EVENT_LAND, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_isDown && !UpdateVictim())
            return;

        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_START:
                    if (_comesDown)
                    {
                        _landing = PointFrom(PlatformCenter, frand(14.0f, 28.0f), frand(0.0f, 2.0f * float(M_PI)));
                        FlyTo(POINT_PLATFORM, _landing, 22.0f);
                        _events.ScheduleEvent(EVENT_LAND, 10s);
                    }
                    else
                    {
                        DoZoneInCombat();
                        _events.ScheduleEvent(EVENT_CIRCLE, 1ms);
                    }
                    break;
                case EVENT_LAND:
                    Land();
                    break;
                case EVENT_CIRCLE:
                {
                    // Twenty yards over the platform, within reach of bows and spells
                    Position goal = PointFrom(PlatformCenter, frand(8.0f, 34.0f), frand(0.0f, 2.0f * float(M_PI)));
                    goal.m_positionZ += 20.0f;
                    FlyTo(POINT_CIRCLE, goal, 9.0f);
                    _events.Repeat(5s, 8s);
                    break;
                }
                case EVENT_CHEEP:
                    if (Player* target = PickOnPlatform(me))
                        me->CastSpell(target, SPELL_CHEEP_JUVENILE, true);

                    _events.Repeat(5s, 15s);
                    break;
                default:
                    break;
            }
        }

        if (_isDown)
            DoMeleeAttackIfReady();
    }

private:
    static uint32 CountJuveniles(Creature* jiKun)
    {
        std::list<Creature*> juveniles;
        jiKun->GetCreatureListWithEntryInGrid(juveniles, NPC_JUVENILE, 150.0f);
        return uint32(std::count_if(juveniles.begin(), juveniles.end(), [](Creature* juvenile)
        {
            return juvenile->IsAlive();
        }));
    }

    void Land()
    {
        if (_isDown)
            return;

        _isDown = true;
        me->SetDisableGravity(false);
        me->SetImmuneToPC(false);
        me->RemoveUnitFlag(UNIT_FLAG_PACIFIED);
        if (!IsOnPlatform(me))
            me->NearTeleportTo(_landing.GetPositionX(), _landing.GetPositionY(), _landing.GetPositionZ() + 0.5f,
                _landing.GetOrientation());

        me->SetHomePosition(_landing);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
    }

    void FlyTo(uint32 id, Position const& goal, float speed)
    {
        me->GetMotionMaster()->MovePoint(id, goal, FORCED_MOVEMENT_RUN, speed, false);
    }

    EventMap _events;
    Position _landing;
    bool _comesDown = false;
    bool _isDown = false;
};

// 68178, 70130 - feed in the air
struct npc_ji_kun_feed : public ScriptedAI
{
    npc_ji_kun_feed(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        MakeProp(me);
        me->SetDisableGravity(true);
    }

    void AttackStart(Unit* /*victim*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE || id != POINT_FEED || _isGone)
            return;

        _isGone = true;
        Creature* jiKun = GetJiKun(me);
        if (jiKun && IsFightOn(me))
        {
            if (me->GetEntry() == NPC_FEED)
                DropPool(jiKun);
            else
                FeedHatchling();
        }

        me->DespawnOrUnsummon(1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_isGone)
            return;

        if (_pulse > diff)
        {
            _pulse -= diff;
            return;
        }

        _pulse = 250;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 4.0f))
            if (player->HasAura(SPELL_FLIGHT) && !player->HasAura(SPELL_PRIMAL_NUTRIMENT)
                && player->IsWithinDist3d(me, 4.0f))
            {
                // Caught in flight: slimed, but well fed
                _isGone = true;
                player->CastSpell(player, SPELL_PRIMAL_NUTRIMENT, true);
                if (Creature* jiKun = GetJiKun(me))
                    Slime(jiKun, player);

                me->DespawnOrUnsummon(1ms);
                return;
            }
    }

    static void Slime(Creature* jiKun, Player* player)
    {
        jiKun->AddAura(SpellFor(jiKun, SPELL_SLIMED_VULNERABLE), player);
        jiKun->AddAura(SpellFor(jiKun, SPELL_SLIMED), player);
    }

private:
    void DropPool(Creature* jiKun)
    {
        std::list<Creature*> pools;
        jiKun->GetCreatureListWithEntryInGrid(pools, NPC_FEED_POOL, 60.0f);
        if (pools.size() >= MAX_FEED_POOLS)
            return;

        // Bots do not soak it up.
        Position place = me->GetPosition();
        place.m_positionZ = PlatformCenter.GetPositionZ();
        jiKun->SummonCreature(NPC_FEED_POOL, place, TEMPSUMMON_TIMED_DESPAWN,
            HasHuman(me->GetMap(), PlatformCenter, PlatformRadius) ? 120000 : 40000);
    }

    // One hatchling for each piece
    void FeedHatchling()
    {
        std::list<Creature*> hatchlings;
        me->GetCreatureListWithEntryInGrid(hatchlings, NPC_HATCHLING, 12.0f);
        for (Creature* hatchling : hatchlings)
            if (hatchling->IsAlive() && !hatchling->HasAura(SPELL_EVOLUTION)
                && !hatchling->HasUnitState(UNIT_STATE_ROOT))
            {
                SendAction(hatchling, ACTION_EAT);
                return;
            }
    }

    uint32 _pulse = 250;
    bool _isGone = false;
};

// 68188 - a pool of feed on the platform: who stands in it for three seconds soaks it up
struct npc_ji_kun_feed_pool : public ScriptedAI
{
    npc_ji_kun_feed_pool(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        MakeProp(me);
        DoCastSelf(SPELL_FEED_POOL_VISUAL, true);
    }

    void AttackStart(Unit* /*victim*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (_isDry)
            return;

        if (_pulse > diff)
        {
            _pulse -= diff;
            return;
        }

        _pulse = 1000;
        std::map<ObjectGuid, uint32> ticks;
        for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), 3.6f))
        {
            if (!IsOnPlatform(player))
                continue;

            StrikeFor(me, player, SPELL_FEED_POOL, SpareBot(player, ValueOf(me, SPELL_FEED_POOL), 4));
            uint32 const count = _ticks[player->GetGUID()] + 1;
            if (count >= TICKS_TO_DRY_POOL && player->IsAlive())
            {
                _isDry = true;
                if (Creature* jiKun = GetJiKun(me))
                    npc_ji_kun_feed::Slime(jiKun, player);

                me->DespawnOrUnsummon(1ms);
                return;
            }

            ticks[player->GetGUID()] = count;
        }

        // Who has left begins again.
        _ticks = std::move(ticks);
    }

private:
    std::map<ObjectGuid, uint32> _ticks;
    uint32 _pulse = 1000;
    bool _isDry = false;
};

// 216453 - the feather the brood drops: wings for four flights (heroic: three)
struct go_ji_kun_nest_feather : public GameObjectAI
{
    go_ji_kun_nest_feather(GameObject* go) : GameObjectAI(go) { }

    bool GossipHello(Player* player, bool reportUse) override
    {
        if (reportUse || _isTaken || player->HasAura(SPELL_DAEDALIAN_WINGS)
            || HasAuraFor(player, SPELL_LESSON_OF_ICARUS))
            return true;

        _isTaken = true;
        player->CastSpell(player, SPELL_DAEDALIAN_WINGS, true);
        me->DespawnOrUnsummon(100ms);
        return true;
    }

private:
    bool _isTaken = false;
};

// 134385 - Regurgitate
class spell_ji_kun_regurgitate : public SpellScript
{
    PrepareSpellScript(spell_ji_kun_regurgitate);

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (Creature* jiKun = GetHitCreature())
            SendAction(jiKun, ACTION_REGURGITATE);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ji_kun_regurgitate::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 138923 - Caw: two players (25: five) who stand back
class spell_ji_kun_caw : public SpellScript
{
    PrepareSpellScript(spell_ji_kun_caw);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_CAW_MISSILE });
    }

    void PickTargets(std::list<WorldObject*>& targets)
    {
        Creature* jiKun = GetCaster()->ToCreature();
        targets.remove_if([](WorldObject* target)
        {
            Player* player = target->ToPlayer();
            return !player || IsTank(player) || player->HasAura(SPELL_FLIGHT) || !IsOnPlatform(player);
        });

        std::list<WorldObject*> back = targets;
        back.remove_if([jiKun](WorldObject* target)
        {
            return jiKun && jiKun->IsWithinMeleeRange(target->ToPlayer());
        });

        std::size_t const count = GetCaster()->GetMap()->Is25ManRaid() ? 5 : 2;
        if (back.size() >= count)
            targets = std::move(back);

        Acore::Containers::RandomResize(targets, count);
    }

    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            GetCaster()->CastSpell(target, SPELL_CAW_MISSILE, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ji_kun_caw::PickTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_ji_kun_caw::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 134375, 140129 - Caw and Cheep hit everybody around their target; bots stand together
class spell_ji_kun_splash : public SpellScript
{
    PrepareSpellScript(spell_ji_kun_splash);

    void SpareBots(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            SetHitDamage(SpareBot(target, GetHitDamage(), 20));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ji_kun_splash::SpareBots, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 134339 - Daedalian Wings
class spell_ji_kun_daedalian_wings : public AuraScript
{
    PrepareAuraScript(spell_ji_kun_daedalian_wings);

    void SetFlights(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        SetStackAmount(GetTarget()->GetMap()->IsHeroic() ? 3 : 4);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_ji_kun_daedalian_wings::SetFlights, EFFECT_0,
            SPELL_AURA_OVERRIDE_SPELLS, AURA_EFFECT_HANDLE_REAL);
    }
};

// 133755 - Flight: every one takes a feather off the wings
class spell_ji_kun_flight : public AuraScript
{
    PrepareAuraScript(spell_ji_kun_flight);

    void TakeFeather(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Aura* wings = GetTarget()->GetAura(SPELL_DAEDALIAN_WINGS))
            wings->ModStackAmount(-1);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_ji_kun_flight::TakeFeather, EFFECT_0, SPELL_AURA_FLY,
            AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
    }
};

void AddSC_boss_jikun_dc()
{
    RegisterToTCreatureAI(boss_ji_kun);
    RegisterToTCreatureAI(npc_ji_kun_egg);
    RegisterToTCreatureAI(npc_ji_kun_nestling);
    RegisterToTCreatureAI(npc_ji_kun_juvenile);
    RegisterToTCreatureAI(npc_ji_kun_feed);
    RegisterToTCreatureAI(npc_ji_kun_feed_pool);
    RegisterToTGameObjectAI(go_ji_kun_nest_feather);
    RegisterSpellScript(spell_ji_kun_regurgitate);
    RegisterSpellScript(spell_ji_kun_caw);
    RegisterSpellScript(spell_ji_kun_splash);
    RegisterSpellScript(spell_ji_kun_daedalian_wings);
    RegisterSpellScript(spell_ji_kun_flight);
}
