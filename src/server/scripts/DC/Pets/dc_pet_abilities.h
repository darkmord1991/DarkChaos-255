#ifndef DC_PET_ABILITIES_H
#define DC_PET_ABILITIES_H

#include "Define.h"
#include <vector>

class Pet;
class Player;

// What a hunter's pet can do beyond WotLK. The abilities themselves are spells, written by
// tools/pets/gen_pet_abilities.py; the ones a pet learns by level come from SkillLineAbility.dbc like all others.
namespace DCPets
{
    // At startup. A row whose spell is missing is left out, with an error line.
    void LoadAbilityData();

    // What this pet has from its creature: a wild trait, or the signature of a rare beast. 0 for none.
    uint32 GetBeastSpell(Pet const* pet);
    uint32 GetBeastSpellOfEntry(uint32 entry);

    // The number of the signature this pet has, 0 without one
    uint32 GetSignature(Pet const* pet);
    void TeachBeastSpell(Pet* pet);

    // The ability that this pet's family learns at level 100, whether the pet has it yet or not
    uint32 GetSecondAbility(Pet const* pet);
    uint32 GetSecondAbilityOfFamily(uint32 family);

    // The amounts of damage in the text of such a spell, in their order, as a pet of this level has them without the
    // share of its attack power. For pets that are not out: the client then only knows the amounts a spell starts with.
    std::vector<uint32> GetDamageInText(uint32 spellId, uint8 level);

    // Of each kind one on autocast, for a pet that has just been loaded. Tells the owner if something went off.
    void KeepOneOfAKind(Player* owner, Pet* pet);
}

#endif
