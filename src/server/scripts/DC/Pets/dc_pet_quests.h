#ifndef DC_PET_QUESTS_H
#define DC_PET_QUESTS_H

#include "Define.h"

class Creature;
class Pet;
class Player;

// The hunter quests of a map, and what else a tamed beast counts for. Which quest asks for what is in the table
// dc_pet_quests of the world database, so the quests of another map need no code. All of it is written by
// tools/pets/gen_pet_zone.py, which also checks that the numbers here are the same.
namespace DCPets
{
    // Creatures that stand nowhere, for the achievements. The achievements of the maps ask for the map as well.
    enum TamingCredit : uint32
    {
        CREDIT_VARIANT      = 880060,       // + dc_pet_wild_variants.id
        CREDIT_SIGNATURE    = 880070,       // + GetSignature
        CREDIT_KIND         = 880100        // + creature_template.family
    };

    // At startup, after creatures and quests. A row that nobody could do is left out, with an error line.
    void LoadQuestData();

    // After anything that a quest about the bond or about the pets in the stable may have waited for
    void CheckQuests(Player* player);

    void CreditFavouriteMeal(Player* player);

    // This beast has just become this pet, which is not in the stable data yet
    void CreditTaming(Player* player, Pet const* pet, Creature const* beast);

    // The beast that came to this player's lure, nullptr when there is none
    Creature* GetLuredBeast(Player* player);
}

#endif
