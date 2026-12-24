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
 * Stormstout Brewery: Ook-Ook, his rolling barrels and the hozen that throw them.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/StormstoutBrewery/boss_ook_ook.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 * Second opinion: SylvaniaCore (2f6ddb61, the same file) for the jump and barrel fixes named below.
 *
 *   boss_ook_ook               56637
 *   npc_barrel                 56682 Rolling Barrel
 *   npc_hozen_hollerer         56783
 *   spell_ground_pound         106807 Ground Pound
 *   spell_brew_barrel_ride     106614 Brew Barrel Ride
 *   spell_barrel_hostile       107351, 106784 Brew Explosion (bound by the SQL proposal, see below)
 *
 * DC deltas vs LoA:
 *   * No barrel riding: the Brew Barrel vehicle (1891) does not exist in 3.3.5. Clicking a barrel sends it rolling
 *     at Ook-Ook at twice the speed; it explodes on him with the hostile explosion only (106769). Barrels nobody
 *     clicked explode on players, on the wall bunnies (45979) and on Ook-Ook with both explosions, as in LoA.
 *     spell_brew_barrel_ride is kept for 106614 but nothing casts that spell; it blows up the barrel, not the rider.
 *   * spell_barrel_hostile keeps player-controlled units out of the hostile explosion (LoA: players). The 5.4.8
 *     data never bound it; K:/tmp/pandaria_ssb_cpp/sql_proposal.sql binds it to 107351 and 106784, the two spells
 *     106769 triggers. Until then a clicked barrel also hurts players within 5 yards of Ook-Ook.
 *   * The hollerers summon the Rolling Barrel themselves: Barrel Toss (106847) aims at the nearest object of any
 *     kind (DEST_NEARBY_ENTRY without conditions). They throw while Ook-Ook is awake or fighting (LoA: always).
 *     The landing point and every leg of the roll take the ground height, falling back to the arena floor.
 *   * Barrels roll in 20-yard legs (SylvaniaCore) and leave after 30 seconds or 45 yards from the arena centre.
 *   * Ook-Ook jumps in passive and turns aggressive on landing (SylvaniaCore). He says his death line (group 4).
 *   * Ground Pound holds his facing with DisableRotate (AC); LoA set UNIT_STATE_CANNOT_TURN.
 *   * Going Bananas is cast triggered, so it does not cut a Ground Pound channel short.
 *   * No encounter frame. "Going Bananas" emote (group 3) is not in the creature_text of the dungeon: SayIfText.
 */

#include "CreatureScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "stormstout_brewery_dc.h"
#include <cmath>
#include <list>

namespace StormstoutBrewery::OokOok
{
enum Spells
{
    SPELL_BARREL_EXPLOSION_HOSTILE  = 106769,
    SPELL_BARREL_EXPLOSION_PLAYER   = 107016,
    SPELL_ROLLING_BARREL_COSMETIC   = 106647,
    SPELL_GOING_BANANAS             = 106651,
    SPELL_GROUND_POUND              = 106807
};

enum Events
{
    // boss
    EVENT_GOING_BANANAS             = 1,
    EVENT_GROUND_POUND,
    EVENT_GROUND_POUND_CANCEL,

    // barrel
    EVENT_BARREL_ROLL,
    EVENT_BARREL_ARM,
    EVENT_BARREL_CHASE,
    EVENT_BARREL_LAUNCH_END,

    // hollerer
    EVENT_BARREL_TOSS
};

enum Texts
{
    TALK_INTRO                      = 0,
    TALK_AGGRO                      = 1,
    TALK_SPELL                      = 2,
    EMOTE_GOING_BANANAS             = 3,    // not in the dungeon's creature_text
    TALK_DEATH                      = 4
};

enum Points
{
    POINT_OOK_JUMP                  = 1,
    POINT_BARREL_ROLL               = 2,
    POINT_BARREL_CHASE              = 3
};

Position const OokJumpPos = { -755.68f, 1351.83f, 146.92f, 1.82f };

float const ArenaFloorZ = 146.79f;
float const ArenaRadius = 45.0f;
float const BarrelLegLength = 20.0f;
float const BarrelSpeedRate = 0.85f;
float const BarrelLaunchSpeedRate = 2.0f;
float const BarrelHitDistance = 3.5f;                // from middle to middle: Brew Explosion reaches 4 yards
uint32 const BarrelLifetimeMs = 30000;

// The ground below a point of the arena; the floor height when the map has nothing there.
float GetArenaGroundZ(Map const* map, float x, float y, float referenceZ)
{
    float const groundZ = map->GetHeight(x, y, referenceZ + 5.0f, true, 15.0f);
    if (groundZ <= INVALID_HEIGHT || std::fabs(groundZ - referenceZ) > 5.0f)
        return referenceZ;

    return groundZ;
}

// LoA's CheckIfAgainstUnit: a barrel explodes against a wall bunny, a player or Ook-Ook.
bool IsBarrelAgainstUnit(Creature* barrel, Unit const* ignore)
{
    if (Creature* bunny = barrel->FindNearestCreature(NPC_BARREL_TOSS_BUNNY, 10.0f))
        if (barrel->GetDistance(bunny) < 3.3f)
            return true;

    for (auto const& ref : barrel->GetMap()->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player != ignore && player->IsAlive() && !player->IsGameMaster()
                && barrel->GetExactDist(player) < BarrelHitDistance)
                return true;

    if (Creature* ookOok = barrel->FindNearestCreature(NPC_OOK_OOK, 100.0f))
        if (barrel->GetExactDist(ookOok) < BarrelHitDistance)
            return true;

    return false;
}

struct boss_ook_ook : public BossAI
{
    boss_ook_ook(Creature* creature) : BossAI(creature, DATA_OOK_OOK) { }

    void InitializeAI() override
    {
        // Read before Reset(): _Reset() puts the encounter back to NOT_STARTED.
        bool const partyOver = instance && instance->GetBossState(DATA_OOK_OOK) == SPECIAL;

        BossAI::InitializeAI();
        me->setActive(true);

        if (partyOver)
            StartIntro();
        else if (!_awake)
        {
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_PASSIVE);
        }
    }

    void Reset() override
    {
        _Reset();
        _groundPoundTargetGuid.Clear();
        DCPandariaSSB::HoldFacing(me, false);

        if (_awake && !_jumping)
            me->SetReactState(REACT_AGGRESSIVE);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_OOK_WAKE_UP)
            StartIntro();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(TALK_AGGRO);

        events.ScheduleEvent(EVENT_GOING_BANANAS, 2s);
        events.ScheduleEvent(EVENT_GROUND_POUND, 8s, 14s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE || id != POINT_OOK_JUMP)
            return;

        _jumping = false;
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetFacingTo(OokJumpPos.GetOrientation());
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        DCPandariaSSB::HoldFacing(me, false);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(TALK_DEATH);
        DCPandariaSSB::HoldFacing(me, false);

        std::list<Creature*> hollerers;
        me->GetCreatureListWithEntryInGrid(hollerers, NPC_HOZEN_HOLLERER, 150.0f);
        for (Creature* hollerer : hollerers)
            hollerer->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_GOING_BANANAS:
                    if (me->GetHealthPct() < GetGoingBananasThreshold())
                    {
                        DoCastSelf(SPELL_GOING_BANANAS, true);
                        Talk(TALK_SPELL);
                        DCPandaria::SayIfText(me, EMOTE_GOING_BANANAS);
                    }
                    events.Repeat(2s);
                    break;
                case EVENT_GROUND_POUND:
                    if (Unit* victim = me->GetVictim())
                    {
                        _groundPoundTargetGuid = victim->GetGUID();
                        DCPandariaSSB::PrepareChanneledCast(me, me->GetAngle(victim), SPELL_GROUND_POUND);
                        Talk(TALK_SPELL);
                        events.ScheduleEvent(EVENT_GROUND_POUND_CANCEL, 5s);
                    }
                    events.Repeat(10s, 14s);
                    break;
                case EVENT_GROUND_POUND_CANCEL:
                    DCPandariaSSB::RemoveChanneledCast(me, _groundPoundTargetGuid);
                    break;
                default:
                    break;
            }
        }

        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

private:
    void StartIntro()
    {
        if (_awake)
            return;

        _awake = true;
        _jumping = true;

        if (instance && instance->GetBossState(DATA_OOK_OOK) != SPECIAL)
            instance->SetBossState(DATA_OOK_OOK, SPECIAL);

        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetReactState(REACT_PASSIVE);
        Talk(TALK_INTRO);
        me->SetHomePosition(OokJumpPos);
        me->GetMotionMaster()->MoveJump(OokJumpPos, 25.0f, 25.0f, POINT_OOK_JUMP);
    }

    // 90, 60 and 30 percent.
    float GetGoingBananasThreshold() const
    {
        if (Aura const* bananas = me->GetAura(SPELL_GOING_BANANAS))
            return 90.0f - bananas->GetStackAmount() * 30.0f;

        return 90.0f;
    }

    ObjectGuid _groundPoundTargetGuid;
    bool _awake = false;
    bool _jumping = false;
};

struct npc_barrel : public ScriptedAI
{
    npc_barrel(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->AddAura(SPELL_ROLLING_BARREL_COSMETIC, me);
        me->SetSpeed(MOVE_WALK, BarrelSpeedRate);
        me->SetSpeed(MOVE_RUN, BarrelSpeedRate);
        me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);

        events.ScheduleEvent(EVENT_BARREL_ROLL, 0ms);
        events.ScheduleEvent(EVENT_BARREL_ARM, 2s);
    }

    void OnSpellClick(Unit* clicker, bool& /*result*/) override
    {
        if (_launched || _exploded || !clicker || !clicker->IsAlive() || !me->IsWithinDistInMap(clicker, 10.0f))
            return;

        _launched = true;
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        me->SetSpeed(MOVE_WALK, BarrelLaunchSpeedRate);
        me->SetSpeed(MOVE_RUN, BarrelLaunchSpeedRate);

        events.CancelEvent(EVENT_BARREL_ROLL);
        events.ScheduleEvent(EVENT_BARREL_CHASE, 0ms);
        events.ScheduleEvent(EVENT_BARREL_LAUNCH_END, 12s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_BARREL_ROLL && !_launched && !_exploded)
            events.ScheduleEvent(EVENT_BARREL_ROLL, 0ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_exploded)
            return;

        if (_launched)
        {
            Creature* ookOok = GetOokOok();
            if (ookOok && me->GetExactDist(ookOok) < BarrelHitDistance)
            {
                Explode(true);
                return;
            }
        }
        else if (_armed && IsBarrelAgainstUnit(me, nullptr))
        {
            Explode(false);
            return;
        }

        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BARREL_ROLL:
                    RollForward();
                    break;
                case EVENT_BARREL_ARM:
                    _armed = true;
                    break;
                case EVENT_BARREL_CHASE:
                    if (Creature* ookOok = GetOokOok())
                    {
                        me->GetMotionMaster()->MovePoint(POINT_BARREL_CHASE, ookOok->GetPositionX(),
                            ookOok->GetPositionY(), ookOok->GetPositionZ(), FORCED_MOVEMENT_NONE, 0.0f,
                            me->GetAngle(ookOok), false);
                        events.Repeat(500ms);
                    }
                    else
                        me->DespawnOrUnsummon();
                    break;
                case EVENT_BARREL_LAUNCH_END:
                    Explode(true);
                    return;
                default:
                    break;
            }
        }
    }

private:
    Creature* GetOokOok() const
    {
        if (!_instance)
            return nullptr;

        Creature* ookOok = _instance->GetCreature(DATA_OOK_OOK);
        return ookOok && ookOok->IsAlive() ? ookOok : nullptr;
    }

    // LoA moved the barrel 5 yards ahead every 300 ms; SylvaniaCore rolls it in longer legs.
    void RollForward()
    {
        if (me->GetExactDist2d(OokJumpPos.GetPositionX(), OokJumpPos.GetPositionY()) > ArenaRadius)
        {
            me->DespawnOrUnsummon();
            return;
        }

        float x = 0.0f;
        float y = 0.0f;
        DCPandariaSSB::GetPositionWithDistInOrientation(me, BarrelLegLength, me->GetOrientation(), x, y);
        float const z = GetArenaGroundZ(me->GetMap(), x, y, me->GetPositionZ());

        me->GetMotionMaster()->MovePoint(POINT_BARREL_ROLL, x, y, z, FORCED_MOVEMENT_NONE, 0.0f, me->GetOrientation(),
            false);
    }

    void Explode(bool hostileOnly)
    {
        _exploded = true;
        events.Reset();
        me->StopMoving();
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);

        DoCastSelf(SPELL_BARREL_EXPLOSION_HOSTILE, true);
        if (!hostileOnly)
            DoCastSelf(SPELL_BARREL_EXPLOSION_PLAYER, true);

        me->KillSelf();
        me->DespawnOrUnsummon(1s);
    }

    InstanceScript* _instance;
    bool _armed = false;
    bool _launched = false;
    bool _exploded = false;
};

struct npc_hozen_hollerer : public ScriptedAI
{
    npc_hozen_hollerer(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        events.ScheduleEvent(EVENT_BARREL_TOSS, 1s);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            if (eventId != EVENT_BARREL_TOSS)
                continue;

            if (IsOokOokAwake())
                TossBarrel();

            events.Repeat(GetBarrelTimer());
        }
    }

private:
    bool IsOokOokAwake() const
    {
        if (!_instance)
            return false;

        EncounterState const state = _instance->GetBossState(DATA_OOK_OOK);
        return state == SPECIAL || state == IN_PROGRESS;
    }

    void TossBarrel()
    {
        float x = 0.0f;
        float y = 0.0f;
        DCPandariaSSB::GetPositionWithDistInOrientation(me, frand(5.0f, 10.0f), me->GetOrientation(), x, y);
        float const z = GetArenaGroundZ(me->GetMap(), x, y, ArenaFloorZ);

        me->SummonCreature(NPC_ROLLING_BARREL, x, y, z, me->GetOrientation(), TEMPSUMMON_TIMED_DESPAWN,
            BarrelLifetimeMs);
    }

    Milliseconds GetBarrelTimer() const
    {
        if (_instance)
            if (Creature* ookOok = _instance->GetCreature(DATA_OOK_OOK))
                if (Aura const* bananas = ookOok->GetAura(SPELL_GOING_BANANAS))
                {
                    switch (bananas->GetStackAmount())
                    {
                        case 1:
                            return randtime(8s, 12s);
                        case 2:
                            return randtime(6s, 10s);
                        case 3:
                            return randtime(4s, 7s);
                        default:
                            break;
                    }
                }

        return randtime(10s, 14s);
    }

    InstanceScript* _instance;
};

// 106807 Ground Pound: Ook-Ook keeps the facing he started the channel with.
class spell_ground_pound : public AuraScript
{
    PrepareAuraScript(spell_ground_pound);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        DCPandariaSSB::HoldFacing(GetTarget(), true);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        DCPandariaSSB::HoldFacing(GetTarget(), false);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_ground_pound::HandleApply, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        OnEffectRemove += AuraEffectRemoveFn(spell_ground_pound::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 106614 Brew Barrel Ride: a ridden barrel explodes against a wall bunny, a player or Ook-Ook. Nothing casts it in
// DC (no vehicle 1891); kept for the binding.
class spell_brew_barrel_ride : public AuraScript
{
    PrepareAuraScript(spell_brew_barrel_ride);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* owner = GetUnitOwner();
        if (!owner)
            return;

        // Effect 2 lands on the caster: with a rider, the barrel is the vehicle under it.
        Unit* barrel = owner->IsPlayer() ? owner->GetVehicleBase() : owner;
        if (!barrel || !barrel->IsCreature() || !barrel->IsAlive())
            return;

        if (!IsBarrelAgainstUnit(barrel->ToCreature(), owner))
            return;

        barrel->CastSpell(barrel, SPELL_BARREL_EXPLOSION_HOSTILE, true);
        barrel->CastSpell(barrel, SPELL_BARREL_EXPLOSION_PLAYER, true);
        barrel->KillSelf();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_brew_barrel_ride::HandlePeriodic, EFFECT_2,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 107351, 106784 Brew Explosion (triggered by 106769, the hostile barrel explosion): not on the players' side.
class spell_barrel_hostile : public SpellScript
{
    PrepareSpellScript(spell_barrel_hostile);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target)
        {
            if (target->GetEntry() == NPC_BARREL_TOSS_BUNNY)
                return true;

            Unit const* unit = target->ToUnit();
            return unit && unit->IsControlledByPlayer();
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_barrel_hostile::FilterTargets, EFFECT_ALL,
            TARGET_UNIT_SRC_AREA_ENTRY);
    }
};
}

void AddSC_boss_ook_ook_dc()
{
    using namespace StormstoutBrewery;
    using namespace StormstoutBrewery::OokOok;
    RegisterSSBCreatureAI(boss_ook_ook);
    RegisterSSBCreatureAI(npc_barrel);
    RegisterSSBCreatureAI(npc_hozen_hollerer);
    RegisterSpellScript(spell_ground_pound);
    RegisterSpellScript(spell_brew_barrel_ride);
    RegisterSpellScript(spell_barrel_hostile);
}
