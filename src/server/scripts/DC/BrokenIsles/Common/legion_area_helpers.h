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
 * Broken Isles five-mans: areas that move or do something special.
 *
 * The newer client has "area triggers": shapes that lie on the ground, fly or grow and do something to whoever is
 * inside. Areas that only hurt who stands in them became dynamic objects (GROUND in the data files). For the others a
 * script summons a helper creature with an invisible body; it wears the look of the area as an aura and looks who is
 * inside.
 */

#ifndef DEF_BROKENISLES_AREA_HELPERS_H
#define DEF_BROKENISLES_AREA_HELPERS_H

#include "../DarkheartThicket/legion_fight_helpers.h"
#include "MotionMaster.h"
#include "ScriptedCreature.h"
#include <cmath>
#include <set>

namespace DCLegionFight
{
struct AreaHelperAI : public ScriptedAI
{
    AreaHelperAI(Creature* creature, float radius, Milliseconds tick = 250ms)
        : ScriptedAI(creature), _radius(radius), _tick(tick), _wait(tick)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        me->SetCombatMovement(false);
    }

    // Once when they step in, once when they step out (or die), and at every look round while they are inside.
    virtual void OnEnter(Player* /*player*/) { }
    virtual void OnLeave(Player* /*player*/) { }
    virtual void OnStay(Player* /*player*/) { }

    virtual bool IsInside(Player const* player) const
    {
        return player->GetExactDist2d(me) <= _radius && std::fabs(player->GetPositionZ() - me->GetPositionZ()) < 8.0f;
    }

    void SetRadius(float radius) { _radius = radius; }
    [[nodiscard]] float GetRadius() const { return _radius; }

    void AttackStart(Unit* /*target*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }
    void OnDespawn() override { LeaveAll(); }

    void JustDied(Unit* /*killer*/) override { LeaveAll(); }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!me->IsInWorld() || !me->IsAlive())
            return;

        if (_wait > Milliseconds(diff))
        {
            _wait -= Milliseconds(diff);
            return;
        }

        _wait = _tick;
        LookRound();
    }

protected:
    // A straight flight at a fixed speed, without a path over the ground.
    void FlyTo(Position const& place, float speed, uint32 id = 0)
    {
        me->GetMotionMaster()->MovePoint(id, place, FORCED_MOVEMENT_RUN, speed, false);
    }

    void LeaveAll()
    {
        for (ObjectGuid const& guid : _inside)
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                OnLeave(player);

        _inside.clear();
    }

private:
    void LookRound()
    {
        std::set<ObjectGuid> now;
        for (Player* player : LivingPlayers(me->GetMap()))
        {
            if (!IsInside(player))
                continue;

            now.insert(player->GetGUID());
            if (!_inside.count(player->GetGUID()))
                OnEnter(player);

            OnStay(player);
            if (!me->IsInWorld() || me->IsDuringRemoveFromWorld())
                return;
        }

        std::set<ObjectGuid> const before = std::move(_inside);
        _inside = std::move(now);
        for (ObjectGuid const& guid : before)
            if (!_inside.count(guid))
                if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                    OnLeave(player);
    }

    float _radius;
    Milliseconds const _tick;
    Milliseconds _wait;
    std::set<ObjectGuid> _inside;
};
}

#endif // DEF_BROKENISLES_AREA_HELPERS_H
