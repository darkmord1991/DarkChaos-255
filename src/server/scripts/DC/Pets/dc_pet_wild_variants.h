#ifndef DC_PET_WILD_VARIANTS_H
#define DC_PET_WILD_VARIANTS_H

#include "Define.h"
#include <string>

class Unit;

// Wild beasts that are something special: an Alpha, an Elder or a Runt (dc_pet_wild_variants in the world database,
// written by tools/pets/gen_pet_life.py). They differ in size and nothing else. The pet such a beast becomes keeps the
// size, and its first quirk is never a common one.
namespace DCPets
{
    constexpr uint32 SPELL_VARIANT_FIRST = 970501;
    constexpr uint32 SPELL_VARIANT_LAST = 970599;

    // Before the first creature comes into the world
    void LoadWildVariants();

    // What this beast in the wild is, 0 for all the usual ones. "beast" may be nullptr.
    uint8 GetWildVariant(Unit const* beast);

    // All three: 0 or empty for a variant that is not there
    uint32 GetVariantSpell(uint8 variant);
    uint8 GetVariantSizePct(uint8 variant);
    std::string DescribeVariant(uint8 variant);     // "an Alpha"

    // Since the server started
    void CountTamedVariant();
    std::string GetVariantReport();
}

#endif
