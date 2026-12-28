#ifndef DC_PET_DISHES_H
#define DC_PET_DISHES_H

#include "ItemTemplate.h"

// Special dishes for hunter pets of every diet: items with one spell each, which gives the pet its bonus (items
// 910001-910020, written by tools/pets/gen_pet_dishes.py). The hunter uses the item, or chooses it for Feed Pet.
namespace DarkChaos::PetDishes
{
    constexpr uint32 FIRST_SPELL = 970221;
    constexpr uint32 LAST_SPELL = 970240;

    // The spell of a dish, 0 for any other item
    inline uint32 GetSpell(ItemTemplate const& item)
    {
        uint32 const spell = item.Spells[0].SpellId > 0 ? uint32(item.Spells[0].SpellId) : 0;
        return spell >= FIRST_SPELL && spell <= LAST_SPELL ? spell : 0;
    }
}

#endif
