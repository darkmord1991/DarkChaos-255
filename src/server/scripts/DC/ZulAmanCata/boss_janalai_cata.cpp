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

// Jan'alai, the dragonhawk: fire breath, a floor full of bombs, and servants who hatch his eggs.
// The course of the fight comes from TrinityCore's master and CataTC branches (GPL version 2 or later), written anew
// here.

#include "CreatureScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "zulaman_cata.h"

namespace ZulAmanCata::Janalai
{
enum Texts
{
    SAY_INTRO           = 0,
    SAY_AGGRO           = 1,
    EMOTE_FRENZY        = 2,
    SAY_FIRE_BOMBS      = 3,
    SAY_ALL_EGGS        = 4,
    SAY_HATCHERS        = 5,
    SAY_SLAY            = 6,
    SAY_DEATH           = 7
};

enum Events
{
    // Jan'alai
    EVENT_FLAME_BREATH  = 1,
    EVENT_HATCHERS,
    EVENT_FIRE_BOMBS,
    EVENT_FETCH_PLAYERS,
    EVENT_THROW_BOMBS,
    EVENT_FIGHT_AGAIN,
    EVENT_BLAST,
    EVENT_ALL_EGGS,
    EVENT_FRENZY,
    EVENT_BERSERK,

    // Hatchers and hatchlings
    EVENT_NEXT_POINT,
    EVENT_HATCH,
    EVENT_FLAME_BUFFET
};

// The middle of the terrace, where he throws the bombs from
Position const center = { -34.6677f, 1149.56f, 19.1438f, 3.1416f };

// Inside of the four walls of fire
constexpr float BOMB_MIN_X = -50.0f;
constexpr float BOMB_MAX_X = -14.0f;
constexpr float BOMB_MIN_Y = 1126.0f;
constexpr float BOMB_MAX_Y = 1174.0f;

// A bomb reaches three yards. In normal mode no two of them can strike the same place, so that somebody who does not run
// loses much, but not everything. In heroic mode they lie closer together.
constexpr uint32 BOMBS_NORMAL = 24;
constexpr uint32 BOMBS_HEROIC = 36;
constexpr float  BOMB_GAP_NORMAL = 8.0f;
constexpr float  BOMB_GAP_HEROIC = 5.5f;

constexpr float  FETCH_DISTANCE = 25.0f;
constexpr float  EGG_RANGE = 100.0f;
constexpr float  EGG_SIDE_RANGE = 35.0f;

// When all eggs open at 35 %, a group of normal difficulty gets no more than this many at once
constexpr uint32 ALL_EGGS_NORMAL = 18;

// Up the stairs, onto the terrace and to the eggs of his own side
Position const hatcherWayRight[] =
{
    { -86.57f, 1132.85f, 6.0f, 1.29f }, { -73.94f, 1146.0f, 6.0f }, { -55.0589f, 1147.5952f, 18.7052f },
    { -34.4389f, 1104.4828f, 18.7115f }
};

Position const hatcherWayLeft[] =
{
    { -87.46f, 1170.09f, 6.0f, 4.97f }, { -74.41f, 1154.75f, 6.0f }, { -55.0473f, 1153.5929f, 18.7052f },
    { -34.7678f, 1192.8434f, 18.7114f }
};

struct boss_janalai_za826 : public ZaBossAI
{
    boss_janalai_za826(Creature* creature) : ZaBossAI(creature, DATA_ZA_JANALAI, SAY_SLAY, SAY_DEATH) { }

    void Reset() override
    {
        ZaBossAI::Reset();
        me->RemoveAurasDueToSpell(SPELL_ZA_FIRE_BOMB_CHANNEL);
        me->SetReactState(REACT_AGGRESSIVE);
        _frenzied = false;
        _allEggs = false;

        std::list<Creature*> eggs;
        me->GetCreatureListWithEntryInGrid(eggs, NPC_ZA_DRAGONHAWK_EGG, EGG_RANGE);
        for (Creature* egg : eggs)
            if (!egg->IsAlive())
                egg->Respawn(true);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_greeted && who->IsPlayer() && !me->IsEngaged() && me->IsWithinDistInMap(who, 60.0f))
        {
            _greeted = true;
            Talk(SAY_INTRO);
        }

        ZaBossAI::MoveInLineOfSight(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_AGGRO);
        events.ScheduleEvent(EVENT_FLAME_BREATH, 7s);
        events.ScheduleEvent(EVENT_HATCHERS, 12s);
        events.ScheduleEvent(EVENT_FIRE_BOMBS, 55s);
        events.ScheduleEvent(EVENT_FRENZY, 5min);
        events.ScheduleEvent(EVENT_BERSERK, 10min);

        ScheduleHealthCheckEvent(35, [this]
        {
            HatchTheRest();
        });
        ScheduleHealthCheckEvent(20, [this]
        {
            events.RescheduleEvent(EVENT_FRENZY, 1ms);
        });
    }

    // A hatcher has finished his work: the id is the number of eggs he opens
    void SetGUID(ObjectGuid const& guid, int32 count) override
    {
        if (Creature* hatcher = ObjectAccessor::GetCreature(*me, guid))
            OpenEggs(hatcher, EGG_SIDE_RANGE, uint32(count));
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FLAME_BREATH:
                if (Unit* target = SelectNonTank(50.0f))
                {
                    me->SetFacingToObject(target);
                    DoCast(target, SPELL_ZA_FLAME_BREATH);
                }
                events.Repeat(8s);
                break;
            case EVENT_HATCHERS:
                CallHatchers();
                break;
            case EVENT_FIRE_BOMBS:
                Talk(SAY_FIRE_BOMBS);
                me->AttackStop();
                me->SetReactState(REACT_PASSIVE);
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveIdle();
                me->NearTeleportTo(center.GetPositionX(), center.GetPositionY(), center.GetPositionZ(),
                    center.GetOrientation());
                events.ScheduleEvent(EVENT_FETCH_PLAYERS, 1s);
                events.ScheduleEvent(EVENT_THROW_BOMBS, 2500ms);
                events.RescheduleEvent(EVENT_FLAME_BREATH, 16s);
                events.Repeat(30s);
                break;
            case EVENT_FETCH_PLAYERS:
                FetchPlayers();
                break;
            case EVENT_THROW_BOMBS:
                DoCastSelf(SPELL_ZA_FIRE_BOMB_CHANNEL, true);
                LightFireWalls();
                ThrowBombs();
                events.ScheduleEvent(EVENT_FIGHT_AGAIN, 5s);
                events.ScheduleEvent(EVENT_BLAST, 10s);
                break;
            case EVENT_FIGHT_AGAIN:
                me->RemoveAurasDueToSpell(SPELL_ZA_FIRE_BOMB_CHANNEL);
                me->SetReactState(REACT_AGGRESSIVE);
                break;
            case EVENT_BLAST:
                summons.DoAction(ACTION_ZA_BLAST);
                break;
            case EVENT_ALL_EGGS:
                OpenEggs(me, EGG_RANGE, IsHeroic() ? 0 : ALL_EGGS_NORMAL);
                break;
            case EVENT_FRENZY:
                if (!_frenzied)
                {
                    _frenzied = true;
                    Talk(EMOTE_FRENZY);
                    DoCastSelf(SPELL_ZA_FRENZY, true);
                }
                break;
            case EVENT_BERSERK:
                DoCastSelf(SPELL_ZA_BERSERK, true);
                break;
            default:
                break;
        }
    }

private:
    // ----- eggs -----
    void CallHatchers()
    {
        if (_allEggs || !HasEggs(me, EGG_RANGE))
            return;

        // Never more than one pair
        if (summons.HasEntry(NPC_ZA_HATCHER_RIGHT) || summons.HasEntry(NPC_ZA_HATCHER_LEFT))
        {
            events.ScheduleEvent(EVENT_HATCHERS, 30s);
            return;
        }

        Talk(SAY_HATCHERS);
        me->SummonCreature(NPC_ZA_HATCHER_RIGHT, hatcherWayRight[0], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 4000);
        me->SummonCreature(NPC_ZA_HATCHER_LEFT, hatcherWayLeft[0], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 4000);
        events.ScheduleEvent(EVENT_HATCHERS, 60s);
    }

    void HatchTheRest()
    {
        if (_allEggs)
            return;

        _allEggs = true;
        events.CancelEvent(EVENT_HATCHERS);
        if (!HasEggs(me, EGG_RANGE))
            return;

        Talk(SAY_ALL_EGGS);
        DoCastSelf(SPELL_ZA_HATCH_ALL_EGGS);
        events.ScheduleEvent(EVENT_ALL_EGGS, 2s);
    }

    static bool HasEggs(WorldObject const* around, float range)
    {
        return around->FindNearestCreature(NPC_ZA_DRAGONHAWK_EGG, range, true) != nullptr;
    }

    // Opens the nearest eggs; 0 means all of them. When he opens all at once, the ones above the limit break empty.
    void OpenEggs(Creature* around, float range, uint32 limit)
    {
        std::list<Creature*> eggs;
        around->GetCreatureListWithEntryInGrid(eggs, NPC_ZA_DRAGONHAWK_EGG, range);
        eggs.remove_if([](Creature const* egg) { return !egg->IsAlive(); });
        eggs.sort([around](Creature const* left, Creature const* right)
        {
            return around->GetExactDistSq(left) < around->GetExactDistSq(right);
        });

        uint32 opened = 0;
        for (Creature* egg : eggs)
        {
            if (limit && opened >= limit)
            {
                if (around != me)
                    break;

                egg->KillSelf();
                continue;
            }

            ++opened;
            Position const pos = egg->GetPosition();
            egg->KillSelf();
            if (Creature* hatchling = me->SummonCreature(NPC_ZA_HATCHLING, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 4000))
                hatchling->AI()->DoZoneInCombat();
        }
    }

    // ----- bombs -----
    // Whoever stands outside of the walls of fire is brought to him
    void FetchPlayers()
    {
        me->GetMap()->DoForAllPlayers([this](Player* player)
        {
            if (player->IsAlive() && !player->IsGameMaster() && player->IsInCombat() &&
                player->GetExactDist2d(me) > FETCH_DISTANCE)
                me->CastSpell(player, SPELL_ZA_SUMMON_PLAYER, true);
        });
    }

    void LightFireWalls()
    {
        std::list<Creature*> triggers;
        me->GetCreatureListWithEntryInGrid(triggers, NPC_ZA_FIRE_WALL_TRIGGER, 40.0f);
        for (Creature* trigger : triggers)
            if (trigger->GetExactDist2d(center) > 10.0f)
                trigger->CastSpell(trigger, SPELL_ZA_FIRE_WALL, true);
    }

    void ThrowBombs()
    {
        uint32 const wanted = DUNGEON_MODE(BOMBS_NORMAL, BOMBS_HEROIC);
        float const gap = DUNGEON_MODE(BOMB_GAP_NORMAL, BOMB_GAP_HEROIC);

        std::vector<Position> places;
        for (uint32 attempt = 0; attempt < 400 && places.size() < wanted; ++attempt)
        {
            Position pos(frand(BOMB_MIN_X, BOMB_MAX_X), frand(BOMB_MIN_Y, BOMB_MAX_Y), 18.8f);
            bool const free = std::all_of(places.begin(), places.end(), [&pos, gap](Position const& other)
            {
                return pos.GetExactDist2d(other) >= gap;
            });
            if (free)
                places.push_back(pos);
        }

        for (Position const& pos : places)
            if (Creature* bomb = me->SummonCreature(NPC_ZA_FIRE_BOMB, pos, TEMPSUMMON_TIMED_DESPAWN, 16000))
                me->CastSpell(bomb, SPELL_ZA_FIRE_BOMB_THROW, true);
    }

    bool _frenzied = false;
    bool _allEggs = false;
    bool _greeted = false;
};

// 7423920 - Fire Bomb
struct npc_janalai_fire_bomb_za826 : public NullCreatureAI
{
    npc_janalai_fire_bomb_za826(Creature* creature) : NullCreatureAI(creature) { }

    void SpellHit(Unit* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_ZA_FIRE_BOMB_THROW)
            DoCastSelf(SPELL_ZA_FIRE_BOMB_DUMMY, true);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_ZA_BLAST)
            return;

        DoCastSelf(SPELL_ZA_FIRE_BOMB_DAMAGE, true);
        me->RemoveAurasDueToSpell(SPELL_ZA_FIRE_BOMB_DUMMY);
        me->DespawnOrUnsummon(3s);
    }
};

// 7423818, 7424504 - Amani'shi Hatcher: he runs to the eggs and opens more of them each time
struct npc_janalai_hatcher_za826 : public ScriptedAI
{
    npc_janalai_hatcher_za826(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoZoneInCombat();
        me->SetWalk(false);
        events.ScheduleEvent(EVENT_NEXT_POINT, 500ms);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != _step)
            return;

        ++_step;
        events.RescheduleEvent(EVENT_NEXT_POINT, _step == LAST_STEP ? 1500ms : 1ms);
    }

    void OnSpellCast(SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_ZA_HATCH_EGGS)
            return;

        ++_casts;
        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* janalai = instance->GetCreature(DATA_ZA_JANALAI))
                janalai->AI()->SetGUID(me->GetGUID(), int32(std::min<uint32>(_casts, MAX_EGGS)));
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_NEXT_POINT:
                    GoOn();
                    break;
                case EVENT_HATCH:
                    if (!me->FindNearestCreature(NPC_ZA_DRAGONHAWK_EGG, EGG_SIDE_RANGE, true))
                    {
                        TryOtherSide();
                        break;
                    }

                    DoCastSelf(SPELL_ZA_HATCH_EGGS);
                    events.Repeat(5s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    static constexpr uint32 LAST_STEP = 3;
    static constexpr uint32 MAX_EGGS = 3;

    [[nodiscard]] bool IsRight() const { return me->GetEntry() == NPC_ZA_HATCHER_RIGHT; }

    void GoOn()
    {
        if (_step > LAST_STEP)
        {
            events.ScheduleEvent(EVENT_HATCH, 1ms);
            return;
        }

        Position const (&way)[4] = IsRight() ? hatcherWayRight : hatcherWayLeft;
        Position target = way[_step];

        // Nothing left on his side: both of them work on the other one
        if (_step == LAST_STEP)
        {
            Position const& other = (IsRight() ? hatcherWayLeft : hatcherWayRight)[LAST_STEP];
            if (CountEggs(target) == 0 && CountEggs(other) > 0)
                target = other;
        }

        me->GetMotionMaster()->MovePoint(_step, target, FORCED_MOVEMENT_RUN);
    }

    void TryOtherSide()
    {
        for (Position const& side : { hatcherWayRight[LAST_STEP], hatcherWayLeft[LAST_STEP] })
        {
            if (CountEggs(side) == 0)
                continue;

            _step = LAST_STEP;
            me->GetMotionMaster()->MovePoint(_step, side, FORCED_MOVEMENT_RUN);
            return;
        }

        // Nothing left to do for him
        me->DespawnOrUnsummon(2s);
    }

    [[nodiscard]] uint32 CountEggs(Position const& side) const
    {
        std::list<Creature*> eggs;
        me->GetCreatureListWithEntryInGrid(eggs, NPC_ZA_DRAGONHAWK_EGG, 150.0f);
        return uint32(std::count_if(eggs.begin(), eggs.end(), [&side](Creature const* egg)
        {
            return egg->IsAlive() && egg->GetExactDist2d(side) < EGG_SIDE_RANGE;
        }));
    }

    uint32 _step = 1;
    uint32 _casts = 0;
};

// 7423598 - Amani Dragonhawk Hatchling
struct npc_janalai_hatchling_za826 : public ScriptedAI
{
    npc_janalai_hatchling_za826(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_FLAME_BUFFET, 5s, 8s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (events.ExecuteEvent() == EVENT_FLAME_BUFFET)
        {
            DoCastVictim(SPELL_ZA_FLAME_BUFFET);
            events.ScheduleEvent(EVENT_FLAME_BUFFET, 6s, 8s);
        }

        DoMeleeAttackIfReady();
    }
};

// 483140, 97855 - Flame Breath: a line of burning ground in front of him
class spell_janalai_flame_breath_za826 : public AuraScript
{
    PrepareAuraScript(spell_janalai_flame_breath_za826);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ZA_FLAME_BREATH_GROUND });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        _start = GetTarget()->GetPosition();
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        uint32 const tick = aurEff->GetTickNumber();
        if (!tick || tick > FIRES)
            return;

        float const distance = 4.0f * tick;
        float const x = _start.GetPositionX() + std::cos(_start.GetOrientation()) * distance;
        float const y = _start.GetPositionY() + std::sin(_start.GetOrientation()) * distance;
        float z = _start.GetPositionZ();
        GetTarget()->UpdateGroundPositionZ(x, y, z);
        GetTarget()->CastSpell(x, y, z, SPELL_ZA_FLAME_BREATH_GROUND, true);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_janalai_flame_breath_za826::HandleApply, EFFECT_1,
            SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_janalai_flame_breath_za826::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_DUMMY);
    }

private:
    static constexpr uint32 FIRES = 9;
    Position _start;
};
}

void AddSC_boss_janalai_za826()
{
    using namespace ZulAmanCata;
    using namespace ZulAmanCata::Janalai;

    RegisterZulAmanCataCreatureAI(boss_janalai_za826);
    RegisterZulAmanCataCreatureAI(npc_janalai_fire_bomb_za826);
    RegisterZulAmanCataCreatureAI(npc_janalai_hatcher_za826);
    RegisterZulAmanCataCreatureAI(npc_janalai_hatchling_za826);
    RegisterSpellScript(spell_janalai_flame_breath_za826);
}
