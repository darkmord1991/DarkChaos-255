#ifndef DC_PET_FEEDING_H
#define DC_PET_FEEDING_H

#include "Define.h"

class Pet;
class Player;

// What a hunter's pet has from its food, and what the hunter has from the pet. The spells behind both are data
// (dc_pet_food_buffs and dc_pet_companion_auras in the world database, written by tools/pets/gen_pet_feeding.py). The
// special dishes are items with a spell each (tools/pets/gen_pet_dishes.py).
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

    // The bonus of this kind of food, in the place of the one the pet has, also of a dish
    void Feed(Player const* owner, Pet* pet, uint32 foodType);

    // The same for a special dish, by its spell (see PetDishes.h). The spell itself is the meal.
    bool CanEatDish(Pet const* pet, uint32 dishSpell);

    // For a pet that has just come: a saved bonus stands still while the pet is away, so in the half/half test it could
    // outlive the hour it was given in
    void CheckLoadedFood(Player const* owner, Pet* pet);

    // The bonus the pet has now: 0 none, 1-6 the kind of food, 11-16 the same as its favourite food, 21-30 a dish
    uint8 GetFood(Pet const* pet);

    // Meals with a bonus since the server started, dishes too
    uint32 GetMealCount(bool ofBots);

    // The passive spell with which this pet helps its hunter, 0 for none
    uint32 GetCompanionSpell(Pet const* pet);
    uint32 GetCompanionSpellOfFamily(uint32 family);
    void TeachCompanionSpell(Pet* pet);
}

#endif
