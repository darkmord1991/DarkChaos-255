/*
 * Dark Chaos - how a player's own pet moves (hunter pets, demons, ghoul, water elemental)
 *
 * What differs from the stock movement: after a teleport a pet arrives with its
 * owner at the stock distance, whatever the view distance of the map is. A pet
 * whose owner dropped off a ledge, or that is left far behind, is put beside its
 * owner. A pet without a way to the spot behind its target looks for another spot,
 * and leaves a target without any way alone for a few seconds. Beside its owner it
 * stands on the ground, on the side that is no drop. No ship or zeppelin carries a
 * pet: it is put away while its owner is aboard, as by a mount.
 * The pets of real players always have these rules. DC.Perf.HalfTest 0x200 takes
 * them away from the pets of one half of the bots. That a pet always walks and
 * never flies (Creature::GetMovementTemplate) is not part of the test.
 */

#ifndef DC_PET_MOVEMENT_H
#define DC_PET_MOVEMENT_H

#include "PetCounters.h"

class Creature;
class Pet;
class Player;
class Unit;
struct Position;

namespace DarkChaos
{
    bool HasPetMovementRules(Player const* owner);
    bool HasPetMovementRules(Pet const* pet);

    // The distance to its owner at which a pet is left behind: the view distance of the map, but not more than on a
    // stock server.
    float GetPetLeash(Player const* owner);

    // Whether the pet may be put beside its owner now: it follows, neither of them fights, flies or stands on
    // something that moves. Falling is not asked here.
    bool MayPlacePet(Pet* pet, Player const* owner);
    void PlacePetBesideOwner(Pet* pet, Player* owner, PetCounter reason);

    // The place for the pet beside its owner, who stands at "from" or is about to be there. Always on the ground, also
    // for an owner that may fly, on the other side where the ground at this one is much lower, and at "from" itself where
    // it is lower on both.
    Position GetSpotBesideOwner(Pet const* pet, Player* owner, Position const& from, float distance, float angle,
        bool ownerMoves);

    // On a ship or zeppelin of the open world. Lifts and the ships of instances and battlegrounds do not count: pets
    // fight there.
    bool IsAboardShip(Player const* player);

    // The owner is aboard and the pet is to be put away. One that fights beside its owner stays.
    bool IsLeftAshore(Pet const* pet, Player const* owner);

    // The owner is a floor lower than the pet.
    bool IsOwnerBelow(Pet const* pet, Player const* owner);

    // The pet found no way to its target. It tells its owner and forgets the spell it was sent for.
    void OnPetChaseGivenUp(Pet* pet, Unit const* target);

    // Whether the pet leaves this target alone because it found no way to it a moment ago. An order of a real player
    // ends the pause.
    bool IsPetChasePaused(Creature* pet, Unit const* target);
    void EndPetChasePause(Unit* pet);
}

#endif
