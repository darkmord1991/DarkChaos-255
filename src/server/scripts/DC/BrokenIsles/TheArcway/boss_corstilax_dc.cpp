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
 * The Arcway (map 1516): Corstilax.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/TheArcway/boss_corstilax.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_corstilax_dc                  creature 98205
 *   npc_arcway_quarantine              creature 99560, the prison around a player
 *
 * DC deltas vs LegionCore:
 *   * The prison is a stun with a crystal at the place instead of a vehicle. A click of a friend breaks it; a bot
 *     nearby breaks it after three seconds, and it breaks by itself after twelve.
 *   * Who walks into a pool of the Energy Burst takes it with them: one stack of Nightwell Energy, the pool is gone.
 *     Cleansing Force takes one stack every two seconds; who still wears one when it strikes is stunned for four
 *     seconds.
 *   * Cleansing Force does not pull players in: bots would never get out again.
 *   * The orb's field is a lying area effect, so that bots step out of it by themselves; it lasts thirty seconds.
 */

#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "../../Pandaria/pandaria_script_helpers.h"
#include "the_arcway_dc.h"

namespace TheArcway::Corstilax
{
enum Texts
{
    // Quarantine
    EMOTE_IMPRISONED                = 0,

    // Suppression Protocol
    WHISPER_TARGETED                = 0
};

enum Spells
{
    SPELL_PROTOCOL_FIXATE           = 196068,
    SPELL_PROTOCOL_CHANNEL          = 196070,
    SPELL_PROTOCOL_BEAM             = 196074,
    SPELL_PROTOCOL_ROOM             = 196213,
    SPELL_QUARANTINE                = 195791,
    SPELL_QUARANTINE_PRISON         = 195804,
    SPELL_CLEANSING_FORCE           = 196115,
    SPELL_CLEANSING_FORCE_STRIKE    = 196142,
    SPELL_EXTERMINATE               = 203649,
    SPELL_DESTABILIZED_ORB          = 220481,
    SPELL_DESTABILIZED_ORB_LOOK     = 220482,
    SPELL_DESTABILIZED_ORB_FIELD    = 220500,
    SPELL_ENERGY_BURST_PIPE         = 195516,
    SPELL_ENERGY_BURST_POOL         = 195523,
    SPELL_NIGHTWELL_ENERGY          = 195362
};

Position const RoomCenter = { 3147.14f, 4887.08f, 617.62f };

float const RoomRadius = 75.0f;
float const PoolRange = 40.0f;
float const PoolRadius = 4.0f;
uint32 const PoolCount = 10;
uint32 const PoolTime = 15 * IN_MILLISECONDS;
uint32 const OrbTime = 30 * IN_MILLISECONDS;
float const ProtocolSpeed = 6.0f;                               // a player runs at seven
uint32 const ProtocolTime = 9 * IN_MILLISECONDS;

// 98205 - Corstilax
struct boss_corstilax_dc : public ArcwayBossAI
{
    enum CorstilaxEvents
    {
        EVENT_PROTOCOL              = 1,
        EVENT_DESTABILIZED_ORB,
        EVENT_ENERGY_BURST,
        EVENT_QUARANTINE,
        EVENT_CLEANSING_FORCE
    };

    boss_corstilax_dc(Creature* creature) : ArcwayBossAI(creature, DATA_CORSTILAX, RoomRadius) { }

    void Reset() override
    {
        _Reset();
        ClearField();
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        events.ScheduleEvent(EVENT_PROTOCOL, 5s);
        events.ScheduleEvent(EVENT_DESTABILIZED_ORB, 13s);
        events.ScheduleEvent(EVENT_ENERGY_BURST, 18s);
        events.ScheduleEvent(EVENT_QUARANTINE, 20s);
        events.ScheduleEvent(EVENT_CLEANSING_FORCE, 28s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        EndFight();
        ArcwayBossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        EndFight();
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (!target->IsPlayer())
            return;

        switch (spell->Id)
        {
            case SPELL_QUARANTINE:
                me->CastSpell(target, SPELL_QUARANTINE_PRISON, true);
                if (Creature* prison = me->SummonCreature(NPC_QUARANTINE, target->GetPosition(),
                    TEMPSUMMON_TIMED_DESPAWN, 21 * IN_MILLISECONDS))
                    prison->AI()->SetGUID(target->GetGUID());
                break;
            case SPELL_DESTABILIZED_ORB:
                if (Creature* orb = me->SummonCreature(NPC_DESTABILIZED_ORB, target->GetPosition(),
                    TEMPSUMMON_TIMED_DESPAWN, OrbTime))
                {
                    orb->CastSpell(orb, SPELL_DESTABILIZED_ORB_LOOK, true);
                    CastAt(orb->GetPosition(), SPELL_DESTABILIZED_ORB_FIELD);
                }
                break;
            case SPELL_CLEANSING_FORCE_STRIKE:
                if (target->HasAura(SPELL_NIGHTWELL_ENERGY))
                {
                    target->RemoveAurasDueToSpell(SPELL_NIGHTWELL_ENERGY);
                    me->CastSpell(target, SPELL_EXTERMINATE, true);
                }
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (!UpdateFight(diff) || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_PROTOCOL:
                    SendProtocol();
                    events.ScheduleEvent(EVENT_PROTOCOL, 36s);
                    break;
                case EVENT_DESTABILIZED_ORB:
                    DoCastSelf(SPELL_DESTABILIZED_ORB);
                    events.ScheduleEvent(EVENT_DESTABILIZED_ORB, 32s);
                    break;
                case EVENT_ENERGY_BURST:
                    BurstPipe();
                    events.ScheduleEvent(EVENT_ENERGY_BURST, 32s);
                    break;
                case EVENT_QUARANTINE:
                    DoCastSelf(SPELL_QUARANTINE);
                    events.ScheduleEvent(EVENT_QUARANTINE, 32s);
                    break;
                case EVENT_CLEANSING_FORCE:
                    _cleansingTime = 0;
                    DoCastSelf(SPELL_CLEANSING_FORCE);
                    events.ScheduleEvent(EVENT_CLEANSING_FORCE, 32s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    struct Pool
    {
        ObjectGuid Helper;
        uint32 Time;
    };

    // The protocol hunts one player, his beam follows it.
    void SendProtocol()
    {
        Player* prey = PickFighter(me->GetMap(), me->GetPosition(), RoomRadius);
        if (!prey)
            return;

        Creature* protocol = me->SummonCreature(NPC_SUPPRESSION_PROTOCOL, prey->GetPosition(), TEMPSUMMON_TIMED_DESPAWN,
            ProtocolTime);
        if (!protocol)
            return;

        _protocol = protocol->GetGUID();
        _prey = prey->GetGUID();
        _protocolTime = 0;
        protocol->CastSpell(prey, SPELL_PROTOCOL_FIXATE, true);
        DCPandaria::SayIfText(protocol, WHISPER_TARGETED, prey);
        DoCast(protocol, SPELL_PROTOCOL_CHANNEL);
    }

    void BurstPipe()
    {
        if (Creature* pipe = me->FindNearestCreature(NPC_PIPE_STALKER, 100.0f))
            pipe->CastSpell(pipe, SPELL_ENERGY_BURST_PIPE, true);

        for (uint32 i = 0; i < PoolCount; ++i)
        {
            Position place = RoomCenter;
            me->MovePositionToFirstCollision(place, frand(5.0f, PoolRange), frand(0.0f, 2.0f * float(M_PI)));
            if (Creature* pool = ShowSpell(me, place, SPELL_ENERGY_BURST_POOL, PoolTime))
                _pools.push_back({ pool->GetGUID(), PoolTime });
        }
    }

    // The hunt, the pools on the floor and the stacks that Cleansing Force takes away.
    void UpdateField(uint32 diff) override
    {
        if (_protocol)
            UpdateProtocol(diff);

        for (auto itr = _pools.begin(); itr != _pools.end();)
        {
            Creature* pool = ObjectAccessor::GetCreature(*me, itr->Helper);
            if (!pool || itr->Time <= diff)
            {
                itr = _pools.erase(itr);
                continue;
            }

            itr->Time -= diff;
            std::vector<Player*> const players = GetFighters(me->GetMap(), pool->GetPosition(), PoolRadius, 6.0f);
            if (players.empty())
            {
                ++itr;
                continue;
            }

            itr = _pools.erase(itr);
            pool->DespawnOrUnsummon();
            me->CastSpell(players.front(), SPELL_NIGHTWELL_ENERGY, true);
        }

        if (me->FindCurrentSpellBySpellId(SPELL_CLEANSING_FORCE))
        {
            _cleansingTime += diff;
            if (_cleansingTime >= 2 * IN_MILLISECONDS)
            {
                _cleansingTime -= 2 * IN_MILLISECONDS;
                for (Player* player : GetFighters(me->GetMap(), me->GetPosition(), PoolRange))
                    if (Aura* energy = player->GetAura(SPELL_NIGHTWELL_ENERGY))
                        energy->ModStackAmount(-1);
            }
        }
    }

    void UpdateProtocol(uint32 diff)
    {
        Creature* protocol = ObjectAccessor::GetCreature(*me, _protocol);
        if (!protocol)
        {
            _protocol.Clear();
            return;
        }

        _protocolTime += diff;
        if (_protocolTime < IN_MILLISECONDS)
            return;

        _protocolTime -= IN_MILLISECONDS;
        if (Player* prey = ObjectAccessor::GetPlayer(*me, _prey))
            if (prey->IsAlive())
                protocol->GetMotionMaster()->MovePoint(1, prey->GetPosition(), FORCED_MOVEMENT_RUN, ProtocolSpeed);

        if (!protocol->HasAura(SPELL_PROTOCOL_CHANNEL))
            return;

        CastAt(protocol->GetPosition(), SPELL_PROTOCOL_BEAM, 8);
        me->CastSpell(me, SPELL_PROTOCOL_ROOM, true);
    }

    void ClearField()
    {
        _pools.clear();
        _protocol.Clear();
        _prey.Clear();
        _protocolTime = 0;
        _cleansingTime = 0;
    }

    void EndFight()
    {
        ClearField();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        for (uint32 const spellId : { SPELL_NIGHTWELL_ENERGY, SPELL_QUARANTINE_PRISON, SPELL_PROTOCOL_FIXATE,
            SPELL_EXTERMINATE })
            instance->DoRemoveAurasDueToSpellOnPlayers(spellId);
    }

    std::vector<Pool> _pools;
    ObjectGuid _protocol;
    ObjectGuid _prey;
    uint32 _protocolTime = 0;
    uint32 _cleansingTime = 0;
};

// 99560 - Quarantine: the prison around a player.
struct npc_arcway_quarantine : public NullCreatureAI
{
    npc_arcway_quarantine(Creature* creature) : NullCreatureAI(creature) { }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _prisoner = guid;
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        DCPandaria::SayIfText(me, EMOTE_IMPRISONED, ObjectAccessor::GetPlayer(*me, guid));
    }

    void sGossipHello(Player* player) override
    {
        CloseGossipMenuFor(player);
        if (player->GetGUID() != _prisoner && player->IsAlive() && !player->HasAura(SPELL_QUARANTINE_PRISON))
            Shatter();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_prisoner)
            return;

        _time += diff;
        _checkTime += diff;
        if (_checkTime < 500)
            return;

        _checkTime = 0;
        Player* prisoner = ObjectAccessor::GetPlayer(*me, _prisoner);
        if (!prisoner || !prisoner->IsAlive() || !prisoner->HasAura(SPELL_QUARANTINE_PRISON)
            || _time >= 12 * IN_MILLISECONDS)
        {
            Shatter();
            return;
        }

        if (_time < 3 * IN_MILLISECONDS)
            return;

        for (Player const* player : GetFighters(me->GetMap(), me->GetPosition(), 40.0f))
            if (player->GetGUID() != _prisoner && IsBot(player) && !player->HasAura(SPELL_QUARANTINE_PRISON))
            {
                Shatter();
                return;
            }
    }

private:
    void Shatter()
    {
        if (Player* prisoner = ObjectAccessor::GetPlayer(*me, _prisoner))
            prisoner->RemoveAurasDueToSpell(SPELL_QUARANTINE_PRISON);

        _prisoner.Clear();
        me->DespawnOrUnsummon();
    }

    ObjectGuid _prisoner;
    uint32 _time = 0;
    uint32 _checkTime = 0;
};
}

void AddSC_boss_corstilax_dc()
{
    using namespace TheArcway;
    using namespace TheArcway::Corstilax;

    RegisterArcwayCreatureAI(boss_corstilax_dc);
    RegisterArcwayCreatureAI(npc_arcway_quarantine);
}
