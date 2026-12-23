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
 * Mogu'shan Palace (map 994): the Trial of the King.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/MogushanPalace/: boss_trial_of_the_king.cpp and instance_mogu_shan_palace.cpp at
 * 02665d9f). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_xian_the_weaponmaster_trigger  creature 61884, Xin at the trial: leads it, also when he has left
 *   boss_ming_the_cunning              creature 61444
 *   boss_kuai_the_brute                creature 61442
 *   boss_haiyan_the_unstoppable        creature 61445
 *   npc_whirling_dervish               creature 61626
 *   npc_mu_shiba                       creature 61453
 *   npc_adepts                         creatures 61447, 61449, 61450, 61549, 61550, 61551 (the three clans)
 *   npc_glintrok_scout                 creature 64243, the thief who shows the way into the cave
 *   spell_magnetic_field               120100
 *   spell_haiyan_conflagrate           120160
 *   spell_haiyan_meteor                120196
 *
 * Xin sends his three clan leaders against the group, one after the other and in random order. Each gives up at a
 * tenth of his health and walks back to his clan. The third one ends the trial: chest, thief, open floor.
 *
 * DC deltas vs LoA:
 *   * Xin's AI leads the trial (LoA: the instance script). A leader who has given up stays beaten after a wipe, as in
 *     LoA; the next one steps forward when somebody comes back.
 *   * Nobody dies here, so the credit for instance_encounters is given by script when the third leader gives up.
 *   * Kuai's Shockwave is thrown up by the script in six steps of 10 yards; the missile chain 119922 -> 119933 takes 25
 *     seconds a step here.
 *   * Magnetic Field pulls three times, 15, 25 and 40 yards wide (LoA: twice a second, nobody could cast). Its damage
 *     is a third, because bots do not run out of it.
 *   * Mu'Shiba leaps at his victim and tears at it as long as he holds it; 119946 makes the victim a vehicle in 5.4.8.
 *   * The dervish circles the middle of the arena, and throws a player once in 2 seconds.
 *   * Conflagrate burns its victim and jumps once to whoever stands within 5 yards at its end.
 *   * The clans cheer, retire and brawl with emotes only. LoA let 80 of them fight each other for good.
 *   * No bats are added to the cave's own.
 */

#include "Containers.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "mogushan_palace_dc.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <list>
#include <vector>

namespace MogushanPalace::Trial
{
enum Texts
{
    // Xin
    SAY_XIN_SPEECH_1                = 0,
    SAY_XIN_SPEECH_2                = 1,

    // The clan leaders
    SAY_INTRO                       = 0,
    SAY_DEFEATED                    = 1,
    SAY_SLAY                        = 2,
    SAY_AFTERMATH                   = 3,
    SAY_IDLE                        = 4,    // Ming, Haiyan
    SAY_KUAI_AFTERMATH_2            = 4,
    SAY_KUAI_IDLE                   = 5
};

enum Spells
{
    SPELL_TRIAL_CREDIT              = 126952,

    // Ming the Cunning
    SPELL_LIGHTNING_BOLT            = 123654,
    SPELL_WHIRLING_DERVISH          = 119981,
    SPELL_MAGNETIC_FIELD            = 120100,
    SPELL_MAGNETIC_PULL             = 120111,

    // Whirling Dervish
    SPELL_WHIRLING_DERVISH_AURA     = 119982,
    SPELL_THROW_DAMAGE              = 120087,
    SPELL_THROW_KNOCK_BACK          = 120035,

    // Kuai the Brute
    SPELL_SHOCKWAVE                 = 119922,

    // Mu'Shiba
    SPELL_RAVAGE                    = 119948,
    SPELL_RAVAGE_DAMAGE             = 119949,

    // Haiyan the Unstoppable
    SPELL_TRAUMATIC_BLOW            = 123655,
    SPELL_CONFLAGRATE               = 120160,
    SPELL_CONFLAGRATE_BURN          = 120201,
    SPELL_METEOR                    = 120195,
    SPELL_METEOR_DAMAGE             = 120196,

    // The clans
    SPELL_KICK                      = 121724,

    // The thief
    SPELL_TAKE_THE_LOOT_AND_RUN     = 125265
};

enum Actions
{
    // To Xin
    ACTION_LEADER_GAVE_UP           = 1,
    ACTION_LEADER_WON,

    // To a leader
    ACTION_STEP_FORWARD,
    ACTION_STOP_FIGHT,
    ACTION_TALK_IDLE,
    ACTION_TALK_AFTERMATH,
    ACTION_TALK_AFTERMATH_2,

    // To Mu'Shiba
    ACTION_ATTACK,
    ACTION_HEEL,

    // To the clans
    ACTION_CHEER,
    ACTION_RETIRE,
    ACTION_BRAWL,

    // To the thief
    ACTION_TAKE_THE_LOOT
};

enum Points
{
    POINT_FRONT                     = 1,
    POINT_HOME,
    POINT_DOOR,
    POINT_JUMP
};

// The middle of the floor between the three clans.
Position const ArenaCenter = { -4230.0f, -2613.5f, 16.8f, 3.14f };
float const ArenaRadius = 85.0f;
float const FightRange = 110.0f;

Position const XinJumpPoint = { -4296.391f, -2613.577f, 22.325f, 0.0f };
Position const XinDoorPoint = { -4326.0f, -2613.6f, 22.4f, 0.0f };

// Leads a creature's AI to the one who runs the trial.
inline Creature* GetXin(InstanceScript* instance)
{
    return instance ? instance->GetCreature(DATA_XIN_AT_THE_TRIAL) : nullptr;
}

// What the three clan leaders share: they wait among their clan, step forward, fight, and give up at 10 percent.
struct ClanLeaderAI : public ScriptedAI
{
    ClanLeaderAI(Creature* creature, Position const& front, uint8 idleText) : ScriptedAI(creature),
        _instance(creature->GetInstanceScript()), _summons(creature), _front(front), _idleText(idleText)
    {
        DCPandariaMGP::MakeSteadfast(me);
    }

    void Reset() override
    {
        events.Reset();
        _summons.DespawnAll();
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToPC(true);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_STEP_FORWARD:
                if (_phase == Phase::Waiting)
                    StepForward();
                break;
            case ACTION_STOP_FIGHT:
                EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                break;
            case ACTION_TALK_IDLE:
                DCPandaria::SayIfText(me, _idleText);
                break;
            case ACTION_TALK_AFTERMATH:
                DCPandaria::SayIfText(me, SAY_AFTERMATH);
                break;
            case ACTION_TALK_AFTERMATH_2:
                DCPandaria::SayIfText(me, SAY_KUAI_AFTERMATH_2);
                break;
            default:
                break;
        }
    }

    void AttackStart(Unit* who) override
    {
        if (_phase == Phase::Fighting)
            ScriptedAI::AttackStart(who);
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_FRONT && _phase == Phase::SteppingForward)
            BeginFight();
        else if (type == POINT_MOTION_TYPE && id == POINT_HOME)
            me->SetFacingTo(me->GetHomePosition().GetOrientation());
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        if (_phase == Phase::Fighting && me->HealthBelowPctDamaged(10, damage))
            _phase = Phase::GivingUp;

        // The hit that ends it comes from anywhere, an aura tick included: UpdateAI does the rest.
        if (_phase != Phase::Fighting)
            damage = 0;
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_SLAY);
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_phase == Phase::SteppingForward)
        {
            _phase = Phase::Waiting;
            events.Reset();
            me->GetMotionMaster()->MovePoint(POINT_HOME, me->GetHomePosition());
        }
        else if (_phase == Phase::Fighting)
        {
            _phase = Phase::Waiting;
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            ScriptedAI::EnterEvadeMode(why);
        }
        else
            return;

        DCPandariaMGP::SendAction(GetXin(_instance), ACTION_LEADER_WON);
    }

    void UpdateAI(uint32 diff) override
    {
        switch (_phase)
        {
            case Phase::Waiting:
            case Phase::Beaten:
                events.Update(diff);
                while (uint32 const eventId = events.ExecuteEvent())
                    HandleQuietEvent(eventId);
                return;
            case Phase::SteppingForward:
                // Something may have kept him from his place.
                if (_stepTimer <= diff)
                    BeginFight();
                else
                    _stepTimer -= diff;
                return;
            case Phase::GivingUp:
                GiveUp();
                return;
            case Phase::Fighting:
                break;
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);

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

protected:
    virtual void ScheduleFight() = 0;
    virtual void HandleEvent(uint32 eventId) = 0;
    virtual void HandleQuietEvent(uint32 /*eventId*/) { }
    virtual void OnGiveUp() { }

    bool HasGivenUp() const { return _phase == Phase::Beaten; }

    // Anybody but the one in front of him, if there is anybody else.
    Unit* SelectVictim(float range)
    {
        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 1, range, true))
            return target;
        return SelectTarget(SelectTargetMethod::Random, 0, range, true);
    }

    InstanceScript* _instance;
    SummonList _summons;

private:
    enum class Phase : uint8
    {
        Waiting,
        SteppingForward,
        Fighting,
        GivingUp,
        Beaten
    };

    void StepForward()
    {
        _phase = Phase::SteppingForward;
        _stepTimer = 8 * IN_MILLISECONDS;
        events.Reset();
        DCPandaria::SayIfText(me, SAY_INTRO);
        me->GetMotionMaster()->MovePoint(POINT_FRONT, _front);
    }

    void BeginFight()
    {
        _phase = Phase::Fighting;
        me->SetImmuneToPC(false);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
        if (!me->GetVictim())
            if (Player* player = me->SelectNearestPlayer(FightRange))
                AttackStart(player);

        _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        ScheduleFight();
    }

    void GiveUp()
    {
        _phase = Phase::Beaten;
        events.Reset();
        me->InterruptNonMeleeSpells(true);
        me->RemoveAllAuras();
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToPC(true);
        me->CombatStop(true);
        _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        OnGiveUp();
        DCPandaria::SayIfText(me, SAY_DEFEATED);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(POINT_HOME, me->GetHomePosition());
        DCPandariaMGP::SendAction(GetXin(_instance), ACTION_LEADER_GAVE_UP);
    }

    Position const _front;
    uint8 const _idleText;
    Phase _phase = Phase::Waiting;
    uint32 _stepTimer = 0;
};

// 61444 - Ming the Cunning, Clan Harthak
struct boss_ming_the_cunning : public ClanLeaderAI
{
    enum MingEvents
    {
        EVENT_LIGHTNING_BOLT        = 1,
        EVENT_WHIRLING_DERVISH,
        EVENT_MAGNETIC_FIELD
    };

    boss_ming_the_cunning(Creature* creature)
        : ClanLeaderAI(creature, { -4251.8f, -2613.6f, 17.49f, 0.0f }, SAY_IDLE) { }

protected:
    void ScheduleFight() override
    {
        events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 5s);
        events.ScheduleEvent(EVENT_WHIRLING_DERVISH, 20s);
        events.ScheduleEvent(EVENT_MAGNETIC_FIELD, 30s);
    }

    void HandleEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_LIGHTNING_BOLT:
                DoCastVictim(SPELL_LIGHTNING_BOLT);
                events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 5s, 6s);
                break;
            case EVENT_WHIRLING_DERVISH:
                DoCastSelf(SPELL_WHIRLING_DERVISH);
                events.ScheduleEvent(EVENT_WHIRLING_DERVISH, 20s);
                break;
            case EVENT_MAGNETIC_FIELD:
                DoCastSelf(SPELL_MAGNETIC_FIELD);
                events.ScheduleEvent(EVENT_MAGNETIC_FIELD, 30s);
                break;
            default:
                break;
        }
    }
};

// 61626 - Whirling Dervish: circles the arena and throws whoever it runs into.
struct npc_whirling_dervish : public ScriptedAI
{
    npc_whirling_dervish(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_WHIRLING_DERVISH_AURA, true);
        me->DespawnOrUnsummon(16s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_startTimer)
        {
            if (_startTimer > diff)
            {
                _startTimer -= diff;
                return;
            }

            _startTimer = 0;
            float const radius = std::clamp(me->GetExactDist2d(&ArenaCenter), 10.0f, 20.0f);
            me->GetMotionMaster()->MoveCirclePath(ArenaCenter.GetPositionX(), ArenaCenter.GetPositionY(),
                me->GetPositionZ(), radius, roll_chance_i(50), 16);
        }

        for (auto itr = _thrown.begin(); itr != _thrown.end();)
        {
            if (itr->second > diff)
            {
                itr->second -= diff;
                ++itr;
            }
            else
                itr = _thrown.erase(itr);
        }

        if (_checkTimer > diff)
        {
            _checkTimer -= diff;
            return;
        }

        _checkTimer = 250;
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!DCPandariaMGP::CanFight(player) || !me->IsWithinDist(player, 3.0f) || IsThrown(player->GetGUID()))
                continue;

            _thrown.emplace_back(player->GetGUID(), 2 * IN_MILLISECONDS);
            me->CastSpell(player, SPELL_THROW_DAMAGE, true);
            me->CastSpell(player, SPELL_THROW_KNOCK_BACK, true);
        }
    }

private:
    bool IsThrown(ObjectGuid const& guid) const
    {
        return std::any_of(_thrown.begin(), _thrown.end(), [&guid](std::pair<ObjectGuid, uint32> const& entry)
        {
            return entry.first == guid;
        });
    }

    std::vector<std::pair<ObjectGuid, uint32>> _thrown;
    uint32 _startTimer = 2 * IN_MILLISECONDS;
    uint32 _checkTimer = 250;
};

// 61442 - Kuai the Brute, Clan Gurthan, and his quilen
struct boss_kuai_the_brute : public ClanLeaderAI
{
    enum KuaiEvents
    {
        EVENT_CALL_MU_SHIBA         = 1,
        EVENT_SHOCKWAVE,
        EVENT_SHOCKWAVE_STEP
    };

    boss_kuai_the_brute(Creature* creature)
        : ClanLeaderAI(creature, { -4216.0f, -2590.4f, 17.5f, 0.0f }, SAY_KUAI_IDLE) { }

    void Reset() override
    {
        ClanLeaderAI::Reset();
        if (!HasGivenUp())
            events.ScheduleEvent(EVENT_CALL_MU_SHIBA, 2s);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_SHOCKWAVE || target != me)
            return;

        _step = 0;
        events.RescheduleEvent(EVENT_SHOCKWAVE_STEP, 1ms);
    }

protected:
    void ScheduleFight() override
    {
        if (_summons.empty())
            CallMuShiba();

        _summons.DoAction(ACTION_ATTACK);
        events.ScheduleEvent(EVENT_SHOCKWAVE, 15s);
    }

    void OnGiveUp() override
    {
        _summons.DoAction(ACTION_HEEL);
    }

    void HandleQuietEvent(uint32 eventId) override
    {
        if (eventId == EVENT_CALL_MU_SHIBA && _summons.empty())
            CallMuShiba();
    }

    void HandleEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SHOCKWAVE:
                if (Unit* target = SelectVictim(40.0f))
                {
                    DCPandariaMGP::FaceNow(me, target);
                    _angle = me->GetOrientation();
                    DoCastSelf(SPELL_SHOCKWAVE);
                }
                events.ScheduleEvent(EVENT_SHOCKWAVE, 15s);
                break;
            case EVENT_SHOCKWAVE_STEP:
                ThrowUpStep();
                break;
            default:
                break;
        }
    }

private:
    void CallMuShiba()
    {
        Position const home = me->GetHomePosition();
        me->SummonCreature(NPC_MU_SHIBA, home.GetPositionX() + 3.0f, home.GetPositionY() + 2.0f, home.GetPositionZ(),
            home.GetOrientation(), TEMPSUMMON_MANUAL_DESPAWN);
    }

    // The ground breaks open before him, 10 yards a step.
    void ThrowUpStep()
    {
        float const inner = 10.0f * float(_step);
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!DCPandariaMGP::CanFight(player) || std::fabs(player->GetPositionZ() - me->GetPositionZ()) > 4.0f)
                continue;

            float const distance = me->GetExactDist2d(player);
            if (distance < inner || distance >= inner + 10.0f)
                continue;

            float const turn = std::fabs(std::remainder(me->GetAngle(player) - _angle, 2.0f * float(M_PI)));
            if (turn <= float(M_PI) / 10.0f)
                player->KnockbackFrom(me->GetPositionX(), me->GetPositionY(), 3.0f, 25.0f);
        }

        if (++_step < 6)
            events.ScheduleEvent(EVENT_SHOCKWAVE_STEP, 200ms);
    }

    float _angle = 0.0f;
    uint8 _step = 0;
};

// 61453 - Mu'Shiba: leaps at somebody and holds him down.
struct npc_mu_shiba : public ScriptedAI
{
    enum MuShibaEvents
    {
        EVENT_LEAP                  = 1,
        EVENT_RAVAGE,
        EVENT_TEAR
    };

    npc_mu_shiba(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaMGP::MakeSteadfast(me);
    }

    void Reset() override
    {
        events.Reset();
        if (!_attacking)
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetImmuneToPC(true);
        }
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_ATTACK)
        {
            _attacking = true;
            me->SetFaction(FACTION_MONSTER);
            me->SetImmuneToPC(false);
            me->SetReactState(REACT_AGGRESSIVE);
            DoZoneInCombat();
            events.ScheduleEvent(EVENT_LEAP, 7s);
        }
        else if (action == ACTION_HEEL)
        {
            _attacking = false;
            me->InterruptNonMeleeSpells(true);
            me->CombatStop(true);
            Reset();
            me->GetMotionMaster()->MovePoint(0, me->GetHomePosition());
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_attacking || !UpdateVictim())
            return;

        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_LEAP:
                    if (Unit* target = SelectPrey())
                    {
                        _preyGUID = target->GetGUID();
                        me->GetMotionMaster()->MoveJump(target->GetPosition(), 30.0f, 8.0f);
                        events.ScheduleEvent(EVENT_RAVAGE, 1500ms);
                    }
                    events.ScheduleEvent(EVENT_LEAP, 25s);
                    break;
                case EVENT_RAVAGE:
                    if (Unit* target = ObjectAccessor::GetUnit(*me, _preyGUID))
                    {
                        DoCast(target, SPELL_RAVAGE);
                        events.ScheduleEvent(EVENT_TEAR, 2s);
                    }
                    break;
                case EVENT_TEAR:
                {
                    Unit* target = ObjectAccessor::GetUnit(*me, _preyGUID);
                    if (!target || !target->IsAlive() || !me->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                        break;

                    me->CastSpell(target, SPELL_RAVAGE_DAMAGE, true);
                    events.ScheduleEvent(EVENT_TEAR, 2s);
                    break;
                }
                default:
                    break;
            }
        }

        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoMeleeAttackIfReady();
    }

private:
    Unit* SelectPrey()
    {
        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 1, 40.0f, true))
            return target;
        return SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true);
    }

    ObjectGuid _preyGUID;
    bool _attacking = false;
};

// 61445 - Haiyan the Unstoppable, Clan Kargesh
struct boss_haiyan_the_unstoppable : public ClanLeaderAI
{
    enum HaiyanEvents
    {
        EVENT_TRAUMATIC_BLOW        = 1,
        EVENT_CONFLAGRATE,
        EVENT_METEOR
    };

    boss_haiyan_the_unstoppable(Creature* creature)
        : ClanLeaderAI(creature, { -4215.8f, -2636.8f, 17.5f, 0.0f }, SAY_IDLE) { }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_METEOR)
            me->CastSpell(target, SPELL_METEOR_DAMAGE, true);
    }

protected:
    void ScheduleFight() override
    {
        events.ScheduleEvent(EVENT_TRAUMATIC_BLOW, 10s);
        events.ScheduleEvent(EVENT_CONFLAGRATE, 20s);
        events.ScheduleEvent(EVENT_METEOR, 40s);
    }

    void HandleEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_TRAUMATIC_BLOW:
                DoCastVictim(SPELL_TRAUMATIC_BLOW);
                events.ScheduleEvent(EVENT_TRAUMATIC_BLOW, 20s);
                break;
            case EVENT_CONFLAGRATE:
                if (Unit* target = SelectVictim(100.0f))
                    DoCast(target, SPELL_CONFLAGRATE);
                events.ScheduleEvent(EVENT_CONFLAGRATE, 20s);
                break;
            case EVENT_METEOR:
                if (Unit* target = SelectVictim(100.0f))
                    DoCast(target, SPELL_METEOR);
                events.ScheduleEvent(EVENT_METEOR, 30s, 40s);
                break;
            default:
                break;
        }
    }
};

// 61447, 61449, 61450 and 61549, 61550, 61551 - the clans around the arena
struct npc_adepts : public ScriptedAI
{
    enum CrowdEvents
    {
        EVENT_EMOTE                 = 1,
        EVENT_BLOW,
        EVENT_CALM_DOWN
    };

    npc_adepts(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        events.Reset();
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
    }

    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*mask*/) override
    {
        damage = 0;
    }

    // Whoever comes too close to the first row during a fight is kicked back.
    void MoveInLineOfSight(Unit* who) override
    {
        if (_kickTimer || !who->IsPlayer() || !who->IsAlive() || !me->IsWithinDist(who, 1.0f)
            || !me->HasInArc(float(M_PI), who) || !_instance
            || _instance->GetBossState(DATA_TRIAL_OF_THE_KING) != IN_PROGRESS)
            return;

        _kickTimer = 3 * IN_MILLISECONDS;
        me->HandleEmoteCommand(EMOTE_ONESHOT_KICK);
        DoCast(who, SPELL_KICK, true);
    }

    void DoAction(int32 action) override
    {
        events.Reset();
        switch (action)
        {
            case ACTION_CHEER:
                MoveFromHome(3.0f);
                events.ScheduleEvent(EVENT_EMOTE, 1s, 4s);
                break;
            case ACTION_RETIRE:
                me->HandleEmoteCommand(urand(0, 1) ? EMOTE_ONESHOT_NO : EMOTE_ONESHOT_CRY);
                me->GetMotionMaster()->MovePoint(POINT_HOME, me->GetHomePosition());
                break;
            case ACTION_BRAWL:
                MoveFromHome(frand(8.0f, 14.0f));
                me->SetEmoteState(EMOTE_STATE_READY1H);
                events.ScheduleEvent(EVENT_BLOW, 3s, 5s);
                events.ScheduleEvent(EVENT_CALM_DOWN, 90s, 120s);
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_HOME)
            me->SetFacingTo(me->GetHomePosition().GetOrientation());
    }

    void UpdateAI(uint32 diff) override
    {
        _kickTimer = _kickTimer > diff ? _kickTimer - diff : 0;
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_EMOTE:
                    me->HandleEmoteCommand(Acore::Containers::SelectRandomContainerElement(CheerEmotes));
                    events.ScheduleEvent(EVENT_EMOTE, 4s, 9s);
                    break;
                case EVENT_BLOW:
                    me->HandleEmoteCommand(urand(0, 2) ? EMOTE_ONESHOT_ATTACK1H : EMOTE_ONESHOT_PARRY1H);
                    events.ScheduleEvent(EVENT_BLOW, 1500ms, 3500ms);
                    break;
                case EVENT_CALM_DOWN:
                    events.Reset();
                    me->ClearEmoteState();
                    me->GetMotionMaster()->MovePoint(POINT_HOME, me->GetHomePosition());
                    break;
                default:
                    break;
            }
        }
    }

private:
    static constexpr std::array<Emote, 5> CheerEmotes =
    {
        EMOTE_ONESHOT_CHEER, EMOTE_ONESHOT_APPLAUD, EMOTE_ONESHOT_SHOUT, EMOTE_ONESHOT_LAUGH, EMOTE_ONESHOT_RUDE
    };

    void MoveFromHome(float distance)
    {
        Position const home = me->GetHomePosition();
        me->GetMotionMaster()->MovePoint(POINT_FRONT, home.GetPositionX() + distance * std::cos(home.GetOrientation()),
            home.GetPositionY() + distance * std::sin(home.GetOrientation()), home.GetPositionZ());
    }

    InstanceScript* _instance;
    uint32 _kickTimer = 0;
};

// 64243 - Glintrok Scout: takes what he can carry from the chest and opens the way into the cave.
struct npc_glintrok_scout : public ScriptedAI
{
    enum ScoutEvents
    {
        EVENT_RUN                   = 1,
        EVENT_CHECK_WAY,
        EVENT_HIDE
    };

    npc_glintrok_scout(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetVisible(false);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_TAKE_THE_LOOT)
            return;

        me->SetVisible(true);
        me->SetEmoteState(EMOTE_STATE_USE_STANDING);
        events.ScheduleEvent(EVENT_RUN, 5s);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_RUN:
                    me->ClearEmoteState();
                    DoCastSelf(SPELL_TAKE_THE_LOOT_AND_RUN, true);
                    DCPandariaMGP::FollowPoints(me, Way, FORCED_MOVEMENT_RUN);
                    events.ScheduleEvent(EVENT_CHECK_WAY, 2s);
                    break;
                case EVENT_CHECK_WAY:
                    if (DCPandariaMGP::IsFollowingPoints(me))
                        events.ScheduleEvent(EVENT_CHECK_WAY, 500ms);
                    else
                    {
                        me->GetMotionMaster()->MoveJump(Jump, 15.5f, 10.0f, POINT_JUMP);
                        events.ScheduleEvent(EVENT_HIDE, 4s);
                    }
                    break;
                case EVENT_HIDE:
                    me->SetVisible(false);
                    break;
                default:
                    break;
            }
        }
    }

private:
    static std::vector<Position> const Way;
    static Position const Jump;
};

std::vector<Position> const npc_glintrok_scout::Way =
{
    { -4235.7f, -2672.3f,  17.6f },
    { -4230.0f, -2680.0f,  15.5f },
    { -4226.6f, -2686.2f,  13.9f },
    { -4211.7f, -2688.2f,  11.1f },
    { -4199.6f, -2681.4f,   7.8f },
    { -4194.6f, -2666.6f,   3.7f },
    { -4193.5f, -2643.3f,  -3.5f },
    { -4196.6f, -2626.6f,  -7.7f },
    { -4191.7f, -2596.7f,  -9.3f },
    { -4194.9f, -2574.7f,  -9.5f },
    { -4192.1f, -2552.4f, -20.7f },
    { -4196.7f, -2529.2f, -28.2f },
    { -4218.5f, -2518.3f, -28.2f },
    { -4264.0f, -2519.9f, -39.0f },
    { -4284.3f, -2538.9f, -39.0f }
};

Position const npc_glintrok_scout::Jump = { -4290.06f, -2563.96f, -50.9f, 4.65f };

// 61884 - Xin the Weaponmaster at the trial. He leads it to its end, seen or not.
struct npc_xian_the_weaponmaster_trigger : public ScriptedAI
{
    enum XinEvents
    {
        EVENT_IDLE_TALK             = 1,
        EVENT_LOOK_FOR_CHALLENGERS,
        EVENT_SPEECH_1,
        EVENT_SPEECH_2,
        EVENT_JUMP,
        EVENT_TURN,
        EVENT_LEAVE,
        EVENT_NEXT_LEADER,
        EVENT_WIPE_CHECK,
        EVENT_END,
        EVENT_AFTERMATH_1,
        EVENT_AFTERMATH_2,
        EVENT_AFTERMATH_3,
        EVENT_AFTERMATH_4,
        EVENT_BRAWL
    };

    npc_xian_the_weaponmaster_trigger(Creature* creature)
        : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        Acore::Containers::RandomShuffle(_order);
    }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        events.Reset();

        // The first state of a boss counts as loading: without this the doors don't move at the first pull.
        if (_instance->GetBossState(DATA_TRIAL_OF_THE_KING) == TO_BE_DECIDED)
            _instance->SetBossState(DATA_TRIAL_OF_THE_KING, NOT_STARTED);

        if (_instance->IsBossDone(DATA_TRIAL_OF_THE_KING))
        {
            me->SetVisible(false);
            return;
        }

        me->GetMotionMaster()->MoveRandom(5.0f);
        events.ScheduleEvent(EVENT_IDLE_TALK, 5s, 25s);
        events.ScheduleEvent(EVENT_LOOK_FOR_CHALLENGERS, 2s);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_DOOR)
            me->SetVisible(false);
    }

    void DoAction(int32 action) override
    {
        if (!_fighting)
            return;

        if (action == ACTION_LEADER_GAVE_UP)
        {
            _fighting = false;
            SendToClan(_order[_beaten], ACTION_RETIRE);
            if (++_beaten < _order.size())
                events.ScheduleEvent(EVENT_NEXT_LEADER, 11s);
            else
            {
                events.CancelEvent(EVENT_WIPE_CHECK);
                events.ScheduleEvent(EVENT_END, 3s);
            }
        }
        else if (action == ACTION_LEADER_WON)
        {
            SendToClan(_order[_beaten], ACTION_RETIRE);
            LoseChallengers();
        }
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_IDLE_TALK:
                    TalkIdle();
                    events.ScheduleEvent(EVENT_IDLE_TALK, 15s, 25s);
                    break;
                case EVENT_LOOK_FOR_CHALLENGERS:
                    if (!HasChallengers())
                        events.ScheduleEvent(EVENT_LOOK_FOR_CHALLENGERS, 1s);
                    else if (_speechHeld)
                        CallLeader();
                    else
                    {
                        _speechHeld = true;
                        events.CancelEvent(EVENT_IDLE_TALK);
                        events.ScheduleEvent(EVENT_SPEECH_1, 3400ms);
                    }
                    break;
                case EVENT_SPEECH_1:
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MoveIdle();
                    DCPandaria::SayIfText(me, SAY_XIN_SPEECH_1);
                    events.ScheduleEvent(EVENT_SPEECH_2, 11s);
                    break;
                case EVENT_SPEECH_2:
                    DCPandaria::SayIfText(me, SAY_XIN_SPEECH_2);
                    events.ScheduleEvent(EVENT_JUMP, 5s);
                    break;
                case EVENT_JUMP:
                    me->GetMotionMaster()->MoveJump(XinJumpPoint, 45.0f, 25.0f, POINT_JUMP);
                    events.ScheduleEvent(EVENT_TURN, 2800ms);
                    events.ScheduleEvent(EVENT_LEAVE, 8s);
                    break;
                case EVENT_TURN:
                    me->SetFacingTo(6.25f);
                    break;
                case EVENT_LEAVE:
                    me->GetMotionMaster()->MovePoint(POINT_DOOR, XinDoorPoint, FORCED_MOVEMENT_RUN);
                    events.ScheduleEvent(EVENT_NEXT_LEADER, 1400ms);
                    break;
                case EVENT_NEXT_LEADER:
                    CallLeader();
                    break;
                case EVENT_WIPE_CHECK:
                    if (DCPandariaMGP::IsWipe(me->GetMap(), ArenaCenter, FightRange))
                    {
                        // A leader in a fight reports it himself.
                        if (_fighting)
                            DCPandariaMGP::SendAction(_instance->GetCreature(_order[_beaten]), ACTION_STOP_FIGHT);
                        else
                            LoseChallengers();
                    }
                    else
                        events.ScheduleEvent(EVENT_WIPE_CHECK, 2s);
                    break;
                case EVENT_END:
                    EndTrial();
                    break;
                case EVENT_AFTERMATH_1:
                    DCPandariaMGP::SendAction(_instance->GetCreature(DATA_KUAI), ACTION_TALK_AFTERMATH);
                    events.ScheduleEvent(EVENT_AFTERMATH_2, 10s);
                    break;
                case EVENT_AFTERMATH_2:
                    DCPandariaMGP::SendAction(_instance->GetCreature(DATA_MING), ACTION_TALK_AFTERMATH);
                    events.ScheduleEvent(EVENT_AFTERMATH_3, 14s);
                    break;
                case EVENT_AFTERMATH_3:
                    DCPandariaMGP::SendAction(_instance->GetCreature(DATA_HAIYAN), ACTION_TALK_AFTERMATH);
                    events.ScheduleEvent(EVENT_AFTERMATH_4, 13s);
                    break;
                case EVENT_AFTERMATH_4:
                    DCPandariaMGP::SendAction(_instance->GetCreature(DATA_KUAI), ACTION_TALK_AFTERMATH_2);
                    events.ScheduleEvent(EVENT_BRAWL, 4800ms);
                    break;
                case EVENT_BRAWL:
                    for (uint32 const leader : _order)
                        SendToClan(leader, ACTION_BRAWL);
                    break;
                default:
                    break;
            }
        }
    }

private:
    bool HasChallengers() const
    {
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player const* player = ref.GetSource();
            if (DCPandariaMGP::CanFight(player) && player->IsWithinDist2d(&ArenaCenter, 40.0f)
                && std::fabs(player->GetPositionZ() - ArenaCenter.GetPositionZ()) < 8.0f)
                return true;
        }

        return false;
    }

    void TalkIdle()
    {
        uint32 const speaker = Acore::Containers::SelectRandomContainerElement(_order);
        if (speaker == _lastSpeaker || !me->SelectNearestPlayer(150.0f))
            return;

        _lastSpeaker = speaker;
        DCPandariaMGP::SendAction(_instance->GetCreature(speaker), ACTION_TALK_IDLE);
    }

    void CallLeader()
    {
        _instance->SetBossState(DATA_TRIAL_OF_THE_KING, IN_PROGRESS);
        DCPandariaMGP::GatherBots(me->GetMap(), ArenaCenter, ArenaRadius, 10.0f);
        events.RescheduleEvent(EVENT_WIPE_CHECK, 2s);

        _fighting = true;
        SendToClan(_order[_beaten], ACTION_CHEER);

        // Without him the trial would never end.
        Creature* leader = _instance->GetCreature(_order[_beaten]);
        if (leader && leader->IsAlive())
            DCPandariaMGP::SendAction(leader, ACTION_STEP_FORWARD);
        else
            DoAction(ACTION_LEADER_GAVE_UP);
    }

    void LoseChallengers()
    {
        _fighting = false;
        events.Reset();
        _instance->SetBossState(DATA_TRIAL_OF_THE_KING, NOT_STARTED);
        events.ScheduleEvent(EVENT_LOOK_FOR_CHALLENGERS, 15s);
    }

    void EndTrial()
    {
        _instance->SetBossState(DATA_TRIAL_OF_THE_KING, DONE);
        me->GetMap()->UpdateEncounterState(ENCOUNTER_CREDIT_CAST_SPELL, SPELL_TRIAL_CREDIT, me);
        DCPandariaMGP::SendAction(_instance->GetCreature(DATA_TRIAL_SCOUT), ACTION_TAKE_THE_LOOT);
        events.ScheduleEvent(EVENT_AFTERMATH_1, 10s);
    }

    void SendToClan(uint32 leader, int32 action)
    {
        uint32 entries[2] = { NPC_GURTHAN_SCRAPPER, NPC_GURTHAN_SCRAPPER_2 };
        if (leader == DATA_MING)
        {
            entries[0] = NPC_HARTHAK_ADEPT;
            entries[1] = NPC_HARTHAK_ADEPT_2;
        }
        else if (leader == DATA_HAIYAN)
        {
            entries[0] = NPC_KARGESH_GRUNT;
            entries[1] = NPC_KARGESH_GRUNT_2;
        }

        for (uint32 const entry : entries)
        {
            std::list<Creature*> crowd;
            me->GetCreatureListWithEntryInGrid(crowd, entry, 250.0f);
            for (Creature* creature : crowd)
                DCPandariaMGP::SendAction(creature, action);
        }
    }

    InstanceScript* _instance;
    std::array<uint32, 3> _order = { DATA_MING, DATA_KUAI, DATA_HAIYAN };
    std::size_t _beaten = 0;
    uint32 _lastSpeaker = 0;
    bool _speechHeld = false;
    bool _fighting = false;
};

// 120100 - Magnetic Field: pulls everybody around Ming in, three times and from further away each time.
class spell_magnetic_field : public AuraScript
{
    PrepareAuraScript(spell_magnetic_field);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGNETIC_PULL });
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        float radius = 0.0f;
        switch (aurEff->GetTickNumber())
        {
            case 1:
                radius = 15.0f;
                break;
            case 4:
                radius = 25.0f;
                break;
            case 7:
                radius = 40.0f;
                break;
            default:
                return;
        }

        Unit* ming = GetTarget();
        for (auto const& ref : ming->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (DCPandariaMGP::CanFight(player) && player->IsWithinDist(ming, radius)
                && !player->IsWithinDist(ming, 8.0f))
                player->CastSpell(ming->GetPositionX(), ming->GetPositionY(), ming->GetPositionZ(),
                    SPELL_MAGNETIC_PULL, true);
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_magnetic_field::HandlePeriodic, EFFECT_1,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 120160 - Conflagrate: the victim burns and runs about; whoever is next to him at the end burns as well.
class spell_haiyan_conflagrate : public AuraScript
{
    PrepareAuraScript(spell_haiyan_conflagrate);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_CONFLAGRATE_BURN });
    }

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Unit* caster = GetCaster())
            caster->CastSpell(GetTarget(), SPELL_CONFLAGRATE_BURN, true);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* caster = GetCaster();
        if (!caster || GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Unit* victim = GetTarget();
        for (auto const& ref : victim->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (player != victim && DCPandariaMGP::CanFight(player) && player->IsWithinDist(victim, 5.0f))
                caster->CastSpell(player, SPELL_CONFLAGRATE_BURN, true);
        }
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_haiyan_conflagrate::HandleApply, EFFECT_0, SPELL_AURA_MOD_CONFUSE,
            AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_haiyan_conflagrate::HandleRemove, EFFECT_0,
            SPELL_AURA_MOD_CONFUSE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 120196 - Meteor: everybody it hits takes his share.
class spell_haiyan_meteor : public SpellScript
{
    PrepareSpellScript(spell_haiyan_meteor);

    void CountTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            return !target->IsPlayer();
        });
        _targets = uint32(targets.size());
    }

    void ShareDamage()
    {
        if (_targets > 1)
            SetHitDamage(GetHitDamage() / int32(_targets));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_haiyan_meteor::CountTargets, EFFECT_0,
            TARGET_UNIT_DEST_AREA_ENEMY);
        OnHit += SpellHitFn(spell_haiyan_meteor::ShareDamage);
    }

    uint32 _targets = 0;
};
}

void AddSC_boss_trial_of_the_king_dc()
{
    using namespace MogushanPalace;
    using namespace MogushanPalace::Trial;
    RegisterMGPCreatureAI(npc_xian_the_weaponmaster_trigger);
    RegisterMGPCreatureAI(boss_ming_the_cunning);
    RegisterMGPCreatureAI(npc_whirling_dervish);
    RegisterMGPCreatureAI(boss_kuai_the_brute);
    RegisterMGPCreatureAI(npc_mu_shiba);
    RegisterMGPCreatureAI(boss_haiyan_the_unstoppable);
    RegisterMGPCreatureAI(npc_adepts);
    RegisterMGPCreatureAI(npc_glintrok_scout);
    RegisterSpellScript(spell_magnetic_field);
    RegisterSpellScript(spell_haiyan_conflagrate);
    RegisterSpellScript(spell_haiyan_meteor);
}
