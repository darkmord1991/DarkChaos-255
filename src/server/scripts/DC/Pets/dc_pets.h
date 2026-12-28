#ifndef DC_PETS_H
#define DC_PETS_H

#include "PetDefines.h"
#include "PetIdentity.h"
#include "PetLog.h"

class Player;

// Class pets of players: hunter pets, demons, ghouls and water elementals. The core part (the stable, the identity rows
// and the log) is in src/server/game/DC and Player.
namespace DCPets
{
    // Gives a hunter another pet, straight into a free stable slot, with its identity and a line in the log. Returns the
    // pet number, or 0 if there is no free slot or the creature is no tameable beast.
    uint32 GivePetToStable(Player* player, PetStable::PetInfo pet, DarkChaos::PetIdentity identity,
        DarkChaos::PetLogEvent event);

    // Before the stable window shows them: a temperament, quirks and all for every hunter pet that is not out and has none
    // yet. That is what came straight into the stable, or was there before pets had this.
    void RollForStable(Player* player);

    // What a request of the stable window can end with. 0-10 are the values of PetStableResult; the addon has a text for
    // each number, so none may change its meaning.
    enum StableAnswer : uint32
    {
        STABLE_OK                   = uint32(PetStableResult::Ok),
        STABLE_NO_STABLE_MASTER     = 20,
        STABLE_IN_COMBAT            = 21,
        STABLE_BATTLEGROUND         = 22,
        STABLE_ENCOUNTER            = 23,
        STABLE_MYTHIC_PLUS          = 24,
        STABLE_COOLDOWN             = 25,
        STABLE_NOT_A_FAVOURITE      = 26,
        STABLE_TOO_MANY_FAVOURITES  = 27,
        STABLE_DISABLED             = 28
    };

    // DC.Pets.Stable.Enable and .MaxFavourites: 0 with the stable turned off
    uint32 GetMaxFavourites();

    uint32 SetFavourite(Player* player, uint32 petNumber, bool favourite);

    // Brings a favourite out of the stable without a stable master. It comes with full health, so not in the middle of a
    // fight, and not again within DC.Pets.Stable.CallCooldownSeconds.
    uint32 CallFavourite(Player* player, uint32 petNumber);

    // Seconds until the next call. Kept by character for as long as the server runs, a relog does not reset it.
    uint32 GetCallCooldown(Player const* player);
    void ClearCallCooldown(Player const* player);

    // For good. Only from the stable: the pet that is out has Abandon in its own menu.
    uint32 ReleaseStabledPet(Player* player, uint32 petNumber);
}

#endif
