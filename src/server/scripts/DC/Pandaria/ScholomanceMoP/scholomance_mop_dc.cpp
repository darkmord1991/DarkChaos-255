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
 * Scholomance of Pandaria (map 1007): the creatures between the bosses who need more than SmartAI.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/Scholomance/scholomance.cpp at 02665d9f). LoA is GPL-2.0-or-later; its copyright
 * holders are listed in its THANKS.md.
 *
 *   npc_scholomance_flesh_horror_mop_dc     creature 59359
 *   npc_scholomance_carver_mop_dc           creature 59368
 *   npc_scholomance_candle_mop_dc           creature 2359481 (59481 is a trigger of the Townlong Steppes here)
 *   npc_scholomance_talking_skull_mop_dc    creature 64562
 *
 * Acolytes, neophytes, guards, mages, students and Professor Slate have SmartAI rows.
 *
 * DC deltas vs LoA:
 *   * A graft of the Flesh Horror falls off by itself every 15 seconds: a bot does not look for the small ones.
 *   * A Black Candle calls skeletons only while somebody fights near it, and four at a time at most.
 *   * The Talking Skull follows the state of the bosses instead of counted commands. A reloaded instance, a wipe or a
 *     boss killed very fast do not leave it behind.
 *   * Doctor Krastinov (rare) and the achievements are left out.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "Vehicle.h"
#include "../pandaria_script_helpers.h"
#include "scholomance_mop_dc.h"
#include <algorithm>
#include <list>
#include <vector>

namespace ScholomanceMoP::Trash
{
enum Texts
{
    SAY_CARVER_AGGRO                = 0,
    SAY_CARVER_DEATH                = 1,

    SAY_SKULL_START                 = 0,
    SAY_SKULL_CHILLHEART            = 1,
    SAY_SKULL_CHILLHEART_DEAD       = 2,
    SAY_SKULL_HALL                  = 3,
    SAY_SKULL_JANDICE               = 4,
    SAY_SKULL_JANDICE_DEAD          = 5,
    SAY_SKULL_RATTLEGORE            = 6,
    SAY_SKULL_GANDLING_FLEES        = 7,
    SAY_SKULL_RATTLEGORE_DEAD       = 8,
    SAY_SKULL_LILIAN                = 9,
    SAY_SKULL_LILIAN_DONE           = 10,
    SAY_SKULL_GANDLING              = 11
};

enum Spells
{
    SPELL_CLOTTING                  = 114176,
    SPELL_BOILING_BLOODTHIRST       = 114141,
    SPELL_READING                   = 124064,
    SPELL_CANDLE_FLAME              = 114473,
    SPELL_CANDLE_SMOKE              = 114400
};

int8 const Grafts = 4;
uint32 const BloodthirstStacksMax = 99;
float const BloodthirstRange = 10.0f;

std::size_t const SkeletonsPerCandle = 4;
float const CandleRange = 25.0f;
float const CandleMageRange = 15.0f;

// 59359 - Flesh Horror: held together by its four grafts, and healed by them
struct npc_scholomance_flesh_horror_mop_dc : public ScriptedAI
{
    enum Events
    {
        EVENT_CHECK                 = 1,
        EVENT_FALL_OFF
    };

    npc_scholomance_flesh_horror_mop_dc(Creature* creature) : ScriptedAI(creature), _grafts(creature) { }

    void Reset() override
    {
        _events.Reset();
        _grafts.DespawnAll();
    }

    void JustSummoned(Creature* summon) override
    {
        _grafts.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _grafts.Despawn(summon);
    }

    // The core takes a free seat for an invitation to climb on
    void PassengerBoarded(Unit* /*passenger*/, int8 /*seatId*/, bool /*apply*/) override
    {
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        for (int8 seat = 0; seat < Grafts; ++seat)
            if (Creature* graft = me->SummonCreature(NPC_MEAT_GRAFT, me->GetPosition(), TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                5000))
            {
                graft->SetReactState(REACT_PASSIVE);
                graft->EnterVehicle(me, seat);
            }

        DoCastSelf(SPELL_CLOTTING, true);
        _events.ScheduleEvent(EVENT_CHECK, 2s);
        _events.ScheduleEvent(EVENT_FALL_OFF, 20s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _grafts.DespawnAll();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        while (uint32 const eventId = _events.ExecuteEvent())
        {
            std::vector<Creature*> const living = GetLivingGrafts();
            switch (eventId)
            {
                case EVENT_CHECK:
                    if (living.empty())
                    {
                        me->RemoveAurasDueToSpell(SPELL_CLOTTING);
                        DCPandariaSMC::KillForPlayers(me, 60.0f);
                        return;
                    }
                    _events.Repeat(1s);
                    break;
                case EVENT_FALL_OFF:
                    if (!living.empty())
                    {
                        // The one that was hit most
                        Creature* graft = *std::min_element(living.begin(), living.end(),
                            [](Creature const* a, Creature const* b) { return a->GetHealth() < b->GetHealth(); });
                        graft->KillSelf();
                    }
                    _events.Repeat(15s);
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    std::vector<Creature*> GetLivingGrafts()
    {
        std::vector<Creature*> living;
        for (ObjectGuid const& guid : _grafts)
            if (Creature* graft = ObjectAccessor::GetCreature(*me, guid))
                if (graft->IsAlive())
                    living.push_back(graft);

        return living;
    }

    EventMap _events;
    SummonList _grafts;
};

// 59368 - Krastinovian Carver: the blood of a dead one drives the others mad
struct npc_scholomance_carver_mop_dc : public ScriptedAI
{
    enum Data
    {
        DATA_BLOOD                  = 1
    };

    npc_scholomance_carver_mop_dc(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _stacks = 1;
        DoCastSelf(SPELL_BOILING_BLOODTHIRST, true);
        if (roll_chance_i(20))
            DoCastSelf(SPELL_READING, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->RemoveAurasDueToSpell(SPELL_READING);
        if (roll_chance_i(50))
            DCPandaria::SayIfText(me, SAY_CARVER_AGGRO);
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type != DATA_BLOOD)
            return;

        _stacks = std::min(_stacks + data, BloodthirstStacksMax);
        if (Aura* blood = me->GetAura(SPELL_BOILING_BLOODTHIRST))
            blood->SetStackAmount(uint8(_stacks));
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (roll_chance_i(50))
            DCPandaria::SayIfText(me, SAY_CARVER_DEATH);

        std::list<Creature*> carvers;
        me->GetCreatureListWithEntryInGrid(carvers, NPC_CARVER, BloodthirstRange);
        for (Creature* carver : carvers)
            if (carver != me && carver->IsAlive() && carver->IsAIEnabled)
                carver->AI()->SetData(DATA_BLOOD, _stacks);
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (UpdateVictim())
            DoMeleeAttackIfReady();
    }

private:
    uint32 _stacks = 1;
};

// 2359481 - Black Candle: burns as long as one of its Candlestick Mages lives
struct npc_scholomance_candle_mop_dc : public ScriptedAI
{
    enum Events
    {
        EVENT_CHECK                 = 1,
        EVENT_SKELETON
    };

    npc_scholomance_candle_mop_dc(Creature* creature) : ScriptedAI(creature), _skeletons(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        _burning = true;
        _events.Reset();
        _skeletons.DespawnAll();
        DoCastSelf(SPELL_CANDLE_FLAME, true);
        DoCastSelf(SPELL_CANDLE_SMOKE, true);
        _events.ScheduleEvent(EVENT_CHECK, 3s);
        _events.ScheduleEvent(EVENT_SKELETON, 5s);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustSummoned(Creature* summon) override
    {
        _skeletons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _skeletons.Despawn(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_burning)
            return;

        _events.Update(diff);
        switch (_events.ExecuteEvent())
        {
            case EVENT_CHECK:
                if (HasMage())
                {
                    _events.Repeat(2s);
                    break;
                }
                _burning = false;
                me->RemoveAurasDueToSpell(SPELL_CANDLE_FLAME);
                me->RemoveAurasDueToSpell(SPELL_CANDLE_SMOKE);
                break;
            case EVENT_SKELETON:
                CallSkeleton();
                _events.Repeat(6s, 8s);
                break;
            default:
                break;
        }
    }

private:
    bool HasMage()
    {
        std::list<Creature*> mages;
        me->GetCreatureListWithEntryInGrid(mages, NPC_CANDLESTICK_MAGE, CandleMageRange);
        return std::any_of(mages.begin(), mages.end(), [](Creature const* mage) { return mage->IsAlive(); });
    }

    void CallSkeleton()
    {
        if (_skeletons.size() >= SkeletonsPerCandle)
            return;

        for (Player* player : DCPandariaSMC::GetFighters(me->GetMap(), me->GetPosition(), CandleRange))
        {
            if (!player->IsInCombat() || !me->IsWithinLOSInMap(player))
                continue;

            if (Creature* skeleton = me->SummonCreature(NPC_BRITTLE_SKELETON, me->GetNearPosition(3.0f,
                frand(0.0f, 2.0f * float(M_PI))), TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 8000))
                if (skeleton->IsAIEnabled)
                    skeleton->AI()->AttackStart(player);
            return;
        }
    }

    EventMap _events;
    SummonList _skeletons;
    bool _burning = true;
};

Position const SkullPath[] =
{
    { 200.70f,  45.02f, 132.37f }, { 209.48f,  48.92f, 132.33f }, { 229.89f,  49.09f, 119.22f },
    { 231.26f,  25.83f, 119.24f }, { 215.05f, -22.02f, 119.22f }, { 215.17f, -43.60f, 119.24f },
    { 225.47f, -43.50f, 119.24f }, { 250.28f, -43.57f, 113.43f }, { 261.05f, -43.73f, 113.43f },
    { 261.12f, -27.27f, 113.45f }, { 258.16f,  11.97f, 113.40f }, { 259.08f,  67.95f, 113.49f },
    { 259.05f, 139.99f, 113.33f }, { 202.21f, 138.55f, 113.31f }, { 202.28f, 126.76f, 113.31f },
    { 202.39f, 119.86f, 113.37f }, { 202.58f, 107.69f, 108.26f }, { 181.53f,  94.64f, 108.23f },
    { 182.85f,  74.08f, 108.23f }, { 169.07f,  73.79f, 108.24f }, { 165.94f,  73.66f, 106.53f },
    { 145.33f,  73.47f, 106.39f }, { 130.90f,  63.96f, 106.40f }, { 103.02f,  64.30f, 100.94f },
    {  95.71f, 101.35f, 100.92f }, {  75.69f, 100.80f, 101.02f }, {  75.65f,  90.38f, 101.02f },
    {  75.70f,  68.49f,  87.03f }, {  59.60f,  58.23f,  87.02f }, {  53.56f,  59.90f,  87.22f }
};

// Where it waits
enum SkullStops : int8
{
    STOP_NONE                       = -1,
    STOP_CHILLHEART                 = 0,
    STOP_JANDICE_HALL               = 9,        // for a moment only
    STOP_JANDICE                    = 10,
    STOP_RATTLEGORE                 = 11,
    STOP_LILIAN_DOOR                = 14,
    STOP_LILIAN                     = 16,
    STOP_GANDLING                   = 29
};

static_assert(std::size(SkullPath) == STOP_GANDLING + 1);

// 64562 - Talking Skull: comes along from boss to boss
struct npc_scholomance_talking_skull_mop_dc : public ScriptedAI
{
    enum Events
    {
        EVENT_PLACE                 = 1,
        EVENT_GO_ON,
        EVENT_GANDLING_FLEES,
        EVENT_ALEXEI
    };

    npc_scholomance_talking_skull_mop_dc(Creature* creature) : ScriptedAI(creature),
        _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        _events.Reset();
        _point = STOP_NONE;
        _moving = false;
        me->SetWalk(true);
        me->SetSpeed(MOVE_WALK, 2.3f);
        _events.ScheduleEvent(EVENT_PLACE, 1s);
    }

    // The state of a boss has changed
    void SetData(uint32 type, uint32 data) override
    {
        bool const fight = data == IN_PROGRESS;
        bool const done = data == DONE;
        if (!fight && !done)
            return;

        switch (type)
        {
            case DATA_CHILLHEART:
                if (done)
                    DCPandaria::SayIfText(me, SAY_SKULL_CHILLHEART_DEAD);
                break;
            case DATA_JANDICE:
                DCPandaria::SayIfText(me, done ? SAY_SKULL_JANDICE_DEAD : SAY_SKULL_JANDICE);
                break;
            case DATA_RATTLEGORE:
                if (done)
                    DCPandaria::SayIfText(me, SAY_SKULL_RATTLEGORE_DEAD);
                break;
            case DATA_LILIAN:
                if (done)
                {
                    DCPandaria::SayIfText(me, SAY_SKULL_LILIAN_DONE);
                    _events.ScheduleEvent(EVENT_GANDLING_FLEES, 5s);
                }
                break;
            case DATA_GANDLING:
                if (done)
                    _events.ScheduleEvent(EVENT_ALEXEI, 5s);
                return;
            default:
                return;
        }

        _events.RescheduleEvent(EVENT_GO_ON, done ? 6s : 1s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || !_moving || id != uint32(_point + 1))
            return;

        _moving = false;
        ++_point;
        Milliseconds pause = 100ms;
        switch (_point)
        {
            case STOP_CHILLHEART:
                DCPandaria::SayIfText(me, SAY_SKULL_START);
                DCPandaria::SayIfText(me, SAY_SKULL_CHILLHEART, nullptr, 4s);
                break;
            case STOP_JANDICE_HALL:
                DCPandaria::SayIfText(me, SAY_SKULL_HALL);
                pause = 4s;
                break;
            case STOP_RATTLEGORE:
                DCPandaria::SayIfText(me, SAY_SKULL_RATTLEGORE);
                break;
            case STOP_LILIAN:
                DCPandaria::SayIfText(me, SAY_SKULL_LILIAN,
                    DCPandariaSMC::RandomFighter(me->GetMap(), me->GetPosition(), 60.0f));
                break;
            case STOP_GANDLING:
                DCPandaria::SayIfText(me, SAY_SKULL_GANDLING);
                break;
            default:
                break;
        }
        _events.RescheduleEvent(EVENT_GO_ON, pause);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_instance)
            return;

        _events.Update(diff);
        while (uint32 const eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_PLACE:
                    Place();
                    break;
                case EVENT_GO_ON:
                    if (!_moving && _point < GetLimit())
                    {
                        _moving = true;
                        me->GetMotionMaster()->MovePoint(uint32(_point + 1), SkullPath[_point + 1]);
                    }
                    break;
                case EVENT_GANDLING_FLEES:
                    DCPandaria::SayIfText(me, SAY_SKULL_GANDLING_FLEES);
                    break;
                case EVENT_ALEXEI:
                    BecomeAlexei();
                    break;
                default:
                    break;
            }
        }
    }

private:
    int8 GetLimit() const
    {
        if (_instance->IsBossDone(DATA_LILIAN))
            return STOP_GANDLING;
        if (_instance->IsBossDone(DATA_RATTLEGORE))
            return _instance->GetBossState(DATA_LILIAN) == IN_PROGRESS ? STOP_LILIAN : STOP_LILIAN_DOOR;
        if (_instance->IsBossDone(DATA_JANDICE))
            return STOP_RATTLEGORE;
        if (_instance->IsBossDone(DATA_CHILLHEART))
            return STOP_JANDICE;
        return _instance->GetBossState(DATA_CHILLHEART) == IN_PROGRESS ? STOP_CHILLHEART : STOP_NONE;
    }

    // In an instance that was away for a while it stands where it had been
    void Place()
    {
        int8 const limit = GetLimit();
        if (limit > STOP_CHILLHEART)
        {
            _point = limit;
            Position const& stop = SkullPath[limit];
            me->NearTeleportTo(stop.GetPositionX(), stop.GetPositionY(), stop.GetPositionZ(), me->GetOrientation());
        }

        if (_instance->IsBossDone(DATA_GANDLING))
            _events.ScheduleEvent(EVENT_ALEXEI, 1s);
    }

    // The curse is lifted. The skull itself stays, unseen: gone, it would come back to its first place.
    void BecomeAlexei()
    {
        me->StopMoving();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        _moving = false;
        _point = STOP_GANDLING;
        if (!me->SummonCreature(NPC_ALEXEI_BAROV, SkullPath[STOP_GANDLING], TEMPSUMMON_MANUAL_DESPAWN))
            return;

        me->ReplaceAllNpcFlags(UNIT_NPC_FLAG_NONE);
        me->SetVisible(false);
    }

    EventMap _events;
    InstanceScript* _instance;
    int8 _point = STOP_NONE;
    bool _moving = false;
};
}

void AddSC_scholomance_mop_dc()
{
    using namespace ScholomanceMoP;
    using namespace ScholomanceMoP::Trash;

    RegisterSMCCreatureAI(npc_scholomance_flesh_horror_mop_dc);
    RegisterSMCCreatureAI(npc_scholomance_carver_mop_dc);
    RegisterSMCCreatureAI(npc_scholomance_candle_mop_dc);
    RegisterSMCCreatureAI(npc_scholomance_talking_skull_mop_dc);
}
