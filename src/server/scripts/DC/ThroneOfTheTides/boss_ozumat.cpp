/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Ozumat: Neptulon cleans the waters while Ozumat's servants come through the windows; then Ozumat himself comes back.
// The course of the fight comes from CataTC (GPL version 2 or later), written anew here. Differences on purpose: the
// fight starts by itself after a while, and in the last part one of Ozumat's tentacles lies on the platform, so that
// everybody can hit him. In Cataclysm the players swim up to him or shoot at him.

#include "CreatureScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedGossip.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "throne_of_the_tides.h"

namespace ThroneOfTheTides::Ozumat
{
enum Texts
{
    SAY_INTRO_1                 = 0,
    SAY_INTRO_2                 = 1,
    SAY_PURIFY_WATERS_1         = 2,
    SAY_PURIFY_WATERS_2         = 3,
    SAY_OZUMAT_RETURNED         = 4,
    SAY_STUNNED                 = 5,
    SAY_WATERS_CLEANSED_1       = 6,
    SAY_WATERS_CLEANSED_2       = 7,
    EMOTE_OZUMAT_VULNERABLE     = 8
};

enum Events
{
    // Vicious Mindlasher
    EVENT_SHADOW_BOLT           = 1,
    EVENT_BRAIN_SPIKE,
    EVENT_VEIL_OF_SHADOW,

    // Unyielding Behemoth
    EVENT_SHADOW_BLAST,
    EVENT_BLIGHT_SPRAY
};

enum SchedulerGroups : uint32
{
    GROUP_WAIT                  = 1,    // until the fight begins
    GROUP_WAVES                 = 2     // servants, until the waters are clean
};

enum HurtData : uint32
{
    DATA_HURT                   = 1     // SetData of Ozumat: so much damage has reached him
};

// ----- places -----
struct ServantWay
{
    Position spawn;
    Position window;
    Position ground;
};

ServantWay const servantWays[] =
{
    { { -103.066f, 910.313f, 263.1674f }, { -127.332f, 930.429f, 253.371f },
        { -137.7711f, 952.5314f, 231.0441f, 2.1f } },
    { { -65.9722f, 1031.8f, 257.2863f }, { -95.2135f, 1014.13f, 253.908f },
        { -122.5607f, 1001.56f, 230.2997f, 3.9f } }
};

struct SapperPlace
{
    Position sky;
    Position ground;
};

SapperPlace const sapperPlaces[] =
{
    { { -168.227f, 963.314f, 306.8248f, 0.4887f },  { -168.44f, 962.2f, 230.28f, 0.4887f }  },
    { { -166.064f, 1005.38f, 307.5078f, 5.3931f },  { -165.05f, 1002.97f, 230.59f, 5.3931f } },
    { { -125.307f, 1004.49f, 306.9727f, 3.8921f },  { -125.73f, 1004.0f, 230.32f, 3.8921f } }
};

Position const ozumatPos        = { -64.0677f, 845.455f, 310.6913f, 2.1817f };
Position const ozumatEscapePos  = { 69.0865f, 746.204f, 423.8753f };
Position const tentaclePos      = { -132.0f, 975.0f, 230.6f, 2.7f };

// ----- limits -----
constexpr float PLATFORM_RANGE = 62.0f;         // everybody who stands here is ready for the fight
constexpr float FIGHT_RANGE = 110.0f;           // nobody living within this range: the fight is lost

// Seconds until the fight begins by itself: a group of bots that stands ready, a group with people that stands ready, a
// group of bots of which somebody is missing
constexpr uint32 WAIT_BOTS = 20;
constexpr uint32 WAIT_PEOPLE = 90;
constexpr uint32 WAIT_LATECOMERS = 120;

constexpr uint32 MAX_POOLS = 5;
constexpr uint32 MAX_BLIGHT_BEASTS = 4;

// In the last part the blight over the whole platform grows from second to second. Without a healer it kills everybody
// after three quarters of a minute, in heroic mode after 38 seconds. A group of the usual strength needs about 20.
// Neptulon strikes every two and a half seconds: at first he helps, after 20 seconds he brings the end, which comes
// after 43 seconds even if nobody hits Ozumat.
constexpr uint32 PURE_WATER_PCT_EARLY = 1;
constexpr uint32 PURE_WATER_PCT_LATE = 10;
constexpr uint32 PURE_WATER_EARLY_CASTS = 8;

// The strength that Neptulon gives never ends by itself. The watch renews it as long as the fight goes on.
constexpr Milliseconds TIDAL_SURGE_TIME = 10s;

// Neptulon never falls below this health: the fight is lost with the players, not with him
constexpr uint32 NEPTULON_LEAST_PCT = 10;

// 40792 - Neptulon: he leads the whole fight
struct npc_tott_neptulon : public ScriptedAI
{
    npc_tott_neptulon(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()),
        _summons(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        if (!_instance->IsBossDone(DATA_OZUMAT))
            _instance->SetBossState(DATA_OZUMAT, NOT_STARTED);
    }

    void Reset() override { }
    void AttackStart(Unit* /*target*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        uint32 const least = me->CountPctFromMaxHealth(NEPTULON_LEAST_PCT);
        damage = me->GetHealth() > least ? std::min(damage, me->GetHealth() - least) : 0;
    }

    void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
    {
        CloseGossipMenuFor(player);
        Begin();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_NEPTULON_GREET && !_running)
        {
            Talk(SAY_INTRO_1);
            scheduler.Schedule(7s, GROUP_WAIT, [this](TaskContext /*context*/)
            {
                Talk(SAY_INTRO_2);
                WaitForGroup();
            });
        }
        else if (action == ACTION_OZUMAT_DEFEATED && _running)
            End();
    }

    void JustSummoned(Creature* summon) override { _summons.Summon(summon); }
    void SummonedCreatureDespawn(Creature* summon) override { _summons.Despawn(summon); }
    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }

private:
    // ----- before the fight -----
    void WaitForGroup()
    {
        _waited = 0;
        _ready = 0;
        scheduler.Schedule(1s, GROUP_WAIT, [this](TaskContext context)
        {
            GroupCheck const group = CheckGroup(me, PLATFORM_RANGE);
            _ready = group.AllNear() ? _ready + 1 : 0;
            _waited = group.close ? _waited + 1 : 0;

            if (_ready >= (group.humans ? WAIT_PEOPLE : WAIT_BOTS) || (!group.humans && _waited >= WAIT_LATECOMERS))
            {
                Begin();
                return;
            }
            context.Repeat();
        });
    }

    void Begin()
    {
        if (_running || _instance->GetBossState(DATA_OZUMAT) == DONE)
            return;

        _running = true;
        _surge = false;
        scheduler.CancelAll();
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        me->SetFacingTo(0.1396f);
        _instance->SetBossState(DATA_OZUMAT, IN_PROGRESS);
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);

        scheduler.Schedule(2s, [this](TaskContext context)
        {
            if (Watch())
                context.Repeat();
        });
        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            Talk(SAY_PURIFY_WATERS_1);
            DoCastSelf(SPELL_PURIFY);
        });
        scheduler.Schedule(47s, [this](TaskContext /*context*/)
        {
            Talk(SAY_PURIFY_WATERS_2);
        });

        // Five murlocs in a row from one side, the next five from the other one
        for (uint32 wave = 0; wave < 3; ++wave)
            for (uint32 i = 0; i < 5; ++i)
                ScheduleServant(Milliseconds(1000 + wave * 30000 + i * 500), NPC_DEEP_MURLOC_INVADER, wave % 2);

        ScheduleServant(5s, NPC_VICIOUS_MINDLASHER, 1);
        ScheduleServant(21s, NPC_UNYIELDING_BEHEMOTH, 0);
        ScheduleServant(40s, NPC_VICIOUS_MINDLASHER, 0);
        ScheduleServant(75s, NPC_VICIOUS_MINDLASHER, 1);

        scheduler.Schedule(96s, [this](TaskContext /*context*/)
        {
            CallOzumat();
        });
    }

    // false: the fight is lost
    bool Watch()
    {
        if (!CheckGroup(me, FIGHT_RANGE).close)
        {
            Fail();
            return false;
        }

        if (_surge)
            RenewSurge();

        // Whoever has lost sight of everybody comes back into the fight
        for (ObjectGuid const& guid : GuidList(_summons.begin(), _summons.end()))
        {
            Creature* servant = ObjectAccessor::GetCreature(*me, guid);
            if (!servant || !servant->IsAlive() || !IsServant(servant))
                continue;

            if (!servant->IsImmuneToPC() && !servant->IsInCombat())
                servant->AI()->DoZoneInCombat();
        }
        return true;
    }

    static bool IsServant(Creature const* creature)
    {
        switch (creature->GetEntry())
        {
            case NPC_DEEP_MURLOC_INVADER:
            case NPC_VICIOUS_MINDLASHER:
            case NPC_UNYIELDING_BEHEMOTH:
            case NPC_FACELESS_SAPPER:
            case NPC_BLIGHT_BEAST:
                return true;
            default:
                return false;
        }
    }

    [[nodiscard]] uint32 CountLiving(uint32 entry) const
    {
        return uint32(std::count_if(_summons.begin(), _summons.end(), [this, entry](ObjectGuid const& guid)
        {
            Creature const* creature = ObjectAccessor::GetCreature(*me, guid);
            return creature && creature->GetEntry() == entry && creature->IsAlive();
        }));
    }

    // ----- servants -----
    void ScheduleServant(Milliseconds time, uint32 entry, uint32 side)
    {
        scheduler.Schedule(time, GROUP_WAVES, [this, entry, side](TaskContext /*context*/)
        {
            CallServant(entry, side);
        });
    }

    void CallServant(uint32 entry, uint32 side)
    {
        ServantWay const& way = servantWays[side];
        Creature* servant = me->SummonCreature(entry, way.spawn, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 4 * IN_MILLISECONDS);
        if (!servant)
            return;

        Position ground = way.ground;
        if (entry == NPC_DEEP_MURLOC_INVADER)
        {
            ground.m_positionX += frand(-3.0f, 3.0f);
            ground.m_positionY += frand(-3.0f, 3.0f);
        }

        ObjectGuid const neptulonGUID = me->GetGUID();
        SwimIn(servant, way.window, ground, 25.0f, [neptulonGUID](Creature* landed)
        {
            // All of them fight the group, or bots would not see them as enemies. Murlocs run at Neptulon until
            // somebody hits them.
            landed->AI()->DoZoneInCombat();
            Creature* neptulon = ObjectAccessor::GetCreature(*landed, neptulonGUID);
            if (landed->GetEntry() == NPC_DEEP_MURLOC_INVADER && neptulon && landed->IsValidAttackTarget(neptulon))
                landed->GetThreatMgr().AddThreat(neptulon, float(landed->CountPctFromMaxHealth(10)));
        });
    }

    // ----- Ozumat comes back -----
    void CallOzumat()
    {
        Talk(SAY_OZUMAT_RETURNED);
        scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            Creature* ozumat = me->SummonCreature(BOSS_OZUMAT, ozumatPos);
            Creature* vehicle = _instance->GetCreature(DATA_OZUMAT_VEHICLE);
            if (ozumat && vehicle)
                ozumat->EnterVehicle(vehicle, 0);
        });
        scheduler.Schedule(4500ms, [this](TaskContext /*context*/)
        {
            CallSappers();
        });
        scheduler.Schedule(9s, GROUP_WAVES, [this](TaskContext context)
        {
            if (CountLiving(NPC_BLIGHT_BEAST) < MAX_BLIGHT_BEASTS)
                CallServant(NPC_BLIGHT_BEAST, urand(0, 1));
            context.Repeat(20s);
        });

        // Neptulon is held as long as one of the three sappers lives
        scheduler.Schedule(10s, [this](TaskContext context)
        {
            if (CountLiving(NPC_FACELESS_SAPPER))
                context.Repeat(1s);
            else
                CleanWaters();
        });
    }

    void CallSappers()
    {
        ObjectGuid const neptulonGUID = me->GetGUID();
        for (SapperPlace const& place : sapperPlaces)
        {
            Creature* sapper = me->SummonCreature(NPC_FACELESS_SAPPER, place.sky, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                4 * IN_MILLISECONDS);
            if (!sapper)
                continue;

            sapper->CastSpell(sapper, SPELL_WATER_EXPLOSION, true);
            JumpIn(sapper, place.ground, 35.0f, 1.0f, [neptulonGUID](Creature* landed)
            {
                landed->AI()->DoZoneInCombat();
                if (Creature* neptulon = ObjectAccessor::GetCreature(*landed, neptulonGUID))
                    landed->CastSpell(neptulon, SPELL_ENTANGLING_GRASP, false);
            });
        }

        scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            me->RemoveAurasDueToSpell(SPELL_PURIFY);
        });
        scheduler.Schedule(6s, [this](TaskContext /*context*/)
        {
            Talk(SAY_STUNNED);
        });
    }

    // ----- the last part -----
    void CleanWaters()
    {
        scheduler.CancelGroup(GROUP_WAVES);
        scheduler.Schedule(2500ms, [this](TaskContext /*context*/)
        {
            Talk(SAY_WATERS_CLEANSED_1);
            DoCastSelf(SPELL_TIDAL_SURGE_CAST);
        });
        scheduler.Schedule(5700ms, [this](TaskContext /*context*/)
        {
            _surge = true;
            RenewSurge();
        });
        scheduler.Schedule(11200ms, [this](TaskContext /*context*/)
        {
            Talk(SAY_WATERS_CLEANSED_2);
            Talk(EMOTE_OZUMAT_VULNERABLE);
            me->SummonCreature(NPC_BLIGHT_OF_OZUMAT_ALL, me->GetPosition());
            if (Creature* ozumat = _instance->GetCreature(DATA_OZUMAT))
                ozumat->AI()->DoAction(ACTION_OZUMAT_VULNERABLE);
        });
        scheduler.Schedule(12s, [this](TaskContext context)
        {
            Creature* ozumat = _instance->GetCreature(DATA_OZUMAT);
            if (!ozumat)
            {
                // He has got lost: the group must not stand here for ever
                Fail();
                return;
            }

            DoCastSelf(SPELL_PURE_WATER);
            uint32 const pct = context.GetRepeatCounter() < PURE_WATER_EARLY_CASTS ? PURE_WATER_PCT_EARLY
                                                                                  : PURE_WATER_PCT_LATE;
            context.Repeat(2500ms);
            ozumat->AI()->SetData(DATA_HURT, ozumat->CountPctFromMaxHealth(pct));
        });
    }

    template<class Work>
    void ForGroupAndPets(Work const& work)
    {
        me->GetMap()->DoForAllPlayers([&work](Player* player)
        {
            work(player);
            Unit::ControlSet const controlled = player->m_Controlled;
            for (Unit* unit : controlled)
                work(unit);
        });
    }

    void RenewSurge()
    {
        me->GetMap()->DoForAllPlayers([this](Player* player)
        {
            if (player->IsAlive() && player->IsWithinDist(me, FIGHT_RANGE) && !player->HasAura(SPELL_TIDAL_SURGE))
                player->CastSpell(player, SPELL_TIDAL_SURGE, true);
        });
        ForGroupAndPets([](Unit* unit)
        {
            LimitAura(unit, SPELL_TIDAL_SURGE, TIDAL_SURGE_TIME);
            LimitAura(unit, SPELL_TIDAL_SURGE_CAST, TIDAL_SURGE_TIME);
        });
    }

    void StopSurge()
    {
        _surge = false;
        ForGroupAndPets([](Unit* unit)
        {
            unit->RemoveAurasDueToSpell(SPELL_TIDAL_SURGE);
            unit->RemoveAurasDueToSpell(SPELL_TIDAL_SURGE_CAST);
        });
    }

    // ----- the end -----
    void StopFight()
    {
        _running = false;
        scheduler.CancelAll();
        // First the blight: its last two seconds are meant for the health that Tidal Surge gives
        RemoveAuraFromPlayers(me, SPELL_BLIGHT_ALL_AURA);
        StopSurge();
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_PURIFY);
        me->CombatStop(true);
        if (me->IsEngaged())
            EngagementOver();
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void Fail()
    {
        StopFight();
        if (Creature* ozumat = _instance->GetCreature(DATA_OZUMAT))
            ozumat->AI()->DoAction(ACTION_OZUMAT_RETREAT);
        _summons.DespawnAll();
        me->SetFullHealth();
        _instance->SetBossState(DATA_OZUMAT, FAIL);
        _instance->SetBossState(DATA_OZUMAT, NOT_STARTED);

        scheduler.Schedule(30s, GROUP_WAIT, [this](TaskContext /*context*/)
        {
            me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
            WaitForGroup();
        });
    }

    // Ozumat is beaten. He swims away and dies out there, which gives the credit; he takes care of that himself.
    void End()
    {
        StopFight();
        for (ObjectGuid const& guid : GuidList(_summons.begin(), _summons.end()))
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->GetEntry() != BOSS_OZUMAT)
                    summon->DespawnOrUnsummon();

        scheduler.Schedule(8s, [this](TaskContext /*context*/)
        {
            me->SetPhaseMask(PHASE_HIDDEN, true);
        });
    }

    InstanceScript* const _instance;
    SummonList _summons;
    uint32 _waited = 0;
    uint32 _ready = 0;
    bool _running = false;
    bool _surge = false;
};

// 44566 - Ozumat: he hangs outside of the building and is never in a fight himself. What hurts him comes through
// SetData, from his tentacle and from Neptulon.
struct boss_ozumat : public BossAI
{
    boss_ozumat(Creature* creature) : BossAI(creature, DATA_OZUMAT)
    {
        // He channels the blight in the last part, and his end hangs on the scheduler
        scheduler.ClearValidator();
    }

    // Not the one of BossAI: that would take the state back in the middle of the fight
    void Reset() override { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetIsCombatDisallowed(true);
        // Whoever is in no fight gets a third of his health back every two seconds: this one must not
        me->SetRegeneratingHealth(false);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetDisableGravity(true);

        scheduler.Schedule(2500ms, [this](TaskContext /*context*/)
        {
            DoCastSelf(SPELL_OZUMAT_GLOBE_IMPACT, true);
        });
        scheduler.Schedule(3500ms, [this](TaskContext context)
        {
            if (_vulnerable)
                return;

            Player* player = SelectRandomPlayer(me, 300.0f);
            if (player && summons.GetEntryCount(NPC_BLIGHT_OF_OZUMAT) < MAX_POOLS)
                DoCast(player, SPELL_BLIGHT_MISSILE, true);
            context.Repeat(10s);
        });
    }

    void AttackStart(Unit* /*target*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void JustEngagedWith(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void JustSummoned(Creature* summon) override { summons.Summon(summon); }
    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        damage = 0;
    }

    void SetData(uint32 type, uint32 damage) override
    {
        if (type != DATA_HURT || !_vulnerable || _defeated)
            return;

        if (damage < me->GetHealth())
            me->SetHealth(me->GetHealth() - damage);
        else
            Flee();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_OZUMAT_VULNERABLE)
        {
            _vulnerable = true;
            DoCastSelf(SPELL_BLIGHT_CHANNEL, true);
            me->SummonCreature(NPC_OZUMATS_TENTACLE, tentaclePos);
        }
        else if (action == ACTION_OZUMAT_RETREAT)
        {
            scheduler.CancelAll();
            summons.DespawnAll();
        }
    }

    void JustDied(Unit* killer) override
    {
        TellNeptulon();
        BossAI::JustDied(killer);
    }

private:
    void TellNeptulon()
    {
        if (Creature* neptulon = instance->GetCreature(DATA_NEPTULON))
            neptulon->AI()->DoAction(ACTION_OZUMAT_DEFEATED);
    }

    // This is called from the script of whoever has hurt him, so the servants go in the next moment
    void Flee()
    {
        _defeated = true;
        me->SetHealth(1);
        scheduler.CancelAll();
        scheduler.Schedule(1ms, [this](TaskContext /*context*/)
        {
            me->InterruptNonMeleeSpells(false);
            summons.DespawnAll();
            TellNeptulon();
        });
        scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            if (Creature* vehicle = me->GetVehicleCreatureBase())
            {
                vehicle->SetDisableGravity(true);
                vehicle->GetMotionMaster()->MovePoint(0, ozumatEscapePos, FORCED_MOVEMENT_RUN, 45.0f, false);
            }
        });
        scheduler.Schedule(7s, [this](TaskContext /*context*/)
        {
            // The credit of the group hangs on a player who has done the damage and the last blow. The core has seen no
            // damage, because all of it came through the script.
            me->LowerPlayerDamageReq(me->GetMaxHealth());
            if (Player* player = SelectKiller())
                Unit::Kill(player, me);
            else
                me->KillSelf();
        });
    }

    // Somebody who lives, or a dead one if the blight has taken the last of them
    [[nodiscard]] Player* SelectKiller() const
    {
        if (Player* player = SelectRandomPlayer(me, 1000.0f))
            return player;

        Player* found = nullptr;
        me->GetMap()->DoForAllPlayers([&found](Player* player)
        {
            if (!found || found->IsGameMaster())
                found = player;
        });
        return found;
    }

    bool _vulnerable = false;
    bool _defeated = false;
};

// 643000 - Ozumat's Tentacle: every blow against it hurts Ozumat, its health is his
struct npc_tott_ozumat_tentacle : public ScriptedAI
{
    npc_tott_ozumat_tentacle(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetRegeneratingHealth(false);
        me->SetControlled(true, UNIT_STATE_ROOT);
        if (Creature* ozumat = _instance->GetCreature(DATA_OZUMAT))
        {
            me->SetMaxHealth(ozumat->GetMaxHealth());
            me->SetHealth(ozumat->GetHealth());
        }

        _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 2);
        scheduler.Schedule(100ms, [this](TaskContext context)
        {
            Creature* ozumat = _instance->GetCreature(DATA_OZUMAT);
            if (!ozumat || !ozumat->IsAlive())
            {
                me->DespawnOrUnsummon();
                return;
            }

            me->SetMaxHealth(ozumat->GetMaxHealth());
            me->SetHealth(std::max<uint32>(ozumat->GetHealth(), 1));
            if (!me->IsInCombat())
                DoZoneInCombat();
            context.Repeat(500ms);
        });
    }

    void Reset() override { }
    void AttackStart(Unit* /*target*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 diff) override { scheduler.Update(diff); }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        uint32 const received = damage;
        damage = 0;
        if (!attacker || !received)
            return;

        if (Creature* ozumat = _instance->GetCreature(DATA_OZUMAT))
        {
            ozumat->AI()->SetData(DATA_HURT, received);
            me->SetHealth(std::max<uint32>(ozumat->GetHealth(), 1));
        }
    }

private:
    InstanceScript* const _instance;
};

// 44715 - Vicious Mindlasher
struct npc_tott_vicious_mindlasher : public TottFighterAI
{
    npc_tott_vicious_mindlasher(Creature* creature) : TottFighterAI(creature, false) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SHADOW_BOLT, 1ms);
        events.ScheduleEvent(EVENT_VEIL_OF_SHADOW, 8s, 9s);
        events.ScheduleEvent(EVENT_BRAIN_SPIKE, 15s);
    }

protected:
    void HandleEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHADOW_BOLT:
                DoCastVictim(SPELL_SHADOW_BOLT);
                events.Repeat(2500ms);
                break;
            case EVENT_VEIL_OF_SHADOW:
                if (Unit* target = SelectAnybody())
                    DoCast(target, SPELL_VEIL_OF_SHADOW);
                events.Repeat(15s);
                break;
            case EVENT_BRAIN_SPIKE:
                DoCastSelf(SPELL_BRAIN_SPIKE);
                events.Repeat(20s, 25s);
                break;
            default:
                break;
        }
    }
};

// 44648 - Unyielding Behemoth: he leaps and comes down on the one who holds him
struct npc_tott_unyielding_behemoth : public TottFighterAI
{
    npc_tott_unyielding_behemoth(Creature* creature) : TottFighterAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SHADOW_BLAST, 10s);
        events.ScheduleEvent(EVENT_BLIGHT_SPRAY, 14s);
    }

protected:
    void HandleEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHADOW_BLAST:
                Leap();
                events.Repeat(20s);
                break;
            case EVENT_BLIGHT_SPRAY:
                DoCastSelf(SPELL_BLIGHT_SPRAY);
                events.Repeat(15s);
                break;
            default:
                break;
        }
    }

private:
    void Leap()
    {
        Unit* target = me->GetVictim();
        if (!target)
            return;

        // A second and a half in the air, however far it is
        Position const place = target->GetPosition();
        me->GetMotionMaster()->MoveJump(place, std::max(me->GetExactDist(place) / 1.5f, 1.0f), 15.0f);
        scheduler.Schedule(1600ms, [this, place](TaskContext /*context*/)
        {
            me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_SHADOW_BLAST, true);
        });
    }
};

// 44752 - Faceless Sapper: he does nothing but hold Neptulon
struct npc_tott_faceless_sapper : public ScriptedAI
{
    npc_tott_faceless_sapper(Creature* creature) : ScriptedAI(creature)
    {
        creature->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*target*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

// 44841 - Blight Beast
struct npc_tott_blight_beast : public TottFighterAI
{
    npc_tott_blight_beast(Creature* creature) : TottFighterAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_AURA_OF_DREAD, true);
            context.Repeat(2s);
        });
    }

protected:
    void HandleEvent(uint32 /*eventId*/) override { }
};

// 44801 - Blight of Ozumat: a pool where Ozumat has spat at somebody. In Cataclysm it stays; here it dries up after
// half a minute, because bots do not avoid it.
// 44834 - Blight of Ozumat: the whole platform, until the fight is over
struct npc_tott_blight_of_ozumat : public TottHazardAI
{
    npc_tott_blight_of_ozumat(Creature* creature) : TottHazardAI(creature)
    {
        if (creature->GetEntry() == NPC_BLIGHT_OF_OZUMAT_ALL)
        {
            scheduler.Schedule(1ms, [this](TaskContext /*context*/)
            {
                DoCastSelf(SPELL_BLIGHT_ALL, true);
            });
            return;
        }

        scheduler.Schedule(1s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_BLIGHT_POOL, true);
            context.Repeat(3s);
        });
        scheduler.Schedule(20s, 40s, [this](TaskContext /*context*/)
        {
            me->DespawnOrUnsummon();
        });
    }
};

// 76953 - Purify: Neptulon's water goes to the triggers in the height, not to those on the floor
class spell_tott_purify : public SpellScript
{
    PrepareSpellScript(spell_tott_purify);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            return target->GetPositionZ() < 265.42f;
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_tott_purify::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENTRY);
    }
};
}

void AddSC_boss_ozumat()
{
    using namespace ThroneOfTheTides;
    using namespace ThroneOfTheTides::Ozumat;
    RegisterThroneOfTheTidesCreatureAI(npc_tott_neptulon);
    RegisterThroneOfTheTidesCreatureAI(boss_ozumat);
    RegisterThroneOfTheTidesCreatureAI(npc_tott_ozumat_tentacle);
    RegisterThroneOfTheTidesCreatureAI(npc_tott_vicious_mindlasher);
    RegisterThroneOfTheTidesCreatureAI(npc_tott_unyielding_behemoth);
    RegisterThroneOfTheTidesCreatureAI(npc_tott_faceless_sapper);
    RegisterThroneOfTheTidesCreatureAI(npc_tott_blight_beast);
    RegisterThroneOfTheTidesCreatureAI(npc_tott_blight_of_ozumat);
    RegisterSpellScript(spell_tott_purify);
}
