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
 * Scholomance of Pandaria (map 1007): Lilian Voss, her soul, and Darkmaster Gandling as far as he is with her.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/Scholomance/boss_lilian_voss.cpp at 02665d9f; Gandling's part from
 * scholomance.cpp beside it). LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_lilian_voss_mop_dc                 creature 59200
 *   npc_lilian_soul_mop_dc                  creature 58791
 *   npc_gandling_intro_mop_dc               creature 58875
 *   spell_lilian_deaths_grasp_mop_dc        111570
 *   spell_lilian_dark_blaze_mop_dc          111585
 *
 * The story: when Jandice Barov is dead, the two are found in Rattlegore's hall. They talk while the group fights the
 * Boneweavers, then he takes her down to the place of his ritual. Who comes there has to fight her.
 * The fight: at half of her health her soul is torn out and fights alone. Beaten, it comes back to her, and both fight
 * on. At the end she breaks free and goes for him; he flees, and she does not die. The chest beside her holds the loot.
 *
 * DC deltas vs LoA:
 *   * She yields: the encounter is credited once, without a death. LoA let her die.
 *   * After a wipe the ritual goes on, and she waits there again. LoA kept no way back to it.
 *   * The talk is one list in Gandling's script and is cut short when the last Boneweaver is dead.
 *   * She walks after her victim like any other boss; LoA nailed her to the floor between two leaps.
 *   * Dark Blaze leaves its fire where the player stands each second, without a creature for each patch.
 *   * The soul is the only target while she lies there, and cannot be hurt any more once it is back.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "scholomance_mop_dc.h"
#include <algorithm>
#include <list>

namespace ScholomanceMoP::Lilian
{
enum Texts
{
    // Lilian Voss in the fight
    SAY_CAPTIVE                     = 0,
    SAY_AGGRO                       = 1,
    SAY_SOUL_BURNS                  = 2,
    SAY_END_IT                      = 3,
    SAY_FREE                        = 4,
    SAY_LEAVE_ME                    = 5,
    // The talk: hers from 6, Gandling's from 0
    SAY_LILIAN_VISITORS             = 6,
    SAY_LILIAN_SICK                 = 7,
    SAY_LILIAN_NEVER                = 8,
    SAY_LILIAN_THROAT               = 9,
    SAY_LILIAN_TONGUE               = 10,
    SAY_LILIAN_RUN                  = 11,
    SAY_GANDLING_VISITORS           = 0,
    SAY_GANDLING_DEATHS             = 1,
    SAY_GANDLING_TIRED              = 2,
    SAY_GANDLING_WEAVING            = 3,
    SAY_GANDLING_MIRROR             = 4,
    SAY_GANDLING_GIFT               = 5,
    SAY_GANDLING_COME               = 6
};

enum Spells
{
    // Lilian Voss
    SPELL_SHADOW_SHIV               = 111775,
    SPELL_DEATHS_GRASP              = 111570,
    SPELL_DEATHS_GRASP_PULL         = 111573,
    SPELL_DARK_BLAZE                = 111585,
    SPELL_DARK_BLAZE_PATCH          = 111628,
    SPELL_SOUL_RIPPED               = 112057,
    SPELL_KNEEL                     = 123821,
    SPELL_SHADOWSTEP                = 127511,

    // Her soul
    SPELL_UNLEASHED_ANGUISH         = 111649,
    SPELL_FIXATE_ANGER              = 115350,

    // Gandling
    SPELL_SOUL_RIP_BEAM             = 112081,
    SPELL_RITUAL                    = 114201,
    SPELL_TELEPORT                  = 41232
};

enum Points
{
    POINT_SHIV                      = 1001,
    POINT_FREE                      = 1002,
    POINT_DOWN                      = 1,
    POINT_DOOR                      = 2,
    POINT_LEAVE                     = 3
};

Position const HallPos = { 205.0f, 90.0f, 108.3f, 4.71f };
float const HallRadius = 55.0f;
Position const DownPos = { 201.25f, 84.80f, 107.76f, 5.68f };
Position const DoorPos = { 261.03f, 132.80f, 113.49f, 1.59f };
Position const LeavePos = { 176.94f, 73.73f, 108.23f, 3.15f };

// He is noticed from the lower floor of the hall only
float const RitualRange = 25.0f;
float const RitualFloorZ = 110.5f;

uint32 const FactionLilian = 2036;              // her template's: a friend of the players
uint32 const FactionEnemy = 14;
uint32 const FlagsOut = UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE;

struct TalkLine
{
    bool lilian;
    uint8 group;
    Milliseconds pause;                         // until the next one
};

TalkLine const Talks[] =
{
    { false, SAY_GANDLING_VISITORS, 4s },
    { true,  SAY_LILIAN_VISITORS,   6s },
    { false, SAY_GANDLING_DEATHS,   5s },
    { true,  SAY_LILIAN_SICK,       5s },
    { false, SAY_GANDLING_TIRED,    4s },
    { true,  SAY_LILIAN_NEVER,      6s },
    { false, SAY_GANDLING_WEAVING,  6s },
    { true,  SAY_LILIAN_THROAT,     6s },
    { false, SAY_GANDLING_MIRROR,   6s },
    { false, SAY_GANDLING_GIFT,     6s },
    { true,  SAY_LILIAN_TONGUE,     4s }
};

// 59200 - Lilian Voss
struct boss_lilian_voss_mop_dc : public BossAI
{
    enum Events
    {
        EVENT_SHADOW_SHIV           = 1,
        EVENT_DEATHS_GRASP,
        EVENT_DARK_BLAZE,
        EVENT_END_IT,
        EVENT_SOUL,
        EVENT_WIPE_CHECK,

        EVENT_PLACE,
        EVENT_KNEEL,
        EVENT_TURN_HOSTILE,
        EVENT_LEAP_AT_GANDLING,
        EVENT_LAST_WORDS
    };

    enum class Stage : uint8
    {
        Waiting,            // in Rattlegore's hall, then at the ritual
        Fighting,
        SoulOut,
        Together,           // the soul is back
        Free
    };

    boss_lilian_voss_mop_dc(Creature* creature) : BossAI(creature, DATA_LILIAN)
    {
        DCPandariaSMC::MakeSteadfast(me);
    }

    void Reset() override
    {
        if (_stage == Stage::Free)
            return;

        // Beaten before the server stopped: she does not come back for a second fight
        if (instance && instance->GetBossState(DATA_LILIAN) == DONE)
        {
            _stage = Stage::Free;
            me->SetImmuneToAll(true);
            me->SetReactState(REACT_PASSIVE);
            me->DespawnOrUnsummon(1ms);
            return;
        }

        _Reset();
        _script.Reset();
        _stage = Stage::Waiting;
        me->SetFaction(FactionLilian);
        me->SetImmuneToAll(true);
        me->RemoveUnitFlag(UnitFlags(FlagsOut));
        me->SetReactState(REACT_PASSIVE);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->RemoveAurasDueToSpell(SPELL_SOUL_RIPPED);

        _script.ScheduleEvent(EVENT_PLACE, 500ms);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        _stage = Stage::Fighting;
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
        DCPandariaSMC::GatherBots(me->GetMap(), HallPos, 40.0f, -1000.0f, 124.0f);
        ScheduleFight();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_stage == Stage::Free)
            return;

        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_CAPTIVE:
                DoCastSelf(SPELL_SHADOWSTEP, true);
                GoToRitual();
                break;
            case ACTION_FIGHT:
                if (_stage != Stage::Waiting)
                    break;
                DCPandaria::SayIfText(me, SAY_CAPTIVE);
                _script.ScheduleEvent(EVENT_TURN_HOSTILE, 5s);
                break;
            case ACTION_RAISED:
                if (_stage != Stage::SoulOut)
                    break;
                _stage = Stage::Together;
                me->RemoveAurasDueToSpell(SPELL_SOUL_RIPPED);
                me->SetStandState(UNIT_STAND_STATE_STAND);
                me->RemoveUnitFlag(UnitFlags(FlagsOut));
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat();
                ScheduleFight();
                break;
            default:
                break;
        }
    }

    // Nothing but a game master's command does that; she must not lie there for ever
    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_LILIAN_SOUL)
            DoAction(ACTION_RAISED);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE)
            return;

        if (id == POINT_SHIV && (_stage == Stage::Fighting || _stage == Stage::Together))
            DoCastAOE(SPELL_SHADOW_SHIV);
        else if (id == POINT_FREE)
            me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK1H);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        switch (_stage)
        {
            case Stage::Fighting:
                if (!me->HealthBelowPctDamaged(50, damage))
                    break;
                damage = std::min(damage, me->GetHealth() - 1);
                LoseSoul();
                break;
            case Stage::Together:
                if (damage < me->GetHealth())
                    break;
                damage = 0;
                BreakFree();
                break;
            default:
                damage = 0;
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _script.Update(diff);
        while (uint32 const eventId = _script.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_PLACE:
                    // After a wipe, or in an instance where the talk is long over
                    if (instance && instance->GetData(DATA_HALL_FREE))
                        GoToRitual();
                    break;
                case EVENT_KNEEL:
                    // Not on the way back to her place
                    if (me->IsInEvadeMode())
                        _script.Repeat(1s);
                    else
                        DoCastSelf(SPELL_KNEEL);
                    break;
                case EVENT_TURN_HOSTILE:
                    TurnHostile();
                    break;
                case EVENT_LEAP_AT_GANDLING:
                    if (Creature* gandling = instance->GetCreature(DATA_GANDLING_INTRO))
                        me->GetMotionMaster()->MoveJump(gandling->GetPositionX(), gandling->GetPositionY(),
                            gandling->GetPositionZ(), 20.0f, 10.0f, POINT_FREE);
                    break;
                case EVENT_LAST_WORDS:
                    DCPandaria::SayIfText(me, SAY_LEAVE_ME);
                    me->SetStandState(UNIT_STAND_STATE_KNEEL);
                    me->DespawnOrUnsummon(20s);
                    break;
                default:
                    break;
            }
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SHADOW_SHIV:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true))
                        me->GetMotionMaster()->MoveJump(target->GetPosition(), 15.0f, 10.0f, POINT_SHIV);
                    events.Repeat(16700ms, 20s);
                    break;
                case EVENT_DEATHS_GRASP:
                    DoCastAOE(SPELL_DEATHS_GRASP);
                    events.ScheduleEvent(EVENT_DARK_BLAZE, 3500ms);
                    events.Repeat(40s);
                    break;
                case EVENT_DARK_BLAZE:
                    DoCastAOE(SPELL_DARK_BLAZE);
                    break;
                case EVENT_END_IT:
                    DCPandaria::SayIfText(me, SAY_END_IT);
                    me->SetStandState(UNIT_STAND_STATE_DEAD);
                    break;
                case EVENT_SOUL:
                    // Without a soul she would lie there for ever
                    if (!me->SummonCreature(NPC_LILIAN_SOUL, me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN))
                    {
                        DoAction(ACTION_RAISED);
                        return;
                    }
                    break;
                case EVENT_WIPE_CHECK:
                    if (IsWipe())
                    {
                        EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                        return;
                    }
                    events.Repeat(3s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_stage == Stage::Fighting || _stage == Stage::Together)
            DoMeleeAttackIfReady();
    }

private:
    // The hall lies south of its door
    bool IsWipe()
    {
        for (Player const* player : DCPandariaSMC::GetFighters(me->GetMap(), HallPos, HallRadius))
            if (player->GetPositionY() < 124.0f)
                return false;

        return true;
    }

    void GoToRitual()
    {
        me->SetHomePosition(RitualLilianPos);
        // On the way home she gets there by herself
        if (!me->IsInEvadeMode() && me->GetExactDist(&RitualLilianPos) > 2.0f)
        {
            Position ritual = RitualLilianPos;
            me->NearTeleportTo(ritual);
        }
        _script.RescheduleEvent(EVENT_KNEEL, 2s);
        if (instance)
            DCPandariaSMC::SendAction(instance->GetCreature(DATA_GANDLING_INTRO), ACTION_RITUAL);
    }

    void TurnHostile()
    {
        me->InterruptNonMeleeSpells(true);
        me->RemoveAurasDueToSpell(SPELL_KNEEL);
        me->RemoveAurasDueToSpell(SPELL_SOUL_RIP_BEAM);
        me->SetImmuneToAll(false);
        me->SetFaction(FactionEnemy);
        me->SetReactState(REACT_AGGRESSIVE);
        DoZoneInCombat();
        // Everybody ran away in the meantime
        if (!me->IsEngaged())
            Reset();
    }

    void ScheduleFight()
    {
        events.Reset();
        events.ScheduleEvent(EVENT_SHADOW_SHIV, 3500ms, 5s);
        events.ScheduleEvent(EVENT_DEATHS_GRASP, 10s);
        events.ScheduleEvent(EVENT_WIPE_CHECK, 5s);
    }

    void LoseSoul()
    {
        _stage = Stage::SoulOut;
        events.Reset();
        events.ScheduleEvent(EVENT_END_IT, 5s);
        events.ScheduleEvent(EVENT_SOUL, 8s);
        events.ScheduleEvent(EVENT_WIPE_CHECK, 5s);
        me->InterruptNonMeleeSpells(true);
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->RemoveAllAuras();
        me->SetUnitFlag(UnitFlags(FlagsOut));
        me->RemoveAllAttackers();
        DoCastSelf(SPELL_SOUL_RIPPED, true);
        DCPandaria::SayIfText(me, SAY_SOUL_BURNS);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(POINT_DOWN, DownPos);
    }

    // The end of the fight: she is defeated, not dead. The encounter counts, and the chest opens with it.
    void BreakFree()
    {
        _stage = Stage::Free;
        _script.Reset();
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->GetMap()->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, NPC_LILIAN, me);
        // Nobody kills her, so the seasonal chest and the other counters of slain bosses hear it from here
        if (Player* victor = me->GetLootRecipient())
            if (victor->IsInMap(me))
                sScriptMgr->OnPlayerCreatureKill(victor, me);

        me->InterruptNonMeleeSpells(true);
        me->RemoveAllAuras();
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->CombatStop(true);
        me->GetThreatMgr().ClearAllThreat();
        me->GetThreatMgr().RemoveMeFromThreatLists();
        EngagementOver();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->StopMoving();
        me->SetRegeneratingHealth(false);
        me->SetFaction(FactionLilian);
        me->SetImmuneToAll(true);

        DCPandaria::SayIfText(me, SAY_FREE);
        DCPandariaSMC::SendAction(instance->GetCreature(DATA_GANDLING_INTRO), ACTION_LEAVE);
        _script.ScheduleEvent(EVENT_LEAP_AT_GANDLING, 1500ms);
        _script.ScheduleEvent(EVENT_LAST_WORDS, 9s);
    }

    EventMap _script;
    Stage _stage = Stage::Waiting;
};

// 58791 - Lilian's Soul
struct npc_lilian_soul_mop_dc : public ScriptedAI
{
    enum Events
    {
        EVENT_FIXATE_ANGER          = 1,
        EVENT_BACK
    };

    npc_lilian_soul_mop_dc(Creature* creature) : ScriptedAI(creature)
    {
        DCPandariaSMC::MakeSteadfast(me);
    }

    // It comes and goes with her
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        DoCastSelf(SPELL_UNLEASHED_ANGUISH, true);
        _events.ScheduleEvent(EVENT_FIXATE_ANGER, 4s, 5s);
        DoZoneInCombat();
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_beaten)
        {
            damage = 0;
            return;
        }

        if (damage < me->GetHealth())
            return;

        damage = 0;
        _beaten = true;
        _events.Reset();
        _events.ScheduleEvent(EVENT_BACK, 4s);
        me->GetThreatMgr().ClearFixate();
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->RemoveAllAuras();
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->StopMoving();
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        switch (_events.ExecuteEvent())
        {
            case EVENT_FIXATE_ANGER:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                {
                    me->GetThreatMgr().FixateTarget(target);
                    me->AddAura(SPELL_FIXATE_ANGER, target);
                }
                _events.Repeat(10s);
                break;
            case EVENT_BACK:
                me->SetFullHealth();
                me->SetReactState(REACT_AGGRESSIVE);
                DoCastSelf(SPELL_UNLEASHED_ANGUISH, true);
                DoZoneInCombat();
                _events.ScheduleEvent(EVENT_FIXATE_ANGER, 4s, 5s);
                if (InstanceScript* instance = me->GetInstanceScript())
                    DCPandariaSMC::SendAction(instance->GetCreature(DATA_LILIAN), ACTION_RAISED);
                break;
            default:
                break;
        }

        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    bool _beaten = false;
};

// 58875 - Darkmaster Gandling, before his own fight
struct npc_gandling_intro_mop_dc : public ScriptedAI
{
    enum Events
    {
        EVENT_PLACE                 = 1,
        EVENT_TALK,
        EVENT_AT_DOOR,
        EVENT_BE_GONE,
        EVENT_BEAM,
        EVENT_WATCH,
        EVENT_WALK_OFF,
        EVENT_VANISH
    };

    npc_gandling_intro_mop_dc(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void Reset() override
    {
        _walking = false;
        _events.Reset();
        if (_instance)
            _events.ScheduleEvent(EVENT_PLACE, 500ms);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_TALK:
                _line = 0;
                _events.Reset();
                _events.ScheduleEvent(EVENT_TALK, 1s);
                break;
            case ACTION_RITUAL:
                GoToRitual();
                break;
            case ACTION_LEAVE:
                _events.Reset();
                me->InterruptNonMeleeSpells(true);
                me->RemoveAurasDueToSpell(SPELL_RITUAL);
                _events.ScheduleEvent(EVENT_WALK_OFF, 4500ms);
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (id == POINT_DOOR && _walking)
            _events.RescheduleEvent(EVENT_AT_DOOR, 1ms);
        else if (id == POINT_LEAVE && _walking)
            _events.RescheduleEvent(EVENT_VANISH, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        switch (_events.ExecuteEvent())
        {
            case EVENT_PLACE:
                // In an instance that was away for a while
                if (_instance->IsBossDone(DATA_LILIAN))
                    me->DespawnOrUnsummon();
                else if (_instance->GetData(DATA_HALL_FREE))
                    GoToRitual();
                break;
            case EVENT_TALK:
                NextLine();
                break;
            case EVENT_AT_DOOR:
                _walking = false;
                DCPandaria::SayIfText(me, SAY_GANDLING_COME);
                DCPandaria::SayIfText(_instance->GetCreature(DATA_LILIAN), SAY_LILIAN_RUN, nullptr, 2s);
                _events.ScheduleEvent(EVENT_BE_GONE, 4s);
                break;
            case EVENT_BE_GONE:
                DoCastSelf(SPELL_TELEPORT, true);
                _instance->SetData(DATA_HALL_FREE, 1);
                GoToRitual();
                DCPandariaSMC::SendAction(_instance->GetCreature(DATA_LILIAN), ACTION_CAPTIVE);
                break;
            case EVENT_BEAM:
                DoCastSelf(SPELL_RITUAL, true);
                if (Creature* lilian = _instance->GetCreature(DATA_LILIAN))
                    DoCast(lilian, SPELL_SOUL_RIP_BEAM, true);
                _events.ScheduleEvent(EVENT_WATCH, 2s);
                break;
            case EVENT_WATCH:
                if (!SomebodyIsNear())
                {
                    _events.Repeat(1s);
                    break;
                }
                DCPandariaSMC::SendAction(_instance->GetCreature(DATA_LILIAN), ACTION_FIGHT);
                break;
            case EVENT_WALK_OFF:
                _walking = true;
                me->GetMotionMaster()->MovePoint(POINT_LEAVE, LeavePos);
                _events.ScheduleEvent(EVENT_VANISH, 9s);
                break;
            case EVENT_VANISH:
                _walking = false;
                DoCastSelf(SPELL_TELEPORT, true);
                me->DespawnOrUnsummon(500ms);
                break;
            default:
                break;
        }
    }

private:
    void NextLine()
    {
        if (_line >= std::size(Talks) || (_line > 1 && IsHallCleared()))
        {
            _walking = true;
            if (Creature* lilian = _instance->GetCreature(DATA_LILIAN))
                lilian->SetFacingToObject(me);
            me->GetMotionMaster()->MovePoint(POINT_DOOR, DoorPos);
            _events.ScheduleEvent(EVENT_AT_DOOR, 9s);
            return;
        }

        TalkLine const& line = Talks[_line++];
        DCPandaria::SayIfText(line.lilian ? _instance->GetCreature(DATA_LILIAN) : me, line.group);
        _events.ScheduleEvent(EVENT_TALK, line.pause);
    }

    bool IsHallCleared()
    {
        std::list<Creature*> weavers;
        me->GetCreatureListWithEntryInGrid(weavers, NPC_BONEWEAVER, 80.0f);
        return std::none_of(weavers.begin(), weavers.end(), [](Creature const* weaver) { return weaver->IsAlive(); });
    }

    void GoToRitual()
    {
        _walking = false;
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->SetHomePosition(RitualGandlingPos);
        if (me->GetExactDist(&RitualGandlingPos) > 2.0f)
        {
            Position ritual = RitualGandlingPos;
            me->NearTeleportTo(ritual);
        }
        _events.Reset();
        _events.ScheduleEvent(EVENT_BEAM, 5s);
    }

    bool SomebodyIsNear() const
    {
        for (Player const* player : DCPandariaSMC::GetFighters(me->GetMap(), RitualGandlingPos, RitualRange))
            if (player->GetPositionZ() < RitualFloorZ)
                return true;

        return false;
    }

    EventMap _events;
    InstanceScript* _instance;
    std::size_t _line = 0;
    bool _walking = false;
};

// 111570 - Death's Grasp: everybody is pulled to her
class spell_lilian_deaths_grasp_mop_dc : public SpellScript
{
    PrepareSpellScript(spell_lilian_deaths_grasp_mop_dc);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DEATHS_GRASP_PULL });
    }

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (caster->GetExactDist2d(target) > 5.0f)
            target->CastSpell(caster->GetPositionX(), caster->GetPositionY(), caster->GetPositionZ(),
                SPELL_DEATHS_GRASP_PULL, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_lilian_deaths_grasp_mop_dc::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 111585 - Dark Blaze: fire is left where its bearer goes
class spell_lilian_dark_blaze_mop_dc : public AuraScript
{
    PrepareAuraScript(spell_lilian_dark_blaze_mop_dc);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DARK_BLAZE_PATCH });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Unit* target = GetTarget();
        if (Unit* caster = GetCaster())
            if (target->IsPlayer())
                caster->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                    SPELL_DARK_BLAZE_PATCH, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_lilian_dark_blaze_mop_dc::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};
}

void AddSC_boss_lilian_voss_mop_dc()
{
    using namespace ScholomanceMoP;
    using namespace ScholomanceMoP::Lilian;

    RegisterSMCCreatureAI(boss_lilian_voss_mop_dc);
    RegisterSMCCreatureAI(npc_lilian_soul_mop_dc);
    RegisterSMCCreatureAI(npc_gandling_intro_mop_dc);
    RegisterSpellScript(spell_lilian_deaths_grasp_mop_dc);
    RegisterSpellScript(spell_lilian_dark_blaze_mop_dc);
}
