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
 * Scarlet Halls (map 1001): the archery range, the hounds and the watchmen, the cannons and the Hooded Crusader.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/ScarletHalls/scarlet_halls.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_commander_lindon               creature 59191
 *   npc_scarlet_master_archer          creature 59175
 *   npc_reinforced_archery_target      creature 59163
 *   npc_angry_hound                    creature 58674
 *   npc_starving_hound                 creature 58876
 *   npc_bucket_of_meaty_dog_food       creature 65379
 *   npc_scarlet_cannon                 creature 58726
 *   npc_scarlet_cannoneer              creature 59293
 *   npc_sch_hooded_crusader            creature 64738
 *   spell_sch_archery_target_vehicle   113399
 *   spell_sch_heroic_defense           113436
 *   spell_sch_throw_dog_food           113029
 *   spell_sch_dog_food                 111894
 *   at_sch_commander_lindon            area trigger 7532
 *
 * The other creatures of the dungeon run on SmartAI.
 *
 * DC deltas vs LoA:
 *   * Commander Lindon looks for players once a second and leads his archers: they shoot at whoever is in sight, and
 *     draw their blades when somebody is close. Without a player in sight they stop. Each player gets one Shield
 *     Breaker, so nobody is thrown back for ever. No shield is needed to get through: playerbots do not take one.
 *   * A chained hound stays at its stake and bites who is in reach. LoA let it run and evade after four yards, and
 *     somebody who shoots from afar would never have killed it.
 *   * Hounds with dog food before them eat the watchman within eight seconds and lie down at their old place. LoA let
 *     them fight him until he was dead.
 *   * A cannon calls its cannoneer with a plain summon, and shoots at a player in sight.
 *   * No world states, achievement or challenge mode code.
 */

#include "AreaTriggerScript.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "scarlet_halls_dc.h"
#include <list>
#include <set>

namespace ScarletHalls::Trash
{
enum Texts
{
    SAY_LINDON_SHOOT                = 1,
    SAY_LINDON_FIRE                 = 2,
    SAY_LINDON_MELEE                = 3,

    EMOTE_TARGET_TAKEN              = 1,

    SAY_CRUSADER_WELL_DONE          = 0,
    SAY_CRUSADER_CODEX              = 1
};

enum Spells
{
    // Archery range
    SPELL_PIERCING_ARROW            = 113564,
    SPELL_BLEEDING_WOUND            = 113855,
    SPELL_SHIELD_BREAKER            = 125492,
    SPELL_EXPLODING_SHOT            = 113644,
    SPELL_ARCHERY_TARGET            = 114877,

    // Hounds
    SPELL_LEASHED                   = 103169,
    SPELL_HUNGRY_DOG                = 111582,
    SPELL_EATEN                     = 122916,
    SPELL_SLEEPING_DOG              = 113114,
    SPELL_SLEEP_ZZZ                 = 55474,
    SPELL_CARRYING_BUCKET           = 128164,

    // Cannons
    SPELL_FIRE_CANNON               = 113932,
    SPELL_CANNON_BLAST              = 113719
};

float const RangeLength = 85.0f;                // from Lindon to the far end of the archery range
float const RangeMelee = 12.0f;
float const RangeShieldBreaker = 18.0f;
float const RangeArchers = 30.0f;
float const RangeEndX = 950.0f;                 // behind Lindon
uint8 const EmptyChecks = 5;

// 59191 - Commander Lindon
struct npc_commander_lindon : public ScriptedAI
{
    enum Events
    {
        EVENT_LOOK                  = 1,
        EVENT_SHIELD_BREAKER
    };

    enum class Stage : uint8
    {
        Waiting,
        Shooting,
        Melee
    };

    npc_commander_lindon(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        _stage = Stage::Waiting;
        _empty = 0;
        _exploded = false;
        _broken.clear();
        _events.Reset();
        _events.ScheduleEvent(EVENT_LOOK, 1s);
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);

        // He is no BossAI: without a first state the core takes his death for the loading of a save, and the gate stays shut
        if (_instance && _instance->GetBossState(DATA_LINDON) != DONE)
            _instance->SetBossState(DATA_LINDON, NOT_STARTED);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_EXPLODING_SHOTS || _stage != Stage::Shooting || _exploded)
            return;

        _exploded = true;
        Talk(SAY_LINDON_FIRE);
        // One of the two lanes, three shots along it
        Position const lane = roll_chance_i(50) ? Position(905.77f, 534.20f, 12.90f)
            : Position(906.47f, 547.90f, 12.92f);
        for (uint8 i = 0; i < 3; ++i)
            me->CastSpell(lane.GetPositionX() + 12.0f * i, lane.GetPositionY(), lane.GetPositionZ(),
                SPELL_EXPLODING_SHOT, true);
    }

    void JustDied(Unit* /*killer*/) override
    {
        SendArchers(ACTION_MELEE);
        DropShields();
        if (_instance)
            _instance->SetBossState(DATA_LINDON, DONE);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_LOOK:
                    Look();
                    if (_stage != Stage::Melee)
                        _events.Repeat(1s);
                    break;
                case EVENT_SHIELD_BREAKER:
                    BreakShield();
                    _events.Repeat(2s, 3s);
                    break;
                default:
                    break;
            }
        }

        if (_stage != Stage::Melee || !UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    void Look()
    {
        Player* nearest = DCPandariaSCH::NearestPlayer(me, RangeLength);
        if (!nearest)
        {
            if (_stage == Stage::Shooting && ++_empty >= EmptyChecks)
            {
                SendArchers(ACTION_CEASE_FIRE);
                EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            }
            return;
        }

        _empty = 0;
        if (me->IsWithinDist(nearest, RangeMelee))
            StartMelee(nearest);
        else if (_stage == Stage::Waiting)
        {
            _stage = Stage::Shooting;
            Talk(SAY_LINDON_SHOOT);
            SendArchers(ACTION_SHOOT);
            _events.ScheduleEvent(EVENT_SHIELD_BREAKER, 5s, 6s);
        }
    }

    void StartMelee(Player* target)
    {
        _stage = Stage::Melee;
        _events.Reset();
        Talk(SAY_LINDON_MELEE);
        me->SetCombatMovement(true);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
        AttackStart(target);
        SendArchers(ACTION_MELEE);
        DropShields();
    }

    void BreakShield()
    {
        for (Player* player : DCPandariaSCH::PlayersInSight(me, RangeShieldBreaker))
            if (_broken.insert(player->GetGUID()).second)
            {
                DoCast(player, SPELL_SHIELD_BREAKER);
                return;
            }
    }

    void SendArchers(int32 action)
    {
        std::list<Creature*> archers;
        me->GetCreatureListWithEntryInGrid(archers, NPC_MASTER_ARCHER, RangeArchers);
        for (Creature* archer : archers)
            DCPandariaSCH::SendAction(archer, action);
    }

    // The shields are for the archery range only
    void DropShields()
    {
        if (_instance)
            _instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_HEROIC_DEFENSE);
    }

    InstanceScript* _instance;
    EventMap _events;
    GuidSet _broken;
    Stage _stage = Stage::Waiting;
    uint8 _empty = 0;
    bool _exploded = false;
};

// 59175 - Master Archer: Commander Lindon tells him what to do
struct npc_scarlet_master_archer : public ScriptedAI
{
    enum Events
    {
        EVENT_SHOOT                 = 1,
        EVENT_BLEEDING_WOUND
    };

    npc_scarlet_master_archer(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _melee = false;
        _events.Reset();
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_SHOOT:
                if (!_melee)
                    _events.RescheduleEvent(EVENT_SHOOT, 1s, 2s);
                break;
            case ACTION_MELEE:
                if (_melee)
                    break;
                _melee = true;
                _events.Reset();
                _events.ScheduleEvent(EVENT_BLEEDING_WOUND, 2500ms, 4500ms);
                me->SetCombatMovement(true);
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat();
                if (Player* player = DCPandariaSCH::NearestPlayer(me, RangeLength))
                    AttackStart(player);
                break;
            case ACTION_CEASE_FIRE:
                EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (_melee && !UpdateVictim())
            return;

        _events.Update(diff);

        switch (_events.ExecuteEvent())
        {
            case EVENT_SHOOT:
                if (Player* player = DCPandariaSCH::RandomPlayer(me, RangeLength))
                    DoCast(player, SPELL_PIERCING_ARROW);
                _events.Repeat(1s, 2500ms);
                break;
            case EVENT_BLEEDING_WOUND:
                DoCastVictim(SPELL_BLEEDING_WOUND);
                _events.Repeat(5500ms, 6500ms);
                break;
            default:
                break;
        }

        if (_melee)
            DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    bool _melee = false;
};

// 59163 - Reinforced Archery Target: a click picks it up as a shield. It rides on the player, who is its vehicle.
struct npc_reinforced_archery_target : public ScriptedAI
{
    npc_reinforced_archery_target(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        DoCastSelf(SPELL_ARCHERY_TARGET, true);
    }

    void OnSpellClick(Unit* clicker, bool& /*result*/) override
    {
        // The click row casts Heroic Defense first; without the aura nothing was picked up.
        if (!clicker->HasAura(SPELL_HEROIC_DEFENSE, me->GetGUID()))
            return;

        Talk(EMOTE_TARGET_TAKEN, clicker);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (damage >= me->GetHealth())
            damage = 0;
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 58674 - Angry Hound: chained to a stake
struct npc_angry_hound : public ScriptedAI
{
    enum Events
    {
        EVENT_LEASH                 = 1
    };

    npc_angry_hound(Creature* creature) : ScriptedAI(creature) { }

    static constexpr float ReachRange = 4.0f;
    static constexpr float StakeRange = 20.0f;

    void Reset() override
    {
        me->SetCombatMovement(false);
        _events.Reset();
        _events.ScheduleEvent(EVENT_LEASH, 1s, 3s);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (me->IsWithinDistInMap(who, ReachRange))
            ScriptedAI::MoveInLineOfSight(who);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        if (_events.ExecuteEvent() == EVENT_LEASH)
            if (Creature* stake = me->FindNearestCreature(NPC_STAKE, StakeRange))
                if (!stake->IsNonMeleeSpellCast(false))
                    stake->CastSpell(me, SPELL_LEASHED, true);

        if (!UpdateVictim())
            return;

        // The one on top of its list may stand out of reach: bite who is close
        if (!me->IsWithinMeleeRange(me->GetVictim()))
            if (Unit* target = SelectTarget(SelectTargetMethod::MinDistance, 0, NOMINAL_MELEE_RANGE, false))
                me->Attack(target, true);

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
};

// 58876 - Starving Hound
struct npc_starving_hound : public ScriptedAI
{
    enum Events
    {
        EVENT_HUNGRY_DOG            = 1,
        EVENT_BITE,
        EVENT_FED,
        EVENT_SLEEP
    };

    enum Points
    {
        POINT_LEAP                  = 1,
        POINT_BED                   = 2
    };

    npc_starving_hound(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        if (!_food)
            return;

        // Only after a respawn: a fed hound does not evade
        _food.Clear();
        me->RemoveAurasDueToSpell(SPELL_SLEEPING_DOG);
        me->RemoveAurasDueToSpell(SPELL_SLEEP_ZZZ);
        me->RestoreFaction();
        me->SetReactState(REACT_AGGRESSIVE);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetStandState(UNIT_STAND_STATE_STAND);
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != DATA_DOG_FOOD || _food || !me->IsAlive())
            return;

        Creature* watchman = ObjectAccessor::GetCreature(*me, guid);
        if (!watchman || !watchman->IsAlive())
            return;

        _food = guid;
        _bed = me->GetPosition();
        _events.Reset();
        me->SetReactState(REACT_PASSIVE);
        me->CombatStop(true);
        me->SetFaction(FACTION_FRIENDLY);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->GetMotionMaster()->MoveJump(watchman->GetNearPosition(1.5f, frand(0.0f, 2.0f * float(M_PI))), 20.0f, 7.5f,
            POINT_LEAP);
        _events.ScheduleEvent(EVENT_BITE, 1500ms, 2500ms);
        _events.ScheduleEvent(EVENT_FED, 7s, 9s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_HUNGRY_DOG, 8s, 15s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_BED && _food)
            _events.RescheduleEvent(EVENT_SLEEP, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_food && !UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (_events.ExecuteEvent())
        {
            case EVENT_HUNGRY_DOG:
                DoCastVictim(SPELL_HUNGRY_DOG);
                break;
            case EVENT_BITE:
                if (Creature* watchman = ObjectAccessor::GetCreature(*me, _food))
                    DCPandariaSCH::FaceNow(me, watchman);
                me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
                _events.Repeat(1500ms, 2500ms);
                break;
            case EVENT_FED:
                if (Creature* watchman = ObjectAccessor::GetCreature(*me, _food))
                    DCPandariaSCH::KillForPlayers(watchman);
                _events.Reset();
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MovePoint(POINT_BED, _bed);
                _events.ScheduleEvent(EVENT_SLEEP, 15s);
                break;
            case EVENT_SLEEP:
                _events.Reset();
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveIdle();
                me->SetStandState(UNIT_STAND_STATE_SLEEP);
                DoCastSelf(SPELL_SLEEPING_DOG, true);
                DoCastSelf(SPELL_SLEEP_ZZZ, true);
                break;
            default:
                break;
        }

        if (!_food)
            DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    ObjectGuid _food;
    Position _bed;
};

// 65379 - Bucket of Meaty Dog Food: its click row gives the player the bucket to throw
struct npc_bucket_of_meaty_dog_food : public ScriptedAI
{
    npc_bucket_of_meaty_dog_food(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    void OnSpellClick(Unit* clicker, bool& /*result*/) override
    {
        if (!clicker->HasAura(SPELL_CARRYING_BUCKET))
            return;

        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        me->DespawnOrUnsummon(1500ms);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 58726 - Scarlet Cannon: the invisible creature at each cannon
struct npc_scarlet_cannon : public ScriptedAI
{
    npc_scarlet_cannon(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        // Nobody can kill it and it never goes home: its shots must not hold the players in combat
        me->SetIsCombatDisallowed(true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_manned)
            return;

        // Not while the map loads its creatures
        _wait += diff;
        if (_wait < 2 * IN_MILLISECONDS)
            return;

        _manned = true;
        me->SummonCreature(NPC_SCARLET_CANNONEER, me->GetNearPosition(2.0f, -float(M_PI) / 2.0f),
            TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60 * IN_MILLISECONDS);
    }

private:
    uint32 _wait = 0;
    bool _manned = false;
};

// 59293 - Scarlet Cannoneer: stays at the cannon and fires it
struct npc_scarlet_cannoneer : public ScriptedAI
{
    enum Events
    {
        EVENT_FIRE                  = 1
    };

    static constexpr float FirstShotRange = 20.0f;
    static constexpr float ShotRange = 30.0f;

    npc_scarlet_cannoneer(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _cannon = summoner->GetGUID();
        me->SetHomePosition(me->GetPosition());
    }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        _events.Reset();
        _events.ScheduleEvent(EVENT_FIRE, 1500ms, 4s);
    }

    void UpdateAI(uint32 diff) override
    {
        // Passive and without a victim: he has to end the combat with those who walk on by himself
        if (me->IsInCombat() && !me->SelectNearestPlayer(60.0f))
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        _events.Update(diff);

        if (_events.ExecuteEvent() != EVENT_FIRE)
            return;

        _events.Repeat(1500ms, 4s);
        Player* player = DCPandariaSCH::RandomPlayer(me, me->IsInCombat() ? ShotRange : FirstShotRange);
        if (!player)
            return;

        if (Creature* cannon = ObjectAccessor::GetCreature(*me, _cannon))
        {
            // The cannon stays out of combat, so its gunner has to start the fight: nobody strikes back otherwise
            if (!me->IsInCombat())
                me->EngageWithTarget(player);

            DoCastSelf(SPELL_FIRE_CANNON, true);
            cannon->CastSpell(player, SPELL_CANNON_BLAST, true);
        }
    }

private:
    EventMap _events;
    ObjectGuid _cannon;
};

// 64738 - Hooded Crusader: the one in Koegler's room walks in once Koegler is dead
struct npc_sch_hooded_crusader : public ScriptedAI
{
    enum Points
    {
        POINT_FIRST                 = 1,
        POINT_LAST                  = 2
    };

    npc_sch_hooded_crusader(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_CODEX)
            me->GetMotionMaster()->MovePoint(POINT_FIRST, FirstPos);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (id == POINT_FIRST)
        {
            Talk(SAY_CRUSADER_WELL_DONE);
            _wait = 6 * IN_MILLISECONDS;
        }
        else if (id == POINT_LAST)
        {
            me->SetHomePosition(LastPos);
            Talk(SAY_CRUSADER_CODEX);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_wait)
            return;

        if (_wait > diff)
        {
            _wait -= diff;
            return;
        }

        _wait = 0;
        me->GetMotionMaster()->MovePoint(POINT_LAST, LastPos);
    }

private:
    Position const FirstPos = { 1276.34f, 549.60f, 12.82f, 0.02f };
    Position const LastPos = { 1295.33f, 549.61f, 12.79f, 6.24f };
    uint32 _wait = 0;
};

// 113399 - makes the players near an archery target a vehicle, so that the target can ride on them
class spell_sch_archery_target_vehicle : public SpellScript
{
    PrepareSpellScript(spell_sch_archery_target_vehicle);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        ObjectGuid const casterGuid = GetCaster()->GetGUID();
        uint32 const spellId = GetSpellInfo()->Id;
        targets.remove_if([casterGuid, spellId](WorldObject* target)
        {
            Player* player = target->ToPlayer();
            if (!player || DCPandariaSCH::IsBot(player) || player->IsMounted())
                return true;

            // Two targets must not fight over one player
            return player->HasAura(spellId) && !player->HasAura(spellId, casterGuid);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sch_archery_target_vehicle::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 113436 - Heroic Defense: the shield is gone with the aura
class spell_sch_heroic_defense : public AuraScript
{
    PrepareAuraScript(spell_sch_heroic_defense);

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Unit* caster = GetCaster())
            if (Creature* shield = caster->ToCreature())
                shield->DespawnOrUnsummon(1ms);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_sch_heroic_defense::HandleRemove, EFFECT_0,
            SPELL_AURA_CONTROL_VEHICLE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 113029 - Throw Bucket of Meaty Dog Food
class spell_sch_throw_dog_food : public SpellScript
{
    PrepareSpellScript(spell_sch_throw_dog_food);

    SpellCastResult CheckCast()
    {
        return GetCaster()->IsInCombat() ? SPELL_FAILED_AFFECTING_COMBAT : SPELL_CAST_OK;
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_sch_throw_dog_food::CheckCast);
    }
};

// 111894 - Dog Food: the hounds near the watchman who is hit eat him
class spell_sch_dog_food : public SpellScript
{
    PrepareSpellScript(spell_sch_dog_food);

    static constexpr float FoodRange = 10.0f;

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            return target->GetEntry() != NPC_VIGILANT_WATCHMAN;
        });
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Creature* watchman = GetHitCreature();
        if (!watchman || !watchman->IsAlive())
            return;

        std::list<Creature*> hounds;
        watchman->GetCreatureListWithEntryInGrid(hounds, NPC_STARVING_HOUND, FoodRange);
        // A hound that eats or has eaten takes no second one; it cannot be attacked from then on
        hounds.remove_if([](Creature* hound)
        {
            return !hound->IsAlive() || !hound->IsAIEnabled || hound->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        });
        if (hounds.empty())
            return;

        watchman->AddAura(SPELL_EATEN, watchman);       // rooted and pacified
        watchman->SetReactState(REACT_PASSIVE);
        for (Creature* hound : hounds)
            hound->AI()->SetGUID(watchman->GetGUID(), DATA_DOG_FOOD);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sch_dog_food::FilterTargets, EFFECT_0,
            TARGET_UNIT_DEST_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_sch_dog_food::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 7532 - on the archery range
class at_sch_commander_lindon : public AreaTriggerScript
{
public:
    at_sch_commander_lindon() : AreaTriggerScript("at_sch_commander_lindon") { }

    bool OnTrigger(Player* player, AreaTrigger const* /*trigger*/) override
    {
        InstanceScript* instance = player->GetInstanceScript();
        if (!instance || player->IsGameMaster())
            return false;

        DCPandariaSCH::SendAction(instance->GetCreature(DATA_LINDON), ACTION_EXPLODING_SHOTS);
        if (player->GetPositionX() > RangeEndX)
            player->RemoveAurasDueToSpell(SPELL_HEROIC_DEFENSE);

        return false;
    }
};
}

void AddSC_scarlet_halls_dc()
{
    using namespace ScarletHalls;
    using namespace ScarletHalls::Trash;

    RegisterSCHCreatureAI(npc_commander_lindon);
    RegisterSCHCreatureAI(npc_scarlet_master_archer);
    RegisterSCHCreatureAI(npc_reinforced_archery_target);
    RegisterSCHCreatureAI(npc_angry_hound);
    RegisterSCHCreatureAI(npc_starving_hound);
    RegisterSCHCreatureAI(npc_bucket_of_meaty_dog_food);
    RegisterSCHCreatureAI(npc_scarlet_cannon);
    RegisterSCHCreatureAI(npc_scarlet_cannoneer);
    RegisterSCHCreatureAI(npc_sch_hooded_crusader);
    RegisterSpellScript(spell_sch_archery_target_vehicle);
    RegisterSpellScript(spell_sch_heroic_defense);
    RegisterSpellScript(spell_sch_throw_dog_food);
    RegisterSpellScript(spell_sch_dog_food);
    new at_sch_commander_lindon();
}
