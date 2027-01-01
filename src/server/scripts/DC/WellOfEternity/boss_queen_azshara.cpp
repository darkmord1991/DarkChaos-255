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

// Queen Azshara: she does not fight herself. Six of her magi come in three pairs, while she makes the strangers obey.
// Who lets her finish her words stands still for a while. When the last magus is dead, she leaves.
// The course comes from ArgusCore and Legends-of-Azeroth (GPL version 2 or later), written anew here. Differences on
// purpose: Total Obedience ends the fight for nobody. It holds the group for some seconds, bots only for two; an
// interrupt stops it, and so do enough blows at the queen. Her puppets do nothing, and come free by themselves.

#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"
#include "well_of_eternity.h"
#include <array>
#include <cmath>

namespace WellOfEternity
{
namespace
{
enum Texts : uint8
{
    SAY_AGGRO                   = 0,
    SAY_STRUCK                  = 1,
    SAY_ENOUGH                  = 2,
    SAY_RIDERS                  = 3,
    SAY_NOBLE_VAROTHEN          = 4,
    SAY_WIPE                    = 5,
    SAY_PUPPET                  = 7,
    SAY_SERVE                   = 8,
    SAY_CALL                    = 9     // one for each pair
};

// 54882, 54883, 54884
enum MagusTexts : uint8
{
    SAY_MAGUS_COMES             = 0     // three of them
};

enum Events : uint32
{
    EVENT_CALL_PAIR             = 1,
    EVENT_TOTAL_OBEDIENCE,
    EVENT_SERVANT,

    EVENT_BOLT,
    EVENT_FIREBOMB,
    EVENT_BLAST_WAVE,
    EVENT_BLADES_OF_ICE,
    EVENT_COLDFLAME,
    EVENT_HAMMER
};

// ----- numbers to calibrate: normal, heroic and Mythic -----
constexpr std::array<Milliseconds, 2> OBEDIENCE_HOLDS   = { 4s, 6s };
constexpr Milliseconds OBEDIENCE_HOLDS_BOTS             = 2s;
constexpr std::array<uint32, 2> OBEDIENCE_BLOWS         = { 100000, 150000 };   // so much damage breaks it as well
constexpr Milliseconds OBEDIENCE_LONGEST                = 10s;                  // something has gone wrong
constexpr Milliseconds OBEDIENCE_FIRST                  = 12s;                  // after a pair has come
constexpr Milliseconds SERVANT_FIRST                    = 25s;
constexpr Milliseconds SERVANT_HOLDS                    = 6s;
constexpr Milliseconds SERVANT_HOLDS_BOTS               = 3s;
constexpr Milliseconds PAIR_NEXT                        = 6s;                   // after the last pair is dead

constexpr float WELCOME_RANGE                           = 35.0f;
constexpr float SEEN_RANGE                              = 60.0f;    // the group has reached her hall
constexpr float HANDMAIDEN_RANGE                        = 30.0f;
constexpr uint32 HANDMAIDEN_PATIENCE                    = 90;       // seconds; then she begins without their death
constexpr float HALL_RANGE                              = 80.0f;    // who is further away has left the fight
constexpr uint32 EMPTY_HALL                             = 3;        // seconds
constexpr uint32 PAUSE_AFTER_WIPE                       = 10;

constexpr float FIREBOMB_RADIUS                         = 5.0f;
constexpr float FIREBOMB_SPEED                          = 15.0f;
constexpr Milliseconds FIREBOMB_CAST                    = 2s;
constexpr float COLDFLAME_RADIUS                        = 3.0f;
constexpr float COLDFLAME_STEP                          = 2.5f;
constexpr uint32 COLDFLAME_COUNT                        = 12;
constexpr uint32 COLDFLAME_SECONDS                      = 3;
constexpr float HAMMER_RADIUS                           = 5.0f;     // as wide as the mark on the ground
constexpr float HAMMER_HEIGHT                           = 25.0f;
constexpr Milliseconds HAMMER_FALLS                     = 5s;

struct Magus
{
    uint32 entry;
    Position pos;
};

// They stand behind her throne. Always two of them come, and never two of the same kind.
constexpr std::size_t MAGUS_COUNT = 6;
constexpr std::size_t PAIR = 2;

std::array<Magus, MAGUS_COUNT> const magi =
{{
    { NPC_MAGUS_FIRE,       { 3453.03f, -5282.74f, 230.03f, 1.45f } },
    { NPC_MAGUS_FROST,      { 3443.54f, -5280.37f, 230.03f, 1.45f } },
    { NPC_MAGUS_ARCANE,     { 3461.14f, -5283.17f, 230.03f, 1.45f } },
    { NPC_MAGUS_FIRE,       { 3435.59f, -5278.35f, 230.03f, 1.45f } },
    { NPC_MAGUS_FROST,      { 3469.73f, -5282.43f, 230.03f, 1.45f } },
    { NPC_MAGUS_ARCANE,     { 3428.43f, -5274.59f, 230.03f, 1.45f } }
}};
}

// 54853 - Queen Azshara. Nobody can fight her, so she is never in combat: what she does she does by the clock.
struct boss_queen_azshara : public NullCreatureAI
{
    boss_queen_azshara(Creature* creature) : NullCreatureAI(creature), _instance(creature->GetInstanceScript()),
        summons(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetIsCombatDisallowed(true);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        if (_instance->IsBossDone(DATA_AZSHARA))
        {
            _state = State::Gone;
            me->SetPhaseMask(PHASE_HIDDEN, true);
        }
    }

    void JustSummoned(Creature* summon) override { summons.Summon(summon); }
    void SummonedCreatureDespawn(Creature* summon) override { summons.Despawn(summon); }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_HAND_OF_THE_QUEEN)
            FreeServant();
        else
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, summon);
    }

    // Blows do not hurt her, but they disturb her
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_speaks)
            _blows += damage;
        damage = 0;
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (_speaks && spell->Id == GetDifficultySpell(me, SPELL_TOTAL_OBEDIENCE))
            _obeyed = true;
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        _sinceTick += diff;
        if (_sinceTick >= IN_MILLISECONDS)
        {
            _sinceTick = 0;
            Tick();
        }

        if (_state != State::Fights)
            return;

        events.Update(diff);
        if (_speaks)
        {
            ListenToHer(diff);
            return;
        }

        if (uint32 const eventId = events.ExecuteEvent())
            HandleEvent(eventId);
    }

private:
    enum class State : uint8
    {
        Waits,
        Fights,
        Pauses,         // after a wipe
        Gone
    };

    [[nodiscard]] bool IsHeroic() const { return me->GetMap()->IsHeroic(); }

    // Once a second
    void Tick()
    {
        switch (_state)
        {
            case State::Waits:
                WaitForGroup();
                break;
            case State::Fights:
                WatchFight();
                break;
            case State::Pauses:
                if (++_patience >= PAUSE_AFTER_WIPE)
                {
                    _patience = 0;
                    _state = State::Waits;
                }
                break;
            default:
                break;
        }
    }

    // ----- before the fight -----
    // false: one of them could not come, and without all six there is no fight to win
    bool CallMagi()
    {
        bool complete = true;
        for (std::size_t i = 0; i < magi.size(); ++i)
        {
            Creature const* magus = ObjectAccessor::GetCreature(*me, _magusGUIDs[i]);
            if (magus && magus->IsAlive())
                continue;

            _magusGUIDs[i].Clear();
            if (Creature* called = me->SummonCreature(magi[i].entry, magi[i].pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                20 * IN_MILLISECONDS))
                _magusGUIDs[i] = called->GetGUID();
            else
                complete = false;
        }
        return complete;
    }

    void WaitForGroup()
    {
        if (!CallMagi() || !_instance->CheckRequiredBosses(DATA_AZSHARA))
            return;

        // From now on the way after a wipe leads here
        if (CheckGroup(me->GetMap(), *me, SEEN_RANGE).close)
            _instance->SetData(DATA_STEPS, STEP_QUEEN_REACHED);

        if (!CheckGroup(me->GetMap(), *me, WELCOME_RANGE).close)
        {
            _patience = 0;
            return;
        }

        // First those who comb her hair
        bool guarded = false;
        for (Creature* handmaiden : GetTrash(me, HANDMAIDEN_RANGE))
        {
            guarded = true;
            SetOnNearestPlayer(handmaiden, SEEN_RANGE);
        }

        if (!guarded || ++_patience >= HANDMAIDEN_PATIENCE)
            Begin();
    }

    void Begin()
    {
        _state = State::Fights;
        _patience = 0;
        _called = 0;
        _callComes = true;
        _empty = 0;

        // She is never in combat, so nothing else keeps her clock running when all have gone back to the entrance
        me->setActive(true);
        _instance->SetBossState(DATA_AZSHARA, IN_PROGRESS);
        Talk(SAY_AGGRO);
        events.Reset();
        bool const brief = IsGroupOfBots(me->GetMap()) || IsKeystoneRunning(me->GetMap());
        events.ScheduleEvent(EVENT_CALL_PAIR, brief ? 4s : 11s);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_SERVANT, SERVANT_FIRST);
    }

    // ----- the fight -----
    void WatchFight()
    {
        if (!CheckGroup(me->GetMap(), *me, HALL_RANGE).close)
        {
            if (++_empty >= EMPTY_HALL)
                Fail();
            return;
        }

        _empty = 0;
        uint32 living = 0;
        for (std::size_t i = 0; i < _called; ++i)
        {
            Creature* magus = ObjectAccessor::GetCreature(*me, _magusGUIDs[i]);
            if (!magus || !magus->IsAlive())
                continue;

            // One who has lost his enemy or gone home looks for the next one
            ++living;
            SetOnNearestPlayer(magus, HALL_RANGE);
        }

        if (living || _callComes)
            return;

        if (_called >= MAGUS_COUNT)
        {
            End();
            return;
        }

        _callComes = true;
        StopSpeaking();
        events.CancelEvent(EVENT_TOTAL_OBEDIENCE);
        events.RescheduleEvent(EVENT_CALL_PAIR, PAIR_NEXT);
    }

    void HandleEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_CALL_PAIR:
                CallPair();
                break;
            case EVENT_TOTAL_OBEDIENCE:
                _speaks = true;
                _obeyed = false;
                _blows = 0;
                _speakTime = 0;
                Talk(SAY_SERVE);
                me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                DoCastSelf(SPELL_TOTAL_OBEDIENCE);
                events.Repeat(28s, 34s);
                break;
            case EVENT_SERVANT:
                TakeServant();
                events.Repeat(26s, 32s);
                break;
            default:
                break;
        }
    }

    void CallPair()
    {
        Talk(uint8(SAY_CALL + _called / PAIR));
        _callComes = false;
        for (std::size_t i = _called; i < _called + PAIR && i < MAGUS_COUNT; ++i)
            if (Creature* magus = ObjectAccessor::GetCreature(*me, _magusGUIDs[i]))
            {
                if (magus->IsAIEnabled)
                    magus->AI()->DoAction(ACTION_ENGAGE);
                _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, magus, 1);
            }

        _called += PAIR;
        events.RescheduleEvent(EVENT_TOTAL_OBEDIENCE, OBEDIENCE_FIRST);
    }

    // ----- Total Obedience -----
    void ListenToHer(uint32 diff)
    {
        _speakTime += diff;
        if (_obeyed)
        {
            StopSpeaking();
            Milliseconds const time = IsGroupOfBots(me->GetMap()) ? OBEDIENCE_HOLDS_BOTS :
                OBEDIENCE_HOLDS[IsHeroic() ? 1 : 0];
            for (Player* player : GetPlayers(me, HALL_RANGE))
                GiveAura(me, player, SPELL_TOTAL_OBEDIENCE_HOLD, time);
            return;
        }

        if (_blows < OBEDIENCE_BLOWS[IsHeroic() ? 1 : 0] && me->IsNonMeleeSpellCast(false) &&
            _speakTime < uint32(OBEDIENCE_LONGEST.count()))
            return;

        // Somebody has shut her mouth
        StopSpeaking();
        Talk(SAY_STRUCK);
    }

    void StopSpeaking()
    {
        _speaks = false;
        _obeyed = false;
        me->InterruptNonMeleeSpells(false);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    }

    // ----- Servant of the Queen: one of them hangs on her strings until somebody cuts them -----
    void TakeServant()
    {
        FreeServant();

        // Not the one whom a magus strikes
        std::vector<Player*> free = GetPlayers(me, HALL_RANGE, [this](Player const* player)
        {
            for (std::size_t i = 0; i < _called; ++i)
                if (Creature const* magus = ObjectAccessor::GetCreature(*me, _magusGUIDs[i]))
                    if (magus->GetVictim() == player)
                        return false;
            return true;
        });
        if (free.empty() || !_called || _callComes)
            return;

        Player* servant = free[urand(0, uint32(free.size()) - 1)];
        Milliseconds const time = IsGroupOfBots(me->GetMap()) ? SERVANT_HOLDS_BOTS : SERVANT_HOLDS;
        Talk(SAY_PUPPET, servant);
        GiveAura(me, servant, SPELL_SERVANT_OF_THE_QUEEN, time);
        _servantGUID = servant->GetGUID();
        me->SummonCreature(NPC_HAND_OF_THE_QUEEN, *servant, TEMPSUMMON_TIMED_DESPAWN, uint32(time.count()));
    }

    void FreeServant()
    {
        if (Player* servant = ObjectAccessor::GetPlayer(*me, _servantGUID))
            RemoveDifficultyAura(servant, SPELL_SERVANT_OF_THE_QUEEN);
        _servantGUID.Clear();
    }

    // ----- the end, one way or the other -----
    void Clear()
    {
        events.Reset();
        StopSpeaking();
        FreeServant();
        RemoveAuraFromPlayers(me, SPELL_TOTAL_OBEDIENCE_HOLD);
        for (ObjectGuid const& guid : _magusGUIDs)
            if (Creature* magus = ObjectAccessor::GetCreature(*me, guid))
                _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, magus);
    }

    void Fail()
    {
        Clear();
        Talk(SAY_WIPE);
        summons.DespawnAll();
        for (ObjectGuid& guid : _magusGUIDs)
            guid.Clear();
        _called = 0;
        _patience = 0;
        _state = State::Pauses;
        _instance->SetBossState(DATA_AZSHARA, NOT_STARTED);
    }

    // She is beaten, not dead: the encounter counts, the cache opens, and only then she speaks
    void End()
    {
        Clear();
        _state = State::Gone;
        _instance->SetBossState(DATA_AZSHARA, DONE);
        me->GetMap()->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, BOSS_QUEEN_AZSHARA, me);

        // Nobody kills her, so the counters of slain bosses hear it from here
        std::vector<Player*> const victors = GetPlayers(me, MAX_VISIBILITY_DISTANCE);
        if (!victors.empty())
            sScriptMgr->OnPlayerCreatureKill(victors.front(), me);
        GiveCredit(me->GetMap(), BOSS_QUEEN_AZSHARA);

        SayLater(scheduler, _instance, 1s, DATA_AZSHARA, SAY_ENOUGH);
        SayLater(scheduler, _instance, 5s, DATA_AZSHARA, SAY_RIDERS);
        SayLater(scheduler, _instance, 8s, DATA_AZSHARA, SAY_NOBLE_VAROTHEN);
        scheduler.Schedule(15s, [this](TaskContext /*context*/)
        {
            me->SetPhaseMask(PHASE_HIDDEN, true);
        });
    }

    InstanceScript* const _instance;
    SummonList summons;
    State _state = State::Waits;
    std::array<ObjectGuid, MAGUS_COUNT> _magusGUIDs;
    ObjectGuid _servantGUID;
    std::size_t _called = 0;        // so many magi have been called
    uint32 _sinceTick = 0;
    uint32 _patience = 0;
    uint32 _empty = 0;
    uint32 _blows = 0;
    uint32 _speakTime = 0;
    bool _callComes = false;        // the next pair will be called in a moment
    bool _speaks = false;
    bool _obeyed = false;
};

// 54882, 54883, 54884 - Enchanted Magus of fire, frost and arcane power
struct npc_woe_enchanted_magus : public ScriptedAI
{
    explicit npc_woe_enchanted_magus(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        // They wait until the queen calls them
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetImmuneToAll(true);
        me->SetReactState(REACT_PASSIVE);
        me->CastSpell(me, GetWaitingLook(), true);
        ScriptedAI::InitializeAI();
    }

    void Reset() override
    {
        events.Reset();
        scheduler.CancelAll();
        _ground.Clear();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_ENGAGE || !me->IsAlive())
            return;

        RemoveDifficultyAura(me, GetWaitingLook());
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
        Talk(SAY_MAGUS_COMES + urand(0, 2));
        SetOnNearestPlayer(me, 100.0f);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        scheduler.CancelAll();
        events.ScheduleEvent(EVENT_BOLT, 2s);
        switch (me->GetEntry())
        {
            case NPC_MAGUS_FIRE:
                events.ScheduleEvent(EVENT_FIREBOMB, 7s, 9s);
                events.ScheduleEvent(EVENT_BLAST_WAVE, 13s, 16s);
                break;
            case NPC_MAGUS_FROST:
                events.ScheduleEvent(EVENT_BLADES_OF_ICE, 7s, 9s);
                events.ScheduleEvent(EVENT_COLDFLAME, 12s, 15s);
                break;
            default:
                events.ScheduleEvent(EVENT_HAMMER, 7s, 9s);
                break;
        }

        scheduler.Schedule(1s, [this](TaskContext context)
        {
            _ground.Hurt(me, SPELL_COLDFLAME, COLDFLAME_RADIUS);
            if (me->IsEngaged())
                context.Repeat();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        scheduler.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            HandleEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    [[nodiscard]] uint32 GetWaitingLook() const
    {
        return me->GetEntry() == NPC_MAGUS_FIRE ? SPELL_WAITING_FIRE :
            me->GetEntry() == NPC_MAGUS_FROST ? SPELL_WAITING_FROST : SPELL_WAITING_ARCANE;
    }

    [[nodiscard]] uint32 GetBolt() const
    {
        return me->GetEntry() == NPC_MAGUS_FIRE ? SPELL_FIREBALL :
            me->GetEntry() == NPC_MAGUS_FROST ? SPELL_ICE_FLING : SPELL_ARCANE_SHOCK;
    }

    void HandleEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_BOLT:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                    DoCast(target, GetBolt());
                events.Repeat(5s, 7s);
                break;
            case EVENT_FIREBOMB:
                ThrowBomb();
                events.Repeat(15s, 18s);
                break;
            case EVENT_BLAST_WAVE:
                if (me->GetVictim() && me->IsWithinMeleeRange(me->GetVictim()))
                    DoCastSelf(SPELL_BLAST_WAVE);
                events.Repeat(15s, 18s);
                break;
            case EVENT_BLADES_OF_ICE:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true, false))
                    DoCast(target, SPELL_BLADES_OF_ICE);
                events.Repeat(14s, 17s);
                break;
            case EVENT_COLDFLAME:
                SendColdflame();
                events.Repeat(18s, 21s);
                break;
            case EVENT_HAMMER:
                CallHammer();
                events.Repeat(16s, 19s);
                break;
            default:
                break;
        }
    }

    void ThrowBomb()
    {
        Player const* target = SelectRandomPlayer(me, 60.0f);
        if (!target)
            return;

        Position const place = target->GetPosition();
        Milliseconds const time = FIREBOMB_CAST +
            Milliseconds(uint32(me->GetExactDist(place) / FIREBOMB_SPEED * float(IN_MILLISECONDS)));
        if (Creature* mark = CallDummy(me, place, time))
            mark->CastSpell(mark, SPELL_GROUND_MARK, true);
        me->CastSpell(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(), SPELL_FIREBOMB_THROW, false);
        HitLater(time, place, SPELL_FIREBOMB, FIREBOMB_RADIUS);
    }

    void HitLater(Milliseconds time, Position const& place, uint32 spellId, float radius)
    {
        scheduler.Schedule(time, [this, place, spellId, radius](TaskContext /*context*/)
        {
            HitPlayers(me, spellId, [&place, radius](Player const* player)
            {
                return IsOnSpot(*player, place, radius);
            });
        });
    }

    // Flames of frost that run from him at somebody and beyond
    void SendColdflame()
    {
        Player const* target = SelectRandomPlayer(me, 60.0f);
        if (!target)
            return;

        DoCastSelf(SPELL_COLDFLAME_CAST);
        Position const from = me->GetPosition();
        float const angle = me->GetAngle(target);
        scheduler.Schedule(1500ms, [this, from, angle, step = 0u](TaskContext context) mutable
        {
            Position const place = GetGroundPoint(me, from, angle, COLDFLAME_STEP * float(++step));
            _ground.Add(place, COLDFLAME_SECONDS);
            if (Creature* flame = me->SummonCreature(NPC_COLDFLAME, place, TEMPSUMMON_TIMED_DESPAWN,
                COLDFLAME_SECONDS * IN_MILLISECONDS))
                flame->CastSpell(flame, SPELL_COLDFLAME_LOOK, true);
            if (step < COLDFLAME_COUNT)
                context.Repeat(500ms);
        });
    }

    // It hangs over the place of somebody and sinks: there is time to go
    void CallHammer()
    {
        Player const* target = SelectRandomPlayer(me, 60.0f);
        if (!target)
            return;

        DoCastSelf(SPELL_HAMMER_CAST);
        Position const place = target->GetPosition();
        if (Creature* mark = CallDummy(me, place, HAMMER_FALLS))
            mark->CastSpell(mark, SPELL_GROUND_MARK, true);
        Position above = place;
        above.m_positionZ += HAMMER_HEIGHT;
        if (Creature* hammer = me->SummonCreature(NPC_HAMMER_OF_DIVINITY, above, TEMPSUMMON_TIMED_DESPAWN,
            uint32(HAMMER_FALLS.count()) + 500))
        {
            hammer->SetCanFly(true);
            hammer->SetDisableGravity(true);
            hammer->CastSpell(hammer, SPELL_HAMMER_LOOK, true);
            hammer->GetMotionMaster()->MovePoint(1, place, FORCED_MOVEMENT_RUN,
                HAMMER_HEIGHT * float(IN_MILLISECONDS) / float(HAMMER_FALLS.count()), false);
            scheduler.Schedule(HAMMER_FALLS, [this, guid = hammer->GetGUID()](TaskContext /*context*/)
            {
                if (Creature* fallen = ObjectAccessor::GetCreature(*me, guid))
                    fallen->CastSpell(fallen, SPELL_HAMMER_BURST, true);
            });
        }
        HitLater(HAMMER_FALLS, place, SPELL_ARCANE_BOMB, HAMMER_RADIUS);
    }

    HarmfulGround _ground;
};

// 54728 - Hand of the Queen: it holds the strings; whoever destroys it frees the servant
struct npc_woe_hand_of_the_queen : public NullCreatureAI
{
    explicit npc_woe_hand_of_the_queen(Creature* creature) : NullCreatureAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->CastSpell(me, SPELL_PUPPET_CROSS, true);
    }
};
}

void AddSC_boss_queen_azshara()
{
    using namespace WellOfEternity;
    RegisterWellOfEternityCreatureAI(boss_queen_azshara);
    RegisterWellOfEternityCreatureAI(npc_woe_enchanted_magus);
    RegisterWellOfEternityCreatureAI(npc_woe_hand_of_the_queen);
}
