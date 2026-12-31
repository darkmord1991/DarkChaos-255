/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "TargetedMovementGenerator.h"
#include "CombatManager.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "GameTime.h"
#include "HalfTest.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "Pet.h"
#include "PetMovement.h"
#include "PetState.h"
#include "Player.h"
#include "Spell.h"
#include "ThreatManager.h"
#include "Transport.h"
#include <G3D/Vector3.h>

static bool IsMutualChase(Unit* owner, Unit* target)
{
    if (target->GetMotionMaster()->GetCurrentMovementGeneratorType() != CHASE_MOTION_TYPE)
        return false;

    return target->GetVictim() == owner;
}

inline float GetChaseRange(Unit const* owner, Unit const* target)
{
    float hitboxSum = owner->GetCombatReach() + target->GetCombatReach();

    float hoverDelta = owner->GetHoverHeight() - target->GetHoverHeight();
    if (hoverDelta != 0.0f)
        return std::sqrt(std::max(hitboxSum * hitboxSum - hoverDelta * hoverDelta, 0.0f));

    return hitboxSum;
}

namespace
{
    // DarkChaos: how often a chase without a real player looks for a new path (part of the 400 ms distance check)
    constexpr int32 CHASE_STEP = 200;

    // DarkChaos: how long a free view stays valid while the chaser and its target stand (a door may close)
    constexpr Milliseconds FREE_VIEW_TIME = 1s;

    // DarkChaos: how long, and how far the target may move, until a pet tries the spot behind it again
    constexpr Milliseconds PET_SPOT_TIME = 2s;
    constexpr float PET_SPOT_DISTANCE = 10.0f;

    bool BelongsToRealPlayer(Unit const* unit)
    {
        Player const* player = unit->GetCharmerOrOwnerPlayerOrPlayerItself();
        return player && player->GetSession() && !player->GetSession()->IsBot();
    }

    // DC.Perf.HalfTest: a creature type or a bot in the half without the steps
    bool ChasesWithoutSteps(Unit const* owner)
    {
        uint32 const id = owner->IsPlayer() ? owner->GetGUID().GetCounter() : owner->GetEntry();
        return DarkChaos::IsRuleOff(DarkChaos::HalfTestRule::ChaseStep, id);
    }

    // Whether a pet walks more than twice the direct distance to a spot around its target
    bool IsLongWayToSpot(Unit const* pet, float x, float y, float z, float pathLength)
    {
        constexpr float MIN_LENGTH = 10.0f; // below that, another spot saves nothing

        return pathLength > MIN_LENGTH && pathLength > 2.0f * pet->GetExactDist(x, y, z);
    }
}

template<class T>
bool ChaseMovementGenerator<T>::PositionOkay(T* owner, Unit* target, Optional<float> maxDistance, Optional<ChaseAngle> angle)
{
    Optional<bool> withinLOS;
    return PositionOkay(owner, target, maxDistance, angle, withinLOS);
}

template<class T>
bool ChaseMovementGenerator<T>::PositionOkay(T* owner, Unit* target, Optional<float> maxDistance,
    Optional<ChaseAngle> angle, Optional<bool>& withinLOS)
{
    float const distSq = owner->GetExactDistSq(target);

    // Distance between owner(chaser) and target is greater than the allowed distance.
    if (maxDistance && distSq > G3D::square(*maxDistance))
        return false;

    // owner's relative angle to its target is not within boundaries
    if (angle && !angle->IsAngleOkay(target->GetRelativeAngle(owner)))
        return false;

    // owner cannot see its target
    if (!withinLOS)
        withinLOS = owner->IsWithinLOSInMap(target);

    return *withinLOS;
}

// DarkChaos: a fight on one place asked for the same line of sight at every step. In the open world, a free view stays
// valid for FREE_VIEW_TIME while neither of the two moves.
template<class T>
bool ChaseMovementGenerator<T>::SeesStandingTarget(T* owner, Unit* target)
{
    if (owner->GetMap()->Instanceable())
        return owner->IsWithinLOSInMap(target);

    Milliseconds const now = GameTime::GetGameTimeMS();
    if (_freeView && now - _freeView->Time < FREE_VIEW_TIME && owner->GetExactDistSq(_freeView->Owner) == 0.0f &&
        target->GetExactDistSq(_freeView->Target) == 0.0f)
        return true;

    _freeView.reset();
    if (!owner->IsWithinLOSInMap(target))
        return false;

    _freeView = FreeView{ owner->GetPosition(), target->GetPosition(), now };
    return true;
}

// DarkChaos: whether the spot of the last search around the target still counts
template<class T>
bool ChaseMovementGenerator<T>::RemembersSpot(Unit const* target)
{
    if (_petSpot && (GameTime::GetGameTimeMS() - _petSpot->Time >= PET_SPOT_TIME ||
        target->GetExactDistSq(_petSpot->Target) >= G3D::square(PET_SPOT_DISTANCE)))
        _petSpot.reset();

    return _petSpot.has_value();
}

template<class T>
void ChaseMovementGenerator<T>::SetOffsetAndAngle(std::optional<ChaseRange> dist, std::optional<ChaseAngle> angle)
{
    _range = dist;
    _angle = angle;
    _fallbackPositioning = false;
    _lastTargetPosition.reset();
    _petSpot.reset();
    if (i_path)
        i_path->Clear();
}

template<class T>
void ChaseMovementGenerator<T>::SetNewTarget(Unit* target)
{
    if (target != GetTarget())
        _firstPath = true;

    SetTarget(target);
    _fallbackPositioning = false;
    _lastTargetPosition.reset();
    _freeView.reset();
    _petSpot.reset();
    if (i_path)
        i_path->Clear();
}

template<class T>
void ChaseMovementGenerator<T>::DistanceYourself(T* owner, float distance)
{
    // make a new path if we have to...
    if (!i_path)
        i_path = std::make_unique<PathGenerator>(owner);
    else
        i_path->Clear();

    float x, y, z;
    GetTarget()->GetNearPoint(owner, x, y, z, owner->GetBoundaryRadius(), distance, GetTarget()->GetAngle(owner));
    if (DispatchSplineToPosition(owner, x, y, z, false, false, 0.f, false, false))
    {
        m_currentMode = CHASE_MODE_DISTANCING;
        if constexpr (!std::is_same_v<T, Player>)
        {
            owner->AI()->DistancingStarted();
        }
    }
}

// Whether the owner could attack its target while standing at the given position
template<class T>
bool ChaseMovementGenerator<T>::IsTargetInReachFrom(Creature const* owner, G3D::Vector3 const& pos) const
{
    Unit const* target = GetTarget();
    float const meleeRange = owner->GetMeleeRange(target);

    if (!IsMeleeChase())
    {
        float const maxRange = std::max(_range->MaxRange + GetChaseRange(owner, target), meleeRange);
        return target->GetExactDistSq(pos.x, pos.y, pos.z) <= G3D::square(maxRange);
    }

    // fliers are not bound to the height their path ends at
    if (owner->CanFly())
        return target->GetExactDist2dSq(pos.x, pos.y) <= G3D::square(meleeRange);

    return target->GetExactDistSq(pos.x, pos.y, pos.z) <= G3D::square(meleeRange);
}

// Whether the given position is right below or above the target and still out of reach
template<class T>
bool ChaseMovementGenerator<T>::IsDeadEnd(Creature const* owner, G3D::Vector3 const& pos) const
{
    return GetTarget()->GetExactDist2dSq(pos.x, pos.y) <= G3D::square(owner->GetMeleeRange(GetTarget()))
        && !IsTargetInReachFrom(owner, pos);
}

template<class T>
void ChaseMovementGenerator<T>::SetTargetUnreachable(Creature* owner)
{
    Unit* target = GetTarget();

    // the evade timer of a previous target does not count for this one
    if (owner->GetCannotReachTarget() != target->GetGUID())
        owner->SetCannotReachTarget();

    owner->SetCannotReachTarget(target->GetGUID());

    // ranged units also chase into melee for a while (e.g. silenced or without line of sight)
    bool const isMeleeUnit = IsMeleeChase() && !(owner->AI() && owner->AI()->IsRangedUnit());

    // a melee creature with nobody else to fight does not wait for a flying target to come down
    if (!NeedsOnlyPath(owner) && isMeleeUnit && target->IsFlying() && !owner->IsWithinMeleeRange(target)
        && owner->GetThreatMgr().GetThreatListSize() <= 1)
        owner->GetCombatManager().ExpireEvadeTimer();
}

// Whether the target only counts as unreachable when no path is found
template<class T>
bool ChaseMovementGenerator<T>::NeedsOnlyPath(Creature const* owner) const
{
    if (owner->IsPet() || owner->IsControlledByPlayer())
        return true;

    // fights between NPCs may be staged out of reach
    Unit const* target = GetTarget();
    if (!target->IsCharmedOwnedByPlayerOrPlayer())
        return true;

    // vehicles driven by players fight from the air, out of reach of their attackers (e.g. Oculus drakes)
    return target->IsCreature() && target->IsVehicle();
}

template<class T>
void ChaseMovementGenerator<T>::UpdateReachabilityOnArrival(Creature* owner)
{
    if (NeedsOnlyPath(owner) || IsTargetInReachFrom(owner, owner->GetPosition()))
        owner->SetCannotReachTarget();
    // jumps and knockbacks end soon
    else if (!GetTarget()->IsFalling() && !GetTarget()->IsOnParabolicSpline())
        SetTargetUnreachable(owner);
}

template<class T>
bool ChaseMovementGenerator<T>::DispatchSplineToPosition(T* owner, float x, float y, float z, bool walk, bool cutPath, float maxTarget, bool forceDest, bool target)
{
    Creature* cOwner = owner->ToCreature();
    Pet* pet = cOwner ? cOwner->ToPet() : nullptr;
    G3D::Vector3 const targetPos = GetTarget()->GetPosition();

    if (owner->IsHovering())
        owner->UpdateAllowedPositionZ(x, y, z);

    auto isPathUsable = [&]()
    {
        uint32 pathType = i_path->GetPathType();
        if (pathType & PATHFIND_NOPATH)
            return false;

        // For pets, treat incomplete paths as failures to avoid clipping through geometry
        // Players and Player-controlled units have more erratic movement, skip failure
        if (cOwner && (cOwner->IsPet() || cOwner->IsControlledByPlayer())
            && !GetTarget()->IsCharmedOwnedByPlayerOrPlayer())
        {
            if (pathType & PATHFIND_INCOMPLETE)
                return false;

            // DarkChaos: a way too long for the path search comes back as a straight line through everything
            if ((pathType & PATHFIND_SHORT) && pet && DarkChaos::HasPetMovementRules(pet))
                return false;
        }

        return true;
    };

    bool pathFailed = !i_path->CalculatePath(x, y, z, forceDest) || !isPathUsable();
    bool usedFallback = false;

    // DarkChaos: the spot of the last search has no way any more. The next update starts again behind the target.
    if (pathFailed && _petSpot)
    {
        _petSpot.reset();
        _lastTargetPosition.reset();
        return false;
    }

    bool const otherSpotAllowed = IsMeleeChase() && !GetTarget()->IsCharmedOwnedByPlayerOrPlayer();

    // DarkChaos: a pet looks for another spot around every target, not only around a big one, and also when the way to
    // the spot behind the target is a long one. What it finds counts for a while, so there is one such round at most in
    // PET_SPOT_TIME.
    bool looksAround = false;
    std::unique_ptr<PathGenerator> longWay;
    if (pet && otherSpotAllowed && (pathFailed ||
        (!cutPath && !_petSpot && IsLongWayToSpot(owner, x, y, z, i_path->getPathLength()))) &&
        DarkChaos::HasPetMovementRules(pet))
    {
        looksAround = true;
        if (!pathFailed)
        {
            longWay = std::move(i_path);
            i_path = std::make_unique<PathGenerator>(owner);
            pathFailed = true;
        }
    }

    auto findOtherWay = [&]()
    {
        if (pet)
            DarkChaos::PetCounters::Count(DarkChaos::PetCounter::ChaseExtraSearch, DarkChaos::IsBotPet(pet));

        // Instead of a long way, only a clearly shorter one
        i_path->Clear();
        return i_path->CalculatePath(x, y, z, forceDest) && isPathUsable() &&
            (!longWay || i_path->getPathLength() < 0.75f * longWay->getPathLength());
    };

    // Targets with an oversized combat reach can stand entirely over unwalkable space
    // (e.g. Kologarn) so pathing to their center or to an angled near point (pets chase
    // to behind the target, which may hang over the void) fails even though the melee
    // ring covers the navmesh. Retry against the nearest point on the ring, ignoring the
    // chase angle, via GetNearPoint2D: GetNearPoint's LoS repositioning must be avoided
    // here, it can rotate the point to the far side of the target.
    if (pathFailed && otherSpotAllowed && (looksAround || GetTarget()->GetCombatReach() > NOMINAL_MELEE_RANGE))
    {
        GetTarget()->GetNearPoint2D(owner, x, y, 0.0f, GetTarget()->GetAngle(owner));
        z = targetPos.z;
        owner->UpdateAllowedPositionZ(x, y, z);
        if (std::abs(z - targetPos.z) < maxTarget)
        {
            pathFailed = !findOtherWay();
            // the destination already lies on the melee ring, nothing to cut
            cutPath = false;

            if (!pathFailed)
                usedFallback = true;
        }

        if (pathFailed)
        {
            // If the nearest point on the melee ring is also unpathable (e.g. Brain of Yogg-Saron
            // where the 30yd combat reach extends beyond the room's walls into geometry, but the
            // floor directly underneath the target is walkable), fall back to pathing directly
            // toward the target's ground position and cut the path once within combat range.
            float groundZ = targetPos.z;
            owner->UpdateAllowedPositionZ(targetPos.x, targetPos.y, groundZ);
            if (std::abs(groundZ - targetPos.z) < maxTarget)
            {
                x = targetPos.x;
                y = targetPos.y;
                z = groundZ;
                pathFailed = !findOtherWay();
                cutPath = true;
                if (!pathFailed)
                    usedFallback = true;
            }
        }
    }

    if (longWay && pathFailed)
    {
        i_path = std::move(longWay);
        cutPath = false;
        pathFailed = false;
    }

    if (looksAround && !pathFailed)
    {
        PetSpotKind kind = PetSpotKind::Behind;
        if (usedFallback)
            kind = cutPath ? PetSpotKind::Target : PetSpotKind::Nearest;

        _petSpot = PetSpot{ kind, GetTarget()->GetPosition(), GameTime::GetGameTimeMS() };
    }

    if (pathFailed)
    {
        _fallbackPositioning = false;
        if (cOwner)
        {
            if (pet)
                DarkChaos::OnPetChaseGivenUp(pet, GetTarget());

            SetTargetUnreachable(cOwner);

            if (cOwner->IsPet() || cOwner->IsControlledByPlayer())
                cOwner->AttackStop();
        }

        owner->StopMoving();
        return false;
    }

    _fallbackPositioning = usedFallback || (_petSpot && _petSpot->Kind != PetSpotKind::Behind);
    if (usedFallback && pet)
        DarkChaos::PetCounters::Count(DarkChaos::PetCounter::ChaseSecondTry, DarkChaos::IsBotPet(pet));

    if (cutPath)
        i_path->ShortenPathUntilDist(targetPos, maxTarget);

    if (cOwner)
    {
        // the fallback destinations were already checked against the target's reach
        if (!target || usedFallback || NeedsOnlyPath(cOwner)
            || IsTargetInReachFrom(cOwner, i_path->GetPath().back()))
            cOwner->SetCannotReachTarget();
        // only the first path may lead below or above a target out of reach, jumps and knockbacks end soon
        else if (!_firstPath && !GetTarget()->IsFalling() && !GetTarget()->IsOnParabolicSpline()
            && IsDeadEnd(cOwner, i_path->GetPath().back()))
        {
            // a movement already under way is finished first
            if (!owner->HasUnitState(UNIT_STATE_CHASE_MOVE))
                UpdateReachabilityOnArrival(cOwner);

            return false;
        }
        else if (cOwner->GetCannotReachTarget() != GetTarget()->GetGUID())
            cOwner->SetCannotReachTarget();
    }

    if (target)
        _firstPath = false;

    owner->AddUnitState(UNIT_STATE_CHASE_MOVE);
    i_recalculateTravel = true;

    Movement::MoveSplineInit init(owner);
    init.MovebyPath(i_path->GetPath());
    if (target)
        init.SetFacing(GetTarget());
    init.SetWalk(walk);
    init.Launch();

    return true;
}

template<class T>
bool ChaseMovementGenerator<T>::DoUpdate(T* owner, uint32 time_diff)
{
    if (!GetTarget() || !GetTarget()->IsInWorld() || !owner->IsInMap(GetTarget()))
        return false;

    if (!owner || !owner->IsAlive())
        return false;

    Creature* cOwner = owner->ToCreature();

    if (owner->HasUnitState(UNIT_STATE_NO_COMBAT_MOVEMENT)) // script paused combat movement
    {
        owner->StopMoving();
        _lastTargetPosition.reset();
        if (i_path)
            i_path->Clear();

        if (cOwner)
            cOwner->SetCannotReachTarget();

        return true;
    }

    bool isStoppedBecauseOfCasting = cOwner && cOwner->IsMovementPreventedByCasting();

    // the owner might be unable to move (rooted or casting), or we have lost the target, pause movement
    if (owner->HasUnitState(UNIT_STATE_NOT_MOVE) || HasLostTarget(owner) || isStoppedBecauseOfCasting)
    {
        // Every time a caster mob stops to cast a spell, the leash timer ticks down. Once the timer expires, the mob evades and walks home.
        owner->StopMoving();
        _lastTargetPosition.reset();
        if (i_path)
            i_path->Clear();

        if (cOwner)
            cOwner->SetCannotReachTarget();

        return true;
    }

    bool forceDest =
        //(cOwner && (cOwner->isWorldBoss() || cOwner->IsDungeonBoss())) || // force for all bosses, even not in instances
        (GetTarget()->IsPlayer() && GetTarget()->ToPlayer()->IsGameMaster()) || // for .npc follow
        (owner->CanFly())
        ; // closes "bool forceDest", that way it is more appropriate, so we can comment out crap whenever we need to

    Unit* target = GetTarget();

    bool mutualChase = IsMutualChase(owner, target);
    bool const mutualTarget = target->GetVictim() == owner;
    float const chaseRange = GetChaseRange(owner, target);
    float const meleeRange = owner->GetMeleeRange(target);
    float const minTarget = (_range ? _range->MinTolerance : 0.0f) + chaseRange;
    float const maxRange = _range ? _range->MaxRange + chaseRange : meleeRange; // melee range already includes hitboxes
    float const maxTarget = _range ? _range->MaxTolerance + chaseRange : CONTACT_DISTANCE + chaseRange;

    Optional<ChaseAngle> angle = (mutualChase || _fallbackPositioning) ? Optional<ChaseAngle>() : _angle;

    // Prevent almost infinite spinning of mutual targets.
    if (angle && !mutualChase && _mutualChase && mutualTarget && chaseRange < meleeRange)
    {
        angle = Optional<ChaseAngle>();
        mutualChase = true;
    }

    // Prevent almost infinite spinning for pets with mutualTarget
    // _mutualChase is false for previous check
    if (angle && !mutualChase && !_mutualChase && mutualTarget && chaseRange < meleeRange && cOwner && cOwner->IsPet())
    {
        angle = Optional<ChaseAngle>();
        mutualChase = true;
    }

    // periodically check if we're already in the expected range...
    int32 const expiryBefore = i_recheckDistance.GetExpiry();
    i_recheckDistance.Update(time_diff);
    bool chaseStepDue = expiryBefore / CHASE_STEP != i_recheckDistance.GetExpiry() / CHASE_STEP;
    bool const recheck = i_recheckDistance.Passed();
    Optional<bool> withinLOS;
    if (recheck)
    {
        chaseStepDue = true;
        i_recheckDistance.Reset(400); // Sniffed value

        if (m_currentMode != CHASE_MODE_DISTANCING)
        {
            if (i_recalculateTravel && PositionOkay(owner, target, maxTarget, angle, withinLOS))
            {
                if ((owner->HasUnitState(UNIT_STATE_CHASE_MOVE) && !target->isMoving() && !mutualChase) || _range)
                {
                    i_recalculateTravel = false;
                    i_path = nullptr;
                    if (cOwner)
                        cOwner->SetCannotReachTarget();
                    owner->StopMoving();
                    owner->SetInFront(target);
                    MovementInform(owner);
                    return true;
                }
            }
        }
    }

    // ignore orientation-only changes when no chase angle is enforced
    auto hasTargetMoved = [&]()
    {
        constexpr float CHASE_TARGET_MOVED_DIST_SQ = 0.04f; // 0.2 yd
        return !_lastTargetPosition
            || target->GetExactDistSq(_lastTargetPosition.value()) > CHASE_TARGET_MOVED_DIST_SQ
            || (angle && !G3D::fuzzyEq(target->GetOrientation(), _lastTargetPosition->GetOrientation()));
    };

    // if we're done moving, we want to clean up
    if (owner->HasUnitState(UNIT_STATE_CHASE_MOVE) && owner->movespline->Finalized())
    {
        i_recalculateTravel = false;
        i_path = nullptr;
        owner->ClearUnitState(UNIT_STATE_CHASE_MOVE);
        owner->SetInFront(target);

        if (cOwner)
        {
            if (m_currentMode == CHASE_MODE_DISTANCING || _fallbackPositioning)
                cOwner->SetCannotReachTarget();
            // a target that moved meanwhile gets a new path below
            else if (!hasTargetMoved())
                UpdateReachabilityOnArrival(cOwner);
        }

        MovementInform(owner);
    }

    if (cOwner)
    {
        if (i_recalculateTravel)
            i_leashExtensionTimer.Reset(cOwner->GetAttackTime(BASE_ATTACK));
    }

    if (m_currentMode == CHASE_MODE_DISTANCING)
        return true;

    // DarkChaos: a new path needs a path search, and a target that stands needs a line of sight test on each update. In
    // the open world a chase without a real player does both once per step, and at once when the owner stands and the
    // target moved.
    if (!chaseStepDue && _lastTargetPosition && mutualChase == _mutualChase && !owner->GetMap()->Instanceable()
        && (!owner->movespline->Finalized() || target->GetPosition() == _lastTargetPosition.value())
        && !BelongsToRealPlayer(target) && !BelongsToRealPlayer(owner) && !ChasesWithoutSteps(owner))
        return true;

    // if the target moved, we have to consider whether to adjust
    // lost sight alone only matters once stopped
    bool const targetMoved = hasTargetMoved();
    bool stoppedLostLOS = false;
    if (!targetMoved && mutualChase == _mutualChase && recheck && !owner->HasUnitState(UNIT_STATE_CHASE_MOVE))
    {
        if (!withinLOS)
            withinLOS = SeesStandingTarget(owner, target);

        stoppedLostLOS = !*withinLOS;
    }

    if (targetMoved || mutualChase != _mutualChase || stoppedLostLOS)
    {
        _lastTargetPosition = target->GetPosition();
        _mutualChase = mutualChase;
        _fallbackPositioning = false;
        angle = mutualChase ? Optional<ChaseAngle>() : _angle;

        // DarkChaos: a moment ago the spot behind the target had no way, and another one had
        bool const otherSpot = RemembersSpot(target) && _petSpot->Kind != PetSpotKind::Behind;
        if (otherSpot)
            angle.reset();

        if (owner->HasUnitState(UNIT_STATE_CHASE_MOVE) || stoppedLostLOS
            || !PositionOkay(owner, target, maxTarget, angle, withinLOS))
        {
            // can we get to the target?
            if (cOwner && !target->isInAccessiblePlaceFor(cOwner))
            {
                if (Pet* pet = cOwner->ToPet(); pet && !pet->CanNotReachTarget())
                    DarkChaos::OnPetChaseGivenUp(pet, target);

                SetTargetUnreachable(cOwner);
                cOwner->StopMoving();
                i_path = nullptr;
                return true;
            }

            // figure out which way we want to move
            float x, y, z;
            target->GetPosition(x, y, z);
            bool withinRange = owner->IsInDist(target, maxRange);
            bool moveToward = true;
            if (withinRange)
            {
                if (!withinLOS)
                    withinLOS = owner->IsWithinLOSInMap(target);

                moveToward = !*withinLOS;
            }

            // keep existing PathGenerator across same-target repaths to reuse Detour poly corridor
            if (!i_path)
                i_path = std::make_unique<PathGenerator>(owner);
            else if (moveToward != _movingTowards)
                i_path->Clear();

            _movingTowards = moveToward;

            // Predict chase destination to keep up with chase target
            float additionalRange = 0;
            bool predictDestination = !mutualChase && target->isMoving();
            if (predictDestination)
            {
                UnitMoveType moveType = MOVE_RUN;
                if (target->CanFly())
                    moveType = target->HasUnitMovementFlag(MOVEMENTFLAG_BACKWARD) ? MOVE_FLIGHT_BACK : MOVE_FLIGHT;
                else
                {
                    if (target->IsWalking())
                        moveType = MOVE_WALK;
                    else
                        moveType = target->HasUnitMovementFlag(MOVEMENTFLAG_BACKWARD) ? MOVE_RUN_BACK : MOVE_RUN;
                }
                float speed = target->GetSpeed(moveType) * 0.5f;
                additionalRange = owner->GetExactDistSq(target) < G3D::square(speed) ? 0 : speed;
            }

            bool shortenPath;

            // if we want to move toward the target and there's no fixed angle...
            if (moveToward && !angle)
            {
                // ...we'll pathfind to the center, then shorten the path
                shortenPath = true;

                if (otherSpot)
                {
                    if (_petSpot->Kind == PetSpotKind::Nearest)
                    {
                        target->GetNearPoint2D(owner, x, y, 0.0f, target->GetAngle(owner));
                        shortenPath = false;
                    }

                    owner->UpdateAllowedPositionZ(x, y, z);
                }
            }
            else
            {
                // otherwise, we fall back to nearpoint finding
                target->GetNearPoint(owner, x, y, z, (moveToward ? maxTarget : minTarget) - chaseRange - additionalRange, 0, angle ? target->ToAbsoluteAngle(angle->RelativeAngle) : target->GetAngle(owner));
                shortenPath = false;
            }

            bool walk = false;
            if (cOwner && !cOwner->IsPet())
            {
                switch (cOwner->GetMovementTemplate().GetChase())
                {
                    case CreatureChaseMovementType::CanWalk:
                        walk = owner->IsWalking();
                        break;
                    case CreatureChaseMovementType::AlwaysWalk:
                        walk = true;
                        break;
                    default:
                        break;
                }
            }

            DispatchSplineToPosition(owner, x, y, z, walk, shortenPath, maxTarget, forceDest, true);
        }
        else if (cOwner)
            cOwner->SetCannotReachTarget();
    }

    return true;
}

//-----------------------------------------------//
template<>
void ChaseMovementGenerator<Player>::DoInitialize(Player* owner)
{
    i_path = nullptr;
    _lastTargetPosition.reset();
    _movingTowards = true;
    _fallbackPositioning = false;
    _firstPath = true;
    owner->StopMoving();
    owner->AddUnitState(UNIT_STATE_CHASE);
}

template<>
void ChaseMovementGenerator<Creature>::DoInitialize(Creature* owner)
{
    i_path = nullptr;
    _lastTargetPosition.reset();
    _petSpot.reset();
    _movingTowards = true;
    _fallbackPositioning = false;
    _firstPath = true;
    i_recheckDistance.Reset(0);
    i_leashExtensionTimer.Reset(owner->GetAttackTime(BASE_ATTACK));
    owner->AddUnitState(UNIT_STATE_CHASE);
}

template<class T>
void ChaseMovementGenerator<T>::DoFinalize(T* owner)
{
    owner->ClearUnitState(UNIT_STATE_CHASE | UNIT_STATE_CHASE_MOVE);
    if (Creature* cOwner = owner->ToCreature())
    {
        cOwner->SetCannotReachTarget();
    }
}

template<class T>
void ChaseMovementGenerator<T>::DoReset(T* owner)
{
    DoInitialize(owner);
}

template<class T>
void ChaseMovementGenerator<T>::MovementInform(T* owner)
{
    if (!owner->IsCreature())
        return;

    switch (m_currentMode)
    {
        default:
        {
            // Pass back the GUIDLow of the target. If it is pet's owner then PetAI will handle
            if (CreatureAI* AI = owner->ToCreature()->AI())
                AI->MovementInform(CHASE_MOTION_TYPE, GetTarget()->GetGUID().GetCounter());
            break;
        }
        case CHASE_MODE_DISTANCING:
        {
            if (CreatureAI* AI = owner->ToCreature()->AI())
                AI->DistancingEnded();
            break;
        }
    }

    m_currentMode = CHASE_MODE_NORMAL;
}

//-----------------------------------------------//

// Sniffed: a pet catching up to its owner tops out at 2.6x the owner's current run speed.
constexpr float FOLLOW_CATCHUP_MAX_MULTIPLIER = 2.6f;

// A pet, guardian or companion that follows a bot gets a new follow path at most this often while it still walks
// its last one. Bots move almost all the time, and a follower of a moving owner gets a new path on almost every
// update: with 5,000 bots these paths were about 30% of all path search time.
constexpr int32 BOT_FOLLOWER_REPATH_MS = 400;

static bool IsBot(Unit const* unit)
{
    Player const* player = unit->ToPlayer();
    return player && player->GetSession() && player->GetSession()->IsBot();
}

// Whether a follower walks more than twice the direct distance, for example back up to an owner who jumped off a ledge.
static bool IsLongWayRound(Unit const* follower, G3D::Vector3 const& destination, float pathLength)
{
    constexpr float MIN_DISTANCE = 5.0f; // below that, a step around a corner would count

    float const direct = follower->GetExactDist(destination.x, destination.y, destination.z);
    return direct > MIN_DISTANCE && pathLength > 2.0f * direct;
}

static float GetTargetSpeedInMotion(Unit* target)
{
    if (!target->movespline->Finalized())
        return target->movespline->Velocity();

    return target->GetSpeed(target->m_movementInfo.GetSpeedType());
}

static Optional<float> GetVelocity(Unit* owner, Unit* target, G3D::Vector3 const& dest, bool playerPet)
{
    Optional<float> speed = {};
    if (owner->IsInCombat() || owner->IsVehicle() || owner->HasUnitFlag(UNIT_FLAG_POSSESSED))
        return speed;

    // Guardians without a pet bar (Mirror Image, Shaman Elementals, ...) keep their own run speed.
    if (owner->IsGuardian() && !owner->IsControllableGuardian())
        return speed;

    bool isPetLike = owner->IsPet() || owner->IsGuardian() || owner->GetGUID() == target->GetCritterGUID() || owner->GetCharmerOrOwnerGUID() == target->GetGUID();

    // For pets/guardians/critters: sync with target's speed
    if (isPetLike)
    {
        speed = GetTargetSpeedInMotion(target);

        if (playerPet)
        {
            float distance = owner->GetDistance2d(dest.x, dest.y) - target->GetObjectSize() - (*speed / 2.f);
            if (distance > 0.f)
            {
                float const multiplier = std::min(1.f + (distance / 10.f), FOLLOW_CATCHUP_MAX_MULTIPLIER);
                *speed *= multiplier;
            }
        }
    }
    // Creature following another creature: keep the leader's pace only while it moves. A standing leader
    // would hand out its walk or run speed, so the follower closes in at its own speed instead.
    else if (owner->IsCreature() && target->IsCreature() && !target->movespline->Finalized())
        speed = target->movespline->Velocity();

    return speed;
}

static Position const PredictPosition(Unit* target)
{
    Position pos = target->GetPosition();
    // 0.5 - it's time (0.5 sec) between starting movement opcode (e.g. MSG_MOVE_START_FORWARD) and MSG_MOVE_HEARTBEAT sent by client
    float speed = target->GetSpeed(target->m_movementInfo.GetSpeedType()) * 0.5f;
    float orientation = target->GetOrientation();

    if (target->m_movementInfo.HasMovementFlag(MOVEMENTFLAG_FORWARD))
    {
        pos.m_positionX += cos(orientation) * speed;
        pos.m_positionY += std::sin(orientation) * speed;
    }
    else if (target->m_movementInfo.HasMovementFlag(MOVEMENTFLAG_BACKWARD))
    {
        pos.m_positionX -= cos(orientation) * speed;
        pos.m_positionY -= std::sin(orientation) * speed;
    }

    if (target->m_movementInfo.HasMovementFlag(MOVEMENTFLAG_STRAFE_LEFT))
    {
        pos.m_positionX += cos(orientation + M_PI / 2.f) * speed;
        pos.m_positionY += std::sin(orientation + M_PI / 2.f) * speed;
    }
    else if (target->m_movementInfo.HasMovementFlag(MOVEMENTFLAG_STRAFE_RIGHT))
    {
        pos.m_positionX += cos(orientation - M_PI / 2.f) * speed;
        pos.m_positionY += std::sin(orientation - M_PI / 2.f) * speed;
    }

    return pos;
}

static bool IsValidPredictedPosition(Unit* target, Position const& predicted)
{
    Position current = target->GetPosition();

    if (current.GetExactDist2d(&predicted) > 15.0f)
        return false;

    // Check line of sight from current to predicted to avoid clipping through geometry
    if (!target->IsWithinLOS(predicted.GetPositionX(), predicted.GetPositionY(), predicted.GetPositionZ()))
        return false;

    return true;
}

template<class T>
bool FollowMovementGenerator<T>::PositionOkay(Unit* target, bool isPlayerPet, bool& targetIsMoving, uint32 diff)
{
    if (!_lastTargetPosition)
        return false;

    float exactDistSq = target->GetExactDistSq(_lastTargetPosition->GetPositionX(), _lastTargetPosition->GetPositionY(), _lastTargetPosition->GetPositionZ());
    float distanceTolerance = 0.25f;
    // For creatures, increase tolerance
    if (target->IsCreature())
    {
        distanceTolerance += _range + _range;
    }

    if (isPlayerPet)
    {
        targetIsMoving = target->m_movementInfo.HasMovementFlag(MOVEMENTFLAG_FORWARD | MOVEMENTFLAG_BACKWARD | MOVEMENTFLAG_STRAFE_LEFT | MOVEMENTFLAG_STRAFE_RIGHT);
    }

    if (exactDistSq > distanceTolerance)
        return false;

    if (isPlayerPet)
    {
        if (!targetIsMoving)
        {
            if (i_recheckPredictedDistanceTimer.GetExpiry())
            {
                i_recheckPredictedDistanceTimer.Update(diff);
                if (i_recheckPredictedDistanceTimer.Passed())
                {
                    i_recheckPredictedDistanceTimer = 0;
                    return false;
                }
            }

            return true;
        }

        return false;
    }

    return true;
}

// DarkChaos: far behind and not coming closer for a while. By time and distance only: under water, the kind of path
// says nothing (azerothcore-wotlk issue 25071).
template<class T>
bool FollowMovementGenerator<T>::IsLeftBehind(Pet* pet, Player const* petOwner)
{
    constexpr float FAR_BEHIND = 30.0f;
    constexpr Milliseconds PATIENCE = 5s;

    float const distance = pet->GetExactDist(petOwner);
    if (distance <= FAR_BEHIND || !DarkChaos::MayPlacePet(pet, petOwner))
    {
        _farBehind.reset();
        return false;
    }

    Milliseconds const now = GameTime::GetGameTimeMS();
    if (!_farBehind || distance < _farBehind->Distance - 1.0f)
    {
        _farBehind = FarBehind{ distance, now };
        return false;
    }

    // Not in the middle of a jump. The mark of a fall can stay on a bot, so this has an end.
    return now - _farBehind->Since >= (petOwner->Unit::IsFalling() ? 2 * PATIENCE : PATIENCE);
}

template<class T>
bool FollowMovementGenerator<T>::DoUpdate(T* owner, uint32 time_diff)
{
    if (!GetTarget() || !GetTarget()->IsInWorld() || !owner->IsInMap(GetTarget()))
        return false;

    if (!owner || !owner->IsAlive())
        return false;

    Creature* cOwner = owner->ToCreature();
    Unit* target = GetTarget();

    // the owner might be unable to move (rooted or casting), or we have lost the target, pause movement
    if (owner->HasUnitState(UNIT_STATE_NOT_MOVE) || (cOwner && owner->ToCreature()->IsMovementPreventedByCasting()))
    {
        i_path = nullptr;
        owner->StopMoving();
        _lastTargetPosition.reset();
        _farBehind.reset();
        return true;
    }

    bool followingMaster = false;
    Pet* oPet = owner->ToPet();
    if (oPet)
    {
        if (target->GetGUID() == oPet->GetOwnerGUID())
            followingMaster = true;
    }

    Player* petOwner = followingMaster ? target->ToPlayer() : nullptr;
    if (petOwner && IsLeftBehind(oPet, petOwner))
    {
        DarkChaos::PlacePetBesideOwner(oPet, petOwner, DarkChaos::PetCounter::PlacedLeftBehind);
        return true;
    }

    bool forceDest =
        (followingMaster) || // allow pets following their master to cheat while generating paths
        (GetTarget()->IsPlayer() && GetTarget()->ToPlayer()->IsGameMaster()) // for .npc follow
        ; // closes "bool forceDest", that way it is more appropriate, so we can comment out crap whenever we need to

    bool targetIsMoving = false;
    // A bot's companion follows like a pet: it aims ahead of the moving bot and runs faster when it is behind.
    bool const followsBot = IsBot(target);
    bool const botCompanion = followsBot && owner->GetGUID() == target->GetCritterGUID();
    bool const guardianLike = owner->IsGuardian() || botCompanion;
    bool const limitRepath = followsBot && guardianLike &&
        !DarkChaos::IsRuleOff(DarkChaos::HalfTestRule::BotFollowerRepath, target->GetGUID().GetCounter());
    bool isPlayerPet = guardianLike && target->IsPlayer();
    bool isFollowingPlayer = target->IsPlayer();

    if (!_botFollowerRepathTimer.Passed())
        _botFollowerRepathTimer.Update(time_diff);

    if (!_repathCooldown.Passed())
        _repathCooldown.Update(time_diff);

    if (PositionOkay(target, isPlayerPet, targetIsMoving, time_diff))
    {
        if (owner->HasUnitState(UNIT_STATE_FOLLOW_MOVE) && owner->movespline->Finalized())
        {
            owner->ClearUnitState(UNIT_STATE_FOLLOW_MOVE);
            i_path = nullptr;
            MovementInform(owner);

            if (i_recheckPredictedDistance)
            {
                i_recheckPredictedDistanceTimer.Reset(1000);
            }

            owner->SetFacingTo(target->GetOrientation());
        }
    }
    else
    {
        // DarkChaos: its owner jumped off a ledge. The pet waits for the landing, it does not run off on the way round.
        if (petOwner && target->IsFalling() && DarkChaos::IsOwnerBelow(oPet, petOwner) &&
            DarkChaos::MayPlacePet(oPet, petOwner))
        {
            constexpr Milliseconds LONGEST_FALL = 10s; // the mark of a fall can stay on a bot

            Milliseconds const now = GameTime::GetGameTimeMS();
            if (!_ownerFellAt)
                _ownerFellAt = now;

            if (now - *_ownerFellAt < LONGEST_FALL)
                return true;
        }

        // A bot's pet or companion walks on along its last path for a short time, unless that path came to its end.
        if (limitRepath && !_botFollowerRepathTimer.Passed() && owner->HasUnitState(UNIT_STATE_FOLLOW_MOVE) &&
            !owner->movespline->Finalized())
            return true;

        // Throttle repaths while actively following a moving target unless it teleported or stopped
        constexpr float FOLLOW_TELEPORT_DIST_SQ = 100.0f; // 10 yd
        bool const leaderMoving = isPlayerPet ? targetIsMoving : target->isMoving();
        if (_lastTargetPosition && !_repathCooldown.Passed()
            && owner->HasUnitState(UNIT_STATE_FOLLOW_MOVE) && !owner->movespline->Finalized()
            && leaderMoving
            && target->GetExactDistSq(*_lastTargetPosition) < FOLLOW_TELEPORT_DIST_SQ)
            return true;

        Position targetPosition = target->GetPosition();
        _lastTargetPosition = targetPosition;

        // If player is moving and their position is not updated, we need to predict position
        if (targetIsMoving)
        {
            Position predictedPosition = PredictPosition(target);
            if (_lastPredictedPosition && _lastPredictedPosition->GetExactDistSq(&predictedPosition) < 0.25f)
                return true;

            if (IsValidPredictedPosition(target, predictedPosition))
            {
                _lastPredictedPosition = predictedPosition;
                targetPosition = predictedPosition;
                i_recheckPredictedDistance = true;
            }
            else
            {
                _lastPredictedPosition.reset();
                i_recheckPredictedDistance = false;
            }
        }
        else
        {
            i_recheckPredictedDistance = false;
            i_recheckPredictedDistanceTimer.Reset(0);
            _lastPredictedPosition.reset();
        }

        if (!i_path)
            i_path = std::make_unique<PathGenerator>(owner);

        float const besideDistance = owner->GetCombatReach() + _range;
        float const besideAngle = target->ToAbsoluteAngle(_angle.RelativeAngle) - target->GetOrientation();
        // DarkChaos: a pet stands on the ground, also where its owner stands at a ledge and may fly
        if (petOwner)
            targetPosition = DarkChaos::GetSpotBesideOwner(oPet, petOwner, targetPosition, besideDistance, besideAngle,
                targetIsMoving);
        else
            target->MovePositionToFirstCollision(targetPosition, besideDistance, besideAngle);

        float x, y, z;
        targetPosition.GetPosition(x, y, z);

        if (owner->IsHovering())
            owner->UpdateAllowedPositionZ(x, y, z);

        bool success = i_path->CalculatePath(x, y, z, forceDest);
        if (!success || (i_path->GetPathType() & PATHFIND_NOPATH && !followingMaster))
        {
            if (!owner->IsStopped())
                owner->StopMoving();

            // Teleport if stuck and too far away
            if (cOwner && isFollowingPlayer)
            {
                float const distance = owner->GetDistance2d(target);
                if (distance > 20.f)
                {
                    float teleX;
                    float teleY;
                    float teleZ;

                    target->GetClosePoint(teleX, teleY, teleZ, owner->GetCombatReach());
                    teleZ = owner->GetMapHeight(teleX, teleY, teleZ);
                    i_path.reset();
                    _lastTargetPosition.reset();
                    _lastPredictedPosition.reset();
                    owner->NearTeleportTo(teleX, teleY, teleZ, target->GetOrientation());
                    return true;
                }
            }
            return true;
        }

        // DarkChaos: the owner is a floor lower, and the pet has no way there or a long one. A pet in the water
        // can swim down.
        bool const ownerFell = _ownerFellAt.has_value();
        if (!target->IsFalling())
            _ownerFellAt.reset();

        if (petOwner && DarkChaos::IsOwnerBelow(oPet, petOwner) && !oPet->IsInWater() && !target->IsFalling())
        {
            constexpr float MAX_DROP_DISTANCE = 25.0f; // when nobody saw the owner fall

            float const distance = oPet->GetExactDist(petOwner);
            if ((ownerFell || distance <= MAX_DROP_DISTANCE) &&
                (i_path->GetPathType() != PATHFIND_NORMAL || i_path->getPathLength() > 2.0f * distance) &&
                DarkChaos::MayPlacePet(oPet, petOwner))
            {
                DarkChaos::PlacePetBesideOwner(oPet, petOwner, DarkChaos::PetCounter::PlacedAfterDrop);
                return true;
            }
        }

        if (followingMaster && IsLongWayRound(owner, i_path->GetActualEndPosition(), i_path->getPathLength()))
            DarkChaos::PetCounters::Count(DarkChaos::PetCounter::FollowLongWay, followsBot);

        _repathCooldown.Reset(200);
        owner->AddUnitState(UNIT_STATE_FOLLOW_MOVE);

        Movement::MoveSplineInit init(owner);
        init.MovebyPath(i_path->GetPath());
        if (_inheritWalkState)
            init.SetWalk(target->IsWalking());

        if (_inheritSpeed)
            if (Optional<float> velocity = GetVelocity(owner, target, i_path->GetActualEndPosition(), guardianLike))
                init.SetVelocity(*velocity);
        init.Launch();

        if (limitRepath)
            _botFollowerRepathTimer.Reset(BOT_FOLLOWER_REPATH_MS);
    }

    return true;
}

template<class T>
void FollowMovementGenerator<T>::DoInitialize(T* owner)
{
    i_path = nullptr;
    _repathCooldown.Reset(0);
    _lastTargetPosition.reset();
    _botFollowerRepathTimer.Reset(0);
    _farBehind.reset();
    _ownerFellAt.reset();
    owner->AddUnitState(UNIT_STATE_FOLLOW);
}

template<class T>
void FollowMovementGenerator<T>::DoFinalize(T* owner)
{
    owner->ClearUnitState(UNIT_STATE_FOLLOW | UNIT_STATE_FOLLOW_MOVE);
}

template<class T>
void FollowMovementGenerator<T>::DoReset(T* owner)
{
    DoInitialize(owner);
}

template<class T>
void FollowMovementGenerator<T>::MovementInform(T* owner)
{
    if (!owner->IsCreature())
        return;

    // Pass back the GUIDLow of the target. If it is pet's owner then PetAI will handle
    if (CreatureAI* AI = owner->ToCreature()->AI())
        AI->MovementInform(FOLLOW_MOTION_TYPE, GetTarget()->GetGUID().GetCounter());
}

//-----------------------------------------------//

template void ChaseMovementGenerator<Player>::DoFinalize(Player*);
template void ChaseMovementGenerator<Creature>::DoFinalize(Creature*);
template void ChaseMovementGenerator<Player>::DoReset(Player*);
template void ChaseMovementGenerator<Creature>::DoReset(Creature*);
template bool ChaseMovementGenerator<Player>::DoUpdate(Player*, uint32);
template bool ChaseMovementGenerator<Creature>::DoUpdate(Creature*, uint32);
template void ChaseMovementGenerator<Unit>::MovementInform(Unit*);

template bool ChaseMovementGenerator<Creature>::PositionOkay(Creature*, Unit*, Optional<float>, Optional<ChaseAngle>);
template void ChaseMovementGenerator<Creature>::SetOffsetAndAngle(std::optional<ChaseRange>, std::optional<ChaseAngle>);
template void ChaseMovementGenerator<Creature>::SetNewTarget(Unit*);
template void ChaseMovementGenerator<Creature>::DistanceYourself(Creature*, float);
template bool ChaseMovementGenerator<Player>::PositionOkay(Player*, Unit*, Optional<float>, Optional<ChaseAngle>);
template void ChaseMovementGenerator<Player>::SetOffsetAndAngle(std::optional<ChaseRange>, std::optional<ChaseAngle>);
template void ChaseMovementGenerator<Player>::SetNewTarget(Unit*);
template void ChaseMovementGenerator<Player>::DistanceYourself(Player*, float);

template void FollowMovementGenerator<Player>::DoInitialize(Player*);
template void FollowMovementGenerator<Creature>::DoInitialize(Creature*);
template void FollowMovementGenerator<Player>::DoFinalize(Player*);
template void FollowMovementGenerator<Creature>::DoFinalize(Creature*);
template void FollowMovementGenerator<Player>::DoReset(Player*);
template void FollowMovementGenerator<Creature>::DoReset(Creature*);
template bool FollowMovementGenerator<Player>::DoUpdate(Player*, uint32);
template bool FollowMovementGenerator<Creature>::DoUpdate(Creature*, uint32);
