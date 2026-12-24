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
 * Cathedral of Eternal Night (map 1677): Agronox, first boss, in the Twilight Grove.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/CathedralEternalNight/boss_agronox.cpp at d107da614).
 *
 *   boss_agronox                   117193
 *   npc_cen_fulminating_lasher     119169 (Agronox), 119978, 121318 (garden)
 *   npc_cen_choking_vines          120014
 *   spell_cen_poisonous_spores     236524
 *
 * What a bot has to do: kill the lashers that run at it. Vines let go of a playerbot after five seconds.
 *
 * DC deltas vs LegionCore:
 *   * A Fulminating Lasher runs after its player by itself and explodes when it reaches him. Legion's Fixate (243613)
 *     is a pet possession in 3.3.5, so only its mark is put on the player, as a plain aura.
 *   * Choking Vines grow two steps from their player instead of pulling him to one of four places in the garden: 3.3.5
 *     has no such pull (effect 254).
 *   * Lashers come at 10 and 40 seconds and then every 40, not only twice.
 *   * The sap of a dead Succulent Lasher (mythic) is laid down by Agronox, so that it does not hang on a corpse.
 */

#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../../Pandaria/pandaria_script_helpers.h"
#include "cathedral_of_eternal_night_dc.h"

namespace CathedralOfEternalNight::Agronox
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_SPORES                      = 1,
    SAY_VINES                       = 2,
    SAY_DEATH                       = 3
};

enum Spells
{
    SPELL_TIMBER_SMASH              = 235751,
    SPELL_POISONOUS_SPORES          = 236524,
    SPELL_CHOKING_VINES             = 238598,
    SPELL_FIXATE                    = 243613,
    SPELL_FLORAL_FULMINATION        = 238673,

    // Mythic
    SPELL_TOXIC_SAP                 = 236640
};

enum Events
{
    EVENT_TIMBER_SMASH              = 1,
    EVENT_FULMINATING_LASHERS,
    EVENT_POISONOUS_SPORES,
    EVENT_CHOKING_VINES,
    EVENT_SUCCULENT_LASHERS,
    EVENT_ROOM_CHECK
};

Position const RoomCenter = { -523.0f, 2525.0f, 388.13f, 0.0f };
float const RoomRadius = 75.0f;

Position const LasherPositions[] =
{
    { -500.26f, 2541.83f, 388.13f, 4.49f },
    { -497.23f, 2534.99f, 388.13f, 4.01f },
    { -536.12f, 2551.06f, 388.13f, 4.89f },
    { -545.49f, 2548.70f, 388.13f, 4.99f },
    { -548.39f, 2539.13f, 388.13f, 5.13f }
};

float const VinesReach = 20.0f;

// 117193 - Agronox
struct boss_agronox : public BossAI
{
    boss_agronox(Creature* creature) : BossAI(creature, DATA_AGRONOX) { }

    void Reset() override
    {
        _Reset();
        _lashersCame = false;
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_POISONOUS_SPORES);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        events.ScheduleEvent(EVENT_TIMBER_SMASH, 5s);
        events.ScheduleEvent(EVENT_FULMINATING_LASHERS, 10s);
        events.ScheduleEvent(EVENT_POISONOUS_SPORES, 11s);
        events.ScheduleEvent(EVENT_CHOKING_VINES, 24s);
        events.ScheduleEvent(EVENT_ROOM_CHECK, 5s);

        if (GetDifficulty() == DUNGEON_DIFFICULTY_EPIC)
            events.ScheduleEvent(EVENT_SUCCULENT_LASHERS, 18s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        DCPandaria::SayIfText(me, SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_POISONOUS_SPORES);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_SUCCULENT_LASHER)
            me->CastSpell(summon->GetPositionX(), summon->GetPositionY(), summon->GetPositionZ(), SPELL_TOXIC_SAP,
                true);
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
            switch (eventId)
            {
                case EVENT_TIMBER_SMASH:
                    DoCastVictim(SPELL_TIMBER_SMASH);
                    events.Repeat(31s);
                    break;
                case EVENT_FULMINATING_LASHERS:
                    SummonLashers();
                    events.Repeat(_lashersCame ? 40s : 30s);
                    _lashersCame = true;
                    break;
                case EVENT_POISONOUS_SPORES:
                    DCPandaria::SayIfText(me, SAY_SPORES);
                    DoCastAOE(SPELL_POISONOUS_SPORES);
                    events.Repeat(20s);
                    break;
                case EVENT_CHOKING_VINES:
                    GrowVines();
                    events.Repeat(35s);
                    break;
                case EVENT_SUCCULENT_LASHERS:
                    for (uint8 i = 0; i < 3; ++i)
                        me->SummonCreature(NPC_SUCCULENT_LASHER, LasherPositions[urand(0, 4)],
                            TEMPSUMMON_CORPSE_TIMED_DESPAWN, 3 * IN_MILLISECONDS);
                    events.Repeat(30s, 42s);
                    break;
                case EVENT_ROOM_CHECK:
                    if (!me->IsWithinDist2d(&RoomCenter, RoomRadius))
                    {
                        EnterEvadeMode(EVADE_REASON_BOUNDARY);
                        return;
                    }
                    events.Repeat(2500ms);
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
    // One lasher for every living player, and it knows whom it wants.
    void SummonLashers()
    {
        std::size_t place = urand(0, 4);
        for (auto const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!DCCathedral::IsFighter(player) || !player->IsWithinDist2d(&RoomCenter, RoomRadius))
                continue;

            if (Creature* lasher = me->SummonCreature(NPC_FULMINATING_LASHER,
                LasherPositions[place++ % std::size(LasherPositions)], TEMPSUMMON_TIMED_OR_DEAD_DESPAWN,
                40 * IN_MILLISECONDS))
                lasher->AI()->SetGUID(player->GetGUID());
        }
    }

    void GrowVines()
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, RoomRadius, true, false);
        if (!target)
            target = me->GetVictim();
        if (!target)
            return;

        DCPandaria::SayIfText(me, SAY_VINES);

        Position place = target->GetPosition();
        target->GetNearPoint2D(place.m_positionX, place.m_positionY, 2.0f, frand(0.0f, 2.0f * float(M_PI)));
        me->UpdateAllowedPositionZ(place.m_positionX, place.m_positionY, place.m_positionZ);

        if (Creature* vines = me->SummonCreature(NPC_CHOKING_VINES, place, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN,
            20 * IN_MILLISECONDS))
            vines->AI()->SetGUID(target->GetGUID());
    }

    bool _lashersCame = false;
};

// 119169, 119978, 121318 - a Fulminating Lasher runs at one player and explodes beside him.
struct npc_cen_fulminating_lasher : public ScriptedAI
{
    npc_cen_fulminating_lasher(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _exploding = false;
        _target.Clear();
        SetAutoAttackAllowed(false);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        Unit* target = ObjectAccessor::GetUnit(*me, guid);
        if (!target)
            return;

        _target = guid;
        AttackStart(target);
        DoAddThreat(target, 1000000.0f);
        me->AddAura(SPELL_FIXATE, target);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Unit* target = ObjectAccessor::GetUnit(*me, _target))
            target->RemoveAurasDueToSpell(SPELL_FIXATE, me->GetGUID());
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        // Half a second of cast, then it is gone together with the lasher.
        if (_exploding || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        _armed += diff;
        if (_armed < 1500 || !me->IsWithinCombatRange(me->GetVictim(), 5.0f))
            return;

        _exploding = true;
        DoCastSelf(SPELL_FLORAL_FULMINATION);
        me->DespawnOrUnsummon(3s);
    }

private:
    ObjectGuid _target;
    uint32 _armed = 0;
    bool _exploding = false;
};

// 120014 - Choking Vines hold one player until he is twenty yards away or the flower is dead.
struct npc_cen_choking_vines : public ScriptedAI
{
    npc_cen_choking_vines(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _target = guid;
        scheduler.Schedule(1500ms, [this](TaskContext const& /*context*/)
        {
            if (Unit* target = ObjectAccessor::GetUnit(*me, _target))
                DoCast(target, SPELL_CHOKING_VINES);
        });

        scheduler.Schedule(2500ms, [this](TaskContext context)
        {
            Unit* target = ObjectAccessor::GetUnit(*me, _target);
            bool const tired = context.GetRepeatCounter() >= 10;            // five seconds
            if (!target || !target->IsAlive() || !me->IsWithinDist2d(target, VinesReach)
                || (tired && DCCathedral::IsBot(target)))
            {
                Release();
                return;
            }

            context.Repeat(500ms);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        scheduler.CancelAll();
        RemoveVines();
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }

private:
    void RemoveVines()
    {
        if (Unit* target = ObjectAccessor::GetUnit(*me, _target))
            target->RemoveAurasDueToSpell(SPELL_CHOKING_VINES, me->GetGUID());
    }

    void Release()
    {
        me->InterruptNonMeleeSpells(false);
        RemoveVines();
        me->DespawnOrUnsummon(1s);
    }

    ObjectGuid _target;
};

// 236524 - Poisonous Spores: only for the players in the garden, not for their pets far away.
class spell_cen_poisonous_spores : public SpellScript
{
    PrepareSpellScript(spell_cen_poisonous_spores);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        WorldObject const* caster = GetCaster();
        targets.remove_if([caster](WorldObject const* object)
        {
            return !object->IsPlayer() || !object->IsWithinDist2d(caster, RoomRadius);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_cen_poisonous_spores::FilterTargets, EFFECT_0,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};
}

using namespace CathedralOfEternalNight;
using namespace CathedralOfEternalNight::Agronox;

void AddSC_boss_agronox_dc()
{
    RegisterCENCreatureAI(boss_agronox);
    RegisterCENCreatureAI(npc_cen_fulminating_lasher);
    RegisterCENCreatureAI(npc_cen_choking_vines);
    RegisterSpellScript(spell_cen_poisonous_spores);
}
