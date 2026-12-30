/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// The trash in Alysrazor's arena, and the scene in which Majordomo Staghelm frees her. The arena trash is ported from
// CataTC 4.3.4 (Kalimdor/Firelands/boss_alysrazor.cpp), the scene from ArgusCore (same path).
// Two sides, north and south: Harbingers channel on a sleeping Blazing Monstrosity; awake it spits a Molten Barrage
// that crawls after the next player, while the Egg Pile hatches Smouldering Hatchlings. Two players can ride the
// monstrosities and strike the barrage out of its way with the four spells of their bar. AC deltas:
//   * After a wipe only the side that evaded comes back, not both.
//   * The barrage looks for the next player itself, once per second (CataTC: threat through 100462, which is not used).
//   * The four strikes throw the barrage directly instead of 100084-100087 (effect 138 with a turned caster).
//   * Shared health of the seat on the monstrosity (101502, 101503) is left out: nobody can attack the seat.
//   * No anim kits: emotes. The eggs burst with 100105 (100099 is not in our spell data).
//   * A raid of bots alone never rides: there the barrage crawls to the Egg Pile, then to the monstrosity, as a good
//     rider would send it. As soon as one person is on the map it hunts players.
//   * Majordomo cannot be fought here. He speaks as soon as both monstrosities are dead and a living player is near.
//     DATA_MAJORDOMO_ALYSRAZOR is not saved: after a restart the scene plays again, as long as she lives.
//   * Smouldering Roots end after RootsLast at the latest (the aura is endless and would be saved with the player).

#include "Containers.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "firelands.h"

namespace Firelands::AlysrazorEvent
{
// Numbers to calibrate
float constexpr EventRadius                 = 150.0f;
float constexpr MiddleOfTheSides            = -276.0f;  // y; the northern side is above it
float constexpr EggPileRadius               = 20.0f;
float constexpr BarrageSmackSpeedXY         = 15.0f;    // of effect 138 of 100084-100087
float constexpr BarrageSmackSpeedZ          = 10.0f;
float constexpr SceneRange                  = 50.0f;
float constexpr RootsRange                  = 100.0f;
Milliseconds constexpr RootsLast            = 40s;
float constexpr MajordomoFlightSpeed        = 25.0f;

enum Spells
{
    // Harbinger of Flame
    SPELL_FIRE_IT_UP                            = 100093,
    SPELL_FIEROBLAST_TRASH                      = 100094,
    SPELL_FIEROCLAST_BARRAGE                    = 100095,
    SPELL_FIRE_CHANNELING                       = 100109,

    // Blazing Monstrosity
    SPELL_RIDE_MONSTROSITY                      = 93970,
    SPELL_SLEEP_ULTRA_HIGH_PRIORITY             = 99480,
    SPELL_LEFT_SIDE_SMACK_L                     = 100076,
    SPELL_RIGHT_SIDE_SMACK_L                    = 100078,
    SPELL_TICKLE_L                              = 100082,
    SPELL_LEFT_SIDE_SMACK_R                     = 100090,
    SPELL_RIGHT_SIDE_SMACK_R                    = 100091,
    SPELL_TICKLE_R                              = 100092,
    SPELL_MOLTEN_BARRAGE_EFFECT_L               = 100071,
    SPELL_MOLTEN_BARRAGE_LEFT                   = 100072,
    SPELL_MOLTEN_BARRAGE_RIGHT                  = 100073,
    SPELL_MOLTEN_BARRAGE_EFFECT_R               = 100074,

    // Molten Barrage
    SPELL_MOLTEN_BARRAGE_VISUAL                 = 100075,
    SPELL_INVISIBILITY_AND_STEALTH_DETECTION    = 18950,

    // Egg Pile
    SPELL_SUMMON_SMOULDERING_HATCHLING          = 100096,
    SPELL_MOLTEN_EGG_TRASH_CALL_L               = 100097,
    SPELL_MOLTEN_EGG_TRASH_CALL_R               = 100098,
    SPELL_COSMETIC_EGG_XPLOSION                 = 100105,

    // Majordomo Staghelm
    SPELL_SMOULDERING_ROOTS                     = 100556,
    SPELL_SACRIFICE_TO_THE_FLAME                = 100558,
    SPELL_VOLCANO_ERUPTION                      = 98402
};

enum Displays
{
    MODEL_INVISIBLE_STALKER                     = 11686,
    MODEL_MAJORDOMO_FIREHAWK                    = 38012
};

enum Events
{
    // Harbinger of Flame
    EVENT_CHANNEL                               = 1,
    EVENT_FIEROBLAST                            = 2,
    EVENT_FIEROCLAST_BARRAGE                    = 3,

    // Blazing Monstrosity
    EVENT_START_SPITTING                        = 1,
    EVENT_CONTINUE_SPITTING                     = 2,

    // Egg Pile
    EVENT_SUMMON_SMOULDERING_HATCHLING          = 1
};

enum Texts
{
    EMOTE_CRACKING_EGGS                         = 0,

    SAY_MAJORDOMO_VISITORS                      = 0,
    SAY_MAJORDOMO_REBORN                        = 1,
    SAY_MAJORDOMO_FAREWELL                      = 2
};

enum Points
{
    POINT_VOLCANO                               = 1,
    POINT_AWAY                                  = 2
};

Position const MajordomoVolcanoPosition     = { 77.05f, -379.10f, 135.54f, 0.0f };
Position const MajordomoAwayPosition        = { 134.79f, -447.93f, 267.67f, 0.0f };
Position const AlysrazorVolcanoPosition     = { 108.0f, -408.306f, 21.55f, 2.4f };

static bool IsOnNorthernSide(Creature const* creature)
{
    return creature->GetHomePosition().GetPositionY() > MiddleOfTheSides;
}

// One side has gone back: its dead come back with it, its children go
static void RestoreSide(Creature* creature)
{
    static std::vector<uint32> const entries =
    {
        NPC_BLAZING_MONSTROSITY_LEFT, NPC_BLAZING_MONSTROSITY_RIGHT, NPC_EGG_PILE, NPC_HARBINGER_OF_FLAME,
        NPC_MOLTEN_EGG_TRASH, NPC_SMOULDERING_HATCHLING
    };

    std::list<Creature*> others;
    creature->GetCreatureListWithEntryInGrid(others, entries, EventRadius);
    for (Creature* other : others)
    {
        if (IsOnNorthernSide(other) != IsOnNorthernSide(creature))
            continue;

        if (other->GetEntry() == NPC_SMOULDERING_HATCHLING)
            other->DespawnOrUnsummon();
        else if (!other->IsAlive())
            other->Respawn(true);
    }
}

// 53793 - Harbinger of Flame
struct npc_harbinger_of_flame : public ScriptedAI
{
    npc_harbinger_of_flame(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        _events.ScheduleEvent(EVENT_CHANNEL, 2s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (Creature* monstrosity = FindMonstrosity())
            DoZoneInCombat(monstrosity);

        me->InterruptNonMeleeSpells(false);
        _events.Reset();
        _events.ScheduleEvent(EVENT_FIEROBLAST, 1ms);
        _events.ScheduleEvent(EVENT_FIEROCLAST_BARRAGE, 6s);
    }

    void JustReachedHome() override
    {
        RestoreSide(me);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!me->IsInCombat() && who->IsCharmedOwnedByPlayerOrPlayer())
            ScriptedAI::MoveInLineOfSight(who);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            if (me->IsInEvadeMode())
                return;

            _events.Update(diff);
            if (_events.ExecuteEvent() == EVENT_CHANNEL)
            {
                if (!me->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                    if (Creature* monstrosity = FindMonstrosity())
                        DoCast(monstrosity, SPELL_FIRE_CHANNELING);
                _events.ScheduleEvent(EVENT_CHANNEL, 5s);
            }
            return;
        }

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FIEROBLAST:
                    // The cast takes longer, but it gets shorter each time (Fire It Up!)
                    _events.ScheduleEvent(EVENT_FIEROBLAST, 500ms);
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, false, true,
                        -SPELL_RIDE_MONSTROSITY))
                        DoCast(target, SPELL_FIEROBLAST_TRASH);
                    break;
                case EVENT_FIEROCLAST_BARRAGE:
                    DoCastAOE(SPELL_FIEROCLAST_BARRAGE);
                    _events.ScheduleEvent(EVENT_FIEROCLAST_BARRAGE, 9s, 12s);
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
    Creature* FindMonstrosity() const
    {
        return me->FindNearestCreature(IsOnNorthernSide(me) ? NPC_BLAZING_MONSTROSITY_LEFT :
            NPC_BLAZING_MONSTROSITY_RIGHT, EventRadius);
    }

    EventMap _events;
};

// 53786, 53791 - Blazing Monstrosity
struct npc_blazing_monstrosity : public PassiveAI
{
    npc_blazing_monstrosity(Creature* creature) : PassiveAI(creature), _summons(creature),
        _left(creature->GetEntry() == NPC_BLAZING_MONSTROSITY_LEFT) { }

    void EnterEvadeMode(EvadeReason why) override
    {
        Quiet();
        PassiveAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Quiet();
    }

    void JustReachedHome() override
    {
        RestoreSide(me);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoZoneInCombat();
        me->RemoveAurasDueToSpell(SPELL_SLEEP_ULTRA_HIGH_PRIORITY);
        me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
        _events.Reset();
        _events.ScheduleEvent(EVENT_START_SPITTING, 6s);
        _events.ScheduleEvent(EVENT_CONTINUE_SPITTING, 9s);
    }

    void PassengerBoarded(Unit* passenger, int8 /*seat*/, bool apply) override
    {
        if (!apply)
            return;

        // The passenger is a seat of its own, the one players take
        passenger->SetFaction(FACTION_FRIENDLY);
        passenger->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);

        // Lift the seat, or players who leave it end below the ground
        Movement::MoveSplineInit init(passenger);
        init.DisableTransportPathTransformations();
        init.MoveTo(0.6654003f, 0.0f, 1.9815f);
        init.SetFacing(0.0f);
        init.Launch();
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_START_SPITTING:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, false, true,
                        -SPELL_RIDE_MONSTROSITY))
                        DoCast(target, _left ? SPELL_MOLTEN_BARRAGE_LEFT : SPELL_MOLTEN_BARRAGE_RIGHT);
                    if (_summons.empty())
                        _events.ScheduleEvent(EVENT_START_SPITTING, 2s);
                    break;
                case EVENT_CONTINUE_SPITTING:
                    // The channel has no end; look after it, a stun would stop it for good
                    if (!me->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                        DoCastAOE(_left ? SPELL_MOLTEN_BARRAGE_EFFECT_L : SPELL_MOLTEN_BARRAGE_EFFECT_R);
                    WakeEggPile();
                    _events.ScheduleEvent(EVENT_CONTINUE_SPITTING, 5s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    void Quiet()
    {
        _summons.DespawnAll();
        _events.Reset();
        _eggPileAwake = false;
    }

    void WakeEggPile()
    {
        if (_eggPileAwake)
            return;

        std::list<Creature*> piles;
        me->GetCreatureListWithEntryInGrid(piles, NPC_EGG_PILE, EventRadius);
        for (Creature* pile : piles)
        {
            if (!pile->IsAlive() || !pile->IsAIEnabled || IsOnNorthernSide(pile) != IsOnNorthernSide(me))
                continue;

            pile->AI()->DoAction(me->GetEntry());
            _eggPileAwake = true;
        }
    }

    SummonList _summons;
    EventMap _events;
    bool _left;
    bool _eggPileAwake = false;
};

// 53787, 53788 - Molten Barrage: the place the monstrosity spits at
struct npc_molten_barrage : public NullCreatureAI
{
    npc_molten_barrage(Creature* creature) : NullCreatureAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (summoner)
            _monstrosity = summoner->GetGUID();

        DoCastSelf(SPELL_MOLTEN_BARRAGE_VISUAL);
        DoCastSelf(SPELL_INVISIBILITY_AND_STEALTH_DETECTION, true);

        scheduler.Schedule(100ms, [this](TaskContext context)
        {
            Crawl();
            context.Repeat(1s);
        });
    }

    void MovementInform(uint32 type, uint32 /*id*/) override
    {
        // Landed after a strike: whoever is next now
        if (type == EFFECT_MOTION_TYPE)
            _target.Clear();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void Crawl()
    {
        // A strike has just thrown it
        if (me->GetMotionMaster()->GetMotionSlotType(MOTION_SLOT_CONTROLLED) == EFFECT_MOTION_TYPE)
            return;

        if (Unit* target = ObjectAccessor::GetUnit(*me, _target))
            if (target->IsAlive() && !target->HasAura(SPELL_RIDE_MONSTROSITY))
                return;

        Unit* target = FindTarget();
        if (!target)
        {
            _target.Clear();
            return;
        }

        _target = target->GetGUID();
        me->GetMotionMaster()->MoveFollow(target, 0.0f, 0.0f, MOTION_SLOT_ACTIVE, false, false);
    }

    Unit* FindTarget() const
    {
        if (IsRaidOfBots(me->GetMap()))
        {
            Creature* monstrosity = ObjectAccessor::GetCreature(*me, _monstrosity);
            Creature* pile = monstrosity ? monstrosity->FindNearestCreature(NPC_EGG_PILE, EventRadius) : nullptr;
            if (pile && IsOnNorthernSide(pile) == IsOnNorthernSide(monstrosity))
                return pile;

            return monstrosity;
        }

        Player* nearest = nullptr;
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || !player->IsAlive() || player->IsGameMaster() || player->HasAura(SPELL_RIDE_MONSTROSITY) ||
                !me->IsWithinDist(player, EventRadius))
                continue;

            if (!nearest || me->GetExactDistSq(player) < me->GetExactDistSq(nearest))
                nearest = player;
        }

        return nearest;
    }

    ObjectGuid _monstrosity;
    ObjectGuid _target;
};

// 53795 - Egg Pile
struct npc_egg_pile : public ScriptedAI
{
    npc_egg_pile(Creature* creature) : ScriptedAI(creature) { }

    void AttackStart(Unit* /*who*/) override { }

    void MoveInLineOfSight(Unit* /*who*/) override { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        _events.Reset();
        _callHatchlingSpell = 0;
    }

    void JustDied(Unit* /*killer*/) override
    {
        _events.Reset();
        std::list<Creature*> eggs;
        me->GetCreatureListWithEntryInGrid(eggs, NPC_MOLTEN_EGG_TRASH, EggPileRadius);
        for (Creature* egg : eggs)
            if (egg->IsAlive())
                egg->CastSpell(egg, SPELL_COSMETIC_EGG_XPLOSION, true);

        me->SetDisplayId(MODEL_INVISIBLE_STALKER);
    }

    void JustReachedHome() override
    {
        RestoreSide(me);
    }

    void DoAction(int32 action) override
    {
        if (action != NPC_BLAZING_MONSTROSITY_LEFT && action != NPC_BLAZING_MONSTROSITY_RIGHT)
            return;

        bool const left = action == NPC_BLAZING_MONSTROSITY_LEFT;
        if (left)
            Talk(EMOTE_CRACKING_EGGS);

        _callHatchlingSpell = left ? SPELL_MOLTEN_EGG_TRASH_CALL_L : SPELL_MOLTEN_EGG_TRASH_CALL_R;
        DoZoneInCombat();
        _events.Reset();
        _events.ScheduleEvent(EVENT_SUMMON_SMOULDERING_HATCHLING, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (_events.ExecuteEvent() == EVENT_SUMMON_SMOULDERING_HATCHLING)
        {
            HatchOne();
            DoCastSelf(_callHatchlingSpell, true);
            _events.ScheduleEvent(EVENT_SUMMON_SMOULDERING_HATCHLING, 6s, 10s);
        }
    }

private:
    void HatchOne()
    {
        std::list<Creature*> eggs;
        me->GetCreatureListWithEntryInGrid(eggs, NPC_MOLTEN_EGG_TRASH, EggPileRadius);
        eggs.remove_if([](Creature* egg)
        {
            return !egg->IsAlive() || egg->GetDisplayId() != egg->GetNativeDisplayId();
        });
        if (eggs.empty())
            return;

        // The shell is gone for a while; the next egg of the pile takes its place
        Creature* egg = Acore::Containers::SelectRandomContainerElement(eggs);
        egg->CastSpell(egg, SPELL_SUMMON_SMOULDERING_HATCHLING, true);
        egg->SetDisplayId(MODEL_INVISIBLE_STALKER);
        egg->m_Events.AddEventAtOffset([egg]
        {
            if (egg->IsAlive())
                egg->SetDisplayId(egg->GetNativeDisplayId());
        }, 5s);
    }

    EventMap _events;
    uint32 _callHatchlingSpell = 0;
};

// 54015 - Majordomo Staghelm above the arena
struct npc_majordomo_staghelm : public ScriptedAI
{
    npc_majordomo_staghelm(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void AttackStart(Unit* /*who*/) override { }

    void MoveInLineOfSight(Unit* /*who*/) override { }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        _released = false;

        scheduler.CancelAll();
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            if (_instance->GetBossState(DATA_ALYSRAZOR) == DONE ||
                _instance->GetData(DATA_MAJORDOMO_ALYSRAZOR) == DONE)
                LeaveForGood();
            else if (IsRaidHere())
                Speak();
            else
                context.Repeat(1s);
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_VOLCANO)
            scheduler.Schedule(1ms, [this](TaskContext /*context*/) { ReleaseAlysrazor(); });
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    bool IsRaidHere() const
    {
        bool here = false;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive() && !player->IsGameMaster() && me->IsWithinDist(player, SceneRange))
                    here = true;

        return here && !me->FindNearestCreature(NPC_BLAZING_MONSTROSITY_LEFT, EventRadius) &&
            !me->FindNearestCreature(NPC_BLAZING_MONSTROSITY_RIGHT, EventRadius);
    }

    void Speak()
    {
        me->setActive(true);
        Talk(SAY_MAJORDOMO_VISITORS);

        // 33 s from the first word to the fight, as in Cata
        scheduler.Schedule(2s, [this](TaskContext /*context*/) { RootPlayers(); });
        scheduler.Schedule(8s, [this](TaskContext /*context*/) { Talk(SAY_MAJORDOMO_REBORN); });
        scheduler.Schedule(14s, [this](TaskContext /*context*/) { SacrificeDruids(); });
        scheduler.Schedule(19s, [this](TaskContext /*context*/) { Talk(SAY_MAJORDOMO_FAREWELL); });
        scheduler.Schedule(23s, [this](TaskContext /*context*/)
        {
            me->SetDisplayId(MODEL_MAJORDOMO_FIREHAWK);
            me->SetCanFly(true);
            me->SetDisableGravity(true);
            FlyTo(POINT_VOLCANO, MajordomoVolcanoPosition);
        });
        // Should the flight fail, she comes all the same
        scheduler.Schedule(32s, [this](TaskContext /*context*/) { ReleaseAlysrazor(); });
    }

    void FlyTo(uint32 point, Position const& position)
    {
        me->GetMotionMaster()->MovePoint(point, position.GetPositionX(), position.GetPositionY(),
            position.GetPositionZ(), FORCED_MOVEMENT_NONE, MajordomoFlightSpeed, 0.0f, false, false);
    }

    void RootPlayers()
    {
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || !player->IsAlive() || player->IsGameMaster() || !me->IsWithinDist(player, RootsRange))
                continue;

            player->CastSpell(player, SPELL_SMOULDERING_ROOTS, true);
            if (Aura* roots = player->GetAura(SPELL_SMOULDERING_ROOTS))
            {
                roots->SetMaxDuration(int32(RootsLast.count()));
                roots->SetDuration(int32(RootsLast.count()));
            }
        }
    }

    std::list<Creature*> FindDruids() const
    {
        std::list<Creature*> druids;
        me->GetCreatureListWithEntryInGrid(druids, NPC_CAPTIVE_DRUID_OF_THE_TALON, EventRadius);
        return druids;
    }

    void SacrificeDruids()
    {
        for (Creature* druid : FindDruids())
        {
            if (!druid->IsAlive())
                continue;

            me->CastSpell(druid, SPELL_SACRIFICE_TO_THE_FLAME, true);
            druid->m_Events.AddEventAtOffset([druid]
            {
                if (druid->IsAlive())
                    druid->KillSelf();
            }, 1s);
        }
    }

    void ReleaseAlysrazor()
    {
        if (_released)
            return;

        _released = true;
        Creature* alysrazor = _instance->GetCreature(DATA_ALYSRAZOR);
        if (!alysrazor)
            alysrazor = me->GetMap()->SummonCreature(BOSS_ALYSRAZOR, AlysrazorVolcanoPosition);
        if (alysrazor)
            alysrazor->CastSpell(alysrazor, SPELL_VOLCANO_ERUPTION, true);

        SetBuildingState(_instance->GetGameObject(DATA_VOLCANO), GO_DESTRUCTIBLE_DESTROYED);
        _instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_SMOULDERING_ROOTS);
        _instance->SetData(DATA_MAJORDOMO_ALYSRAZOR, DONE);
        if (alysrazor && alysrazor->IsAIEnabled)
            alysrazor->AI()->SetData(DATA_MAJORDOMO_ALYSRAZOR, DONE);

        FlyTo(POINT_AWAY, MajordomoAwayPosition);
        me->DespawnOrUnsummon(8s);
    }

    void LeaveForGood()
    {
        SetBuildingState(_instance->GetGameObject(DATA_VOLCANO), GO_DESTRUCTIBLE_DESTROYED);
        for (Creature* druid : FindDruids())
            druid->DespawnOrUnsummon();

        me->DespawnOrUnsummon();
    }

    InstanceScript* _instance;
    bool _released = false;
};

// 100105 - Alysrazor Cosmetic Egg Xplosion
class spell_alysrazor_cosmetic_egg_xplosion : public SpellScript
{
    PrepareSpellScript(spell_alysrazor_cosmetic_egg_xplosion);

    void HandleExplosion(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Creature* egg = GetHitCreature())
        {
            egg->SetDisplayId(MODEL_INVISIBLE_STALKER);
            egg->DespawnOrUnsummon(4s);
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_alysrazor_cosmetic_egg_xplosion::HandleExplosion, EFFECT_0,
            SPELL_EFFECT_DUMMY);
    }
};

// 100076, 100078, 100080, 100082 (north), 100090, 100091, 100089, 100092 (south) - the strikes of a rider
class spell_alysrazor_turn_monstrosity : public SpellScript
{
    PrepareSpellScript(spell_alysrazor_turn_monstrosity);

    void ThrowBarrage(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Creature* barrage = GetHitCreature();
        Unit* monstrosity = GetCaster()->GetVehicleBase();
        if (!barrage || !monstrosity)
            return;

        float angle = monstrosity->GetAngle(barrage);
        monstrosity->SetFacingTo(angle);
        switch (GetSpellInfo()->Id)
        {
            case SPELL_RIGHT_SIDE_SMACK_L:
            case SPELL_RIGHT_SIDE_SMACK_R:
                angle -= float(M_PI) / 2.0f;
                break;
            case SPELL_LEFT_SIDE_SMACK_L:
            case SPELL_LEFT_SIDE_SMACK_R:
                angle += float(M_PI) / 2.0f;
                break;
            case SPELL_TICKLE_L:
            case SPELL_TICKLE_R:
                angle += float(M_PI);
                break;
            default:    // Head Bonk: straight away from the monstrosity
                break;
        }

        barrage->SetOrientation(Position::NormalizeOrientation(angle));
        barrage->GetMotionMaster()->MoveJumpTo(0.0f, BarrageSmackSpeedXY, BarrageSmackSpeedZ);
    }

    void TurnMonstrosity(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        GetHitUnit()->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_alysrazor_turn_monstrosity::ThrowBarrage, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
        OnEffectHitTarget += SpellEffectFn(spell_alysrazor_turn_monstrosity::TurnMonstrosity, EFFECT_1,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 100094 (Harbinger of Flame), 101223, 101294, 101295, 101296 (Blazing Talon Initiate) - Fieroblast
class spell_alysrazor_fieroblast : public SpellScript
{
    PrepareSpellScript(spell_alysrazor_fieroblast);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_FIRE_IT_UP });
    }

    void FireItUp()
    {
        GetCaster()->CastSpell(GetCaster(), SPELL_FIRE_IT_UP, true);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_alysrazor_fieroblast::FireItUp);
    }
};
}

void AddSC_boss_alysrazor_event()
{
    using namespace Firelands;
    using namespace Firelands::AlysrazorEvent;
    RegisterFirelandsCreatureAI(npc_harbinger_of_flame);
    RegisterFirelandsCreatureAI(npc_blazing_monstrosity);
    RegisterFirelandsCreatureAI(npc_molten_barrage);
    RegisterFirelandsCreatureAI(npc_egg_pile);
    RegisterFirelandsCreatureAI(npc_majordomo_staghelm);

    RegisterSpellScript(spell_alysrazor_cosmetic_egg_xplosion);
    RegisterSpellScript(spell_alysrazor_turn_monstrosity);
    RegisterSpellScript(spell_alysrazor_fieroblast);
}
