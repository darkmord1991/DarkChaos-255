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

// Jin'do the Godbreaker: a duel around zones without magic, then the spirit world, where three chains hold the spirit
// of Hakkar. The course comes from CataTC (GPL version 2 or later), written anew here. Differences on purpose: the
// spirit world is the second phase of the map; Jin'do himself goes there and there is no second Jin'do; the slams of
// the spirits that break the barriers of the chains come from their own script, not from a button; where a bot is
// marked, the spirit takes the nearest chain, and a barrier that nobody breaks gives way after a while.

#include "Containers.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "zulgurub_cata.h"
#include <algorithm>
#include <array>
#include <list>

namespace ZulGurubCata
{
namespace
{
enum Texts : uint8
{
    SAY_WAY_OPEN            = 0,
    SAY_AGGRO               = 1,
    SAY_SHADOWS_ANNOUNCE    = 2,
    SAY_SPIRIT_WORLD        = 3,
    SAY_SLAY                = 4,
    SAY_DEFEATED            = 5,

    SAY_HAKKAR_IMPRISONED   = 0,
    SAY_HAKKAR_FREED        = 1,
    SAY_HAKKAR_LEAVES       = 2,

    SAY_BARRIER_BROKEN      = 0
};

enum Events : uint32
{
    // The duel
    EVENT_DEADZONE          = 1,
    EVENT_SHADOWS,

    // The spirit world
    EVENT_SHADOW_SPIKE,
    EVENT_TWISTED_SPIRIT,

    // The spirits of the Gurubashi
    EVENT_FRENZY            = 1,
    EVENT_GAZE
};

enum Points : uint32
{
    POINT_GATE              = 1
};

enum class Stage : uint8
{
    WAITING,
    DUEL,
    GATE,               // on his way to the place where he opens the spirit world
    SPIRIT_WORLD,
    ENDING              // the chains are broken, nothing can stop his end any more
};

constexpr uint32 SOUND_HAKKAR_LAUGH = 24245;

// ----- numbers to calibrate -----
constexpr uint32 SPIRIT_WORLD_HEALTH = 70;
constexpr float SHADOWS_BOT_SHARE = 0.15f;          // bots do not walk into the zone; the zone itself takes 90 % away
constexpr uint32 SHADOWS_BLOWS = 4;

constexpr float SPIKE_RADIUS = 3.0f;
constexpr Milliseconds SPIKE_CAST       = 2500ms;
constexpr float SPIKE_FLIGHT = 16.7f;               // so far the picture flies in this time

constexpr uint32 TWISTED_SPIRITS_PEOPLE = 8;        // at the same time
constexpr uint32 TWISTED_SPIRITS_BOTS = 4;

constexpr uint32 WARRIORS = 2;
constexpr uint32 WARRIOR_RETURN = 15;               // seconds, before a killed one is replaced
constexpr Milliseconds GAZE_TIME        = 3s;       // the time to run to a chain, or away
constexpr float SLAM_RADIUS = 8.0f;
constexpr float SLAM_SPEED = 25.0f;

// Seconds without a chain that can be hurt: then the nearest barrier breaks by itself
constexpr uint32 BARRIER_PATIENCE_PEOPLE = 45;
constexpr uint32 BARRIER_PATIENCE_BOTS = 20;

// ----- places -----
Position const gatePos          = { -11787.0f, -1695.73f, 52.95971f, 1.570796f };
Position const spiritJindoPos   = { -11786.32f, -1715.629f, 43.72891f, 1.466077f };
Position const hakkarPos        = { -11786.46f, -1690.924f, 53.01948f, 1.605703f };

constexpr uint32 CHAINS = 3;
Position const chainPos[][CHAINS] =
{
    { { -11796.3f, -1659.99f, 53.0936f }, { -11761.5f, -1649.87f, 52.9657f }, { -11772.7f, -1676.9f, 53.0477f } },
    { { -11801.4f, -1678.39f, 53.0471f }, { -11778.6f, -1659.42f, 53.0633f }, { -11814.6f, -1652.12f, 52.9663f } }
};

Position const warriorPos[WARRIORS] =
{
    { -11823.3f, -1665.2f, 53.0806f, 0.0f },
    { -11756.9f, -1680.79f, 53.0772f, 2.4f }
};

Position const portalPos[] =
{
    { -11750.0f, -1631.24f, 52.8949f },
    { -11827.6f, -1634.12f, 52.9348f },
    { -11805.7f, -1664.72f, 53.0641f },
    { -11756.9f, -1680.79f, 53.0772f },
    { -11752.4f, -1645.15f, 52.8756f },
    { -11764.7f, -1636.48f, 52.9897f },
    { -11751.9f, -1662.83f, 53.0806f },
    { -11817.0f, -1682.87f, 53.0777f },
    { -11823.6f, -1647.46f, 52.8773f },
    { -11823.3f, -1665.2f, 53.0806f },
    { -11788.6f, -1628.26f, 54.8602f },
    { -11769.5f, -1663.59f, 53.0644f },
    { -11782.1f, -1646.38f, 54.5637f },
    { -11793.9f, -1646.39f, 54.6289f },
    { -11811.9f, -1637.99f, 52.9957f }
};
}

// 52148 - Jin'do the Godbreaker
struct boss_jindo_zg859 : public ZgBossAI
{
    boss_jindo_zg859(Creature* creature) : ZgBossAI(creature, DATA_JINDO, SAY_SLAY, NO_TEXT) { }

    void Reset() override
    {
        if (_stage == Stage::ENDING)
            return;

        ZgBossAI::Reset();
        if (me->IsEngaged() || !me->IsAlive())
            return;

        _stage = Stage::WAITING;
        LeaveSpiritWorld();
        me->SetReactState(REACT_AGGRESSIVE);
        SetLocked(!instance->GetData(DATA_JINDO_OPEN));
        me->m_Events.AddEventAtOffset([this]
        {
            DrainEssence();
        }, 2s);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_JINDO_OPEN || !_locked)
            return;

        SetLocked(false);
        me->m_Events.AddEventAtOffset([this]
        {
            if (me->IsAlive() && !me->IsEngaged())
                Talk(SAY_WAY_OPEN);
        }, 8s);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        _stage = Stage::DUEL;
        Talk(SAY_AGGRO);
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_DRAIN_SPIRIT_ESSENCE);
        events.ScheduleEvent(EVENT_DEADZONE, 13s);
        events.ScheduleEvent(EVENT_SHADOWS, 21s);
        ScheduleHealthCheckEvent(SPIRIT_WORLD_HEALTH, [this]
        {
            scheduler.Schedule(1ms, [this](TaskContext /*context*/)
            {
                GoToGate();
            });
        });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // The chains are broken: what is left happens even if nobody lives any more
        if (_stage == Stage::ENDING)
            return;

        // From the place in the spirit world there is no way home
        if (_stage == Stage::GATE || _stage == Stage::SPIRIT_WORLD)
        {
            Position const home = me->GetHomePosition();
            me->SetPhaseMask(PHASE_WORLD, true);
            me->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(), home.GetOrientation());
        }
        ZgBossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        _stage = Stage::WAITING;
        LeaveSpiritWorld();
        ZgBossAI::JustDied(killer);
    }

    // From the gate on only the chains count
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
    {
        if (_stage == Stage::WAITING || _stage == Stage::DUEL)
            ZgBossAI::DamageTaken(attacker, damage, type, school);
        else
            damage = 0;
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_GATE)
            scheduler.Schedule(1s, [this](TaskContext /*context*/)
            {
                EnterSpiritWorld();
            });
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() != NPC_HAKKARS_CHAINS)
            return;

        summon->DespawnOrUnsummon(2500ms);
        scheduler.Schedule(1ms, [this](TaskContext /*context*/)
        {
            CountChains();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (_stage == Stage::ENDING)
        {
            scheduler.Update(diff);
            return;
        }

        ZgBossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DEADZONE:
                // Under the one he fights: there everybody finds it
                if (Unit const* victim = me->GetVictim())
                    me->CastSpell(victim->GetPositionX(), victim->GetPositionY(), victim->GetPositionZ(),
                        SPELL_DEADZONE, true);
                events.Repeat(19s, 20s);
                break;
            case EVENT_SHADOWS:
                CastShadows();
                events.Repeat(19s, 20s);
                break;
            case EVENT_SHADOW_SPIKE:
                CastSpike();
                events.Repeat(3500ms, 5s);
                break;
            case EVENT_TWISTED_SPIRIT:
                OpenPortal();
                events.Repeat(5s, 7s);
                break;
            default:
                break;
        }
    }

private:
    // What he does until somebody comes. The next reset takes the events away.
    void DrainEssence()
    {
        if (!me->IsAlive() || me->IsEngaged())
            return;

        DoCastSelf(SPELL_DRAIN_SPIRIT_ESSENCE, true);
        me->m_Events.AddEventAtOffset([this]
        {
            DrainEssence();
        }, 20s);
    }

    // As long as the other bosses live he is only a shadow
    void SetLocked(bool locked)
    {
        _locked = locked;
        me->SetImmuneToAll(locked);
        if (locked)
        {
            me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
            me->AddAura(SPELL_JINDO_WAITS, me);
        }
        else
        {
            me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
            me->RemoveAurasDueToSpell(SPELL_JINDO_WAITS);
        }
    }

    // ----- the duel -----
    void CastShadows()
    {
        Talk(SAY_SHADOWS_ANNOUNCE);
        DoCastSelf(SPELL_SHADOWS_OF_HAKKAR);
        scheduler.Schedule(3500ms, [this](TaskContext context)
        {
            if (_stage != Stage::DUEL)
                return;

            HitPlayers(me, SPELL_SHADOWS_OF_HAKKAR_DAMAGE, nullptr, SHADOWS_BOT_SHARE);
            if (context.GetRepeatCounter() + 1 < SHADOWS_BLOWS)
                context.Repeat(2s);
        });
    }

    // ----- to the spirit world -----
    void GoToGate()
    {
        if (_stage != Stage::DUEL)
            return;

        _stage = Stage::GATE;
        events.Reset();
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_SHADOWS_OF_HAKKAR);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        // No immunity against players here: with it he could not hurt them either
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        Talk(SAY_SPIRIT_WORLD);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(POINT_GATE, gatePos, FORCED_MOVEMENT_RUN);

        // Whatever holds him on the way must not hold up the fight
        scheduler.Schedule(10s, [this](TaskContext /*context*/)
        {
            EnterSpiritWorld();
        });
    }

    void EnterSpiritWorld()
    {
        if (_stage != Stage::GATE)
            return;

        _stage = Stage::SPIRIT_WORLD;
        _seconds = 0;
        _barrierPatience = 0;
        _brokenChains = 0;
        DoCastSelf(SPELL_JINDO_VANISH, true);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->SetPhaseMask(PHASE_SPIRIT, true);
        me->NearTeleportTo(spiritJindoPos.GetPositionX(), spiritJindoPos.GetPositionY(),
            spiritJindoPos.GetPositionZ(), spiritJindoPos.GetOrientation());
        TakePlayers();

        ObjectGuid hakkarGUID;
        if (Creature* hakkar = me->SummonCreature(NPC_SPIRIT_OF_HAKKAR, hakkarPos))
        {
            hakkarGUID = hakkar->GetGUID();
            hakkar->AI()->Talk(SAY_HAKKAR_IMPRISONED);
        }

        for (Position const& pos : chainPos[urand(0, uint32(std::size(chainPos)) - 1)])
            if (Creature* chain = me->SummonCreature(NPC_HAKKARS_CHAINS, pos))
                chain->AI()->SetGUID(hakkarGUID);

        for (Position const& pos : warriorPos)
            me->SummonCreature(NPC_GURUBASHI_SPIRIT, pos);

        events.ScheduleEvent(EVENT_SHADOW_SPIKE, 5s);
        events.ScheduleEvent(EVENT_TWISTED_SPIRIT, 8s);
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (_stage != Stage::SPIRIT_WORLD)
                return;

            WatchSpiritWorld();
            context.Repeat();
        });
    }

    // The aura that keeps a player there has an end, so nobody can carry it out of the dungeon. Once a second it is
    // renewed, for whoever comes in later, too.
    void TakePlayers()
    {
        me->GetMap()->DoForAllPlayers([this](Player* player)
        {
            if (!player->IsGameMaster())
                GiveAura(me, player, SPELL_SPIRIT_WORLD, 5s);
        });
    }

    void LeaveSpiritWorld()
    {
        RemoveAuraFromPlayers(me, SPELL_SPIRIT_WORLD);
        if (me->GetPhaseMask() != PHASE_WORLD)
            me->SetPhaseMask(PHASE_WORLD, true);
        me->RemoveAurasDueToSpell(SPELL_JINDO_VANISH);
    }

    void WatchSpiritWorld()
    {
        ++_seconds;
        TakePlayers();
        // Whoever has come back to life belongs to the fight, too
        DoZoneInCombat();

        // Without a template there are no chains, and then nothing holds the spirit
        if (!summons.IsAnyCreatureWithEntryAlive(NPC_HAKKARS_CHAINS))
        {
            StartEnd();
            return;
        }

        if (_seconds % WARRIOR_RETURN == 0 && CountAlive(NPC_GURUBASHI_SPIRIT) < WARRIORS)
            me->SummonCreature(NPC_GURUBASHI_SPIRIT, warriorPos[urand(0, WARRIORS - 1)]);

        // As long as there is a chain to strike at, nobody needs a new one
        Creature* shielded = nullptr;
        Player const* player = SelectRandomPlayer(me, 150.0f);
        for (ObjectGuid const& guid : summons)
        {
            Creature* chain = ObjectAccessor::GetCreature(*me, guid);
            if (!chain || chain->GetEntry() != NPC_HAKKARS_CHAINS || !chain->IsAlive())
                continue;

            if (!chain->HasAura(SPELL_BRITTLE_BARRIER))
            {
                _barrierPatience = 0;
                return;
            }

            if (!shielded || (player && player->GetExactDist(chain) < player->GetExactDist(shielded)))
                shielded = chain;
        }

        uint32 const patience = IsGroupOfBots(me->GetMap()) ? BARRIER_PATIENCE_BOTS : BARRIER_PATIENCE_PEOPLE;
        if (shielded && ++_barrierPatience >= patience)
        {
            _barrierPatience = 0;
            shielded->AI()->DoAction(ACTION_CHAIN_BARRIER_BREAK);
        }
    }

    uint32 CountAlive(uint32 entry) const
    {
        return uint32(std::count_if(summons.begin(), summons.end(), [this, entry](ObjectGuid const& guid)
        {
            Creature const* summon = ObjectAccessor::GetCreature(*me, guid);
            return summon && summon->GetEntry() == entry && summon->IsAlive();
        }));
    }

    void CastSpike()
    {
        Player const* player = SelectRandomPlayer(me, 150.0f);
        if (!player)
            return;

        Position const pos = player->GetPosition();
        CallThrower(me, pos, pos.GetAbsoluteAngle(me), SPIKE_FLIGHT)->CastSpell(pos.GetPositionX(), pos.GetPositionY(),
            pos.GetPositionZ(), SPELL_SHADOW_SPIKE_LOOK, true);
        DoCastSelf(SPELL_SHADOW_SPIKE);
        scheduler.Schedule(SPIKE_CAST, [this, pos](TaskContext /*context*/)
        {
            if (_stage == Stage::SPIRIT_WORLD)
                HitPlayers(me, SPELL_SHADOW_SPIKE_DAMAGE, [&pos](Player const* target)
                {
                    return IsOnSpot(*target, pos, SPIKE_RADIUS);
                });
        });
    }

    void OpenPortal()
    {
        uint32 const most = IsGroupOfBots(me->GetMap()) ? TWISTED_SPIRITS_BOTS : TWISTED_SPIRITS_PEOPLE;
        if (CountAlive(NPC_TWISTED_SPIRIT) >= most)
            return;

        Position const& pos = portalPos[urand(0, uint32(std::size(portalPos)) - 1)];
        if (Creature* portal = me->SummonCreature(NPC_SPIRIT_PORTAL, pos, TEMPSUMMON_TIMED_DESPAWN, 6000))
            me->CastSpell(portal, SPELL_SUMMON_SPIRIT, true);

        scheduler.Schedule(2s, [this, &pos](TaskContext /*context*/)
        {
            if (_stage == Stage::SPIRIT_WORLD)
                me->SummonCreature(NPC_TWISTED_SPIRIT, pos);
        });
    }

    void CountChains()
    {
        if (_stage != Stage::SPIRIT_WORLD)
            return;

        if (!summons.IsAnyCreatureWithEntryAlive(NPC_HAKKARS_CHAINS))
        {
            StartEnd();
            return;
        }

        // What the chains have cost him, so that everybody sees how far the fight is
        ++_brokenChains;
        me->SetHealth(me->CountPctFromMaxHealth(int32(SPIRIT_WORLD_HEALTH * (CHAINS - _brokenChains) / CHAINS)));
        if (Creature* hakkar = summons.GetCreatureWithEntry(NPC_SPIRIT_OF_HAKKAR))
            hakkar->PlayDirectSound(SOUND_HAKKAR_LAUGH);
    }

    // ----- the end -----
    void StartEnd()
    {
        if (_stage != Stage::SPIRIT_WORLD)
            return;

        _stage = Stage::ENDING;
        events.Reset();
        me->InterruptNonMeleeSpells(false);
        me->SetHealth(1);
        // Out of a fight he would get his health back by himself
        me->SetRegeneratingHealth(false);
        for (uint32 entry : { NPC_GURUBASHI_SPIRIT, NPC_TWISTED_SPIRIT, NPC_SPIRIT_PORTAL, NPC_HAKKARS_CHAINS })
            summons.DespawnEntry(entry);

        if (Creature* hakkar = summons.GetCreatureWithEntry(NPC_SPIRIT_OF_HAKKAR))
        {
            hakkar->AI()->Talk(SAY_HAKKAR_FREED);
            hakkar->CastSpell(hakkar, SPELL_HAKKAR_BREAKS_FREE, true);
            hakkar->SetFacingTo(hakkar->GetAbsoluteAngle(spiritJindoPos));
        }

        // They stay for his end
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            TakePlayers();
            context.Repeat();
        });
        scheduler.Schedule(4s, [this](TaskContext /*context*/)
        {
            Talk(SAY_DEFEATED);
        });
        scheduler.Schedule(6s, [this](TaskContext /*context*/)
        {
            if (Creature* hakkar = summons.GetCreatureWithEntry(NPC_SPIRIT_OF_HAKKAR))
                hakkar->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK1H);
        });
        scheduler.Schedule(8s, [this](TaskContext /*context*/)
        {
            if (Creature* hakkar = summons.GetCreatureWithEntry(NPC_SPIRIT_OF_HAKKAR))
                hakkar->AI()->Talk(SAY_HAKKAR_LEAVES);
        });
        scheduler.Schedule(11s, [this](TaskContext /*context*/)
        {
            Fall();
        });
    }

    // His body lies in the world of the living, where everybody can reach it
    void Fall()
    {
        scheduler.CancelAll();
        LeaveSpiritWorld();
        me->NearTeleportTo(gatePos.GetPositionX(), gatePos.GetPositionY(), gatePos.GetPositionZ(),
            gatePos.GetOrientation());
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        DoCastSelf(SPELL_JINDO_DEAD_TRANSFORM, true);

        // Most of the damage went into the chains, and the credit of the group hangs on what he himself has taken
        me->LowerPlayerDamageReq(me->GetMaxHealth());
        if (Player* player = SelectRandomPlayer(me, 200.0f))
            Unit::Kill(player, me);
        else
            me->KillSelf();
    }

    Stage _stage = Stage::WAITING;
    uint32 _seconds = 0;
    uint32 _barrierPatience = 0;
    uint32 _brokenChains = 0;
    bool _locked = false;
};

// 52430 - Hakkar's Chains: they stand there and hold; the barrier must break before anybody can hurt them
struct npc_jindo_chain_zg859 : public ScriptedAI
{
    explicit npc_jindo_chain_zg859(Creature* creature) : ScriptedAI(creature)
    {
        creature->SetReactState(REACT_PASSIVE);
        creature->SetRegeneratingHealth(false);
        creature->SetControlled(true, UNIT_STATE_ROOT);
    }

    // The boss has put it in its place
    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        DoCastSelf(SPELL_BRITTLE_BARRIER, true);
        DoCastSelf(SPELL_HAKKARS_CHAINS_LOOK, true);
        if (Creature* hakkar = ObjectAccessor::GetCreature(*me, guid))
            DoCast(hakkar, SPELL_HAKKARS_CHAINS_BEAM, true);
        DoZoneInCombat();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_CHAIN_BARRIER_BREAK || !me->IsAlive() || !me->HasAura(SPELL_BRITTLE_BARRIER))
            return;

        me->RemoveAurasDueToSpell(SPELL_BRITTLE_BARRIER);
        DoCastSelf(SPELL_BARRIER_BREAKS, true);
        Talk(SAY_BARRIER_BROKEN);
        DoZoneInCombat();
    }

    // Whether or not the spell of the barrier does its work
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (me->HasAura(SPELL_BRITTLE_BARRIER))
            damage = 0;
    }

    void AttackStart(Unit* /*target*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }
};

// 52624 - Twisted Spirit
struct npc_jindo_twisted_spirit_zg859 : public ZgFighterAI
{
    explicit npc_jindo_twisted_spirit_zg859(Creature* creature) : ZgFighterAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override { DoZoneInCombat(); }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

protected:
    void HandleEvent(uint32 /*eventId*/) override { }
};

// 52730 - Gurubashi Spirit (the spirit world) and 52167 - Gurubashi Spirit Warrior (on the lower ring): he looks at a
// player for three seconds and leaps to where that one stands by then
struct npc_jindo_spirit_warrior_zg859 : public ZgFighterAI
{
    explicit npc_jindo_spirit_warrior_zg859(Creature* creature) : ZgFighterAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _servant = me->GetEntry() == NPC_GURUBASHI_SPIRIT;
        DoZoneInCombat();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // Jin'do calls his own back when the fight ends
        if (!_servant)
            ZgFighterAI::EnterEvadeMode(why);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FRENZY, 5s, 8s);
        events.ScheduleEvent(EVENT_GAZE, 6s, 9s);
    }

protected:
    void HandleEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FRENZY:
                DoCastSelf(SPELL_SPIRIT_FRENZY);
                events.Repeat(15s, 20s);
                break;
            case EVENT_GAZE:
                if (Unit* target = SelectAnybody())
                {
                    DoCast(target, SPELL_SPIRIT_WARRIORS_GAZE);
                    scheduler.Schedule(GAZE_TIME, [this, guid = target->GetGUID()](TaskContext /*context*/)
                    {
                        Leap(guid);
                    });
                }
                events.Repeat(10s, 13s);
                break;
            default:
                break;
        }
    }

private:
    void Leap(ObjectGuid const& guid)
    {
        Unit const* target = ObjectAccessor::GetUnit(*me, guid);
        if (!target || !target->IsAlive())
            return;

        // A person leads him to a chain; for a bot he finds it himself
        Position pos = target->GetPosition();
        if (_servant && IsBotPlayer(target))
            if (Creature const* chain = FindShieldedChain(200.0f))
                pos = chain->GetPosition();

        DoCastSelf(SPELL_BODY_SLAM, true);
        me->GetMotionMaster()->MoveJump(pos, SLAM_SPEED, 10.0f);
        Milliseconds const travel = Milliseconds(uint32(me->GetExactDist(pos) / SLAM_SPEED * 1000.0f) + 300);
        scheduler.Schedule(travel, [this](TaskContext /*context*/)
        {
            HitPlayers(me, SPELL_BODY_SLAM_DAMAGE, [this](Player const* player)
            {
                return IsOnSpot(*player, *me, SLAM_RADIUS);
            });

            if (_servant)
                if (Creature* chain = FindShieldedChain(SLAM_RADIUS + 2.0f))
                    chain->AI()->DoAction(ACTION_CHAIN_BARRIER_BREAK);
        });
    }

    Creature* FindShieldedChain(float range) const
    {
        std::list<Creature*> chains;
        GetCreatureListWithEntryInGrid(chains, me, NPC_HAKKARS_CHAINS, range);
        Creature* nearest = nullptr;
        for (Creature* chain : chains)
            if (chain->IsAlive() && chain->HasAura(SPELL_BRITTLE_BARRIER) &&
                (!nearest || me->GetExactDist(chain) < me->GetExactDist(nearest)))
                nearest = chain;
        return nearest;
    }

    bool _servant = false;
};
}

void AddSC_boss_jindo_zg859()
{
    using namespace ZulGurubCata;
    RegisterZulGurubCataCreatureAI(boss_jindo_zg859);
    RegisterZulGurubCataCreatureAI(npc_jindo_chain_zg859);
    RegisterZulGurubCataCreatureAI(npc_jindo_twisted_spirit_zg859);
    RegisterZulGurubCataCreatureAI(npc_jindo_spirit_warrior_zg859);
}
