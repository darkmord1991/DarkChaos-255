#ifndef DC_PET_IDENTITY_SCRIPTS_H
#define DC_PET_IDENTITY_SCRIPTS_H

#include "Define.h"
#include "PetIdentity.h"
#include <string>

class Pet;
class Player;

// Temperament, quirks, size and favourite food of class pets. The spells behind them are data (dc_pet_natures and dc_pet_quirks in the
// world database, written by tools/pets/gen_pet_identity.py); what a pet of a player rolled is in dc_pet_identity
// (characters). The pets of bots get theirs from the bot and the creature, without a row.
namespace DCPets
{
    constexpr uint32 SPELL_TEMPERAMENT_TONIC = 970151;
    constexpr uint32 SPELL_PET_MOVE_TO = 970152;
    constexpr uint32 ITEM_TEMPERAMENT_TONIC = 910000;

    // At startup. A row whose spell is missing or is not passive is left out, with an error line.
    void LoadIdentityData();

    // DC.Pets.Identity.Enable, and there is a temperament to roll
    bool IsIdentityEnabled();

    // 0 for a number that is not there
    uint32 GetNatureSpell(uint8 nature);
    uint32 GetQuirkSpell(uint8 quirk);

    // Only the size, for a pet that comes into the world: before anybody sees it
    void ApplySize(Player* owner, Pet* pet);

    // Teaches the pet its passives and sets its size. A pet of a player that never rolled does it now.
    void ApplyIdentity(Player* owner, Pet* pet);

    // The same roll for a pet that is not out. It gets its passives when it appears.
    void RollInStable(Player* owner, PetStable::PetInfo const& info);

    // Gives the pet that is out exactly these (.dcpet set, tests). 0 is none; the pet rolls it when it next appears. Only
    // hunter pets have a favourite food.
    bool SetTraits(Player* owner, Pet* pet, DarkChaos::PetTraits const& traits);

    // What a reroll can end with. The addon has a text for each number, so none may change its meaning.
    enum RerollAnswer : uint32
    {
        REROLL_OK           = 0,
        REROLL_NO_PET       = 30,
        REROLL_DEAD         = 31,
        REROLL_IN_COMBAT    = 32,
        REROLL_NO_IDENTITY  = 33,   // turned off, or a pet without a row
        REROLL_NO_TONIC     = 34,
        REROLL_IN_ARENA     = 35    // nobody may look for the temperament that beats this opponent
    };

    uint32 CanReroll(Player* owner);

    // Another temperament and other quirks than before, both together
    uint32 Reroll(Player* owner);

    // The same for a tonic out of the owner's bags (the button on the pet page)
    uint32 RerollWithTonic(Player* owner);

    // "Fierce, Loud, Stubborn", as links or as plain names. Empty for a pet without a temperament.
    std::string DescribeTraits(uint8 nature, uint8 quirk1, uint8 quirk2, bool asLinks);

    // "It likes fish best.", empty without a favourite food
    std::string DescribeFavouriteFood(uint8 foodType);

    // One line in the owner's chat: what the pet that is out is like
    std::string DescribePet(Pet const* pet);

    // Goes there and stays. False when no way leads all the way there, or when the pet is feared, confused or charging.
    bool SendPetTo(Pet* pet, float x, float y, float z);
}

#endif
