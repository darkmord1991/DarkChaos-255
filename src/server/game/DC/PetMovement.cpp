#include "PetMovement.h"
#include "CharmInfo.h"
#include "GameplayTestActor.h"
#include "HalfTest.h"
#include "Map.h"
#include "Pet.h"
#include "PetState.h"
#include "Player.h"
#include "PlayerMovementMgr.h"
#include "Timer.h"
#include "Transport.h"
#include "World.h"
#include "WorldSession.h"
#include <algorithm>

namespace
{
    // How long a pet leaves a target alone that it has no way to
    constexpr uint32 CHASE_PAUSE_MS = 3 * IN_MILLISECONDS;

    // The owner is told about the same target again after this time
    constexpr uint32 MESSAGE_REPEAT_MS = 30 * IN_MILLISECONDS;

    // A lower floor: more than a step or a low wall
    constexpr float FLOOR_HEIGHT = 4.0f;

    // Down a ledge: WorldObject::GetClosePoint has the same limit
    constexpr float LEDGE_HEIGHT = 3.0f;

    // A fighting pet is put away at this distance from an owner aboard a ship: the ship is leaving
    constexpr float SHIP_LEAVES_DISTANCE = 50.0f;
}

bool DarkChaos::HasPetMovementRules(Player const* owner)
{
    WorldSession const* session = owner->GetSession();
    if (!session || !session->IsBot())
        return true;

    return !IsRuleOff(HalfTestRule::PetMovement, owner->GetGUID().GetCounter()) ||
        DC::GameplayTest::IsGameplayTestActor(owner);
}

bool DarkChaos::HasPetMovementRules(Pet const* pet)
{
    Player const* owner = pet->GetOwner();
    return owner && HasPetMovementRules(owner);
}

float DarkChaos::GetPetLeash(Player const* owner)
{
    Map const* map = owner->GetMap();
    float const range = map->GetVisibilityRange();

    float configured = World::GetMaxVisibleDistanceOnContinents();
    float stock = DEFAULT_VISIBILITY_DISTANCE;
    if (map->IsBattlegroundOrArena())
    {
        configured = World::GetMaxVisibleDistanceInBGArenas();
        stock = DEFAULT_VISIBILITY_BGARENAS;
    }
    else if (map->IsDungeon())
    {
        configured = World::GetMaxVisibleDistanceInInstances();
        stock = DEFAULT_VISIBILITY_INSTANCE;
    }

    // A map with a distance of its own (InitVisibilityDistance: Ulduar, Icecrown Citadel, ...) has it on a stock server
    // too.
    if (range <= stock || range != configured || !HasPetMovementRules(owner))
        return range;

    return stock;
}

bool DarkChaos::MayPlacePet(Pet* pet, Player const* owner)
{
    if (!owner->IsAlive() || owner->IsInCombat() || owner->IsInFlight() || owner->IsFlying() ||
        owner->GetTransport() || owner->GetVehicle() || owner->GetMovementMgr().IsBeingTeleported())
        return false;

    if (pet->IsInCombat() || pet->GetVictim() || pet->GetTransport() || pet->isPossessed() ||
        pet->HasUnitState(UNIT_STATE_NOT_MOVE))
        return false;

    CharmInfo const* charmInfo = pet->GetCharmInfo();
    if (!charmInfo || !charmInfo->HasCommandState(COMMAND_FOLLOW))
        return false;

    return !pet->GetMap()->IsBattlegroundOrArena() && HasPetMovementRules(owner);
}

void DarkChaos::PlacePetBesideOwner(Pet* pet, Player* owner, PetCounter reason)
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    owner->GetClosePoint(x, y, z, pet->GetCombatReach(), PET_FOLLOW_DIST, pet->GetFollowAngle(), pet);
    pet->NearTeleportTo(x, y, z, owner->GetOrientation());
    PetCounters::Count(reason, IsBotPet(pet));
}

Position DarkChaos::GetSpotBesideOwner(Pet const* pet, Player* owner, Position const& from, float distance, float angle,
    bool ownerMoves)
{
    // False where the ground is much lower than the owner, or where there is none
    auto findSpot = [&](float relativeAngle, Position& spot)
    {
        spot = from;
        owner->MovePositionToFirstCollision(spot, distance, relativeAngle);

        // For an owner that may fly, the spot over a ledge or a slope is in the air
        float ground = spot.GetPositionZ();
        if (owner->CanFly())
            pet->UpdateAllowedPositionZ(spot.m_positionX, spot.m_positionY, spot.m_positionZ, &ground);

        return ground > INVALID_HEIGHT && from.GetPositionZ() - spot.GetPositionZ() <= LEDGE_HEIGHT;
    };

    // An owner in the air has no ledge to stay on
    Position usual;
    if (findSpot(angle, usual) || !HasPetMovementRules(owner) || owner->GetPositionZ() - owner->GetFloorZ() > 1.0f)
        return usual;

    Position otherSide;
    if (!ownerMoves && findSpot(angle + float(M_PI), otherSide))
        return otherSide;

    // On a narrow bridge or a roof. For an owner that cannot fly the spot is on its own way, never at the bottom.
    return owner->CanFly() ? from : usual;
}

bool DarkChaos::IsAboardShip(Player const* player)
{
    Transport const* transport = player->GetTransport();
    Map const* map = player->FindMap();
    return transport && transport->IsMotionTransport() && map && !map->Instanceable();
}

bool DarkChaos::IsLeftAshore(Pet const* pet, Player const* owner)
{
    if (!IsAboardShip(owner) || pet->GetTransport() || pet->isPossessed())
        return false;

    // A pet with a time limit would not come back.
    if (!pet->isControlled() || pet->isTemporarySummoned())
        return false;

    return !pet->IsInCombat() || !pet->IsWithinDistInMap(owner, SHIP_LEAVES_DISTANCE);
}

bool DarkChaos::IsOwnerBelow(Pet const* pet, Player const* owner)
{
    return pet->GetPositionZ() - owner->GetPositionZ() >= FLOOR_HEIGHT;
}

void DarkChaos::OnPetChaseGivenUp(Pet* pet, Unit const* target)
{
    PetChaseNote* note = NotePetChaseGivenUp(pet);
    if (!HasPetMovementRules(pet))
        return;

    // With a spell still waiting for the target, the pet would neither return nor stop trying.
    pet->ClearCastWhenWillAvailable();
    if (CharmInfo* charmInfo = pet->GetCharmInfo())
    {
        charmInfo->SetForcedSpell(0);
        charmInfo->SetForcedTargetGUID();
    }

    bool const sameTarget = note->target == target->GetGUID();
    note->target = target->GetGUID();
    if (IsBotPet(pet) || (sameTarget && GetMSTimeDiffToNow(note->messageMs) < MESSAGE_REPEAT_MS))
        return;

    pet->SendPetActionFeedback(FEEDBACK_CANT_ATT_TARGET);
    note->messageMs = note->givenUpMs;
}

bool DarkChaos::IsPetChasePaused(Creature* creature, Unit const* target)
{
    Pet* pet = creature->ToPet();
    if (!pet)
        return false;

    PetChaseNote const* note = pet->CustomData.Get<PetChaseNote>(PET_CHASE_NOTE_KEY);
    return note && note->target == target->GetGUID() && GetMSTimeDiffToNow(note->givenUpMs) < CHASE_PAUSE_MS &&
        !pet->IsWithinMeleeRange(target) && HasPetMovementRules(pet);
}

void DarkChaos::EndPetChasePause(Unit* unit)
{
    if (Pet* pet = unit->ToPet())
        if (PetChaseNote* note = pet->CustomData.Get<PetChaseNote>(PET_CHASE_NOTE_KEY))
            note->target.Clear();
}
