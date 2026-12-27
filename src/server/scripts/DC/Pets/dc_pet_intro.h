#ifndef DC_PET_INTRO_H
#define DC_PET_INTRO_H

#include "Define.h"

class Creature;
class Pet;
class Player;

// The introduction line of the class pets, quests 305000-305004 of the Beast Handler, and the achievements for meals
// and for the bond. The quest log and the achievements count creatures that stand nowhere. Quests, creatures and
// achievements are written by tools/pets/gen_pet_intro.py, which also checks that the numbers here are the same.
namespace DCPets
{
    enum PetCredit : uint32
    {
        CREDIT_SHOWN            = 880030,
        CREDIT_FED              = 880031,
        CREDIT_STORED           = 880032,
        CREDIT_CALLED           = 880033,
        CREDIT_BOND             = 880034,
        CREDIT_FOOD             = 880040,       // + item_template.FoodType, 1-6
        CREDIT_FAVOURITE_FOOD   = 880049
    };

    // DC.Achievements.Enable
    bool HasAchievements();

    void GiveCredit(Player* player, uint32 credit);

    // The Beast Handler looks at the pet and says what it is like, if a quest is waiting for that
    void ShowPet(Player* player, Creature* handler);

    void CreditMeal(Player* player, Pet const* pet, uint32 foodType);

    // For a pet that has just reached this level, and for one that has come back with it
    void CreditBond(Player* player, uint8 bondLevel);

    // Nothing happens when the player has it already, or when DC.Achievements.Enable is off
    void GiveAchievement(Player* player, uint32 achievementId);
}

#endif
