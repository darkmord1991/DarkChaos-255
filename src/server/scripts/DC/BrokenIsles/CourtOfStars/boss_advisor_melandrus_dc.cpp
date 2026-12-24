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
 * Court of Stars (map 1571): Advisor Melandrus, his images and the Enveloping Winds.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/CourtofStars/boss_advisor_melandrus.cpp).
 * LegionCore is GPL-2.0-or-later.
 *
 *   boss_advisor_melandrus_dc          creature 104218
 *   npc_cos_image_of_melandrus         creature 105754
 *   npc_cos_enveloping_winds           creature 112687
 *
 * DC deltas vs LegionCore:
 *   * The talk with Elisande starts when the spy is dead and somebody comes near, not when somebody stands beside him,
 *     and it is held once: after a lost fight he waits like any other boss.
 *   * Blade Surge: a charge of 3.3.5 only moves. His script strikes and leaves the image when he has landed.
 *     There are never more than four images; what they do to a bot is limited, as is what a bot does not walk out of.
 *   * The Enveloping Winds come two at a time, blow away after 25 seconds, and catch whoever is within three yards.
 *   * Piercing Gale can blow a player over the edge: his script brings them back on the terrace before they land.
 */

#include "InstanceScript.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "../../Pandaria/pandaria_script_helpers.h"
#include "court_of_stars_dc.h"

namespace CourtOfStars::Melandrus
{
enum Texts
{
    // Melandrus; the first two and Elisande's three are one talk
    SAY_TALK                        = 0,    // 0, 1
    SAY_AGGRO                       = 2,
    SAY_MAELSTROM                   = 3,
    SAY_BLADE_SURGE                 = 4,
    SAY_SLAY                        = 5,
    SAY_EVADE                       = 6,
    SAY_DEATH                       = 7,

    // Grand Magistrix Elisande
    SAY_ELISANDE_TALK               = 0     // 0 to 2
};

enum Spells
{
    SPELL_PIERCING_GALE             = 209628,
    SPELL_SLICING_MAELSTROM         = 209676,
    SPELL_BLADE_SURGE               = 209602,
    SPELL_BLADE_SURGE_STRIKE        = 209667,

    // image
    SPELL_WIND_IMAGE                = 209614,
    SPELL_SLICING_MAELSTROM_IMAGE   = 209741,

    // winds
    SPELL_ENVELOPING_WINDS_LOOK     = 224330,
    SPELL_ENVELOPING_WINDS_STUN     = 224333
};

enum Actions
{
    ACTION_IMAGE_GALE               = 1,
    ACTION_IMAGE_MAELSTROM          = 2
};

Position const ElisandePlace = { 871.28f, 3111.11f, 54.93f, 5.87f };
Position const TerraceCenter = { 893.50f, 3118.50f, 54.93f, 3.70f };

float const TerraceRadius = 55.0f;
float const TerraceEdge = 50.0f;            // nobody on the terrace stands lower
uint32 const MaxImages = 4;

// 104218 - Advisor Melandrus
struct boss_advisor_melandrus_dc : public BossAI
{
    enum MelandrusEvents
    {
        EVENT_PIERCING_GALE         = 1,
        EVENT_SLICING_MAELSTROM,
        EVENT_BLADE_SURGE,
        EVENT_SURGE_LANDS,
        EVENT_ENVELOPING_WINDS,
        EVENT_PLACE_CHECK
    };

    boss_advisor_melandrus_dc(Creature* creature) : BossAI(creature, DATA_MELANDRUS)
    {
        MakeSteadfast(me);
    }

    void Reset() override
    {
        _Reset();
        _aimed.Stop(me);
        _isSurging = false;
        _talkStep = 0;
        _talkTime = 0;
        _elisande.Clear();

        // Nobody fights him before the talk.
        bool const isReady = instance->GetPersistentData(PERSISTENT_MELANDRUS_INTRO) != 0;
        me->SetReactState(isReady ? REACT_AGGRESSIVE : REACT_PASSIVE);
        me->SetImmuneToAll(!isReady);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        events.ScheduleEvent(EVENT_PIERCING_GALE, 6s);
        events.ScheduleEvent(EVENT_ENVELOPING_WINDS, 10s);
        events.ScheduleEvent(EVENT_SLICING_MAELSTROM, 11s);
        events.ScheduleEvent(EVENT_BLADE_SURGE, 19s);
        events.ScheduleEvent(EVENT_PLACE_CHECK, 500ms);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _aimed.Stop(me);
        if (me->IsInCombat())
            DCPandaria::SayIfText(me, SAY_EVADE);
        BossAI::EnterEvadeMode(why);
    }

    void KilledUnit(Unit* victim) override
    {
        if (victim->IsPlayer())
            DCPandaria::SayIfText(me, SAY_SLAY);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        DCPandaria::SayIfText(me, SAY_DEATH);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        SpareBot(victim, damage, type);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == EVENT_CHARGE && _isSurging)
            events.RescheduleEvent(EVENT_SURGE_LANDS, 1ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!me->IsInCombat() && !instance->GetPersistentData(PERSISTENT_MELANDRUS_INTRO))
        {
            UpdateTalk(diff);
            return;
        }

        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (_aimed.IsRunning(me) || me->HasUnitState(UNIT_STATE_CASTING))
        {
            // Whoever falls does not wait for the end of a cast.
            _fallTime += diff;
            if (_fallTime >= 500)
            {
                _fallTime = 0;
                BringBackTheFallen();
            }
            return;
        }

        while (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_PIERCING_GALE:
                    if (Unit* victim = me->GetVictim())
                        _aimed.Start(me, victim, SPELL_PIERCING_GALE);
                    summons.DoAction(ACTION_IMAGE_GALE, EntryCheckPredicate(NPC_IMAGE_OF_MELANDRUS));
                    events.ScheduleEvent(EVENT_PIERCING_GALE, 20s);
                    break;
                case EVENT_SLICING_MAELSTROM:
                    DCPandaria::SayIfText(me, SAY_MAELSTROM);
                    DoCastSelf(SPELL_SLICING_MAELSTROM);
                    summons.DoAction(ACTION_IMAGE_MAELSTROM, EntryCheckPredicate(NPC_IMAGE_OF_MELANDRUS));
                    events.ScheduleEvent(EVENT_SLICING_MAELSTROM, 18s);
                    break;
                case EVENT_BLADE_SURGE:
                    BladeSurge();
                    events.ScheduleEvent(EVENT_BLADE_SURGE, 19s);
                    break;
                case EVENT_SURGE_LANDS:
                    SurgeLands();
                    break;
                case EVENT_ENVELOPING_WINDS:
                    for (uint8 i = 0; i < 2; ++i)
                        me->SummonCreature(NPC_ENVELOPING_WINDS,
                            me->GetNearPosition(12.0f, frand(0.0f, 2.0f * float(M_PI))), TEMPSUMMON_TIMED_DESPAWN,
                            25 * IN_MILLISECONDS);
                    events.ScheduleEvent(EVENT_ENVELOPING_WINDS, 20s);
                    break;
                case EVENT_PLACE_CHECK:
                    BringBackTheFallen();
                    if (me->GetExactDist2d(&TerraceCenter) > TerraceRadius || me->GetPositionZ() < TerraceEdge)
                    {
                        EnterEvadeMode(EVADE_REASON_BOUNDARY);
                        return;
                    }
                    events.ScheduleEvent(EVENT_PLACE_CHECK, 500ms);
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
    // Elisande leaves the party to him; one line every five seconds.
    void UpdateTalk(uint32 diff)
    {
        _talkTime = _talkTime > diff ? _talkTime - diff : 0;
        if (_talkTime)
            return;

        _talkTime = 1 * IN_MILLISECONDS;
        if (!_talkStep && (instance->GetBossState(DATA_SPY) != DONE
            || GetFighters(me->GetMap(), TerraceCenter, 35.0f, 6.0f).empty()))
            return;

        Creature* elisande = ObjectAccessor::GetCreature(*me, _elisande);
        if (!_talkStep)
        {
            elisande = me->SummonCreature(NPC_ELISANDE, ElisandePlace, TEMPSUMMON_TIMED_DESPAWN,
                MINUTE * IN_MILLISECONDS);
            if (elisande)
                _elisande = elisande->GetGUID();
        }

        ++_talkStep;
        if (_talkStep <= 5)
        {
            _talkTime = 5 * IN_MILLISECONDS;
            if (_talkStep % 2 == 0)
                DCPandaria::SayIfText(me, uint8(SAY_TALK + _talkStep / 2 - 1));
            else
                DCPandaria::SayIfText(elisande, uint8(SAY_ELISANDE_TALK + _talkStep / 2));
            return;
        }

        if (elisande)
            elisande->DespawnOrUnsummon();

        instance->StorePersistentData(PERSISTENT_MELANDRUS_INTRO, 1);
        me->SetImmuneToAll(false);
        me->SetReactState(REACT_AGGRESSIVE);

        std::vector<Player*> const players = GetFighters(me->GetMap(), me->GetPosition(), 30.0f, 6.0f);
        if (!players.empty())
            AttackStart(players.front());
    }

    void BladeSurge()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [this](Unit* unit)
        {
            return unit->IsPlayer() && me->IsWithinDistInMap(unit, 40.0f) && unit->GetPositionZ() > TerraceEdge;
        });
        if (!target)
            return;

        DCPandaria::SayIfText(me, SAY_BLADE_SURGE, target);
        if (me->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(), SPELL_BLADE_SURGE,
            false) != SPELL_CAST_OK)
            return;

        _isSurging = true;
        events.ScheduleEvent(EVENT_SURGE_LANDS, 4s);
    }

    void SurgeLands()
    {
        events.CancelEvent(EVENT_SURGE_LANDS);
        if (!_isSurging)
            return;

        _isSurging = false;
        DoCastSelf(SPELL_BLADE_SURGE_STRIKE, true);
        if (summons.GetEntryCount(NPC_IMAGE_OF_MELANDRUS) < MaxImages)
            me->SummonCreature(NPC_IMAGE_OF_MELANDRUS, me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN);

        if (Unit* victim = me->GetVictim())
            me->GetMotionMaster()->MoveChase(victim);
    }

    void BringBackTheFallen()
    {
        std::vector<Player*> fallen;
        for (Player* player : GetFighters(me->GetMap()))
            if (player->IsInCombat() && player->GetPositionZ() < TerraceEdge
                && player->GetExactDist2d(&TerraceCenter) < 120.0f)
                fallen.push_back(player);

        MovePlayers(fallen, TerraceCenter);
    }

    AimedCast _aimed;
    ObjectGuid _elisande;
    uint32 _talkTime = 0;
    uint32 _talkStep = 0;
    uint32 _fallTime = 0;
    bool _isSurging = false;
};

// 105754 - Image of Advisor Melandrus: stays where he landed and strikes with him.
struct npc_cos_image_of_melandrus : public NullCreatureAI
{
    npc_cos_image_of_melandrus(Creature* creature) : NullCreatureAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        DoCastSelf(SPELL_WIND_IMAGE, true);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_IMAGE_GALE)
            DoCastSelf(SPELL_PIERCING_GALE);
        else if (action == ACTION_IMAGE_MAELSTROM)
            DoCastSelf(SPELL_SLICING_MAELSTROM_IMAGE);
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType type, SpellSchoolMask /*mask*/) override
    {
        SpareBot(victim, damage, type, 8);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 112687 - Enveloping Winds: drift about and hold whoever touches them.
struct npc_cos_enveloping_winds : public NullCreatureAI
{
    npc_cos_enveloping_winds(Creature* creature) : NullCreatureAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        me->SetWalk(true);
        me->SetSpeed(MOVE_WALK, 0.6f);
        me->SetSpeed(MOVE_RUN, 0.2f);
        DoCastSelf(SPELL_ENVELOPING_WINDS_LOOK, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_hasCaught)
            return;

        _moveTime += diff;
        _touchTime += diff;

        if (_touchTime >= 500)
        {
            _touchTime = 0;
            // They need a moment before they catch anybody.
            if (_age++ < 4)
                return;

            std::vector<Player*> const players = GetFighters(me->GetMap(), me->GetPosition(), 3.0f, 4.0f);
            if (!players.empty())
            {
                me->CastSpell(players.front(), SPELL_ENVELOPING_WINDS_STUN, true);
                me->DespawnOrUnsummon(500ms);
                _hasCaught = true;
                return;
            }
        }

        if (_moveTime >= 5 * IN_MILLISECONDS)
        {
            _moveTime = 0;
            std::vector<Player*> const players = GetFighters(me->GetMap(), TerraceCenter, TerraceRadius, 6.0f);
            if (!players.empty())
                me->GetMotionMaster()->MovePoint(1, players[urand(0, uint32(players.size()) - 1)]->GetPosition());
        }
    }

private:
    uint32 _moveTime = 4 * IN_MILLISECONDS;
    uint32 _touchTime = 0;
    uint32 _age = 0;
    bool _hasCaught = false;
};
}

void AddSC_boss_advisor_melandrus_dc()
{
    using namespace CourtOfStars;
    using namespace CourtOfStars::Melandrus;

    RegisterCOSCreatureAI(boss_advisor_melandrus_dc);
    RegisterCOSCreatureAI(npc_cos_image_of_melandrus);
    RegisterCOSCreatureAI(npc_cos_enveloping_winds);
}
