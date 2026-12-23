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
 * Scarlet Monastery of Pandaria (map 1004): Commander Durand and High Inquisitor Whitemane in the chapel.
 *
 * Ported from Legends of Azeroth Pandaria 5.4.8
 * (src/server/scripts/EasternKingdoms/ScarletMonastery/boss_high_inqusitior_whitemane.cpp at 02665d9f).
 * LoA is GPL-2.0-or-later; its copyright holders are listed in its THANKS.md.
 *
 *   boss_commander_durand                  creature 60040
 *   boss_high_inquisitor_whitemane_mop     creature 2303977 (MoP's 3977; map 189 holds that entry)
 *   npc_scm_hooded_crusader_outro          creature 64842
 *   spell_scm_blades_of_the_anointed       126787
 *
 * The fight: Durand comes first, with Flash of Steel and Dashing Strike. When he falls he only lies there: the door
 * opens and Whitemane runs in. At half of her health she puts everybody to sleep, walks to him and raises him with full
 * health; then both fight. She heals, and Mass Resurrection raises the crusade's dead around her: interrupt it.
 *
 * DC deltas vs LoA:
 *   * Every step has a time limit, so the fight goes on when one of the two cannot get to its place.
 *   * She raises him by script. The spell 9232 belongs to the old dungeon: its condition names that Mograine.
 *   * The blow that brings her to half, and the one that fells him, count for the players, who would get no loot
 *     otherwise.
 *   * Dashing Strike hits who stands in the way; LoA hit the one he picked.
 *   * Heal restores a share of the health: the amount of the spell is made for the heroic mode.
 *   * One without the other: with Durand dead for good she stands there to be attacked and raises nobody; with her
 *     dead he dies at the first fall. When one gives up, the other does too.
 *   * The blades of quest 31514 also work when her corpse is gone. Playerbots, who do not use them, get the credit at
 *     her death.
 */

#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../pandaria_script_helpers.h"
#include "scarlet_monastery_mop_dc.h"
#include <algorithm>

namespace ScarletMonasteryMoP::Chapel
{
enum Texts
{
    SAY_DURAND_AGGRO                = 0,
    SAY_DURAND_DASH                 = 1,

    SAY_WHITEMANE_AGGRO             = 0,
    SAY_WHITEMANE_DEATH             = 1,
    SAY_WHITEMANE_SLAY              = 2,
    SAY_WHITEMANE_RESURRECTION      = 3,

    SAY_CRUSADER_DONE               = 0,
    SAY_CRUSADER_DECEPTION          = 1,
    SAY_CRUSADER_LILIAN             = 2,
    SAY_CRUSADER_BLADES             = 3
};

enum Spells
{
    // Durand
    SPELL_FLASH_OF_STEEL            = 115629,
    SPELL_DASHING_STRIKE            = 115739,
    SPELL_DASHING_STRIKE_VANISH     = 115676,

    // Whitemane
    SPELL_SMITE                     = 114848,
    SPELL_HEAL                      = 36678,
    SPELL_MASS_RESURRECTION         = 113134,
    SPELL_DEEP_SLEEP                = 9256,
    SPELL_POWER_WORD_SHIELD         = 22187
};

enum Points
{
    POINT_CHAPEL                    = 1,
    POINT_DURAND                    = 2,
    POINT_DASH                      = 3,
    POINT_CORPSE                    = 4
};

float const FightRange = 80.0f;
float const SmiteRange = 25.0f;
float const CorpseRange = 40.0f;
std::size_t const CorpseLimit = 5;

uint8 const Flashes = 6;
uint8 const Dashes = 6;
float const DashRange = 40.0f;
float const DashSpeed = 60.0f;
float const DashWidth = 2.5f;

float const BladesRange = 10.0f;
float const ChapelRange = 60.0f;
uint32 const BladesTime = 30;                       // seconds

uint32 const FlagsOut = UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE;

// 60040 - Commander Durand
struct boss_commander_durand : public BossAI
{
    enum Events
    {
        EVENT_FLASH_OF_STEEL        = 1,
        EVENT_DASHING_STRIKE,
        EVENT_DASH
    };

    boss_commander_durand(Creature* creature) : BossAI(creature, DATA_DURAND) { }

    void Reset() override
    {
        _Reset();
        _lying = false;
        _raised = false;
        _dashing = false;
        _count = 0;
        me->RemoveUnitFlag(UnitFlags(FlagsOut));
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->SetReactState(REACT_AGGRESSIVE);
        me->RemoveAurasDueToSpell(SPELL_DASHING_STRIKE_VANISH);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_DURAND_AGGRO);
        ScheduleFight();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        BossAI::EnterEvadeMode(why);
        if (instance)
            DCPandariaSCM::SendAction(instance->GetCreature(DATA_WHITEMANE), ACTION_RESET);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_REVIVE:
                if (!_lying)
                    break;
                _lying = false;
                _raised = true;
                me->SetFullHealth();
                me->SetStandState(UNIT_STAND_STATE_STAND);
                me->RemoveUnitFlag(UnitFlags(FlagsOut));
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat();
                ScheduleFight();
                break;
            case ACTION_FALL:
                if (_lying)
                {
                    _raised = true;
                    DCPandariaSCM::KillForPlayers(me);
                }
                break;
            case ACTION_RESET:
                if (me->IsEngaged())
                    EnterEvadeMode(EVADE_REASON_OTHER);
                break;
            default:
                break;
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_raised && !_dashing)
            return;

        if (_lying || _dashing)
        {
            damage = 0;
            return;
        }

        if (damage < me->GetHealth())
            return;

        Creature* whitemane = instance ? instance->GetCreature(DATA_WHITEMANE) : nullptr;
        if (!whitemane || !whitemane->IsAlive())
            return;

        me->LowerPlayerDamageReq(me->GetHealth());
        damage = 0;
        LieDown(whitemane);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        // He can die without the fall before it only by a command; she must not stay behind her door then
        if (instance)
        {
            instance->SetData(DATA_WHITEMANE_DOOR, 1);
            DCPandariaSCM::SendAction(instance->GetCreature(DATA_WHITEMANE), ACTION_INTRO);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (_lying)
        {
            // Nobody came for him, because she was still on her way home: start over
            Creature* whitemane = instance ? instance->GetCreature(DATA_WHITEMANE) : nullptr;
            if (!whitemane || !whitemane->IsAlive() || !whitemane->IsEngaged())
                EnterEvadeMode(EVADE_REASON_OTHER);
            return;
        }

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FLASH_OF_STEEL:
                    if (Unit* target = SelectTarget(SelectTargetMethod::MaxDistance, 0, FightRange, true))
                        DoCast(target, SPELL_FLASH_OF_STEEL);
                    if (++_count < Flashes)
                        events.Repeat(500ms, 1s);
                    else
                        _count = 0;
                    break;
                case EVENT_DASHING_STRIKE:
                    Talk(SAY_DURAND_DASH);
                    events.Reset();
                    _count = 0;
                    _dashing = true;
                    me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                    me->SetReactState(REACT_PASSIVE);
                    me->AttackStop();
                    DoCastSelf(SPELL_DASHING_STRIKE_VANISH, true);
                    events.ScheduleEvent(EVENT_DASH, 500ms);
                    break;
                case EVENT_DASH:
                    if (_count++ < Dashes)
                    {
                        Dash();
                        events.Repeat(500ms, 1s);
                        break;
                    }
                    _count = 0;
                    _dashing = false;
                    me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                    ScheduleFight();
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (!_dashing)
            DoMeleeAttackIfReady();
    }

private:
    void ScheduleFight()
    {
        events.Reset();
        _count = 0;
        events.ScheduleEvent(EVENT_FLASH_OF_STEEL, 9s);
        events.ScheduleEvent(EVENT_DASHING_STRIKE, 24s, 25s);
    }

    void LieDown(Creature* whitemane)
    {
        _lying = true;
        events.Reset();
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->InterruptNonMeleeSpells(true);
        me->RemoveAllAurasOnDeath();
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->StopMoving();
        me->SetHealth(1);
        me->SetUnitFlag(UnitFlags(FlagsOut));
        me->RemoveAllAttackers();
        me->SetStandState(UNIT_STAND_STATE_DEAD);

        instance->SetData(DATA_WHITEMANE_DOOR, 1);
        DCPandariaSCM::SendAction(whitemane, ACTION_INTRO);
    }

    // Through a random player to a spot behind them; everybody in the way is hit
    void Dash()
    {
        std::vector<Player*> const targets = DCPandariaSCM::PlayersInSight(me, DashRange);
        if (targets.empty())
            return;

        Player* target = targets[urand(0, uint32(targets.size()) - 1)];
        Position const from = me->GetPosition();
        Position const to = target->GetFirstCollisionPosition(4.0f,
            Position::NormalizeOrientation(me->GetAngle(target) - target->GetOrientation()));

        for (Player* player : targets)
            if (player == target || DistanceToLine(player, from, to) < DashWidth)
                DoCast(player, SPELL_DASHING_STRIKE, true);

        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveCharge(to.GetPositionX(), to.GetPositionY(), to.GetPositionZ(), DashSpeed,
            POINT_DASH, nullptr, true);
    }

    static float DistanceToLine(Position const* point, Position const& from, Position const& to)
    {
        float const dx = to.GetPositionX() - from.GetPositionX();
        float const dy = to.GetPositionY() - from.GetPositionY();
        float const lengthSq = dx * dx + dy * dy;
        float part = 0.0f;
        if (lengthSq > 0.0f)
            part = std::clamp(((point->GetPositionX() - from.GetPositionX()) * dx
                + (point->GetPositionY() - from.GetPositionY()) * dy) / lengthSq, 0.0f, 1.0f);

        return point->GetExactDist2d(from.GetPositionX() + part * dx, from.GetPositionY() + part * dy);
    }

    uint8 _count = 0;
    bool _lying = false;
    bool _raised = false;
    bool _dashing = false;
};

// 2303977 - High Inquisitor Whitemane
struct boss_high_inquisitor_whitemane_mop : public BossAI
{
    enum Events
    {
        EVENT_ARRIVED               = 1,
        EVENT_SMITE,
        EVENT_HEAL,
        EVENT_MASS_RESURRECTION,

        EVENT_DEEP_SLEEP,
        EVENT_AT_DURAND,
        EVENT_REVIVE
    };

    enum class Stage : uint8
    {
        Waiting,
        Arriving,
        Fighting,
        Reviving
    };

    boss_high_inquisitor_whitemane_mop(Creature* creature) : BossAI(creature, DATA_WHITEMANE) { }

    void Reset() override
    {
        _Reset();
        _stage = Stage::Waiting;
        _slept = false;

        // With Durand dead for good nobody would call her
        bool const alone = instance && instance->IsBossDone(DATA_DURAND);
        if (alone)
        {
            me->RemoveUnitFlag(UnitFlags(FlagsOut));
            me->SetReactState(REACT_AGGRESSIVE);
        }
        else
        {
            me->SetUnitFlag(UnitFlags(FlagsOut));
            me->SetReactState(REACT_PASSIVE);
        }

        if (instance)
            instance->SetData(DATA_WHITEMANE_DOOR, alone);
    }

    void AttackStart(Unit* who) override
    {
        if (!me->HasReactState(REACT_PASSIVE))
            AttackStartCaster(who, SmiteRange);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_WHITEMANE_AGGRO);
        if (_stage == Stage::Waiting)
            StartFight(20s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        BossAI::EnterEvadeMode(why);
        if (instance)
            DCPandariaSCM::SendAction(instance->GetCreature(DATA_DURAND), ACTION_RESET);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_INTRO:
                if (_stage != Stage::Waiting || me->IsEngaged())
                    break;
                _stage = Stage::Arriving;
                DoZoneInCombat();
                if (!me->IsEngaged())
                {
                    // Nobody is left to fight: Durand gives up with his next update
                    Reset();
                    break;
                }
                me->GetMotionMaster()->MovePoint(POINT_CHAPEL, ChapelPos);
                events.ScheduleEvent(EVENT_ARRIVED, 12s);
                break;
            case ACTION_RESET:
                if (me->IsEngaged())
                    EnterEvadeMode(EVADE_REASON_OTHER);
                break;
            default:
                break;
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (_stage == Stage::Reviving)
        {
            damage = std::min(damage, me->GetHealth() - 1);
            return;
        }

        if (_slept || !me->HealthBelowPctDamaged(50, damage))
            return;

        _slept = true;
        if (Creature* durand = instance ? instance->GetCreature(DATA_DURAND) : nullptr)
            if (durand->IsAlive())
            {
                me->LowerPlayerDamageReq(std::min(damage, me->GetHealth()));
                damage = 0;
                _stage = Stage::Reviving;
                events.Reset();
                events.ScheduleEvent(EVENT_DEEP_SLEEP, 1ms);
                me->SetReactState(REACT_PASSIVE);
                me->AttackStop();
                me->InterruptNonMeleeSpells(true);
            }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (id == POINT_CHAPEL && _stage == Stage::Arriving)
            events.RescheduleEvent(EVENT_ARRIVED, 1ms);
        else if (id == POINT_DURAND && _stage == Stage::Reviving && !_atDurand)
            events.RescheduleEvent(EVENT_AT_DURAND, 1ms);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_WHITEMANE_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        Talk(SAY_WHITEMANE_DEATH);

        if (instance)
            DCPandariaSCM::SendAction(instance->GetCreature(DATA_DURAND), ACTION_FALL);

        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (DCPandariaSCM::IsBot(player) && player->GetQuestStatus(QUEST_UNTO_DUST) == QUEST_STATUS_INCOMPLETE)
                    player->KilledMonsterCredit(NPC_BLADES_CREDIT);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ARRIVED:
                    me->RemoveUnitFlag(UnitFlags(FlagsOut));
                    me->SetReactState(REACT_AGGRESSIVE);
                    StartFight(20s);
                    break;
                case EVENT_SMITE:
                    DoCastVictim(SPELL_SMITE);
                    events.Repeat(2600ms, 3s);
                    break;
                case EVENT_HEAL:
                    CastHeal();
                    events.Repeat(9s, 13s);
                    break;
                case EVENT_MASS_RESURRECTION:
                    if (DCPandariaSCM::CrusadeCorpses(me, CorpseRange, 1).empty())
                    {
                        events.Repeat(5s);
                        break;
                    }
                    DoCastSelf(SPELL_MASS_RESURRECTION);            // ten seconds
                    events.Repeat(20s);
                    break;
                case EVENT_DEEP_SLEEP:
                    WalkToDurand();
                    break;
                case EVENT_AT_DURAND:
                    _atDurand = true;
                    if (Creature* durand = instance->GetCreature(DATA_DURAND))
                        DCPandariaSCM::FaceNow(me, durand);
                    Talk(SAY_WHITEMANE_RESURRECTION);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_SPELL_CAST_OMNI);
                    events.ScheduleEvent(EVENT_REVIVE, 2s);
                    break;
                case EVENT_REVIVE:
                    DCPandariaSCM::SendAction(instance->GetCreature(DATA_DURAND), ACTION_REVIVE);
                    instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_DEEP_SLEEP);
                    me->SetReactState(REACT_AGGRESSIVE);
                    DoZoneInCombat();
                    StartFight(10s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        if (_stage == Stage::Fighting)
            DoMeleeAttackIfReady();
    }

private:
    void StartFight(Milliseconds massResurrection)
    {
        _stage = Stage::Fighting;
        events.Reset();
        events.ScheduleEvent(EVENT_SMITE, 500ms);
        events.ScheduleEvent(EVENT_HEAL, 9s, 13s);
        events.ScheduleEvent(EVENT_MASS_RESURRECTION, massResurrection);
    }

    void WalkToDurand()
    {
        _atDurand = false;
        DoCastSelf(SPELL_DEEP_SLEEP, true);
        me->CastCustomSpell(SPELL_POWER_WORD_SHIELD, SPELLVALUE_BASE_POINT0, int32(me->CountPctFromMaxHealth(5)), me,
            true);
        me->GetMotionMaster()->Clear();
        if (Creature* durand = instance->GetCreature(DATA_DURAND))
            me->GetMotionMaster()->MovePoint(POINT_DURAND,
                durand->GetNearPosition(2.0f, frand(0.0f, 2.0f * float(M_PI))));
        events.ScheduleEvent(EVENT_AT_DURAND, 7s);
    }

    // On herself or on him: about three parts in a hundred
    void CastHeal()
    {
        Unit* target = me;
        if (roll_chance_i(50))
            if (Creature* durand = instance->GetCreature(DATA_DURAND))
                if (durand->IsAlive() && durand->IsInCombat() && !durand->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
                    target = durand;

        // The spell adds up to 22,501 to it
        me->CastCustomSpell(SPELL_HEAL, SPELLVALUE_BASE_POINT0, int32(target->CountPctFromMaxHealth(2)), target, false);
    }

    Stage _stage = Stage::Waiting;
    bool _slept = false;
    bool _atDurand = false;
};

// 64842 - Hooded Crusader: takes the blades out of Whitemane's corpse and tells who is under the hood
struct npc_scm_hooded_crusader_outro : public ScriptedAI
{
    enum Events
    {
        EVENT_SAY_DECEPTION         = 1,
        EVENT_SAY_LILIAN,
        EVENT_SAY_BLADES
    };

    npc_scm_hooded_crusader_outro(Creature* creature) : ScriptedAI(creature),
        _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != DATA_BLADES_USED || _told)
            return;

        _told = true;
        Position corpsePos = ChapelPos;
        if (Creature* whitemane = _instance ? _instance->GetCreature(DATA_WHITEMANE) : nullptr)
            if (whitemane->getDeathState() == DeathState::Corpse)
                corpsePos = whitemane->GetPosition();

        for (uint32 entry : { GO_BLADE_UNQUENCHABLE, GO_BLADE_PROVIDENCE })
            me->SummonGameObject(entry, corpsePos.GetPositionX(), corpsePos.GetPositionY(), corpsePos.GetPositionZ(),
                corpsePos.GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, BladesTime);

        // Two yards short of the corpse, on her side of it
        float const angle = corpsePos.GetAngle(me);
        me->GetMotionMaster()->MovePoint(POINT_CORPSE, corpsePos.GetPositionX() + 2.0f * std::cos(angle),
            corpsePos.GetPositionY() + 2.0f * std::sin(angle), corpsePos.GetPositionZ());
        Talk(SAY_CRUSADER_DONE, ObjectAccessor::GetPlayer(*me, guid));
        _events.ScheduleEvent(EVENT_SAY_DECEPTION, 6s);
        _events.ScheduleEvent(EVENT_SAY_LILIAN, 10s);
        _events.ScheduleEvent(EVENT_SAY_BLADES, 16s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_CORPSE)
            me->SetHomePosition(me->GetPosition());
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        switch (_events.ExecuteEvent())
        {
            case EVENT_SAY_DECEPTION:
                Talk(SAY_CRUSADER_DECEPTION);
                break;
            case EVENT_SAY_LILIAN:
                Talk(SAY_CRUSADER_LILIAN);
                break;
            case EVENT_SAY_BLADES:
                Talk(SAY_CRUSADER_BLADES);
                break;
            default:
                break;
        }
    }

private:
    InstanceScript* _instance;
    EventMap _events;
    bool _told = false;
};

// 126787 - Blades of the Anointed: the item of quest 31514, for Whitemane's corpse
class spell_scm_blades_of_the_anointed : public SpellScript
{
    PrepareSpellScript(spell_scm_blades_of_the_anointed);

    bool Load() override
    {
        return GetCaster()->IsPlayer();
    }

    SpellCastResult CheckCast()
    {
        Player* player = GetCaster()->ToPlayer();
        InstanceScript* instance = player->GetInstanceScript();
        if (!instance || player->GetMapId() != MapScarletMonastery || !instance->IsBossDone(DATA_WHITEMANE))
            return SPELL_FAILED_BAD_TARGETS;

        if (player->GetQuestStatus(QUEST_UNTO_DUST) != QUEST_STATUS_INCOMPLETE)
            return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;

        Creature* whitemane = instance->GetCreature(DATA_WHITEMANE);
        bool const inReach = whitemane && whitemane->getDeathState() == DeathState::Corpse
            ? player->IsWithinDistInMap(whitemane, BladesRange) : player->IsWithinDist3d(&ChapelPos, ChapelRange);

        return inReach ? SPELL_CAST_OK : SPELL_FAILED_OUT_OF_RANGE;
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Player* player = GetCaster()->ToPlayer();
        player->KilledMonsterCredit(NPC_BLADES_CREDIT);

        if (InstanceScript* instance = player->GetInstanceScript())
            if (Creature* crusader = instance->GetCreature(DATA_CRUSADER_OUTRO))
                if (crusader->IsAIEnabled)
                    crusader->AI()->SetGUID(player->GetGUID(), DATA_BLADES_USED);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_scm_blades_of_the_anointed::CheckCast);
        OnEffectHitTarget += SpellEffectFn(spell_scm_blades_of_the_anointed::HandleDummy, EFFECT_0,
            SPELL_EFFECT_DUMMY);
    }
};
}

void AddSC_boss_whitemane_and_durand_dc()
{
    using namespace ScarletMonasteryMoP;
    using namespace ScarletMonasteryMoP::Chapel;

    RegisterSCMCreatureAI(boss_commander_durand);
    RegisterSCMCreatureAI(boss_high_inquisitor_whitemane_mop);
    RegisterSCMCreatureAI(npc_scm_hooded_crusader_outro);
    RegisterSpellScript(spell_scm_blades_of_the_anointed);
}
