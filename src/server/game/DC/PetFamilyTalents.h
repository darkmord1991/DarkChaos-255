#ifndef DC_PET_FAMILY_TALENTS_H
#define DC_PET_FAMILY_TALENTS_H

#include "Define.h"

// One talent for every hunter pet family. All of them stand at the same place of their tree, and the client shows a pet
// only the one of its own family. The ids say which family it is: tools/pets/gen_pet_family_talents.py writes them.
namespace DarkChaos::PetFamilyTalents
{
    constexpr uint32 FIRST_TALENT = 2300;       // talent = FIRST_TALENT + CreatureFamily.dbc id, see GetTalent
    constexpr uint32 LAST_TALENT  = 2399;

    constexpr uint32 GetTalent(uint32 family)
    {
        switch (family)
        {
            // These do the same as an older family and have its talent. The generator checks this list.
            case 64: return FIRST_TALENT + 70;
            case 69: return FIRST_TALENT + 63;
            case 72: return FIRST_TALENT + 59;
            case 73: return FIRST_TALENT + 63;
            case 74: return FIRST_TALENT + 67;
            case 76: return FIRST_TALENT + 62;
            case 77: return FIRST_TALENT + 67;
            default: return FIRST_TALENT + family;
        }
    }

    constexpr bool IsFamilyTalent(uint32 talentId) { return talentId > FIRST_TALENT && talentId <= LAST_TALENT; }

    // Every other talent is for all families of its tree
    constexpr bool IsForFamily(uint32 talentId, uint32 family)
    {
        return !IsFamilyTalent(talentId) || talentId == GetTalent(family);
    }
}

#endif
