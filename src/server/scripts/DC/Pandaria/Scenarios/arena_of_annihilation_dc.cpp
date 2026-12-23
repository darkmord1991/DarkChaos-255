/*
 * Arena of Annihilation (map 1031): the fighters.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/Pandaria/Scenarios/ArenaOfAnnihiliation/arena_of_annihiliation.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   npc_aoa_scar_shell                 creature 63311
 *   npc_aoa_jol_grum                   creature 63312
 *   npc_aoa_little_liuyang             creature 63313
 *   npc_aoa_circling_fire              creatures 63539 (Flamecoaxing Spirit) and 63534 (Flame Wall)
 *   npc_aoa_chagan_firehoof            creature 63318
 *   npc_aoa_batu                       creature 63872
 *   npc_aoa_trailblaze                 creature 63544
 *   npc_aoa_cloudbender_kobo           creature 63316
 *   npc_aoa_satay_byu                  creature 64281
 *   npc_aoa_maki_waterblade            creature 64280
 *
 * The fights:
 *   Scar-Shell       Crushing Bite; Stone Spin: he rolls through the arena in his shell and is dizzy afterwards.
 *   Jol'Grum         gets angry when he has to walk; Headbutt; jumps to the middle and slams everybody away.
 *   Little Liuyang   stands in the middle. Fireballs, a line of flames, and walls of fire that circle around him with
 *                    their spirits. A dead spirit takes its walls along; without spirits the lava around him ends.
 *   Chagan Firehoof  comes on his yak Batu, who fights too. Trailblaze: a charge with four trails of fire; Hammer Time.
 *   Final challenger Cloudbender Kobo (kicks, twisters), Satay Byu (jumps at somebody and strikes quickly) or
 *                    Maki Waterblade (Whirlpool, Crashing Slash).
 *
 * DC deltas vs LoA:
 *   * One base class for walking in, starting and leaving. A fighter who has beaten everybody is gone: the instance
 *     calls him again. Nobody has to make the first step, he attacks after some seconds.
 *   * Spell scripts are replaced by the fighters' own AI: MoP's spells carry more effects than this client knows.
 *   * Scar-Shell rolls straight across (LoA looks for random points until one fits, without an end).
 *   * Jol'Grum gets angry after two seconds on his feet, not at the first step.
 *   * Three walls of fire per spirit instead of six, they leave a ring around Liuyang and the edge free; spirits and
 *     lava end by themselves. Playerbots do not walk out of fire.
 *   * Kobo really uses Cyclone Kick and Flying Serpent Kick again (LoA schedules a spell id instead of the event).
 *   * Maki's whirlpool does not pull: this client has no movement forces.
 */

#include "Creature.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include "arena_of_annihilation_dc.h"
#include <cmath>

namespace ArenaOfAnnihilation
{
enum Points
{
    POINT_CENTER                    = 1,
    POINT_ROLL,
    POINT_CIRCLE,
    POINT_TRAIL,
    POINT_JUMP
};

Position GetArenaPoint(float angle, float distance)
{
    return { ArenaCenter.GetPositionX() + distance * std::cos(angle),
        ArenaCenter.GetPositionY() + distance * std::sin(angle), ArenaCenter.GetPositionZ(), angle };
}

Player* GetNearestLivingPlayer(Creature const* creature)
{
    Player* nearest = nullptr;
    for (auto const& ref : creature->GetMap()->GetPlayers())
        if (Player* player = ref.GetSource())
            if (player->IsAlive() && !player->IsGameMaster()
                && (!nearest || creature->GetExactDist2dSq(player) < creature->GetExactDist2dSq(nearest)))
                nearest = player;

    return nearest;
}

// Comes in through the door, fights, and is gone when he has won.
struct ArenaFighterAI : public BossAI
{
    ArenaFighterAI(Creature* creature, uint32 bossId) : BossAI(creature, bossId)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_ENTER)
            return;

        // If he does not get there
        _arrival.Schedule(25s, [this](TaskContext const& /*context*/) { BeginFight(); });
        ComeIn();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_CENTER)
            BeginFight();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        scheduler.Schedule(3s, [this](TaskContext context)
        {
            if (GetNearestLivingPlayer(me))
                context.Repeat();
            else
                EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
        });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
        me->DespawnOrUnsummon(2s);
    }

    void JustDied(Unit* killer) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::JustDied(killer);
    }

    void UpdateAI(uint32 diff) override
    {
        _arrival.Update(diff);
        BossAI::UpdateAI(diff);
    }

protected:
    virtual void ComeIn()
    {
        me->GetMotionMaster()->MovePoint(POINT_CENTER, ArenaCenter);
    }

    virtual void FightBegins() { }

    void BeginFight()
    {
        if (_fightBegun)
            return;

        _fightBegun = true;
        if (!me->IsInDist2d(&ArenaCenter, ArenaRadius))
            me->NearTeleportTo(ArenaCenter.GetPositionX(), ArenaCenter.GetPositionY(), ArenaCenter.GetPositionZ(),
                ArenaCenter.GetOrientation());

        me->SetHomePosition(ArenaCenter);
        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);
        FightBegins();

        _arrival.Schedule(6s, [this](TaskContext context)
        {
            if (!me->IsInCombat())
                if (Player* player = GetNearestLivingPlayer(me))
                    AttackStart(player);
            context.Repeat();
        });
    }

    // Somebody else than the one he is fighting, that one if there is nobody else
    Unit* SelectOther(float distance)
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, distance, true, false);
        return target ? target : me->GetVictim();
    }

private:
    TaskScheduler _arrival;                     // runs outside the fight as well
    bool _fightBegun = false;
};

// 63311 - Scar-Shell
struct npc_aoa_scar_shell : public ArenaFighterAI
{
    enum Spells
    {
        SPELL_CRUSHING_BITE         = 123918,
        SPELL_STONE_SPIN            = 123928,
        SPELL_DIZZY                 = 123930
    };

    enum Events
    {
        EVENT_CRUSHING_BITE         = 1,
        EVENT_STONE_SPIN,
        EVENT_ROLL_ON,
        EVENT_SPIN_END
    };

    npc_aoa_scar_shell(Creature* creature) : ArenaFighterAI(creature, DATA_SCAR_SHELL) { }

    void Reset() override
    {
        _rolling = false;
        ArenaFighterAI::Reset();
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_CRUSHING_BITE, 7s, 13s);
        events.ScheduleEvent(EVENT_STONE_SPIN, 20s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        ArenaFighterAI::OnSpellCast(spell);
        if (spell->Id != SPELL_STONE_SPIN)
            return;

        _rolling = true;
        events.DelayEvents(12s);
        events.ScheduleEvent(EVENT_SPIN_END, 12s);
        RollOn();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        ArenaFighterAI::MovementInform(type, id);
        if (_rolling && type == POINT_MOTION_TYPE && id == POINT_ROLL)
            events.RescheduleEvent(EVENT_ROLL_ON, 200ms);
    }

    // While he rolls he has no victim to run after.
    void UpdateAI(uint32 diff) override
    {
        if (!_rolling)
        {
            ArenaFighterAI::UpdateAI(diff);
            return;
        }

        scheduler.Update(diff);
        events.Update(diff);
        while (uint32 const eventId = events.ExecuteEvent())
            ExecuteEvent(eventId);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CRUSHING_BITE:
                DoCastVictim(SPELL_CRUSHING_BITE);
                events.ScheduleEvent(EVENT_CRUSHING_BITE, 7s, 13s);
                break;
            case EVENT_STONE_SPIN:
                DoCastSelf(SPELL_STONE_SPIN);
                events.ScheduleEvent(EVENT_STONE_SPIN, 29s, 45s);
                break;
            case EVENT_ROLL_ON:
                RollOn();
                break;
            case EVENT_SPIN_END:
                EndSpin();
                break;
            default:
                break;
        }
    }

private:
    // To the other side of the arena, past the middle
    void RollOn()
    {
        float const angle = ArenaCenter.GetAbsoluteAngle(me) + float(M_PI) + frand(-0.8f, 0.8f);
        me->GetMotionMaster()->MovePoint(POINT_ROLL, GetArenaPoint(angle, 34.0f));
    }

    void EndSpin()
    {
        _rolling = false;
        events.CancelEvent(EVENT_ROLL_ON);
        me->RemoveAurasDueToSpell(SPELL_STONE_SPIN);
        me->StopMoving();
        DoCastSelf(SPELL_DIZZY, true);
        if (Unit* victim = me->GetVictim())
            me->GetMotionMaster()->MoveChase(victim);
    }

    bool _rolling = false;
};

// 63312 - Jol'Grum
struct npc_aoa_jol_grum : public ArenaFighterAI
{
    enum Spells
    {
        SPELL_ILL_TEMPERED          = 123933,
        SPELL_ANGRY                 = 123936,
        SPELL_HEADBUTT              = 123931,
        SPELL_SLAM                  = 123934
    };

    enum Events
    {
        EVENT_TEMPER                = 1,
        EVENT_HEADBUTT,
        EVENT_SLAM
    };

    npc_aoa_jol_grum(Creature* creature) : ArenaFighterAI(creature, DATA_JOL_GRUM) { }

    void ScheduleTasks() override
    {
        _steps = 0;
        DoCastSelf(SPELL_ILL_TEMPERED, true);
        events.ScheduleEvent(EVENT_TEMPER, 3s);
        events.ScheduleEvent(EVENT_HEADBUTT, 7s, 13s);
        events.ScheduleEvent(EVENT_SLAM, 20s, 29s);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        // The one he has thrown away is forgotten.
        if (spell->Id == SPELL_HEADBUTT)
            DoResetThreat(target);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        ArenaFighterAI::MovementInform(type, id);
        if (type == EFFECT_MOTION_TYPE && id == POINT_JUMP)
            DoCastAOE(SPELL_SLAM);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_TEMPER:
                _steps = me->isMoving() ? _steps + 1 : 0;
                if (_steps >= 4 && !me->HasAura(SPELL_ANGRY))
                    DoCastSelf(SPELL_ANGRY, true);
                events.ScheduleEvent(EVENT_TEMPER, 500ms);
                break;
            case EVENT_HEADBUTT:
                DoCastVictim(SPELL_HEADBUTT);
                events.ScheduleEvent(EVENT_HEADBUTT, 7s, 13s);
                break;
            case EVENT_SLAM:
                me->GetMotionMaster()->MoveJump(ArenaCenter, 25.0f, 20.0f, POINT_JUMP);
                events.ScheduleEvent(EVENT_SLAM, 20s, 29s);
                break;
            default:
                break;
        }
    }

private:
    uint8 _steps = 0;
};

// 63313 - Little Liuyang
struct npc_aoa_little_liuyang : public ArenaFighterAI
{
    enum Spells
    {
        SPELL_GROWTH                = 122213,
        SPELL_FIREBALL              = 123958,
        SPELL_FLAMELINE             = 123960,
        SPELL_FLAMELINE_GROUND      = 123959,
        SPELL_FLAME_WALL            = 123966
    };

    enum Events
    {
        EVENT_FIREBALL              = 1,
        EVENT_FLAMELINE,
        EVENT_FLAMELINE_STEP,
        EVENT_FLAME_WALL,
        EVENT_LAVA_END
    };

    npc_aoa_little_liuyang(Creature* creature) : ArenaFighterAI(creature, DATA_LITTLE_LIUYANG)
    {
        me->SetCombatMovement(false);
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_FIREBALL, 3s, 5s);
        events.ScheduleEvent(EVENT_FLAMELINE, 12s, 18s);
        events.ScheduleEvent(EVENT_FLAME_WALL, 30s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        ArenaFighterAI::OnSpellCast(spell);
        if (spell->Id == SPELL_FLAMELINE)
        {
            _lineLength = 0.0f;
            events.ScheduleEvent(EVENT_FLAMELINE_STEP, 100ms);
        }
        else if (spell->Id == SPELL_FLAME_WALL)
        {
            float const angle = frand(0.0f, 2.0f * float(M_PI));
            for (uint8 i = 0; i < 3; ++i)
                me->SummonCreature(NPC_FLAMECOAXING_SPIRIT, GetArenaPoint(angle + i * 2.0f * float(M_PI) / 3.0f, 14.5f),
                    TEMPSUMMON_TIMED_DESPAWN, 35 * IN_MILLISECONDS);
            events.ScheduleEvent(EVENT_LAVA_END, 20s);
        }
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        for (ObjectGuid const& guid : summons)
            if (guid != summon->GetGUID())
                if (Creature* other = ObjectAccessor::GetCreature(*me, guid))
                    if (other->GetEntry() == NPC_FLAMECOAXING_SPIRIT && other->IsAlive())
                        return;

        me->RemoveAurasDueToSpell(SPELL_FLAME_WALL);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FIREBALL:
                if (!me->HasAura(SPELL_FLAMELINE))
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        DoCast(target, SPELL_FIREBALL);
                events.ScheduleEvent(EVENT_FIREBALL, 3s, 5s);
                break;
            case EVENT_FLAMELINE:
                // The line goes where the target stood when he began.
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                {
                    _lineAngle = me->GetAbsoluteAngle(target);
                    DoCast(target, SPELL_FLAMELINE);
                }
                events.ScheduleEvent(EVENT_FLAMELINE, 20s, 35s);
                break;
            case EVENT_FLAMELINE_STEP:
                _lineLength += 4.0f;
                if (_lineLength > ArenaRadius - 4.0f)
                {
                    me->RemoveAurasDueToSpell(SPELL_FLAMELINE);
                    break;
                }
                me->CastSpell(me->GetPositionX() + _lineLength * std::cos(_lineAngle),
                    me->GetPositionY() + _lineLength * std::sin(_lineAngle), ArenaCenter.GetPositionZ(),
                    SPELL_FLAMELINE_GROUND, true);
                events.ScheduleEvent(EVENT_FLAMELINE_STEP, 250ms);
                break;
            case EVENT_FLAME_WALL:
                DoCastSelf(SPELL_FLAME_WALL);
                events.ScheduleEvent(EVENT_FLAME_WALL, 50s);
                break;
            case EVENT_LAVA_END:
                me->RemoveAurasDueToSpell(SPELL_FLAME_WALL);
                break;
            default:
                break;
        }
    }

protected:
    void FightBegins() override
    {
        DoCastSelf(SPELL_GROWTH, true);
    }

private:
    float _lineAngle = 0.0f;
    float _lineLength = 0.0f;
};

// 63539 - Flamecoaxing Spirit and 63534 - Flame Wall: they go round Little Liuyang, the walls in a row behind them
struct npc_aoa_circling_fire : public ScriptedAI
{
    npc_aoa_circling_fire(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _summoner = summoner->GetGUID();
        _radius = me->GetExactDist2d(&ArenaCenter);
        _angle = ArenaCenter.GetAbsoluteAngle(me);
        _isWall = me->GetEntry() == NPC_FLAME_WALL;

        if (!_isWall)
            for (uint8 i = 1; i <= 3; ++i)
                me->SummonCreature(NPC_FLAME_WALL, GetArenaPoint(_angle, _radius + i * 4.5f), TEMPSUMMON_TIMED_DESPAWN,
                    35 * IN_MILLISECONDS);

        scheduler.Schedule(2s, [this](TaskContext const& /*context*/) { GoOn(); });
        if (_isWall)
            scheduler.Schedule(1s, [this](TaskContext context)
            {
                Creature const* spirit = ObjectAccessor::GetCreature(*me, _summoner);
                if (spirit && spirit->IsAlive())
                    context.Repeat();
                else
                    me->DespawnOrUnsummon();
            });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_CIRCLE)
            scheduler.Schedule(1ms, [this](TaskContext const& /*context*/) { GoOn(); });
    }

    // Neither attacks nor evades
    void AttackStart(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    // One round takes the same time on every circle, so the row stays a row.
    void GoOn()
    {
        float const RoundsPerSecond = 0.022f;
        _angle += float(M_PI) / 8.0f;
        me->GetMotionMaster()->MovePoint(POINT_CIRCLE, GetArenaPoint(_angle, _radius), FORCED_MOVEMENT_NONE,
            _radius * 2.0f * float(M_PI) * RoundsPerSecond, false);
    }

    ObjectGuid _summoner;
    float _radius = 0.0f;
    float _angle = 0.0f;
    bool _isWall = false;
};

// 63318 - Chagan Firehoof
struct npc_aoa_chagan_firehoof : public ArenaFighterAI
{
    enum Spells
    {
        SPELL_TRAILBLAZE            = 123969,
        SPELL_HAMMER_TIME           = 123974
    };

    enum Events
    {
        EVENT_TRAILBLAZE            = 1,
        EVENT_HAMMER_TIME
    };

    npc_aoa_chagan_firehoof(Creature* creature) : ArenaFighterAI(creature, DATA_CHAGAN_FIREHOOF) { }

    // Batu has carried him to the middle.
    void SetData(uint32 type, uint32 /*data*/) override
    {
        if (type == POINT_CENTER)
            BeginFight();
    }

    void ScheduleTasks() override
    {
        if (Creature* batu = ObjectAccessor::GetCreature(*me, _batu))
            DoZoneInCombat(batu);

        events.ScheduleEvent(EVENT_HAMMER_TIME, 7s, 13s);
        events.ScheduleEvent(EVENT_TRAILBLAZE, 17s, 24s);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_TRAILBLAZE)
            return;

        for (uint8 i = 0; i < 4; ++i)
            me->SummonCreature(NPC_TRAILBLAZE, target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                me->GetAbsoluteAngle(target) + i * float(M_PI) / 2.0f, TEMPSUMMON_TIMED_DESPAWN, 7 * IN_MILLISECONDS);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_TRAILBLAZE:
                DoCast(SelectOther(60.0f), SPELL_TRAILBLAZE);
                events.ScheduleEvent(EVENT_TRAILBLAZE, 17s, 24s);
                break;
            case EVENT_HAMMER_TIME:
                DoCastVictim(SPELL_HAMMER_TIME);
                events.ScheduleEvent(EVENT_HAMMER_TIME, 7s, 13s);
                break;
            default:
                break;
        }
    }

protected:
    void ComeIn() override
    {
        Creature* batu = me->SummonCreature(NPC_BATU, *me);
        if (!batu)
        {
            ArenaFighterAI::ComeIn();
            return;
        }

        _batu = batu->GetGUID();
        me->EnterVehicle(batu, 0);
        batu->GetMotionMaster()->MovePoint(POINT_CENTER, ArenaCenter);
    }

    void FightBegins() override
    {
        me->ExitVehicle();
        if (Creature* batu = ObjectAccessor::GetCreature(*me, _batu))
        {
            batu->SetHomePosition(ArenaCenter);
            batu->SetImmuneToAll(false);
            batu->SetReactState(REACT_AGGRESSIVE);
        }
    }

private:
    ObjectGuid _batu;
};

// 63872 - Batu
struct npc_aoa_batu : public ScriptedAI
{
    enum Spells
    {
        SPELL_YAK_BASH              = 120077
    };

    enum Events
    {
        EVENT_YAK_BASH              = 1
    };

    npc_aoa_batu(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_CENTER)
            return;

        if (TempSummon const* summon = me->ToTempSummon())
            if (Creature* chagan = summon->GetSummonerCreatureBase())
                chagan->AI()->SetData(POINT_CENTER, 0);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_YAK_BASH, 7s, 14s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (events.ExecuteEvent())
        {
            DoCastVictim(SPELL_YAK_BASH);
            events.ScheduleEvent(EVENT_YAK_BASH, 7s, 14s);
        }

        DoMeleeAttackIfReady();
    }
};

// 63544 - Trailblaze: runs away from the place of the charge and sets the ground on fire
struct npc_aoa_trailblaze : public ScriptedAI
{
    enum Misc
    {
        SPELL_TRAILBLAZE_FIRE       = 123976
    };

    npc_aoa_trailblaze(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        float const angle = me->GetOrientation();
        me->GetMotionMaster()->MovePoint(POINT_TRAIL, me->GetPositionX() + 18.0f * std::cos(angle),
            me->GetPositionY() + 18.0f * std::sin(angle), me->GetPositionZ(), FORCED_MOVEMENT_NONE, 7.0f, angle, false);

        scheduler.Schedule(100ms, [this](TaskContext context)
        {
            DoCastSelf(SPELL_TRAILBLAZE_FIRE, true);
            if (context.GetRepeatCounter() < 4)
                context.Repeat(600ms);
        });
    }

    void AttackStart(Unit* /*who*/) override { }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// 63316 - Cloudbender Kobo
struct npc_aoa_cloudbender_kobo : public ArenaFighterAI
{
    enum Spells
    {
        SPELL_CYCLONE_KICK          = 125579,
        SPELL_FLYING_SERPENT_KICK   = 127806,
        SPELL_SERPENT_KICK_HIT      = 127807,
        SPELL_TWISTER               = 131683,
        SPELL_TWISTER_WIND          = 131693
    };

    enum Events
    {
        EVENT_CYCLONE_KICK          = 1,
        EVENT_SERPENT_KICK,
        EVENT_TWISTER
    };

    npc_aoa_cloudbender_kobo(Creature* creature) : ArenaFighterAI(creature, DATA_FINAL_CHALLENGER) { }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_TWISTER, 4s, 12s);
        events.ScheduleEvent(EVENT_SERPENT_KICK, 9s, 16s);
        events.ScheduleEvent(EVENT_CYCLONE_KICK, 18s, 31s);
    }

    void JustSummoned(Creature* summon) override
    {
        ArenaFighterAI::JustSummoned(summon);
        if (summon->GetEntry() != NPC_TWISTER)
            return;

        summon->SetReactState(REACT_PASSIVE);
        summon->CastSpell(summon, SPELL_TWISTER_WIND, true);
        summon->GetMotionMaster()->MoveRandom(7.0f);
        summon->DespawnOrUnsummon(15s);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_FLYING_SERPENT_KICK)
            DoCast(target, SPELL_SERPENT_KICK_HIT, true);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_CYCLONE_KICK:
                DoCastSelf(SPELL_CYCLONE_KICK);
                events.ScheduleEvent(EVENT_CYCLONE_KICK, 18s, 31s);
                break;
            case EVENT_SERPENT_KICK:
                DoCast(SelectOther(40.0f), SPELL_FLYING_SERPENT_KICK);
                events.ScheduleEvent(EVENT_SERPENT_KICK, 12s, 18s);
                break;
            case EVENT_TWISTER:
                DoCast(SelectOther(40.0f), SPELL_TWISTER);
                events.ScheduleEvent(EVENT_TWISTER, 16s, 19s);
                break;
            default:
                break;
        }
    }
};

// 64281 - Satay Byu
struct npc_aoa_satay_byu : public ArenaFighterAI
{
    enum Spells
    {
        SPELL_SPEED_OF_JINJA_HIT    = 125509
    };

    enum Events
    {
        EVENT_JUMP_AT               = 1,
        EVENT_STRIKE,
        EVENT_STRIKES_END
    };

    npc_aoa_satay_byu(Creature* creature) : ArenaFighterAI(creature, DATA_FINAL_CHALLENGER), _isStriking(false) { }

    void Reset() override
    {
        ArenaFighterAI::Reset();
        _isStriking = false;
    }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_JUMP_AT, 9s, 14s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        ArenaFighterAI::MovementInform(type, id);
        if (type != EFFECT_MOTION_TYPE || id != POINT_JUMP || !me->IsInCombat())
            return;

        _isStriking = true;
        events.ScheduleEvent(EVENT_STRIKE, 500ms);
        events.ScheduleEvent(EVENT_STRIKES_END, 5s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_JUMP_AT:
                // He stays with this one until the strikes are over.
                if (Unit* target = SelectOther(40.0f))
                {
                    me->GetThreatMgr().FixateTarget(target);
                    me->GetMotionMaster()->MoveJump(target->GetPosition(), 25.0f, 9.0f, POINT_JUMP);
                }
                events.ScheduleEvent(EVENT_JUMP_AT, 13s, 20s);
                break;
            case EVENT_STRIKE:
                if (!_isStriking)
                    break;
                if (Unit* victim = me->GetVictim())
                    if (me->IsWithinMeleeRange(victim))
                        DoCast(victim, SPELL_SPEED_OF_JINJA_HIT, true);
                events.ScheduleEvent(EVENT_STRIKE, 500ms);
                break;
            case EVENT_STRIKES_END:
                _isStriking = false;
                me->GetThreatMgr().ClearFixate();
                break;
            default:
                break;
        }
    }

private:
    bool _isStriking;
};

// 64280 - Maki Waterblade
struct npc_aoa_maki_waterblade : public ArenaFighterAI
{
    enum Spells
    {
        SPELL_WHIRLPOOL             = 125564,
        SPELL_CRASHING_SLASH        = 125568
    };

    enum Events
    {
        EVENT_WHIRLPOOL             = 1,
        EVENT_CRASHING_SLASH
    };

    npc_aoa_maki_waterblade(Creature* creature) : ArenaFighterAI(creature, DATA_FINAL_CHALLENGER) { }

    void ScheduleTasks() override
    {
        events.ScheduleEvent(EVENT_CRASHING_SLASH, 6500ms);
        events.ScheduleEvent(EVENT_WHIRLPOOL, 15s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_WHIRLPOOL:
                DoCastSelf(SPELL_WHIRLPOOL);
                events.ScheduleEvent(EVENT_WHIRLPOOL, 40s);
                break;
            case EVENT_CRASHING_SLASH:
                if (!me->HasAura(SPELL_WHIRLPOOL))
                    DoCastVictim(SPELL_CRASHING_SLASH);
                events.ScheduleEvent(EVENT_CRASHING_SLASH, 7s);
                break;
            default:
                break;
        }
    }
};
}

using namespace ArenaOfAnnihilation;

void AddSC_arena_of_annihilation()
{
    RegisterAoACreatureAI(npc_aoa_scar_shell);
    RegisterAoACreatureAI(npc_aoa_jol_grum);
    RegisterAoACreatureAI(npc_aoa_little_liuyang);
    RegisterAoACreatureAI(npc_aoa_circling_fire);
    RegisterAoACreatureAI(npc_aoa_chagan_firehoof);
    RegisterAoACreatureAI(npc_aoa_batu);
    RegisterAoACreatureAI(npc_aoa_trailblaze);
    RegisterAoACreatureAI(npc_aoa_cloudbender_kobo);
    RegisterAoACreatureAI(npc_aoa_satay_byu);
    RegisterAoACreatureAI(npc_aoa_maki_waterblade);
}
