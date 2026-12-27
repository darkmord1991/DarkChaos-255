#ifndef DC_PET_BOND_H
#define DC_PET_BOND_H

#include "Define.h"
#include "PetIdentity.h"
#include <string>
#include <utility>

class Creature;
class Pet;
class Player;

// The bond between a character and one of its pets: ten levels, earned while the pet is out, never lost. What the levels
// need is data (dc_pet_bond_levels in the world database). It belongs to the identity of a pet, so it needs
// DC.Pets.Identity.Enable as well. The pets of bots have one by the level of the bot, and earn nothing.
namespace DCPets
{
    constexpr uint32 SPELL_BOND_GLOW = 970201;

    // What a level gives. The second quirk (level 3) is in PetRolls.h.
    enum BondReward : uint8
    {
        BOND_LEVEL_TITLE        = 2,    // "Fang the Fierce"
        BOND_LEVEL_GIFT         = 5,    // a Temperament Tonic for hunters, for all others a pet they can name
        BOND_LEVEL_GLOW         = 7,
        BOND_LEVEL_LAST_TITLE   = 8,    // "Faithful Fang the Fierce"
        BOND_LEVEL_TALENT       = 10    // one more talent point, hunter pets only
    };

    // At startup, after LoadIdentityData
    void LoadBondData();
    bool IsBondEnabled();

    // For a pet that has just come: its glow, and the time together starts to count
    void StartBond(Player* owner, Pet* pet);

    // The glow and the talent point as the bond level of the pet asks for them
    void ApplyBond(Player* owner, Pet* pet);

    // The owner got the credit for a kill while this pet was out
    void AddKill(Player* owner, Creature const* victim);
    void AddMeal(Player* owner, Pet* pet, uint32 foodType);
    void AddDeath(Pet* pet);

    uint8 GetBotBondLevel(Player const* owner);

    // The points a level starts with, 0 for level 0, and those of the next one (the same again at the last level)
    std::pair<uint32, uint32> GetBondRange(uint8 level);

    // On top of what DC.Talents.PetMaxPoints allows. Known before the pet itself is loaded.
    uint8 GetBondTalentPoints(Pet* pet);

    // "Fang", "Fang the Fierce" or "Faithful Fang the Fierce"
    std::string GetNameWithTitle(Pet const* pet);

    // What a request of the pet page can end with, beside those of a reroll (dc_pet_identity.h). The addon has a text for
    // each number, so none may change its meaning.
    enum BondAnswer : uint32
    {
        BOND_OK             = 0,
        BOND_NO_PET         = 30,
        BOND_TOO_LOW        = 36,
        BOND_BAD_NAME       = 37
    };

    // Whether the owner can give this pet a name: a hunter always, the others from BOND_LEVEL_GIFT on
    bool CanName(Player* owner, Pet* pet);
    uint32 SetName(Player* owner, std::string const& name);
    uint32 SetGlow(Player* owner, bool on);
}

#endif
