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
 * Heart of Fear (map 1009): Garalon.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/HeartOfFear/boss_garalon.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_garalon                       creature 62164
 *   npc_garalon_leg                    creature 63053
 *   spell_garalon_pheromones           spell 122835
 *   spell_garalon_furious_swipe        spell 122735
 *   spell_garalon_crush                spell 122774
 *
 * The fight: he slowly follows whoever carries his pheromones, and who touches the carrier takes them over. They make
 * the carrier's poison stronger with every beat, hurt the whole raid and leave a trail on the ground. He swipes in
 * front of him and rages if he hits fewer than two. He crushes whoever stands below him, in heroic mode every 35
 * seconds. His four legs can be broken: each takes 3 % of his health and 15 % of his speed until he mends it after 30
 * seconds. In heroic mode his armour cracks at 35 %: he forgets the pheromones, runs and bites.
 *
 * DC deltas vs LoA:
 *   * No vehicle: the legs are creatures that keep their places beside him, and he is hit himself instead of a body
 *     (63191) that rides him. The damage is twice as high for who stands within 12 yards of the leg (LoA: aura states).
 *   * The beat of the pheromones, the trail and the shares of a broken leg are worked out here. What a broken leg takes
 *     from him counts as the players' damage, so that loot and credit do not depend on it.
 *   * A place of the trail lasts 90 seconds and there are 40 at most (LoA: all of the fight, up to 210).
 *   * Playerbots: a bot does not take the pheromones from another bot by touch (they stand together), only from a
 *     human, and hands them to the bot with the fewest stacks after 15 beats. Bots do not start a Crush by standing
 *     below him; Crush, Furious Swipe and the trail take only a part of their health. If he would hit fewer than two
 *     players, tank bots near him step in front.
 *   * After his armour has cracked he runs at a normal speed (LoA: five times his own).
 */

#include "Creature.h"
#include "EventMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../pandaria_script_helpers.h"
#include "heart_of_fear_dc.h"
#include <array>
#include <deque>
#include <list>
#include <vector>

using namespace HeartOfFear;

namespace
{
enum GaralonSpells : uint32
{
    SPELL_FURIOUS_SWIPE             = 122735,
    SPELL_FURY                      = 122754,
    SPELL_CRUSH                     = 122774,
    SPELL_MASSIVE_CRUSH             = 128555,
    SPELL_PHEROMONES                = 122835,
    SPELL_PUNGENCY                  = 123081,
    SPELL_PHEROMONES_DAMAGE         = 123092,
    SPELL_TRAIL                     = 123106,       // on a place of the trail; only its picture is used
    SPELL_TRAIL_DAMAGE              = 123120,
    SPELL_DAMAGED                   = 123818,
    SPELL_BROKEN_LEG                = 122786,       // the snare on him, one stack per broken leg
    SPELL_BROKEN_LEG_MARK           = 123500        // on the leg
};

enum GaralonEvents
{
    EVENT_FURIOUS_SWIPE             = 1,
    EVENT_CRUSH,

    // They run on while he casts
    EVENT_BEAT,
    EVENT_TOUCH,
    EVENT_TRAIL,
    EVENT_MOVE_LEGS,
    EVENT_WARN_CRUSH,
    EVENT_MEND_LEG,
    EVENT_BERSERK
};

enum GaralonTexts
{
    TALK_CRUSH                      = 0,
    TALK_MEND                       = 1,
    TALK_FURY                       = 2,
    TALK_DAMAGED                    = 3,
    TALK_BERSERK                    = 4
};

int32 const DataLegBroken = 1;                      // SetGUID
int32 const ActionSwipeMissed = 100;
uint32 const PointLanding = 1;

Position const ArenaCenter = { -1925.0f, 475.6f, 471.0f, 3.2f };
float const ArenaRadius = 80.0f;
Position const JumpStart = { -1800.7f, 474.63f, 465.06f, 3.204f };
Position const JumpEnd = { -1907.94f, 475.65f, 470.96f, 3.204f };

// Front right, front left, back right, back left, seen from him
std::array<Position, 4> const LegPlaces =
{{
    { 16.5f, -12.5f, 0.0f, 0.0f },
    { 16.5f, 12.5f, 0.0f, 0.0f },
    { -22.5f, -15.0f, 0.0f, 0.0f },
    { -22.5f, 15.0f, 0.0f, 0.0f }
}};

float const CrushRadius = 14.0f;
float const TouchDistance = 3.5f;
float const TrailRadius = 4.0f;
std::size_t const TrailLimit = 40;
uint8 const BotCarrierStacks = 15;

struct TrailPlace
{
    ObjectGuid Guid;
    Position Place;
    uint32 Age = 0;                                 // seconds
};
}

// 62164 - Garalon
struct boss_garalon : public DCPandariaHOF::HOFBossAI
{
    enum GaralonState
    {
        STATE_HIDDEN,
        STATE_JUMPING,
        STATE_READY
    };

    boss_garalon(Creature* creature) : HOFBossAI(creature, DATA_GARALON, ArenaCenter, ArenaRadius)
    {
        // He waits far below the terrace, where nobody would wake him.
        me->setActive(true);
    }

    void Reset() override
    {
        _Reset();
        _roomEvents.Reset();
        _legs.clear();
        _brokenLegs.clear();
        _trail.clear();
        _carrier.Clear();
        _damaged = false;
        _crushComing = false;
        _fury = false;
        for (uint32 spellId : { SPELL_FURY, SPELL_DAMAGED, SPELL_BROKEN_LEG })
            DCPandariaHOF::RemoveAuraFor(me, spellId);
        me->RemoveAurasDueToSpell(SPELL_BERSERK);
        UpdatePace();
        ClearPlayers();
        ShowFrame(false);

        if (_state == STATE_READY)
            WaitForRaid();
        else
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
            me->SetVisible(false);
        }
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        if (!me->IsEngaged())
            return;

        ShowFrame(true);
        SummonLegs();
        if (instance)
            DCPandariaHOF::SendAction(instance->GetCreature(DATA_MELJARAK_INTRO), ACTION_GARALON_FIGHTS);

        events.ScheduleEvent(EVENT_FURIOUS_SWIPE, 8s);
        _roomEvents.ScheduleEvent(EVENT_BEAT, 2s);
        _roomEvents.ScheduleEvent(EVENT_TOUCH, 3s);
        _roomEvents.ScheduleEvent(EVENT_TRAIL, 3s);
        _roomEvents.ScheduleEvent(EVENT_MOVE_LEGS, 500ms);
        _roomEvents.ScheduleEvent(EVENT_BERSERK, 7min);
        if (IsHeroic())
            _roomEvents.ScheduleEvent(EVENT_WARN_CRUSH, 32s);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        summon->SetFaction(me->GetFaction());
        if (summon->GetEntry() == NPC_PHEROMONE_TRAIL)
        {
            DCPandariaHOF::MakeProp(summon);
            DCPandariaHOF::ShowOnly(summon, SPELL_TRAIL);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        _roomEvents.Reset();
        ClearPlayers();
        ShowFrame(false);
        if (instance)
            DCPandariaHOF::SendAction(instance->GetCreature(DATA_MELJARAK_INTRO), ACTION_GARALON_DEAD);
    }

    void DoAction(int32 action) override
    {
        if (action == ActionSwipeMissed)
            _fury = true;
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != DataLegBroken || !me->IsEngaged())
            return;

        _brokenLegs.push_back(guid);
        _roomEvents.ScheduleEvent(EVENT_MEND_LEG, 30s);
        DCPandariaHOF::TakeHealth(me, me->CountPctFromMaxHealth(3));
        ShowBrokenLegs();
    }

    void MovementInform(uint32 type, uint32 pointId) override
    {
        if (type == EFFECT_MOTION_TYPE && pointId == PointLanding && _state == STATE_JUMPING)
            _waitTimer = 0;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_state != STATE_READY)
        {
            UpdateArrival(diff);
            return;
        }

        if (!UpdateVictim())
            return;

        if (IsAbandoned(diff))
        {
            EndFight();
            return;
        }

        _roomEvents.Update(diff);
        while (uint32 eventId = _roomEvents.ExecuteEvent())
            ExecuteRoomEvent(eventId);

        events.Update(diff);
        if (_beam.IsRunning(me) || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_fury)
        {
            _fury = false;
            DCPandaria::SayIfText(me, TALK_FURY);
            me->AddAura(SPELL_FURY, me);            // one of its targets has no conditions, a cast would fail
            UpdatePace();
        }

        if (!_damaged && IsHeroic() && me->HealthBelowPct(35))
            CrackArmour();

        while (uint32 eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        // He only follows the pheromones until his armour cracks.
        if (_damaged)
            DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FURIOUS_SWIPE:
                _beam.Start(me, me->GetVictim() ? me->GetAngle(me->GetVictim()) : me->GetOrientation(),
                    SPELL_FURIOUS_SWIPE);
                events.ScheduleEvent(EVENT_FURIOUS_SWIPE, 8s);
                break;
            case EVENT_CRUSH:
                _crushComing = false;
                if (!_damaged)
                    DoCastSelf(SPELL_CRUSH);
                break;
            default:
                break;
        }
    }

private:
    // Before the fight

    void UpdateArrival(uint32 diff)
    {
        if (_waitTimer > diff)
        {
            _waitTimer -= diff;
            return;
        }

        if (_state == STATE_JUMPING)
        {
            Land();
            return;
        }

        _waitTimer = 1 * IN_MILLISECONDS;
        if (!instance || instance->GetData(DATA_GARALON_EVENT) != DONE)
            return;

        _state = STATE_JUMPING;
        _waitTimer = 9 * IN_MILLISECONDS;
        me->NearTeleportTo(JumpStart.GetPositionX(), JumpStart.GetPositionY(), JumpStart.GetPositionZ(),
            JumpStart.GetOrientation());
        me->SetVisible(true);
        me->GetMotionMaster()->MoveJump(JumpEnd, 15.0f, 27.77f, PointLanding);
    }

    void Land()
    {
        _state = STATE_READY;
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        if (me->GetExactDist(&JumpEnd) > 2.0f)
            me->NearTeleportTo(JumpEnd.GetPositionX(), JumpEnd.GetPositionY(), JumpEnd.GetPositionZ(),
                JumpEnd.GetOrientation());

        me->SetHomePosition(JumpEnd);
        WaitForRaid();
    }

    void WaitForRaid()
    {
        me->SetVisible(true);
        me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    // Legs

    Position LegPlace(std::size_t leg) const
    {
        Position const& place = LegPlaces[leg];
        float const cosO = std::cos(me->GetOrientation());
        float const sinO = std::sin(me->GetOrientation());
        return Position(me->GetPositionX() + place.GetPositionX() * cosO - place.GetPositionY() * sinO,
            me->GetPositionY() + place.GetPositionX() * sinO + place.GetPositionY() * cosO,
            me->GetPositionZ() + 0.2f, me->GetOrientation());
    }

    void SummonLegs()
    {
        for (std::size_t i = 0; i < LegPlaces.size(); ++i)
            if (Creature* leg = me->SummonCreature(NPC_GARALON_LEG, LegPlace(i), TEMPSUMMON_MANUAL_DESPAWN))
                _legs.push_back(leg->GetGUID());
    }

    void MoveLegs()
    {
        for (std::size_t i = 0; i < _legs.size(); ++i)
        {
            Creature* leg = ObjectAccessor::GetCreature(*me, _legs[i]);
            if (!leg)
                continue;

            Position const place = LegPlace(i);
            float const dist = leg->GetExactDist2d(&place);
            if (dist > 25.0f)
                leg->NearTeleportTo(place.GetPositionX(), place.GetPositionY(), place.GetPositionZ(),
                    place.GetOrientation());
            else if (dist > 1.0f)
                leg->GetMotionMaster()->MovePoint(1, place, FORCED_MOVEMENT_NONE, std::max(dist * 2.0f, 4.0f), false);
        }
    }

    void MendLeg()
    {
        if (_brokenLegs.empty())
            return;

        if (Creature* leg = ObjectAccessor::GetCreature(*me, _brokenLegs.front()))
        {
            DCPandaria::SayIfText(me, TALK_MEND);
            leg->RemoveAurasDueToSpell(SPELL_BROKEN_LEG_MARK);
            leg->SetFullHealth();
            leg->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        }

        _brokenLegs.pop_front();
        ShowBrokenLegs();
    }

    void ShowBrokenLegs()
    {
        uint32 const spellId = DCPandariaHOF::SpellFor(me, SPELL_BROKEN_LEG);
        if (_brokenLegs.empty())
            me->RemoveAurasDueToSpell(spellId);
        else if (me->HasAura(spellId) || me->AddAura(spellId, me))
            me->SetAuraStack(spellId, me, uint32(_brokenLegs.size()));

        UpdatePace();
    }

    // The auras would work it out too, but not all of them are speed auras here.
    void UpdatePace()
    {
        float pace = _damaged ? 1.2f : me->GetCreatureTemplate()->speed_run;
        pace *= 1.0f - 0.15f * _brokenLegs.size();
        pace *= 1.0f + 0.1f * std::min<uint32>(me->GetAuraCount(SPELL_FURY), 10);
        if (std::fabs(me->GetSpeedRate(MOVE_RUN) - pace) > 0.01f)
            me->SetSpeed(MOVE_RUN, pace, true);
    }

    void CrackArmour()
    {
        _damaged = true;
        _crushComing = false;
        events.CancelEvent(EVENT_CRUSH);
        _roomEvents.CancelEvent(EVENT_WARN_CRUSH);
        DCPandaria::SayIfText(me, TALK_DAMAGED);
        me->GetThreatMgr().ClearFixate();
        me->AddAura(SPELL_DAMAGED, me);
        UpdatePace();
    }

    // Pheromones

    Player* Carrier() const
    {
        Player* carrier = ObjectAccessor::GetPlayer(*me, _carrier);
        if (!carrier || !carrier->IsAlive() || carrier->IsCharmed() || !carrier->IsWithinDist2d(&_center, _radius)
            || !DCPandariaHOF::HasAuraFor(carrier, SPELL_PHEROMONES))
            return nullptr;

        return carrier;
    }

    void GivePheromones(Player* player)
    {
        if (Player* before = ObjectAccessor::GetPlayer(*me, _carrier))
            DCPandariaHOF::RemoveAuraFor(before, SPELL_PHEROMONES);

        _carrier = player->GetGUID();
        _beats = 0;
        _touchPause = 3;
        me->AddAura(DCPandariaHOF::SpellFor(me, SPELL_PHEROMONES), player);
        if (_damaged)
            return;

        me->GetThreatMgr().AddThreat(player, 1.0f, nullptr, true, true);
        me->GetThreatMgr().FixateTarget(player);
    }

    uint32 Pungency(Player const* player) const
    {
        return player->GetAuraCount(DCPandariaHOF::SpellFor(me, SPELL_PUNGENCY));
    }

    // Every two seconds: the poison grows, the whole raid feels it.
    void Beat()
    {
        Player* carrier = Carrier();
        if (!carrier)
        {
            // The first one, or the last one is dead or gone: whoever is next to him. A human if there is one near.
            std::vector<Player*> players = Fighters();
            std::erase_if(players, [](Player const* player) { return player->IsCharmed(); });
            if (players.empty())
                return;

            auto const distance = [this](Player* player)
            {
                return me->GetExactDist2d(player) + (DCPandariaHOF::IsBot(player) ? 20.0f : 0.0f);
            };
            GivePheromones(*std::min_element(players.begin(), players.end(), [&distance](Player* left, Player* right)
            {
                return distance(left) < distance(right);
            }));
            return;
        }

        ++_beats;
        me->AddAura(DCPandariaHOF::SpellFor(me, SPELL_PUNGENCY), carrier);
        float const factor = 1.0f + 0.1f * Pungency(carrier);
        ObjectGuid const carrierGuid = carrier->GetGUID();
        for (Player* player : Fighters())
            if (!player->IsCharmed())
                DCPandariaHOF::StrikeWith(me, player, SPELL_PHEROMONES_DAMAGE, factor, EFFECT_1, 10);

        // The beat may have killed the carrier.
        carrier = ObjectAccessor::GetPlayer(*me, carrierGuid);
        if (!carrier || !carrier->IsAlive())
            return;

        LeaveTrail(carrier);
        if (DCPandariaHOF::IsBot(carrier) && _beats >= BotCarrierStacks)
            if (Player* next = FreshBot(carrier))
                GivePheromones(next);
    }

    Player* FreshBot(Player const* carrier) const
    {
        Player* best = nullptr;
        for (Player* player : Fighters())
            if (player != carrier && DCPandariaHOF::IsBot(player) && !player->IsCharmed()
                && (!best || Pungency(player) < Pungency(best)))
                best = player;

        return best && Pungency(best) < Pungency(carrier) ? best : nullptr;
    }

    // Twice a second: whoever is next to the carrier takes the pheromones over.
    void Touch()
    {
        if (_touchPause)
        {
            --_touchPause;
            return;
        }

        Player* carrier = Carrier();
        if (!carrier)
            return;

        bool const bot = DCPandariaHOF::IsBot(carrier);
        for (Player* player : DCPandariaHOF::GetFighters(me->GetMap(), *carrier, TouchDistance))
        {
            if (player == carrier || player->IsCharmed() || (bot && DCPandariaHOF::IsBot(player)))
                continue;

            GivePheromones(player);
            if (!IsHeroic())
                PrepareCrush();
            return;
        }
    }

    void LeaveTrail(Player* carrier)
    {
        for (TrailPlace const& trail : _trail)
            if (carrier->IsWithinDist2d(&trail.Place, 3.0f))
                return;

        Creature* cloud = me->SummonCreature(NPC_PHEROMONE_TRAIL, *carrier, TEMPSUMMON_TIMED_DESPAWN,
            90 * IN_MILLISECONDS);
        if (!cloud)
            return;

        _trail.push_back({ cloud->GetGUID(), carrier->GetPosition() });
        if (_trail.size() <= TrailLimit)
            return;

        if (Creature* oldest = ObjectAccessor::GetCreature(*me, _trail.front().Guid))
            oldest->DespawnOrUnsummon();
        _trail.pop_front();
    }

    void BurnOnTrail()
    {
        for (TrailPlace& trail : _trail)
            ++trail.Age;
        while (!_trail.empty() && _trail.front().Age >= 90)
            _trail.pop_front();

        for (Player* player : Fighters())
            for (TrailPlace const& trail : _trail)
                if (trail.Age >= 2 && player->IsWithinDist2d(&trail.Place, TrailRadius))
                {
                    DCPandariaHOF::StrikeWith(me, player, SPELL_TRAIL_DAMAGE, 1.0f + 0.1f * Pungency(player),
                        EFFECT_0, 2);
                    break;
                }
    }

    // Crush

    void PrepareCrush()
    {
        if (_crushComing || _damaged)
            return;

        _crushComing = true;
        DCPandaria::SayIfText(me, TALK_CRUSH);
        events.ScheduleEvent(EVENT_CRUSH, 3s);
    }

    void LookBelow()
    {
        if (IsHeroic() || _crushComing || _damaged)
            return;

        for (Player* player : DCPandariaHOF::GetFighters(me->GetMap(), *me, CrushRadius))
            if (!DCPandariaHOF::IsBot(player))
            {
                PrepareCrush();
                return;
            }
    }

    void ExecuteRoomEvent(uint32 eventId)
    {
        switch (eventId)
        {
            case EVENT_BEAT:
                Beat();
                _roomEvents.ScheduleEvent(EVENT_BEAT, 2s);
                break;
            case EVENT_TOUCH:
                Touch();
                _roomEvents.ScheduleEvent(EVENT_TOUCH, 500ms);
                break;
            case EVENT_TRAIL:
                BurnOnTrail();
                LookBelow();
                UpdatePace();
                _roomEvents.ScheduleEvent(EVENT_TRAIL, 1s);
                break;
            case EVENT_MOVE_LEGS:
                MoveLegs();
                _roomEvents.ScheduleEvent(EVENT_MOVE_LEGS, 500ms);
                break;
            case EVENT_WARN_CRUSH:
                PrepareCrush();
                _roomEvents.ScheduleEvent(EVENT_WARN_CRUSH, 35s);
                break;
            case EVENT_MEND_LEG:
                MendLeg();
                break;
            case EVENT_BERSERK:
                DCPandaria::SayIfText(me, TALK_BERSERK);
                DoCastSelf(SPELL_BERSERK, true);
                DoCastSelf(SPELL_MASSIVE_CRUSH, true);
                break;
            default:
                break;
        }
    }

    void ClearPlayers()
    {
        for (uint32 spellId : { SPELL_PHEROMONES, SPELL_PUNGENCY })
            DCPandariaHOF::RemoveAuraFromPlayers(me, spellId);
    }

    DCPandariaHOF::AimedCast _beam;
    EventMap _roomEvents;
    GaralonState _state = STATE_HIDDEN;
    uint32 _waitTimer = 2 * IN_MILLISECONDS;
    std::vector<ObjectGuid> _legs;
    std::deque<ObjectGuid> _brokenLegs;
    std::deque<TrailPlace> _trail;
    ObjectGuid _carrier;
    uint32 _beats = 0;
    uint32 _touchPause = 0;
    bool _damaged = false;
    bool _crushComing = false;
    bool _fury = false;
};

// 63053 - Garalon's Leg: breaks instead of dying
struct npc_garalon_leg : public ScriptedAI
{
    npc_garalon_leg(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        // Room for a blade: nobody can see where the leg ends.
        me->SetFloatValue(UNIT_FIELD_COMBATREACH, 5.0f);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void UpdateAI(uint32 /*diff*/) override { }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (me->HasAura(SPELL_BROKEN_LEG_MARK))
        {
            damage = 0;
            return;
        }

        if (attacker && attacker->IsWithinDist2d(me, 12.0f))
            damage *= 2;

        if (damage < me->GetHealth())
            return;

        damage = 0;
        me->SetHealth(1);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->AddAura(SPELL_BROKEN_LEG_MARK, me);
        if (TempSummon* summon = me->ToTempSummon())
            if (Creature* garalon = summon->GetSummonerCreatureBase())
                garalon->AI()->SetGUID(me->GetGUID(), DataLegBroken);
    }
};

// 122835 - Pheromones: he works the beats out himself
class spell_garalon_pheromones : public AuraScript
{
    PrepareAuraScript(spell_garalon_pheromones);

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_garalon_pheromones::HandlePeriodic, EFFECT_ALL,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 122735 - Furious Swipe
class spell_garalon_furious_swipe : public SpellScript
{
    PrepareSpellScript(spell_garalon_furious_swipe);

    void CountTargets(std::list<WorldObject*>& targets)
    {
        Creature* garalon = GetCaster()->ToCreature();
        if (!garalon)
            return;

        targets.remove_if([](WorldObject const* target) { return !target->IsPlayer(); });

        // Tank bots do not know that two have to stand in front of him.
        if (targets.size() < 2)
            for (Player* player : DCPandariaHOF::GetFighters(garalon->GetMap(), *garalon, 45.0f))
                if (targets.size() < 2 && DCPandariaHOF::IsBot(player) && player->HasTankSpec() && !player->IsCharmed()
                    && std::find(targets.begin(), targets.end(), player) == targets.end())
                    targets.push_back(player);

        if (targets.size() < 2)
            garalon->AI()->DoAction(ActionSwipeMissed);
    }

    void SpareBots(SpellEffIndex /*effIndex*/)
    {
        SetHitDamage(DCPandariaHOF::SpareBot(GetHitUnit(), GetHitDamage(), 40));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_garalon_furious_swipe::CountTargets, EFFECT_0,
            TARGET_UNIT_CONE_ENEMY_104);
        OnEffectHitTarget += SpellEffectFn(spell_garalon_furious_swipe::SpareBots, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 122774 - Crush: bots do not know what is below him
class spell_garalon_crush : public SpellScript
{
    PrepareSpellScript(spell_garalon_crush);

    void SpareBots(SpellEffIndex /*effIndex*/)
    {
        SetHitDamage(DCPandariaHOF::SpareBot(GetHitUnit(), GetHitDamage(), 25));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_garalon_crush::SpareBots, EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

void AddSC_boss_garalon_dc()
{
    RegisterHOFCreatureAI(boss_garalon);
    RegisterHOFCreatureAI(npc_garalon_leg);
    RegisterSpellScript(spell_garalon_pheromones);
    RegisterSpellScript(spell_garalon_furious_swipe);
    RegisterSpellScript(spell_garalon_crush);
}
