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
 * Assault on Violet Hold (map 1544): Millificent Manastorm.
 *
 * Follows boss_millificent_manastorm.cpp of LegionCore Reforged (GPL-2.0-or-later like its bases).
 *
 *   boss_millificent_manastorm         creature 101976
 *   npc_vhl_squirrel_bomb              creatures 102043, 102136
 *   npc_vhl_bomb_squirrel              creature 102137
 *   npc_vhl_rocket_chicken             creatures 102103, 102139
 *
 * DC deltas vs Reforged:
 *   * She dies like any boss and her loot is on her. In Legion she gives up at nine percent, walks out and leaves
 *     a box.
 *   * The bombs are enemies with little health. In Legion a player clicks them off; bots cannot, and a kill does the
 *     same here.
 *   * The rockets of the chickens and the squirrels of an overloaded bomb come from the scripts.
 *   * Millhouse's image talks to her during the fight only; no scene holds the fight back.
 *   * The achievement (laughing at her) is not ported.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "violet_hold_legion_dc.h"

namespace VioletHoldLegion::Millificent
{
enum Texts
{
    SAY_RELEASED                    = 0,
    SAY_AGGRO                       = 2,
    SAY_BOMB                        = 3,
    SAY_LASER                       = 4,
    SAY_RAGE                        = 5,
    SAY_MILLHOUSE                   = 6,
    SAY_DEATH                       = 7,

    SAY_IMAGE                       = 3             // the image of Millhouse: seven lines, one at random
};

enum Spells
{
    SPELL_FINGER_LASER              = 201159,
    SPELL_ELEMENTIUM_BOMB           = 201240,
    SPELL_OVERLOADED_BOMB           = 201432,
    SPELL_ROCKET_CHICKEN            = 201392,
    SPELL_REINFORCED_CHICKEN        = 201438,
    SPELL_MILLIFICENTS_RAGE         = 201572,
    SPELL_HOLOGRAM                  = 201239,

    SPELL_EXPLOSION                 = 201291,
    SPELL_OVERLOADED                = 201434,
    SPELL_SQUIRREL_EXPLOSION        = 201303,
    SPELL_SWARM_ROCKET              = 201387,
    SPELL_CHICKEN_ROCKET            = 201369
};

enum Events
{
    EVENT_FINGER_LASER              = 1,
    EVENT_ELEMENTIUM_BOMB,
    EVENT_ROCKET_CHICKEN,
    EVENT_IMAGE_TALKS
};

enum Creatures
{
    NPC_IMAGE_OF_MILLHOUSE          = 102040,
    NPC_OVERLOADED_BOMB             = 102136,
    NPC_BOMB_SQUIRREL               = 102137
};

Position const ImageSpot            = { 4627.0f, 4060.36f, 82.63f, 5.46f };

struct boss_millificent_manastorm : public VHLBossAI
{
    boss_millificent_manastorm(Creature* creature) : VHLBossAI(creature, DATA_MILLIFICENT) { }

    void WalkOut() override
    {
        SayToMap(me, SAY_RELEASED);
        VHLBossAI::WalkOut();
    }

    void ResetFight() override
    {
        me->RemoveAurasDueToSpell(SPELL_MILLIFICENTS_RAGE);
        _isEnraged = false;
        _bombs = 0;
    }

    void StartFight(Unit* /*who*/) override
    {
        SayToMap(me, SAY_AGGRO);
        events.ScheduleEvent(EVENT_FINGER_LASER, 6s);
        events.ScheduleEvent(EVENT_ELEMENTIUM_BOMB, 7s);
        events.ScheduleEvent(EVENT_ROCKET_CHICKEN, 24s);
        events.ScheduleEvent(EVENT_IMAGE_TALKS, 5s);

        if (Creature* image = me->SummonCreature(NPC_IMAGE_OF_MILLHOUSE, ImageSpot))
        {
            _image = image->GetGUID();
            image->SetReactState(REACT_PASSIVE);
            image->SetImmuneToAll(true);
            image->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            image->CastSpell(image, SPELL_HOLOGRAM, true);
        }

        ScheduleHealthCheckEvent(50, [this]
        {
            _isEnraged = true;
            SayToMap(me, SAY_RAGE);
            DoCastSelf(SPELL_MILLIFICENTS_RAGE, true);
        });
    }

    void EndFight() override
    {
        SayToMap(me, SAY_DEATH);
    }

    void JustSummoned(Creature* summon) override
    {
        summons.Summon(summon);
        if (summon->GetEntry() != NPC_IMAGE_OF_MILLHOUSE)
            DoZoneInCombat(summon);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_FINGER_LASER:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                    DoCast(target, SPELL_FINGER_LASER);
                events.ScheduleEvent(EVENT_FINGER_LASER, 7s);
                break;
            case EVENT_ELEMENTIUM_BOMB:
                if (_bombs++ < 3)
                    SayToMap(me, _bombs == 1 ? SAY_BOMB : _bombs == 2 ? SAY_LASER : SAY_MILLHOUSE);
                if (Unit* target = RandomTarget(60.0f))
                    DoCast(target, _isEnraged ? SPELL_OVERLOADED_BOMB : SPELL_ELEMENTIUM_BOMB);
                events.ScheduleEvent(EVENT_ELEMENTIUM_BOMB, 18s);
                break;
            case EVENT_ROCKET_CHICKEN:
                if (Unit* target = RandomTarget(60.0f))
                    DoCast(target, _isEnraged ? SPELL_REINFORCED_CHICKEN : SPELL_ROCKET_CHICKEN);
                events.ScheduleEvent(EVENT_ROCKET_CHICKEN, 18s);
                break;
            case EVENT_IMAGE_TALKS:
                SayToMap(ObjectAccessor::GetCreature(*me, _image), SAY_IMAGE);
                events.ScheduleEvent(EVENT_IMAGE_TALKS, 15s);
                break;
            default:
                break;
        }
    }

private:
    ObjectGuid _image;
    uint8 _bombs = 0;
    bool _isEnraged = false;
};

// Ten seconds to kill it, then it goes off. The overloaded one lets squirrels out meanwhile.
struct npc_vhl_squirrel_bomb : public ScriptedAI
{
    npc_vhl_squirrel_bomb(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();

        scheduler.Schedule(500ms, [this](TaskContext /*context*/)
        {
            if (me->GetEntry() == NPC_OVERLOADED_BOMB)
                DoCastSelf(SPELL_OVERLOADED, true);
            DoCastSelf(SPELL_EXPLOSION);
        });
        scheduler.Schedule(11s, [this](TaskContext /*context*/)
        {
            me->DespawnOrUnsummon();
        });

        if (me->GetEntry() == NPC_OVERLOADED_BOMB)
            scheduler.Schedule(3s, [this](TaskContext context)
            {
                if (Creature* squirrel = me->SummonCreature(NPC_BOMB_SQUIRREL, me->GetPosition(),
                    TEMPSUMMON_TIMED_DESPAWN, 10000))
                    DoZoneInCombat(squirrel);
                context.Repeat(3s);
            });
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->DespawnOrUnsummon(1s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsAlive())
            scheduler.Update(diff);
    }
};

struct npc_vhl_bomb_squirrel : public ScriptedAI
{
    npc_vhl_bomb_squirrel(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_wait > diff)
        {
            _wait -= diff;
            return;
        }

        _wait = 400;
        Player* target = ObjectAccessor::GetPlayer(*me, _target);
        if (!target || !target->IsAlive())
        {
            _target.Clear();
            if (Unit* chosen = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
            {
                _target = chosen->GetGUID();
                me->GetMotionMaster()->MoveFollow(chosen, 0.5f, 0.0f);
            }
            return;
        }

        if (!me->IsWithinDist3d(target, 3.0f))
            return;

        DoCast(target, SPELL_SQUIRREL_EXPLOSION, true);
        me->DespawnOrUnsummon(500ms);
        _wait = 5000;
    }

private:
    ObjectGuid _target;
    uint32 _wait = 500;
};

struct npc_vhl_rocket_chicken : public ScriptedAI
{
    npc_vhl_rocket_chicken(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_SWARM, 2s);
        events.ScheduleEvent(EVENT_ROCKET, 5s);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        switch (events.ExecuteEvent())
        {
            case EVENT_SWARM:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 80.0f, true))
                    DoCast(target, SPELL_SWARM_ROCKET, true);
                events.ScheduleEvent(EVENT_SWARM, 6s);
                break;
            case EVENT_ROCKET:
                // Four seconds of aiming at a fixed place: a line one can leave.
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 80.0f, true))
                {
                    FaceNow(me, me->GetAngle(target));
                    DoCastSelf(SPELL_CHICKEN_ROCKET);
                }
                events.ScheduleEvent(EVENT_ROCKET, 12s);
                break;
            default:
                break;
        }
    }

private:
    enum ChickenEvents
    {
        EVENT_SWARM                 = 1,
        EVENT_ROCKET
    };
};
}

void AddSC_boss_millificent_manastorm_dc()
{
    using namespace VioletHoldLegion;
    using namespace VioletHoldLegion::Millificent;

    RegisterVHLCreatureAI(boss_millificent_manastorm);
    RegisterVHLCreatureAI(npc_vhl_squirrel_bomb);
    RegisterVHLCreatureAI(npc_vhl_bomb_squirrel);
    RegisterVHLCreatureAI(npc_vhl_rocket_chicken);
}
