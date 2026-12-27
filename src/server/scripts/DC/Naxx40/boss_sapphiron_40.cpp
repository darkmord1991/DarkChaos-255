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
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "naxx40_instance.h"
#include "naxx40_raid_size.h"

enum Yells
{
    EMOTE_AIR_PHASE         = 0,
    EMOTE_GROUND_PHASE      = 1,
    EMOTE_BREATH            = 2,
    EMOTE_ENRAGE            = 3,
    EMOTE_RUNES             = 4
};

enum Spells
{
    // Fight
    SPELL_FROST_AURA                = 947071,
    SPELL_CLEAVE                    = 947009,
    SPELL_TAIL_SWEEP                = 947007,
    SPELL_LIFE_DRAIN                = 947072,
    SPELL_BERSERK                   = 26662,

    // Ice block
    SPELL_ICEBOLT_CAST              = 28526,
    SPELL_ICEBOLT_TRIGGER           = 947069,
    SPELL_FROST_MISSILE             = 30101,
    SPELL_FROST_EXPLOSION           = 947070,

    // Frozen Runes: whoever stands in one when the breath comes is safe
    SPELL_RUNE_WARD                 = 947140,

    // Visuals
    SPELL_SAPPHIRON_DIES            = 29357
};

enum Misc
{
    GO_ICE_BLOCK                    = 181247,

    POINT_CENTER                    = 1
};

enum Events
{
    EVENT_BERSERK                   = 1,
    EVENT_CLEAVE                    = 2,
    EVENT_TAIL_SWEEP                = 3,
    EVENT_LIFE_DRAIN                = 4,
    EVENT_BLIZZARD                  = 5,
    EVENT_FLIGHT_START              = 6,
    EVENT_FLIGHT_LIFTOFF            = 7,
    EVENT_FLIGHT_ICEBOLT            = 8,
    EVENT_FLIGHT_BREATH             = 9,
    EVENT_FLIGHT_RUNE_WARD          = 10,
    EVENT_FLIGHT_SPELL_EXPLOSION    = 11,
    EVENT_FLIGHT_START_LAND         = 12,
    EVENT_LAND                      = 13,
    EVENT_GROUND                    = 14
};

constexpr uint8 FROZEN_RUNES = 3;           // a third of the circle apart, so one is never far away
constexpr float FROZEN_RUNE_DISTANCE = 24.0f;
constexpr float FROZEN_RUNE_RADIUS = 6.0f;

class boss_sapphiron_40 : public CreatureScript
{
public:
    boss_sapphiron_40() : CreatureScript("boss_sapphiron_40") { }

    CreatureAI* GetAI(Creature* pCreature) const override
    {
        return GetNaxxramasAI<boss_sapphiron_40AI>(pCreature);
    }

    struct boss_sapphiron_40AI : public BossAI
    {
        explicit boss_sapphiron_40AI(Creature* c) : BossAI(c, BOSS_SAPPHIRON) { }

        void InitializeAI() override
        {
            if (instance->GetBossState(BOSS_SAPPHIRON) != DONE)
            {
                me->SummonGameObject(GO_SAPPHIRON_BIRTH, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(),
                    0, 0, 0, 0, 0, 0);
                me->SetVisible(false);
                me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);
                ScriptedAI::InitializeAI();
            }
        }

        bool IsInRoom()
        {
            if (me->GetExactDist(3523.5f, -5235.3f, 137.6f) > 100.0f)
            {
                EnterEvadeMode(EVADE_REASON_BOUNDARY);
                return false;
            }
            return true;
        }

        void Reset() override
        {
            BossAI::Reset();
            if (me->IsVisible())
                me->SetReactState(REACT_AGGRESSIVE);

            iceboltCount = 0;
            spawnTimer = 0;
            currentTarget.Clear();
            ClearShelters();
        }

        void EnterEvadeMode(EvadeReason why) override
        {
            StopFlying();
            BossAI::EnterEvadeMode(why);
        }

        void JustEngagedWith(Unit* who) override
        {
            BossAI::JustEngagedWith(who);
            me->SetInCombatWithZone();
            DoCastSelf(SPELL_FROST_AURA, true);
            events.ScheduleEvent(EVENT_BERSERK, 15min);
            events.ScheduleEvent(EVENT_CLEAVE, 5s);
            events.ScheduleEvent(EVENT_TAIL_SWEEP, 10s);
            events.ScheduleEvent(EVENT_LIFE_DRAIN, 17s);
            events.ScheduleEvent(EVENT_BLIZZARD, 17s);
            events.ScheduleEvent(EVENT_FLIGHT_START, 45s);
        }

        void JustDied(Unit* killer) override
        {
            BossAI::JustDied(killer);
            ClearShelters();
            DoCastSelf(SPELL_SAPPHIRON_DIES, true);
        }

        void DoAction(int32 param) override
        {
            if (param == ACTION_SAPPHIRON_BIRTH)
                spawnTimer = 1;
        }

        void MovementInform(uint32 type, uint32 id) override
        {
            if (type == POINT_MOTION_TYPE && id == POINT_CENTER)
                events.ScheduleEvent(EVENT_FLIGHT_LIFTOFF, 500ms);
        }

        void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_ICEBOLT_CAST)
                DoCast(target, SPELL_ICEBOLT_TRIGGER, true);
        }

        bool IsInFrozenRune(WorldObject const* target) const
        {
            return std::any_of(runes.begin(), runes.end(), [target](Position const& rune)
            {
                return target->IsWithinDist2d(&rune, FROZEN_RUNE_RADIUS);
            });
        }

        bool IsValidExplosionTarget(WorldObject const* target) const
        {
            if (IsInFrozenRune(target))
                return false;

            for (ObjectGuid const& guid : blockList)
            {
                if (target->GetGUID() == guid)
                    return false;

                if (Unit* block = ObjectAccessor::GetUnit(*me, guid))
                    if (block->IsInBetween(me, target, 2.0f) && block->IsWithinDist(target, 10.0f))
                        return false;
            }
            return true;
        }

        void UpdateAI(uint32 diff) override
        {
            if (spawnTimer)
            {
                spawnTimer += diff;
                if (spawnTimer >= 21500)
                {
                    me->SetVisible(true);
                    me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                    spawnTimer = 0;
                }
                return;
            }

            if (!IsInRoom() || !UpdateVictim())
                return;

            events.Update(diff);
            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            switch (events.ExecuteEvent())
            {
                case EVENT_BERSERK:
                    Talk(EMOTE_ENRAGE);
                    DoCastSelf(SPELL_BERSERK, true);
                    return;
                case EVENT_CLEAVE:
                    DoCastVictim(SPELL_CLEAVE);
                    events.Repeat(10s);
                    return;
                case EVENT_TAIL_SWEEP:
                    DoCastSelf(SPELL_TAIL_SWEEP);
                    events.Repeat(10s);
                    return;
                case EVENT_LIFE_DRAIN:
                    me->CastCustomSpell(SPELL_LIFE_DRAIN, SPELLVALUE_MAX_TARGETS, Naxx40::ByRaidSize(me, 2, 5),
                        me, false);
                    events.Repeat(24s);
                    return;
                case EVENT_BLIZZARD:
                {
                    Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true);
                    if (Creature* blizzard = me->SummonCreature(NPC_BLIZZARD_40, target ? *target : *me->ToUnit(),
                        TEMPSUMMON_TIMED_DESPAWN, 16000))
                        blizzard->GetMotionMaster()->MoveRandom(40);
                    events.Repeat(Milliseconds(Naxx40::ByRaidSize(me, 9000, 6500)));
                    return;
                }
                case EVENT_FLIGHT_START:
                    if (me->HealthBelowPct(11))
                        return;
                    events.Repeat(45s);
                    events.DelayEvents(35s);
                    me->SetReactState(REACT_PASSIVE);
                    me->AttackStop();
                    me->GetMotionMaster()->MovePoint(POINT_CENTER, me->GetHomePosition());
                    return;
                case EVENT_FLIGHT_LIFTOFF:
                    Talk(EMOTE_AIR_PHASE);
                    me->GetMotionMaster()->MoveIdle();
                    me->SendMeleeAttackStop(me->GetVictim());
                    me->HandleEmoteCommand(EMOTE_ONESHOT_LIFTOFF);
                    me->SetDisableGravity(true);
                    me->SetHover(true);
                    currentTarget.Clear();
                    events.ScheduleEvent(EVENT_FLIGHT_ICEBOLT, 3s);
                    iceboltCount = Naxx40::ByRaidSize(me, 2, 4);
                    return;
                case EVENT_FLIGHT_ICEBOLT:
                {
                    if (Unit* target = ObjectAccessor::GetUnit(*me, currentTarget))
                        SummonShelter(GO_ICE_BLOCK, target->GetPosition());

                    std::vector<Unit*> targets;
                    for (ThreatReference const* ref : me->GetThreatMgr().GetUnsortedThreatList())
                    {
                        Unit* target = ref->GetVictim();
                        if (target->IsPlayer() && target->IsAlive()
                            && std::find(blockList.begin(), blockList.end(), target->GetGUID()) == blockList.end())
                            targets.push_back(target);
                    }

                    if (!targets.empty() && iceboltCount)
                    {
                        Unit* target = Acore::Containers::SelectRandomContainerElement(targets);
                        DoCast(target, SPELL_ICEBOLT_CAST);
                        blockList.push_back(target->GetGUID());
                        currentTarget = target->GetGUID();
                        --iceboltCount;
                        events.ScheduleEvent(EVENT_FLIGHT_ICEBOLT, Seconds(uint32(me->GetExactDist(target) / 13.0f)));
                    }
                    else
                        events.ScheduleEvent(EVENT_FLIGHT_BREATH, 1s);
                    return;
                }
                case EVENT_FLIGHT_BREATH:
                    currentTarget.Clear();
                    Talk(EMOTE_BREATH);
                    Talk(EMOTE_RUNES);
                    SummonFrozenRunes();
                    DoCastSelf(SPELL_FROST_MISSILE);
                    events.ScheduleEvent(EVENT_FLIGHT_RUNE_WARD, 500ms);
                    events.ScheduleEvent(EVENT_FLIGHT_SPELL_EXPLOSION, 8500ms);
                    return;
                case EVENT_FLIGHT_RUNE_WARD:
                    // Only a sign for the player that this is a safe place. The breath asks the runes themselves.
                    me->GetMap()->DoForAllPlayers([this](Player* player)
                    {
                        if (player->IsAlive() && IsInFrozenRune(player))
                            player->CastSpell(player, SPELL_RUNE_WARD, true);
                    });
                    if (!runes.empty())
                        events.Repeat(1s);
                    return;
                case EVENT_FLIGHT_SPELL_EXPLOSION:
                    DoCastSelf(SPELL_FROST_EXPLOSION, true);
                    events.CancelEvent(EVENT_FLIGHT_RUNE_WARD);
                    events.ScheduleEvent(EVENT_FLIGHT_START_LAND, 3s);
                    return;
                case EVENT_FLIGHT_START_LAND:
                    ClearShelters();
                    events.ScheduleEvent(EVENT_LAND, 1s);
                    return;
                case EVENT_LAND:
                    me->HandleEmoteCommand(EMOTE_ONESHOT_LAND);
                    StopFlying();
                    events.ScheduleEvent(EVENT_GROUND, 1500ms);
                    return;
                case EVENT_GROUND:
                    Talk(EMOTE_GROUND_PHASE);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->SetInCombatWithZone();
                    return;
                default:
                    break;
            }
            DoMeleeAttackIfReady();
        }

    private:
        void StopFlying()
        {
            me->SetDisableGravity(false);
            me->SetHover(false);
        }

        void SummonShelter(uint32 entry, Position const& where)
        {
            if (GameObject* shelter = me->SummonGameObject(entry, where.GetPositionX(), where.GetPositionY(),
                where.GetPositionZ(), where.GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, 0))
                shelters.push_back(shelter->GetGUID());
        }

        void SummonFrozenRunes()
        {
            runes.clear();
            Position const& home = me->GetHomePosition();
            float const first = frand(0.0f, 2.0f * float(M_PI) / FROZEN_RUNES);
            for (uint8 i = 0; i < FROZEN_RUNES; ++i)
            {
                float const angle = first + 2.0f * float(M_PI) / FROZEN_RUNES * i;
                float const x = home.GetPositionX() + FROZEN_RUNE_DISTANCE * std::cos(angle);
                float const y = home.GetPositionY() + FROZEN_RUNE_DISTANCE * std::sin(angle);
                float z = home.GetPositionZ();
                me->UpdateGroundPositionZ(x, y, z);
                runes.emplace_back(x, y, z, angle);
                SummonShelter(GO_FROZEN_RUNE_40, runes.back());
            }
        }

        // Ice blocks and runes go, whoever was frozen is free again.
        void ClearShelters()
        {
            for (ObjectGuid const& guid : blockList)
                if (Unit* block = ObjectAccessor::GetUnit(*me, guid))
                    block->RemoveAurasDueToSpell(SPELL_ICEBOLT_TRIGGER);
            blockList.clear();
            runes.clear();

            for (ObjectGuid const& guid : shelters)
                if (GameObject* shelter = ObjectAccessor::GetGameObject(*me, guid))
                    me->RemoveGameObject(shelter, true);
            shelters.clear();
        }

        uint8 iceboltCount{0};
        uint32 spawnTimer{0};
        GuidVector blockList;                   // players in an ice block
        GuidVector shelters;                    // the ice blocks and the runes themselves
        std::vector<Position> runes;
        ObjectGuid currentTarget;
    };
};

// 947070 - Frost Breath: an ice block or a Frozen Rune keeps the blast away.
class spell_naxx40_frost_breath : public SpellScript
{
    PrepareSpellScript(spell_naxx40_frost_breath);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Creature* caster = GetCaster()->ToCreature();
        if (!caster)
            return;

        auto* ai = dynamic_cast<boss_sapphiron_40::boss_sapphiron_40AI*>(caster->AI());
        if (!ai)
            return;

        targets.remove_if([ai](WorldObject* target) { return !ai->IsValidExplosionTarget(target); });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_naxx40_frost_breath::FilterTargets, EFFECT_0,
            TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

void AddSC_boss_sapphiron_40()
{
    new boss_sapphiron_40();
    RegisterSpellScript(spell_naxx40_frost_breath);
}
