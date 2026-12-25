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
 * Cathedral of Eternal Night (map 1677): Thrashbite the Scornful, second boss, in the Emerald Archives.
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/CathedralEternalNight/boss_thrashbite_the_scornful.cpp at
 * d107da614).
 *
 *   boss_thrashbite_the_scornful       117194
 *   npc_cen_thrashbite_cudgel          121710
 *   spell_cen_destructive_rampage      240951
 *   spell_cen_scornful_charge          238469
 *
 * What a bot has to do: nothing. A charge costs whoever it hits less than half of the health, and healers keep up.
 *
 * DC deltas vs LegionCore:
 *   * He is hidden until Gazerax is dead (instance data, so also after a restart).
 *   * The end of the gaze and of the charge are timed by himself, not by the aura on the player: if the player dies or
 *     the way is blocked, the fight goes on.
 *   * The cudgel hits a player at most once in three seconds; LegionCore let it hit every 0.3 seconds.
 *   * A bookcase he ran into stays open until the next try. LegionCore never closed one again.
 */

#include "Containers.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "../../Pandaria/pandaria_script_helpers.h"
#include "cathedral_of_eternal_night_dc.h"
#include <cmath>
#include <list>
#include <unordered_map>

namespace CathedralOfEternalNight::Thrashbite
{
enum Texts
{
    SAY_AGGRO                       = 0,
    SAY_PULVERIZING                 = 1,
    SAY_SCORNFUL_GAZE               = 2,
    SAY_SCORNFUL_HIT                = 3,
    SAY_DEATH                       = 4
};

enum Spells
{
    SPELL_PULVERIZING_CUDGEL        = 237276,
    SPELL_HEAVE_CUDGEL              = 243124,
    SPELL_DISARMED                  = 243158,
    SPELL_SCORNFUL_GAZE             = 237726,
    SPELL_SCORNFUL_CHARGE           = 238469,
    SPELL_WILD_THRASH               = 240547,

    // Cudgel
    SPELL_DESTRUCTIVE_RAMPAGE       = 240948,       // ticks 240951
    SPELL_DESTRUCTIVE_RAMPAGE_HIT   = 240951
};

enum Events
{
    EVENT_PULVERIZING_CUDGEL        = 1,
    EVENT_HEAVE_CUDGEL,
    EVENT_SCORNFUL_GAZE
};

enum Points
{
    POINT_CHARGE_PLAYER             = 1,
    POINT_CHARGE_BOOKCASE           = 2
};

float const RoomRadius = 90.0f;
float const ChargeWidth = 5.0f;
float const BookcaseWidth = 9.0f;
float const CudgelReach = 6.0f;
float const CudgelSpeed = 17.0f;

// The way of the cudgel along the shelves (387381 of LegionCore's waypoint_data_script).
std::vector<Position> const CudgelPath =
{
    { -573.15f, 2526.33f, 439.69f }, { -572.39f, 2510.69f, 439.37f }, { -565.99f, 2502.50f, 439.37f },
    { -555.93f, 2495.03f, 439.37f }, { -539.18f, 2492.15f, 439.37f }, { -525.24f, 2496.66f, 439.37f },
    { -517.73f, 2502.92f, 439.37f }, { -512.22f, 2512.73f, 439.37f }, { -510.44f, 2524.23f, 439.69f },
    { -510.55f, 2533.87f, 439.37f }, { -514.46f, 2543.67f, 439.37f }, { -520.82f, 2551.35f, 439.37f },
    { -530.64f, 2556.35f, 439.37f }, { -538.42f, 2558.11f, 439.37f }, { -549.14f, 2557.07f, 439.37f },
    { -555.95f, 2554.84f, 439.37f }, { -561.83f, 2550.75f, 439.37f }, { -567.30f, 2544.07f, 439.37f },
    { -570.44f, 2537.73f, 439.37f }, { -573.31f, 2526.71f, 439.69f }
};

Position const CudgelStart = { -573.15f, 2526.32f, 439.68f, 6.27f };

// Distance of a place from the line between two others, or a large number beside its ends.
float DistanceFromLine(Position const& from, Position const& to, Position const& place)
{
    float const dx = to.GetPositionX() - from.GetPositionX();
    float const dy = to.GetPositionY() - from.GetPositionY();
    float const length = std::sqrt(dx * dx + dy * dy);
    if (length < 0.5f)
        return from.GetExactDist2d(&place);

    float const px = place.GetPositionX() - from.GetPositionX();
    float const py = place.GetPositionY() - from.GetPositionY();
    float const along = (px * dx + py * dy) / length;
    if (along < 0.0f || along > length + ChargeWidth)
        return 1000.0f;

    return std::abs(px * dy - py * dx) / length;
}

// 117194 - Thrashbite the Scornful
struct boss_thrashbite_the_scornful : public BossAI
{
    boss_thrashbite_the_scornful(Creature* creature) : BossAI(creature, DATA_THRASHBITE) { }

    void Reset() override
    {
        _Reset();
        _gazeTarget.Clear();
        _charging = false;
        me->RemoveAurasDueToSpell(SPELL_DISARMED);

        if (!instance->GetData(DATA_THRASHBITE_READY))
            DCCathedral::Conceal(me);
    }

    void DoAction(int32 action) override
    {
        // Also when somebody fights him already: bots walk up to his place and strike before he is there. Hidden and
        // passive he would stay out of reach for everybody but the one who struck.
        if (action == ACTION_APPEAR)
            DCCathedral::Reveal(me);
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);
        DCPandaria::SayIfText(me, SAY_AGGRO);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

        events.ScheduleEvent(EVENT_PULVERIZING_CUDGEL, 5s);
        events.ScheduleEvent(EVENT_HEAVE_CUDGEL, 14s);
        events.ScheduleEvent(EVENT_SCORNFUL_GAZE, 29s);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        scheduler.CancelAll();
        _JustDied();
        DCPandaria::SayIfText(me, SAY_DEATH);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_SCORNFUL_GAZE && target->IsPlayer())
            _gazeTarget = target->GetGUID();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && _charging && (id == POINT_CHARGE_PLAYER || id == POINT_CHARGE_BOOKCASE))
            EndCharge(id);
    }

    // Whoever stands on the way of the last charge.
    bool IsInTheWay(WorldObject const* object) const
    {
        return DistanceFromLine(_chargeStart, me->GetPosition(), object->GetPosition()) <= ChargeWidth;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        if (_charging || me->HasAura(SPELL_WILD_THRASH))
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 const eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_PULVERIZING_CUDGEL:
                    DCPandaria::SayIfText(me, SAY_PULVERIZING);
                    DoCastAOE(SPELL_PULVERIZING_CUDGEL);
                    events.Repeat(34s);
                    break;
                case EVENT_HEAVE_CUDGEL:
                    DoCastSelf(SPELL_HEAVE_CUDGEL);
                    events.Repeat(36s);
                    break;
                case EVENT_SCORNFUL_GAZE:
                    DCPandaria::SayIfText(me, SAY_SCORNFUL_GAZE);
                    _gazeTarget.Clear();
                    DoCastAOE(SPELL_SCORNFUL_GAZE);
                    // The channel lasts seven seconds.
                    scheduler.Schedule(7200ms, [this](TaskContext const& /*context*/)
                    {
                        StartCharge();
                    });
                    events.Repeat(36s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

    void JustSummoned(Creature* summon) override
    {
        BossAI::JustSummoned(summon);
        if (summon->GetEntry() == NPC_CUDGEL)
            if (Aura* disarmed = me->AddAura(SPELL_DISARMED, me))
            {
                disarmed->SetMaxDuration(12 * IN_MILLISECONDS);
                disarmed->SetDuration(12 * IN_MILLISECONDS);
            }
    }

private:
    // The first bookcase still closed on the way to the player, else the first player on it.
    void StartCharge()
    {
        Unit* target = ObjectAccessor::GetUnit(*me, _gazeTarget);
        if (!target || !target->IsAlive() || !me->IsWithinDist2d(target, RoomRadius))
            return;

        me->InterruptNonMeleeSpells(false);

        WorldObject const* goal = target;
        uint32 point = POINT_CHARGE_PLAYER;
        for (uint32 entry = GO_BOOKCASE_FIRST; entry <= GO_BOOKCASE_LAST; ++entry)
            if (GameObject* bookcase = me->FindNearestGameObject(entry, RoomRadius))
                if (bookcase->GetGoState() == GO_STATE_READY && bookcase->IsInBetween(me, target, BookcaseWidth)
                    && (point == POINT_CHARGE_PLAYER || me->GetExactDist2d(bookcase) < me->GetExactDist2d(goal)))
                {
                    goal = bookcase;
                    point = POINT_CHARGE_BOOKCASE;
                }

        if (point == POINT_CHARGE_PLAYER)
            for (auto const& ref : me->GetMap()->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (DCCathedral::IsFighter(player) && player->IsInBetween(me, target, ChargeWidth)
                        && me->GetExactDist2d(player) < me->GetExactDist2d(goal))
                        goal = player;

        _charging = true;
        _chargeStart = me->GetPosition();
        DCCathedral::FaceNow(me, goal);

        // Not into the middle of the shelf.
        float const gap = point == POINT_CHARGE_BOOKCASE ? 5.0f : 1.0f;
        float const distance = std::max(1.0f, me->GetExactDist2d(goal) - gap);
        float x = me->GetPositionX() + std::cos(me->GetOrientation()) * distance;
        float y = me->GetPositionY() + std::sin(me->GetOrientation()) * distance;
        float z = goal->GetPositionZ();
        me->UpdateAllowedPositionZ(x, y, z);
        me->GetMotionMaster()->MoveCharge(x, y, z, SPEED_CHARGE, point);

        scheduler.Schedule(4s, [this, point](TaskContext const& /*context*/)
        {
            if (_charging)
                EndCharge(point);
        });
    }

    void EndCharge(uint32 point)
    {
        _charging = false;

        if (point == POINT_CHARGE_PLAYER)
        {
            DCPandaria::SayIfText(me, SAY_SCORNFUL_HIT);
            DoCastAOE(SPELL_SCORNFUL_CHARGE, true);
            return;
        }

        DoCastSelf(SPELL_WILD_THRASH, true);

        GameObject* nearest = nullptr;
        for (uint32 entry = GO_BOOKCASE_FIRST; entry <= GO_BOOKCASE_LAST; ++entry)
            if (GameObject* bookcase = me->FindNearestGameObject(entry, 15.0f))
                if (bookcase->GetGoState() == GO_STATE_READY
                    && (!nearest || me->GetExactDist2d(bookcase) < me->GetExactDist2d(nearest)))
                    nearest = bookcase;

        if (nearest)
            nearest->SetGoState(GO_STATE_ACTIVE);

        if (GetDifficulty() == DUNGEON_DIFFICULTY_EPIC)
        {
            std::list<uint32> books = { NPC_BOOK_FICTION, NPC_BOOK_SATIRE, NPC_BOOK_BIOGRAPHY };
            Acore::Containers::RandomResize(books, 2);
            for (uint32 const book : books)
            {
                Position place = me->GetPosition();
                place.m_positionX += frand(-5.0f, 5.0f);
                place.m_positionY += frand(-5.0f, 5.0f);
                me->UpdateAllowedPositionZ(place.m_positionX, place.m_positionY, place.m_positionZ);
                if (Creature* summon = me->SummonCreature(book, place, TEMPSUMMON_CORPSE_TIMED_DESPAWN,
                    3 * IN_MILLISECONDS))
                    DoZoneInCombat(summon);
            }
        }
    }

    ObjectGuid _gazeTarget;
    Position _chargeStart;
    bool _charging = false;
};

// 121710 - The cudgel flies once around the library.
struct npc_cen_thrashbite_cudgel : public ScriptedAI
{
    npc_cen_thrashbite_cudgel(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        scheduler.Schedule(100ms, [this](TaskContext const& /*context*/)
        {
            me->NearTeleportTo(CudgelStart.GetPositionX(), CudgelStart.GetPositionY(), CudgelStart.GetPositionZ(),
                CudgelStart.GetOrientation());
            me->AddAura(SPELL_DESTRUCTIVE_RAMPAGE, me);           // no channel: it has to fly
        });

        scheduler.Schedule(300ms, [this](TaskContext const& /*context*/)
        {
            me->SetSpeedRate(MOVE_RUN, CudgelSpeed / baseMoveSpeed[MOVE_RUN]);
            DCCathedral::FollowPoints(me, CudgelPath, FORCED_MOVEMENT_RUN);
        });

        me->DespawnOrUnsummon(13s);
    }

    // At most one hit in three seconds for everybody, and only where the cudgel really is.
    bool MayHit(WorldObject const* object)
    {
        if (!object->IsPlayer() || !object->IsWithinDist2d(me, CudgelReach))
            return false;

        uint32& next = _nextHit[object->GetGUID()];
        if (_time < next)
            return false;

        next = _time + 3 * IN_MILLISECONDS;
        return true;
    }

    void UpdateAI(uint32 diff) override
    {
        _time += diff;
        scheduler.Update(diff);
    }

private:
    std::unordered_map<ObjectGuid, uint32> _nextHit;
    uint32 _time = 1;
};

// 240951 - Destructive Rampage: the target type means "everybody in the area" to 3.3.5.
class spell_cen_destructive_rampage : public SpellScript
{
    PrepareSpellScript(spell_cen_destructive_rampage);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Creature* caster = GetCaster()->ToCreature();
        auto* cudgel = caster ? CAST_AI(npc_cen_thrashbite_cudgel, caster->AI()) : nullptr;
        targets.remove_if([cudgel](WorldObject const* object)
        {
            return !cudgel || !cudgel->MayHit(object);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_cen_destructive_rampage::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 238469 - Scornful Charge: everybody on the way he just ran.
class spell_cen_scornful_charge : public SpellScript
{
    PrepareSpellScript(spell_cen_scornful_charge);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Creature* caster = GetCaster()->ToCreature();
        auto* boss = caster ? CAST_AI(boss_thrashbite_the_scornful, caster->AI()) : nullptr;
        targets.remove_if([boss](WorldObject const* object)
        {
            return !boss || !boss->IsInTheWay(object);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_cen_scornful_charge::FilterTargets, EFFECT_ALL,
            TARGET_UNIT_SRC_AREA_ENEMY);
    }
};
}

using namespace CathedralOfEternalNight;
using namespace CathedralOfEternalNight::Thrashbite;

void AddSC_boss_thrashbite_the_scornful_dc()
{
    RegisterCENCreatureAI(boss_thrashbite_the_scornful);
    RegisterCENCreatureAI(npc_cen_thrashbite_cudgel);
    RegisterSpellScript(spell_cen_destructive_rampage);
    RegisterSpellScript(spell_cen_scornful_charge);
}
