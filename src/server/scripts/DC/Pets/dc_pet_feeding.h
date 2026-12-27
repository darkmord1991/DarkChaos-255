#ifndef DC_PET_FEEDING_H
#define DC_PET_FEEDING_H

#include "Define.h"

class Pet;
class Player;

// What a hunter's pet has from its food, and what the hunter has from the pet. The spells behind both are data
// (dc_pet_food_buffs and dc_pet_companion_auras in the world database, written by tools/pets/gen_pet_feeding.py).
namespace DCPets
{
    // At startup. A row whose spell is missing or does not fit is left out, with an error line.
    void LoadFeedingData();

    // Whether food gives a bonus at all on this server. If not, no pet has a favourite.
    bool HasFoodBonus();

    // "fish" for an item_template.FoodType, nullptr for a number that is no food
    char const* GetFoodName(uint32 foodType);

    // Whether this kind of food gives the pet something new: it does not have the bonus, or not for long any more.
    // False in arenas. It does not ask whether the pet eats this at all, see Pet::HaveInDiet.
    bool CanFeed(Player const* owner, Pet const* pet, uint32 foodType);

    // The bonus of this kind of food, in the place of the one the pet has
    void Feed(Player const* owner, Pet* pet, uint32 foodType);

    // For a pet that has just come: a saved bonus stands still while the pet is away, so in the half/half test it could
    // outlive the hour it was given in
    void CheckLoadedFood(Player const* owner, Pet* pet);

    // The bonus the pet has now: 0 none, 1-6 the kind of food, 11-16 the same as its favourite food
    uint8 GetFood(Pet const* pet);

    // Meals with a bonus since the server started
    uint32 GetMealCount(bool ofBots);

    // The passive spell with which this pet helps its hunter, 0 for none
    uint32 GetCompanionSpell(Pet const* pet);
    void TeachCompanionSpell(Pet* pet);
}

#endif
