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

// Ported from CataTC 4.3.4 (Kalimdor/Firelands/boss_lord_rhyolith.cpp). Timers: BigWigs_Cataclysm / DBM-Cataclysm.
// AC deltas:
//   * No alternate power here: the balance is the number on the aura Balance Bar (98226) of every player, 1 to 50.
//     25 is straight on, less is left, more is right.
//   * The body cannot be selected before phase two (UNIT_FLAG_NOT_SELECTABLE instead of
//     UNIT_FLAG2_UNTARGETABLE_BY_CLIENT), so the feet are what is fought. They have a threat list, or bots would not
//     find them, and a hit on a foot starts the fight.
//   * What turns him is measured per living player instead of 3,000 / 9,000 (see DamagePerPoint).
//   * He steers himself: the movement controller (52659) is not summoned. MovePoint gets his speed as a number,
//     because the templates 54192 and 54199 have the speed of a running creature.
//   * A raid of bots alone cannot steer: there he turns towards the nearest heated volcano himself, as fast as a raid
//     that has all its damage on one foot could turn him.
//   * The body follows the health of the feet directly, and the damage counts for the loot.
//   * The effect CHARGE does not cast its trigger (7, Suicide) here: the script kills the fragment after Meltdown.
//   * Fuse (99875) gives one stack of Obsidian Armor back, CataTC leaves that out.
//   * No anim kit: he sits with the stun emote when his armor breaks.
//   * Molten Armor (98255) is left out: nothing casts it in CataTC, which only takes stacks of it away.

#include "AchievementCriteriaScript.h"
#include "Containers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "firelands.h"
#include <array>
#include <deque>

namespace Firelands::Rhyolith
{
// Numbers to calibrate
// One point of the balance per this much damage a second on one foot more than on the other, per living player. The
// damage counts as CataTC does it: with full armor 1.8 times what the foot loses. With 8,650 damage a second and
// player before the armor (level 130) a raid that is on one foot turns him with 15 of 25 points at first, as Cata's
// 3,000 / 9,000 did, and with all 25 once two volcanoes are broken.
float constexpr DamagePerPoint              = 200.0f;
uint32 constexpr FewestPlayersCounted       = 5;

int32 constexpr BalanceCentre               = 25;       // 0 is all to the left, 50 all to the right
float constexpr GreatestTurn                = static_cast<float>(M_PI) / 4.0f;      // in one second
float constexpr WalkingSpeed                = 2.0f;     // yards a second; Burning Feet doubles it
float constexpr VolcanoRange                = 10.0f;
float constexpr EdgeRange                   = 1.5f;     // so close to the edge he drinks from the lava
float constexpr BotsTurnBackAt              = 32.0f;    // raid of bots without a heated volcano: from the middle
float constexpr AggroRange                  = 40.0f;

int32 constexpr FullArmor                   = 80;       // stacks, 1 percent each
int32 constexpr ArmorPerVolcano             = 16;
uint32 constexpr ArmorFragments             = 5;        // heroic, per heated volcano
uint32 constexpr FragmentsOfRhyolith        = 5;
uint32 constexpr LavaStrikes10              = 3;
uint32 constexpr LavaStrikes25              = 6;

Milliseconds constexpr SteersEvery          = 1s;
Milliseconds constexpr BalanceEvery         = 500ms;
Milliseconds constexpr HealthEvery          = 5s;
Milliseconds constexpr LooksForVolcanoEvery = 500ms;
Milliseconds constexpr HeatedVolcanoNormal  = 40s;
Milliseconds constexpr HeatedVolcanoHeroic  = 25500ms;
Milliseconds constexpr StompPhaseOne        = 30s;
Milliseconds constexpr StompPhaseTwo        = 13s;

enum Texts
{
    SAY_ENGAGE                      = 0,
    SAY_CONCUSSIVE_STOMP            = 1,
    EMOTE_DRINK_MAGMA               = 2,
    SAY_HEATED_VOLCANO              = 3,
    EMOTE_ARMOR_WEAKENED            = 4,
    SAY_ARMOR_WEAKENED              = 5,
    EMOTE_ARMOR_BROKEN              = 6,
    SAY_ARMOR_BROKEN                = 7,
    SAY_DEATH                       = 8,
    SAY_SLAY                        = 9
};

enum Spells
{
    // Lord Rhyolith
    SPELL_OBSIDIAN_ARMOR            = 98632,
    SPELL_BALANCE_BAR               = 98226,
    SPELL_CONCUSSIVE_STOMP          = 97282,
    SPELL_VOLCANIC_BIRTH            = 98010,
    SPELL_HEATED_VOLCANO            = 98493,
    SPELL_DRINK_MAGMA               = 98034,
    SPELL_MOLTEN_SPEW               = 98043,
    SPELL_LAVA_LINE                 = 100650,
    SPELL_SUMMON_TUBE               = 98266,
    SPELL_SUMMON_ROCK_ELEMENTALS    = 98146,
    SPELL_SUMMON_FRAGMENT           = 98135,
    SPELL_SUMMON_SPARK              = 98553,
    SPELL_SUMMON_ARMOR_FRAGMENT     = 98558,
    SPELL_IMMOLATION                = 99846,
    SPELL_UNLEASHED_FLAME           = 101324,
    SPELL_SUPERHEATED               = 101304,
    SPELL_BURNING_FEET              = 98837,

    // Feet
    SPELL_RIDE_VEHICLE              = 98843,

    // Volcano
    SPELL_VOLCANO_BASE              = 98250,
    SPELL_ERUPTION                  = 98264,
    SPELL_LAVA_STRIKE               = 98491,
    SPELL_ERUPTION_DEBUFF           = 98492,
    SPELL_EXPLOSION                 = 97719,
    SPELL_MAGMA                     = 98472,
    SPELL_MAGMA_FLOW                = 97225,
    SPELL_MAGMA_FLOW_MISSILE        = 97230,
    SPELL_MAGMA_FLOW_BLAST          = 97234,

    // Pillar
    SPELL_LAVA_TUBE                 = 98265,

    // Fragment and Spark of Rhyolith
    SPELL_MELTDOWN                  = 98646,
    SPELL_SPARK_IMMOLATION          = 98597,
    SPELL_INFERNAL_RAGE             = 98596,

    // Unleashed Flame
    SPELL_UNLEASHED_FLAME_AURA      = 101313,
    SPELL_UNLEASHED_FLAME_CHANNEL   = 101314,

    // Liquid Obsidian
    SPELL_FUSE                      = 99875
};

enum Events
{
    // Lord Rhyolith
    EVENT_CONCUSSIVE_STOMP          = 1,
    EVENT_BALANCE,
    EVENT_STEER,
    EVENT_HEATED_VOLCANO,
    EVENT_HEALTH_OF_FEET,
    EVENT_LAVA_LINE,
    EVENT_ROCK_ELEMENTALS,
    EVENT_LOOK_FOR_VOLCANO,
    EVENT_SUPERHEATED,
    EVENT_STAND_UP,
    EVENT_TURN_AGGRESSIVE,
    EVENT_UNLEASHED_FLAME,

    // Volcano
    EVENT_ERUPTION,
    EVENT_MAGMA_FLOW
};

enum Phases
{
    PHASE_ONE                       = 1,
    PHASE_TWO                       = 2
};

enum Actions
{
    // Lord Rhyolith
    ACTION_FRAGMENT_FUSED           = 100,

    // Volcano
    ACTION_HEAT_VOLCANO,
    ACTION_BREAK_VOLCANO,
    ACTION_SCHEDULE_MAGMA_FLOW
};

enum Misc
{
    // GetData
    DATA_DAMAGE_PER_SECOND          = 100,
    DATA_NOT_AN_AMBI_TURNER         = 101,
    // GetGUID
    GUID_BROKEN_VOLCANO             = 100,

    POINT_STEER                     = 1,
    POINT_NONE                      = 2,

    // Not in the header
    NPC_LIQUID_OBSIDIAN             = 52619
};

Position const PlateauMiddle        = { -371.577393f, -318.680725f, 102.0f };
float const PlateauRadius           = 50.0f;

struct Form
{
    uint32 Entry;
    float BelowPct;
};

// Three times he looks more broken; the last form is phase two
std::array<Form, 3> constexpr Forms =
{{
    { NPC_LORD_RHYOLITH_DAMAGED_1,  75.0f },
    { NPC_LORD_RHYOLITH_DAMAGED_2,  50.0f },
    { NPC_LORD_RHYOLITH_PHASE_TWO,  25.0f }
}};

std::array<uint32, 2> constexpr Feet = { DATA_LEFT_FOOT, DATA_RIGHT_FOOT };

void SetArmor(Unit* unit, int32 stacks)
{
    if (stacks > 0)
        unit->SetAuraStack(SPELL_OBSIDIAN_ARMOR, unit, stacks);
    else
        unit->RemoveAurasDueToSpell(SPELL_OBSIDIAN_ARMOR);
}

struct boss_lord_rhyolith : public FirelandsBossAI
{
    boss_lord_rhyolith(Creature* creature) : FirelandsBossAI(creature, DATA_LORD_RHYOLITH) { }

    void Reset() override
    {
        _Reset();
        events.SetPhase(0);
        _volcanoes.clear();
        _brokenVolcanoes.clear();
        _balance = BalanceCentre;
        _shownBalance = -1;
        _forms = 0;
        _armor = FullArmor;
        _burningFeet = false;
        _drinking = false;
        _turnedLeft = false;
        _firstVolcanoBroken = false;

        BeUntouchable();
        SetArmor(me, _armor);
        // Not at once: he is not on the map yet when he is created, and _Reset takes this event away again
        me->m_Events.AddEventAtOffset([this]() { SummonFeet(); }, 500ms);
    }

    // The players who come near enough, he is passive
    void MoveInLineOfSight(Unit* who) override
    {
        if (me->IsEngaged() || !who->IsPlayer() || !me->IsWithinDist(who, AggroRange) ||
            !me->IsValidAttackTarget(who) || !me->IsWithinLOSInMap(who))
            return;

        me->EngageWithTarget(who);
    }

    void AttackStart(Unit* who) override
    {
        if (events.IsInPhase(PHASE_TWO))
            FirelandsBossAI::AttackStart(who);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (!StartEncounter(who))
            return;

        Talk(SAY_ENGAGE, who);

        uint32 frame = 2;
        for (uint32 const type : Feet)
        {
            if (Creature* foot = instance->GetCreature(type))
            {
                foot->AI()->DoZoneInCombat();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, foot, frame);
            }
            ++frame;
        }

        events.SetPhase(PHASE_ONE);
        events.ScheduleEvent(EVENT_STEER, 500ms, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_BALANCE, BalanceEvery, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_LOOK_FOR_VOLCANO, LooksForVolcanoEvery, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_HEALTH_OF_FEET, HealthEvery, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_CONCUSSIVE_STOMP, 16s, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_ROCK_ELEMENTALS, 23s, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_HEATED_VOLCANO, 30s, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_SUPERHEATED, IsHeroic() ? 5min : 6min);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        // A place on the plateau without a path to it is no reason to go home
        if (why == EVADE_REASON_NO_PATH || !me->IsAlive() || me->IsInEvadeMode())
            return;

        CleanUp();
        FirelandsBossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_DEATH);
        CleanUp();
        FirelandsBossAI::JustDied(killer);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            Talk(SAY_SLAY, victim);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*type*/,
        SpellSchoolMask /*school*/) override
    {
        // Before phase two only the feet can be hurt, and he may not die in another form than the last one
        if (!events.IsInPhase(PHASE_TWO))
            damage = 0;
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);

        switch (summon->GetEntry())
        {
            case NPC_VOLCANO:
                _volcanoes.push_back(summon->GetGUID());
                summon->SetDisplayFromModel(1);
                summon->CastSpell(summon, SPELL_VOLCANO_BASE, true);
                break;
            case NPC_PILLAR:
                summon->SetReactState(REACT_PASSIVE);
                summon->SetDisableGravity(true);
                summon->CastSpell(summon, SPELL_LAVA_TUBE, true);
                MovePillar(summon, 6.0f);
                summon->m_Events.AddEventAtOffset([summon]()
                {
                    MovePillar(summon, -6.0f);
                    summon->DespawnOrUnsummon(4500ms);
                }, 11s);
                break;
            case NPC_FRAGMENT_OF_RHYOLITH:
            case NPC_SPARK_OF_RHYOLITH:
                if (summon->GetEntry() == NPC_FRAGMENT_OF_RHYOLITH)
                    summon->CastSpell(summon, SPELL_MELTDOWN, true);
                summon->SetCorpseDelay(3);
                summon->SetReactState(REACT_PASSIVE);
                summon->m_Events.AddEventAtOffset([summon]()
                {
                    if (!summon->IsAlive())
                        return;

                    summon->SetReactState(REACT_AGGRESSIVE);
                    if (summon->IsAIEnabled)
                        summon->AI()->DoZoneInCombat();
                    if (summon->GetEntry() == NPC_SPARK_OF_RHYOLITH)
                        summon->CastSpell(summon, SPELL_SPARK_IMMOLATION, true);
                }, 1s);
                break;
            case NPC_UNLEASHED_FLAME:
                summon->SetReactState(REACT_PASSIVE);
                summon->CastSpell(summon, SPELL_UNLEASHED_FLAME_AURA, true);
                summon->CastSpell(summon, SPELL_UNLEASHED_FLAME_CHANNEL, true);
                summon->m_Events.AddEventAtOffset([summon]()
                {
                    summon->GetMotionMaster()->MoveCirclePath(summon->GetPositionX(), summon->GetPositionY(),
                        summon->GetPositionZ(), 10.0f, true, 6);
                }, 1s);
                break;
            case NPC_LEFT_FOOT:
            case NPC_RIGHT_FOOT:
                break;
            default:
                if (me->IsEngaged())
                    DoZoneInCombat(summon);
                break;
        }
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_FRAGMENT_FUSED && events.IsInPhase(PHASE_ONE))
            ChangeArmor(1);
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_NOT_AN_AMBI_TURNER && !_turnedLeft ? 1 : 0;
    }

    ObjectGuid GetGUID(int32 type) const override
    {
        return type == GUID_BROKEN_VOLCANO && !_brokenVolcanoes.empty() ? _brokenVolcanoes.front() :
            ObjectGuid::Empty;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 const eventId = events.ExecuteEvent())
        {
            ExecuteEvent(eventId);
            // One of the events may have ended the fight
            if (!me->IsInCombat() || me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        bool const phaseTwo = events.IsInPhase(PHASE_TWO);

        switch (eventId)
        {
            case EVENT_CONCUSSIVE_STOMP:
                Talk(SAY_CONCUSSIVE_STOMP);
                DoCastAOE(SPELL_CONCUSSIVE_STOMP);
                events.Repeat(phaseTwo ? StompPhaseTwo : StompPhaseOne);
                break;
            case EVENT_BALANCE:
                UpdateBalance();
                events.Repeat(BalanceEvery);
                break;
            case EVENT_STEER:
                events.Repeat(SteersEvery);
                Steer();
                break;
            case EVENT_HEATED_VOLCANO:
                Talk(SAY_HEATED_VOLCANO);
                DoCastAOE(SPELL_HEATED_VOLCANO);
                events.Repeat(IsHeroic() ? HeatedVolcanoHeroic : HeatedVolcanoNormal);
                break;
            case EVENT_HEALTH_OF_FEET:
                events.Repeat(HealthEvery);
                ShareHealth();
                break;
            case EVENT_LAVA_LINE:
                if (!_brokenVolcanoes.empty())
                {
                    DoCastAOE(SPELL_LAVA_LINE);
                    _brokenVolcanoes.pop_front();
                }
                events.Repeat(10s);
                break;
            case EVENT_ROCK_ELEMENTALS:
                DoCastAOE(SPELL_SUMMON_ROCK_ELEMENTALS);
                events.Repeat(23s);
                break;
            case EVENT_LOOK_FOR_VOLCANO:
                LookForVolcano();
                events.Repeat(LooksForVolcanoEvery);
                break;
            case EVENT_SUPERHEATED:
                DoCastSelf(SPELL_SUPERHEATED, true);
                events.Repeat(10s);
                break;
            case EVENT_STAND_UP:
                me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                events.ScheduleEvent(EVENT_TURN_AGGRESSIVE, 3600ms, 0, PHASE_TWO);
                break;
            case EVENT_TURN_AGGRESSIVE:
                me->SetReactState(REACT_AGGRESSIVE);
                break;
            case EVENT_UNLEASHED_FLAME:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, PlateauRadius, true))
                    DoCast(target, SPELL_UNLEASHED_FLAME, true);
                events.Repeat(6s);
                break;
            default:
                break;
        }
    }

private:
    static void MovePillar(Creature* pillar, float height)
    {
        pillar->GetMotionMaster()->MovePoint(POINT_NONE, pillar->GetPositionX(), pillar->GetPositionY(),
            pillar->GetPositionZ() + height, FORCED_MOVEMENT_NONE, 2.0f, 0.0f, false);
    }

    void BeUntouchable()
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
    }

    void SummonFeet()
    {
        int32 seat = 1; // the aura takes 1 away
        for (uint32 const entry : { NPC_LEFT_FOOT, NPC_RIGHT_FOOT })
        {
            if (Creature* foot = me->SummonCreature(entry, me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN))
            {
                foot->SetDisplayFromModel(1);
                SetArmor(foot, FullArmor);
                foot->CastSpell(me, SPELL_RIDE_VEHICLE, CastSpellExtraArgs(true).AddSpellBP0(seat));
                if (!foot->GetVehicle())
                    foot->EnterVehicle(me, seat - 1);
            }
            ++seat;
        }
    }

    void CleanUp()
    {
        for (uint32 const type : Feet)
            if (Creature* foot = instance->GetCreature(type))
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, foot);

        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BALANCE_BAR);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_ERUPTION_DEBUFF);
    }

    void ChangeArmor(int32 stacks)
    {
        _armor = std::clamp(_armor + stacks, 0, FullArmor);
        SetArmor(me, _armor);
        for (uint32 const type : Feet)
            if (Creature* foot = instance->GetCreature(type))
                SetArmor(foot, _armor);
    }

    void UpdateBalance()
    {
        std::array<float, 2> damage = { };
        for (std::size_t i = 0; i < Feet.size(); ++i)
            if (Creature* foot = instance->GetCreature(Feet[i]))
                damage[i] = static_cast<float>(foot->AI()->GetData(DATA_DAMAGE_PER_SECOND));

        uint32 alive = 0;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive() && !player->IsGameMaster())
                    ++alive;

        float const perPoint = DamagePerPoint * std::max(alive, FewestPlayersCounted);
        int32 const offset = static_cast<int32>((damage[1] - damage[0]) / perPoint);
        _balance = std::clamp(BalanceCentre + offset, 0, 2 * BalanceCentre);

        bool const bots = IsRaidOfBots(me->GetMap());
        if (!bots && _balance < BalanceCentre)
            _turnedLeft = true;

        // Nobody reads the bar in a raid of bots. An aura without a stack is no aura, so 0 is shown as 1.
        int32 const shown = std::max(_balance, 1);
        if (bots || shown == _shownBalance)
            return;

        _shownBalance = shown;
        for (auto const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->IsAlive())
                    me->SetAuraStack(SPELL_BALANCE_BAR, player, shown);
    }

    // How far he turns in the next second, left is positive
    float GetTurn()
    {
        if (!IsRaidOfBots(me->GetMap()))
            return GreatestTurn * static_cast<float>(BalanceCentre - _balance) / static_cast<float>(BalanceCentre);

        Position place = PlateauMiddle;
        if (Creature* volcano = GetNearestHeatedVolcano())
            place = volcano->GetPosition();
        else if (me->GetExactDist2d(PlateauMiddle) < BotsTurnBackAt)
            return 0.0f;

        float angle = me->GetRelativeAngle(place.GetPositionX(), place.GetPositionY());
        if (angle > static_cast<float>(M_PI))
            angle -= 2.0f * static_cast<float>(M_PI);

        return std::clamp(angle, -GreatestTurn, GreatestTurn);
    }

    Creature* GetNearestHeatedVolcano()
    {
        Creature* nearest = nullptr;
        for (ObjectGuid const& guid : _volcanoes)
            if (Creature* volcano = ObjectAccessor::GetCreature(*me, guid))
                if (volcano->GetEntry() == NPC_VOLCANO_HEATED &&
                    (!nearest || me->GetExactDist2d(volcano) < me->GetExactDist2d(nearest)))
                    nearest = volcano;

        return nearest;
    }

    // Straight on in the new direction until the edge of the plateau. Asked every second, so he goes in curves.
    void Steer()
    {
        // The channel may have left him with the old facing
        if (_drinking)
            me->SetOrientation(me->GetAngle(PlateauMiddle.GetPositionX(), PlateauMiddle.GetPositionY()));
        _drinking = false;

        float const angle = Position::NormalizeOrientation(me->GetOrientation() + GetTurn());
        float const fromMiddleX = me->GetPositionX() - PlateauMiddle.GetPositionX();
        float const fromMiddleY = me->GetPositionY() - PlateauMiddle.GetPositionY();

        // Where the line meets the circle: a * a + 2 * a * b + c = 0
        float const b = fromMiddleX * std::cos(angle) + fromMiddleY * std::sin(angle);
        float const c = fromMiddleX * fromMiddleX + fromMiddleY * fromMiddleY - PlateauRadius * PlateauRadius;
        float const discriminant = b * b - c;
        float const ahead = discriminant > 0.0f ? -b + std::sqrt(discriminant) : 0.0f;

        if (ahead <= EdgeRange)
        {
            me->GetMotionMaster()->Clear();
            me->StopMoving();
            Talk(EMOTE_DRINK_MAGMA);
            DoCastSelf(SPELL_DRINK_MAGMA);  // its script turns him round
            _drinking = true;
            return;
        }

        float const x = me->GetPositionX() + ahead * std::cos(angle);
        float const y = me->GetPositionY() + ahead * std::sin(angle);
        float z = me->GetMapHeight(x, y, PlateauMiddle.GetPositionZ() + 5.0f);
        if (std::fabs(z - PlateauMiddle.GetPositionZ()) > 10.0f)
            z = me->GetPositionZ();

        me->GetMotionMaster()->MovePoint(POINT_STEER, x, y, z, FORCED_MOVEMENT_NONE,
            WalkingSpeed * (_burningFeet ? 2.0f : 1.0f));
    }

    void LookForVolcano()
    {
        bool onVolcano = false;
        GuidVector const volcanoes = _volcanoes;
        for (ObjectGuid const& guid : volcanoes)
        {
            Creature* volcano = ObjectAccessor::GetCreature(*me, guid);
            if (!volcano || me->GetExactDist2d(volcano) >= VolcanoRange)
                continue;

            onVolcano = true;
            uint32 const entry = volcano->GetEntry();
            if (entry == NPC_VOLCANO_CRATER || !volcano->IsAIEnabled)
                continue;

            volcano->AI()->DoAction(ACTION_BREAK_VOLCANO);
            _brokenVolcanoes.push_back(guid);
            if (!_firstVolcanoBroken)
            {
                _firstVolcanoBroken = true;
                events.ScheduleEvent(EVENT_LAVA_LINE, 11s, 0, PHASE_ONE);
            }

            if (entry != NPC_VOLCANO_HEATED)
                continue;

            Talk(EMOTE_ARMOR_WEAKENED);
            Talk(SAY_ARMOR_WEAKENED);
            ChangeArmor(-ArmorPerVolcano);
            if (IsHeroic())
                for (uint32 i = 0; i < ArmorFragments; ++i)
                    DoCastSelf(SPELL_SUMMON_ARMOR_FRAGMENT, true);
        }

        if (onVolcano != _burningFeet)
            SetBurningFeet(onVolcano);
    }

    void SetBurningFeet(bool burning)
    {
        _burningFeet = burning;

        std::vector<Unit*> units = { me };
        for (uint32 const type : Feet)
            if (Creature* foot = instance->GetCreature(type))
                units.push_back(foot);

        for (Unit* unit : units)
        {
            if (burning)
                unit->CastSpell(unit, SPELL_BURNING_FEET, true);
            else
                unit->RemoveAurasDueToSpell(SPELL_BURNING_FEET);
        }
    }

    // Both feet and the body have the same health in percent
    void ShareHealth()
    {
        Creature* left = instance->GetCreature(DATA_LEFT_FOOT);
        Creature* right = instance->GetCreature(DATA_RIGHT_FOOT);
        if (!left || !right)
        {
            // Without them the fight cannot go on
            EnterEvadeMode(EVADE_REASON_OTHER);
            return;
        }

        // Somebody may have come back into the fight
        left->AI()->DoZoneInCombat();
        right->AI()->DoZoneInCombat();

        float const pct = (left->GetHealthPct() + right->GetHealthPct()) / 2.0f;
        left->SetHealth(std::max<uint32>(CalculatePct(left->GetMaxHealth(), pct), 1));
        right->SetHealth(std::max<uint32>(CalculatePct(right->GetMaxHealth(), pct), 1));

        if (pct >= me->GetHealthPct())
            return;

        // The feet have taken it from players, so it counts for his loot
        uint32 const health = std::max<uint32>(CalculatePct(me->GetMaxHealth(), pct), 1);
        if (health < me->GetHealth())
            me->LowerPlayerDamageReq(me->GetHealth() - health);
        me->SetHealth(health);

        while (_forms < Forms.size() && pct < Forms[_forms].BelowPct)
        {
            me->UpdateEntry(Forms[_forms].Entry, nullptr, false);
            ++_forms;
            BeUntouchable();
        }

        if (_forms == Forms.size())
            StartPhaseTwo();
    }

    void StartPhaseTwo()
    {
        events.SetPhase(PHASE_TWO);
        me->InterruptNonMeleeSpells(true);
        me->GetMotionMaster()->Clear();
        me->StopMoving();

        for (uint32 const type : Feet)
        {
            if (Creature* foot = instance->GetCreature(type))
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, foot);
                foot->ExitVehicle();
            }
        }

        // The craters stay
        for (uint32 const entry : { NPC_LEFT_FOOT, NPC_RIGHT_FOOT, NPC_FRAGMENT_OF_RHYOLITH, NPC_SPARK_OF_RHYOLITH,
            NPC_VOLCANO, NPC_VOLCANO_HEATED, NPC_PILLAR })
            summons.DespawnEntry(entry);
        summons.DespawnEntry(NPC_LIQUID_OBSIDIAN);
        _brokenVolcanoes.clear();

        CleanUp();
        me->RemoveAurasDueToSpell(SPELL_BURNING_FEET);
        me->RemoveAurasDueToSpell(SPELL_OBSIDIAN_ARMOR);
        // The empty seats would make him clickable
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_STUN);
        DoCastSelf(SPELL_IMMOLATION, true);
        Talk(EMOTE_ARMOR_BROKEN);
        Talk(SAY_ARMOR_BROKEN);

        events.ScheduleEvent(EVENT_STAND_UP, 3s, 0, PHASE_TWO);
        events.ScheduleEvent(EVENT_CONCUSSIVE_STOMP, 7s, 0, PHASE_TWO);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_UNLEASHED_FLAME, 1s, 0, PHASE_TWO);
    }

    GuidVector _volcanoes;
    std::deque<ObjectGuid> _brokenVolcanoes;    // still without their lava line
    std::size_t _forms = 0;
    int32 _balance = BalanceCentre;
    int32 _shownBalance = -1;
    int32 _armor = FullArmor;
    bool _burningFeet = false;
    bool _drinking = false;
    bool _turnedLeft = false;
    bool _firstVolcanoBroken = false;
};

// 52577, 53087 - Left Foot, Right Foot: they sit on his seats, take the damage and never leave the fight alone
struct npc_rhyolith_foot : public ScriptedAI
{
    npc_rhyolith_foot(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void JustEngagedWith(Unit* who) override
    {
        EngageBoss(who);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*type*/, SpellSchoolMask /*school*/) override
    {
        if (attacker)
            EngageBoss(attacker);

        // Part of what the armor holds back is added again, as in CataTC
        _damage[0] += CalculatePct(damage, 100 + me->GetAuraCount(SPELL_OBSIDIAN_ARMOR));

        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    // The mean of the last one and a half to two seconds
    uint32 GetData(uint32 type) const override
    {
        if (type != DATA_DAMAGE_PER_SECOND)
            return 0;

        uint32 sum = 0;
        for (uint32 const damage : _damage)
            sum += damage;

        uint32 const time = _sliceTime + (_damage.size() - 1) * SliceLength;
        return static_cast<uint32>(static_cast<uint64>(sum) * IN_MILLISECONDS / time);
    }

    void UpdateAI(uint32 diff) override
    {
        _sliceTime += diff;
        if (_sliceTime < SliceLength)
            return;

        _sliceTime = 0;
        std::rotate(_damage.rbegin(), _damage.rbegin() + 1, _damage.rend());
        _damage[0] = 0;
    }

private:
    static uint32 constexpr SliceLength = 500;

    void EngageBoss(Unit* who)
    {
        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || instance->GetBossState(DATA_LORD_RHYOLITH) == IN_PROGRESS)
            return;

        if (Creature* rhyolith = instance->GetCreature(DATA_LORD_RHYOLITH))
            if (rhyolith->IsAlive() && !rhyolith->IsEngaged())
                rhyolith->EngageWithTarget(who);
    }

    std::array<uint32, 4> _damage = { };
    uint32 _sliceTime = 0;
};

// 52582 - Volcano, later 54071 (heated) and 52866 (crater)
struct npc_rhyolith_volcano : public NullCreatureAI
{
    npc_rhyolith_volcano(Creature* creature) : NullCreatureAI(creature) { }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_HEAT_VOLCANO:
                Become(NPC_VOLCANO_HEATED);
                _events.ScheduleEvent(EVENT_ERUPTION, 5s);
                break;
            case ACTION_BREAK_VOLCANO:
                _events.CancelEvent(EVENT_ERUPTION);
                me->RemoveAurasDueToSpell(SPELL_VOLCANO_BASE);
                me->RemoveAurasDueToSpell(SPELL_ERUPTION);
                DoCastSelf(SPELL_EXPLOSION, true);
                DoCastSelf(SPELL_MAGMA, true);
                Become(NPC_VOLCANO_CRATER);
                break;
            case ACTION_SCHEDULE_MAGMA_FLOW:
                _events.ScheduleEvent(EVENT_MAGMA_FLOW, 4s);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 const eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ERUPTION:
                    DoCastSelf(SPELL_ERUPTION, true);
                    break;
                case EVENT_MAGMA_FLOW:
                    DoCastSelf(SPELL_MAGMA_FLOW, true);
                    break;
                default:
                    break;
            }
        }
    }

private:
    void Become(uint32 entry)
    {
        me->UpdateEntry(entry, nullptr, false);
        me->SetReactState(REACT_PASSIVE);
        me->SetDisplayFromModel(1);
    }

    EventMap _events;
};

// 52619 - Liquid Obsidian (heroic): walks back to him and mends his armor
struct npc_rhyolith_liquid_obsidian : public ScriptedAI
{
    npc_rhyolith_liquid_obsidian(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCorpseDelay(3);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    // Fuse kills its caster, so this is how it tells of its success
    void JustDied(Unit* killer) override
    {
        if (killer != me)
            return;

        if (Creature* rhyolith = GetRhyolith())
            rhyolith->AI()->DoAction(ACTION_FRAGMENT_FUSED);
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < IN_MILLISECONDS || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        _timer = 0;
        Creature* rhyolith = GetRhyolith();
        if (!rhyolith)
            return;

        if (me->GetExactDist2d(rhyolith) >= VolcanoRange)
        {
            me->GetMotionMaster()->MovePoint(POINT_NONE, rhyolith->GetPosition());
            return;
        }

        me->GetMotionMaster()->Clear();
        me->StopMoving();
        // The spell needs him and his feet in `conditions`. Without them it would try for ever.
        if (++_tries > 3)
            me->KillSelf();
        else
            DoCastSelf(SPELL_FUSE);
    }

private:
    Creature* GetRhyolith()
    {
        InstanceScript* instance = me->GetInstanceScript();
        Creature* rhyolith = instance ? instance->GetCreature(DATA_LORD_RHYOLITH) : nullptr;
        return rhyolith && rhyolith->IsAlive() && rhyolith->IsAIEnabled ? rhyolith : nullptr;
    }

    uint32 _timer = 0;
    uint8 _tries = 0;
};

// 98034 - Drink Magma
class spell_rhyolith_drink_magma : public SpellScript
{
    PrepareSpellScript(spell_rhyolith_drink_magma);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MOLTEN_SPEW });
    }

    void TurnRound(SpellEffIndex /*effIndex*/)
    {
        Creature* target = GetHitCreature();
        if (!target)
            return;

        float const angle = target->GetAngle(PlateauMiddle.GetPositionX(), PlateauMiddle.GetPositionY());
        target->SetFacingTo(angle);
        target->SetOrientation(angle);
        target->CastSpell(target, SPELL_MOLTEN_SPEW, false);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_rhyolith_drink_magma::TurnRound, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 102306, 102307, 102308, 102309 - Concussive Stomp: two or three volcanoes grow near players
class spell_rhyolith_concussive_stomp : public SpellScript
{
    PrepareSpellScript(spell_rhyolith_concussive_stomp);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_VOLCANIC_BIRTH });
    }

    void StoreTargets(std::list<WorldObject*>& targets)
    {
        std::list<WorldObject*> chosen = targets;
        Acore::Containers::RandomResize(chosen, urand(2, 3));
        for (WorldObject* target : chosen)
            _targets.push_back(target->GetGUID());
    }

    void MakeVolcanoes(SpellEffIndex /*effIndex*/)
    {
        Creature* caster = GetHitCreature();
        if (!caster || caster->GetEntry() == NPC_LORD_RHYOLITH_PHASE_TWO)
            return;

        for (ObjectGuid const& guid : _targets)
            if (Unit* target = ObjectAccessor::GetUnit(*caster, guid))
                caster->CastSpell(target, SPELL_VOLCANIC_BIRTH, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_rhyolith_concussive_stomp::StoreTargets,
            EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_rhyolith_concussive_stomp::MakeVolcanoes, EFFECT_0,
            SPELL_EFFECT_DUMMY);
    }

    GuidVector _targets;
};

// 98493 - Heated Volcano: one, if possible in front of him
class spell_rhyolith_heated_volcano : public SpellScript
{
    PrepareSpellScript(spell_rhyolith_heated_volcano);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target) { return target->GetEntry() != NPC_VOLCANO; });

        std::list<WorldObject*> inFront = targets;
        inFront.remove_if([caster = GetCaster()](WorldObject const* target) { return !caster->isInFront(target); });
        if (!inFront.empty())
            targets = inFront;

        Acore::Containers::RandomResize(targets, 1);
    }

    void HeatVolcano(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Creature* volcano = GetHitCreature())
            if (volcano->IsAIEnabled)
                volcano->AI()->DoAction(ACTION_HEAT_VOLCANO);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_rhyolith_heated_volcano::FilterTargets,
            EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_rhyolith_heated_volcano::HeatVolcano, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 98489 - Lava Strike: what flies out of the volcano, for the eye only
class spell_rhyolith_lava_strike_visual : public SpellScript
{
    PrepareSpellScript(spell_rhyolith_lava_strike_visual);

    void SetDest(SpellDestination& dest)
    {
        dest.RelocateOffset({ frand(-20.0f, 20.0f), frand(-20.0f, 20.0f), frand(25.0f, 70.0f), 0.0f });
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_rhyolith_lava_strike_visual::SetDest,
            EFFECT_0, TARGET_DEST_CASTER);
    }
};

// 98276 - Lava Strike
class spell_rhyolith_lava_strike : public SpellScript
{
    PrepareSpellScript(spell_rhyolith_lava_strike);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_LAVA_STRIKE });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Acore::Containers::RandomResize(targets,
            GetCaster()->GetMap()->Is25ManRaid() ? LavaStrikes25 : LavaStrikes10);
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        GetCaster()->CastSpell(GetHitUnit(), SPELL_LAVA_STRIKE, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_rhyolith_lava_strike::FilterTargets,
            EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_rhyolith_lava_strike::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 100650 - Lava Line: a pillar comes out of the crater he has made last, and the lava runs from there
class spell_rhyolith_lava_line : public SpellScript
{
    PrepareSpellScript(spell_rhyolith_lava_line);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SUMMON_TUBE });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Creature* caster = GetCaster()->ToCreature();
        ObjectGuid const guid = caster && caster->IsAIEnabled ? caster->AI()->GetGUID(GUID_BROKEN_VOLCANO) :
            ObjectGuid::Empty;
        targets.remove_if([guid](WorldObject const* target) { return target->GetGUID() != guid; });
    }

    void HandleScript(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Creature* crater = GetHitCreature();
        if (!crater || !crater->IsAIEnabled)
            return;

        crater->AI()->DoAction(ACTION_SCHEDULE_MAGMA_FLOW);
        GetCaster()->CastSpell(crater->GetPositionX(), crater->GetPositionY(), crater->GetPositionZ() - 6.0f,
            SPELL_SUMMON_TUBE, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_rhyolith_lava_line::FilterTargets, EFFECT_0,
            TARGET_UNIT_DEST_AREA_ENTRY);
        OnEffectHitTarget += SpellEffectFn(spell_rhyolith_lava_line::HandleScript, EFFECT_0,
            SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 97225 - Magma Flow: four to six winding lines of fire, which blow up at the end
class spell_rhyolith_magma_flow : public AuraScript
{
    PrepareAuraScript(spell_rhyolith_magma_flow);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_MAGMA_FLOW_MISSILE, SPELL_MAGMA_FLOW_BLAST });
    }

    bool Load() override
    {
        _frequencies.resize(urand(4, 6));
        for (float& frequency : _frequencies)
            frequency = frand(0.1f, 0.5f);
        return true;
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        Unit* target = GetTarget();
        uint32 const tick = aurEff->GetTickNumber();
        if (tick > Steps)
        {
            for (Position const& place : _blasts)
                target->CastSpell(place, SPELL_MAGMA_FLOW_BLAST, true);
            _blasts.clear();
            return;
        }

        float const along = static_cast<float>(tick);
        for (std::size_t i = 0; i < _frequencies.size(); ++i)
        {
            float const angle = 2.0f * static_cast<float>(M_PI) * i / _frequencies.size();
            float const aside = std::sin(along * _frequencies[i]);
            float const x = target->GetPositionX() + along * std::cos(angle) + aside * std::sin(angle);
            float const y = target->GetPositionY() + along * std::sin(angle) - aside * std::cos(angle);
            float const z = target->GetMapHeight(x, y, target->GetPositionZ() + 5.0f);
            // The line has left the plateau
            if (std::fabs(z - target->GetPositionZ()) > 10.0f)
                continue;

            Position const place(x, y, z);
            target->CastSpell(place, SPELL_MAGMA_FLOW_MISSILE, true);
            if (tick % 4 == 0)
                _blasts.push_back(place);
        }
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveDynObject(SPELL_MAGMA_FLOW_MISSILE);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_rhyolith_magma_flow::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_rhyolith_magma_flow::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }

    static uint32 constexpr Steps = 40;     // one yard and 200 ms each

    std::vector<float> _frequencies;
    std::vector<Position> _blasts;
};

// 98597 - Immolation (Spark of Rhyolith)
class spell_rhyolith_immolation : public AuraScript
{
    PrepareAuraScript(spell_rhyolith_immolation);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_INFERNAL_RAGE });
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        if (aurEff->GetTickNumber() % 5 == 0)
            GetTarget()->CastSpell(GetTarget(), SPELL_INFERNAL_RAGE, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_rhyolith_immolation::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 98649, 101646, 101647, 101648 - Meltdown: a Fragment of Rhyolith throws itself at somebody, with all it has left
class spell_rhyolith_meltdown : public SpellScript
{
    PrepareSpellScript(spell_rhyolith_meltdown);

    void ChooseTarget(std::list<WorldObject*>& targets)
    {
        Acore::Containers::RandomResize(targets, 1);
        _targets = targets;
    }

    void TakeTarget(std::list<WorldObject*>& targets)
    {
        targets = _targets;
    }

    void SetDamage(SpellEffIndex /*effIndex*/)
    {
        SetEffectValue(CalculatePct(GetCaster()->GetHealth(), GetEffectValue()));
    }

    void Die()
    {
        if (Creature* caster = GetCaster()->ToCreature())
            if (caster->IsAlive())
                caster->KillSelf();
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_rhyolith_meltdown::ChooseTarget, EFFECT_0,
            TARGET_UNIT_DEST_AREA_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_rhyolith_meltdown::TakeTarget, EFFECT_1,
            TARGET_UNIT_DEST_AREA_ENEMY);
        OnEffectLaunchTarget += SpellEffectFn(spell_rhyolith_meltdown::SetDamage, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
        AfterHit += SpellHitFn(spell_rhyolith_meltdown::Die);
    }

    std::list<WorldObject*> _targets;
};

// 98146 - Summon Rock Elementals: five fragments or one spark
class spell_rhyolith_summon_rock_elementals : public SpellScript
{
    PrepareSpellScript(spell_rhyolith_summon_rock_elementals);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SUMMON_FRAGMENT, SPELL_SUMMON_SPARK });
    }

    void StoreTargets(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        for (uint32 i = 0; i < FragmentsOfRhyolith; ++i)
            _targets.push_back(Acore::Containers::SelectRandomContainerElement(targets)->GetGUID());
    }

    void Summon()
    {
        Unit* caster = GetCaster();
        bool const spark = roll_chance_i(50);
        if (spark && _targets.size() > 1)
            _targets.resize(1);

        for (ObjectGuid const& guid : _targets)
            if (Unit* target = ObjectAccessor::GetUnit(*caster, guid))
                caster->CastSpell(target, spark ? SPELL_SUMMON_SPARK : SPELL_SUMMON_FRAGMENT, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
            spell_rhyolith_summon_rock_elementals::StoreTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        AfterCast += SpellCastFn(spell_rhyolith_summon_rock_elementals::Summon);
    }

    GuidVector _targets;
};

class achievement_not_an_ambi_turner : public AchievementCriteriaScript
{
public:
    achievement_not_an_ambi_turner() : AchievementCriteriaScript("achievement_not_an_ambi_turner") { }

    bool OnCheck(Player* /*source*/, Unit* target, uint32 /*criteriaId*/) override
    {
        Creature* rhyolith = target ? target->ToCreature() : nullptr;
        return rhyolith && rhyolith->IsAIEnabled && rhyolith->AI()->GetData(DATA_NOT_AN_AMBI_TURNER) != 0;
    }
};
}

void AddSC_boss_lord_rhyolith()
{
    using namespace Firelands;
    using namespace Firelands::Rhyolith;
    RegisterFirelandsCreatureAI(boss_lord_rhyolith);
    RegisterFirelandsCreatureAI(npc_rhyolith_foot);
    RegisterFirelandsCreatureAI(npc_rhyolith_volcano);
    RegisterFirelandsCreatureAI(npc_rhyolith_liquid_obsidian);

    RegisterSpellScript(spell_rhyolith_drink_magma);
    RegisterSpellScript(spell_rhyolith_concussive_stomp);
    RegisterSpellScript(spell_rhyolith_heated_volcano);
    RegisterSpellScript(spell_rhyolith_lava_strike_visual);
    RegisterSpellScript(spell_rhyolith_lava_strike);
    RegisterSpellScript(spell_rhyolith_lava_line);
    RegisterSpellScript(spell_rhyolith_magma_flow);
    RegisterSpellScript(spell_rhyolith_immolation);
    RegisterSpellScript(spell_rhyolith_meltdown);
    RegisterSpellScript(spell_rhyolith_summon_rock_elementals);

    new achievement_not_an_ambi_turner();
}
