#ifndef DC_PET_TALENT_SETS_H
#define DC_PET_TALENT_SETS_H

#include "Define.h"

class Pet;
class Player;

// A hunter's pet remembers two sets of talents: one for the points Beast Mastery adds, one for the time without them.
// Only for the pets of players; those of bots get their talents from a template.
namespace DarkChaos
{
    // dc_pet_identity.talent_set: which of the two the pet has at the moment
    enum PetTalentSet : uint8
    {
        PET_TALENT_SET_UNKNOWN          = 0,    // not asked since this system exists
        PET_TALENT_SET_USUAL            = 1,
        PET_TALENT_SET_BEAST_MASTERY    = 2
    };

    // The set a pet of this player needs now. A pet that is out when its row is made gets it at once, or the first switch
    // would not know whose talents these are. In the stable it stays unknown until the pet is loaded.
    AC_GAME_API PetTalentSet GetPetTalentSet(Player const* owner);

    // If its owner has gained or lost the points since the pet had its talents, maybe while it was in the stable: puts
    // them aside and brings back those of the other set. Needs all spells of the pet, and has to come before
    // Pet::InitTalentForLevel, which takes away the talents of a pet that has too many.
    AC_GAME_API void SwitchPetTalents(Pet* pet);
}

#endif
