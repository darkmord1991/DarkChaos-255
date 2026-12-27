#ifndef DC_PET_SPELL_KINDS_H
#define DC_PET_SPELL_KINDS_H

#include "Define.h"
#include <array>
#include <functional>
#include <unordered_map>

class Pet;
class SpellInfo;

// Of each kind a hunter's pet has only one spell on autocast. A spell without a kind is free: the basic attack (Bite,
// Claw, Smack), and everything of demons, ghouls and elementals. A cast by hand is always free.
namespace DarkChaos
{
    // dc_pet_spell_kinds.kind
    enum class PetSpellKind : uint8
    {
        None    = 0,
        Aggro   = 1,
        Buff    = 2,
        Attack  = 3
    };

    constexpr uint8 MAX_PET_SPELL_KINDS = 4;

    struct PetSpellKindRow
    {
        PetSpellKind Kind = PetSpellKind::None;
        uint8 Priority = 0;             // the lowest is on at first
    };

    // By the first rank of a spell, written once at startup. An empty one turns the rule off.
    AC_GAME_API void SetPetSpellKinds(std::unordered_map<uint32, PetSpellKindRow>&& kinds);

    AC_GAME_API PetSpellKind GetPetSpellKind(Pet const* pet, SpellInfo const* spellInfo);

    // Whether another spell of the same kind is on autocast
    AC_GAME_API bool HasOtherOfKindOnAutocast(Pet const* pet, SpellInfo const* spellInfo);

    // Whether a spell the pet has just learned goes on autocast by itself. True for spells without a kind.
    AC_GAME_API bool StartsOnAutocast(Pet const* pet, SpellInfo const* spellInfo);

    // The pet went back to a lower rank of a spell: it is on autocast if the higher one was
    AC_GAME_API void KeepAutocastOfRank(Pet* pet, uint32 spellId, bool wasOnAutocast);

    // Turns the others of its kind off, also on the pet bar. The client has to be told by the caller.
    AC_GAME_API void TurnOffOthersOfKind(Pet* pet, SpellInfo const* spellInfo);

    // One spell for each kind, 0 where the pet has none: for a player the one with the lowest priority, for a bot any
    // of them, always the same for the same bot and creature. So some bots use every ability, and it can be measured.
    // With "keepsCurrent" the pet of a player stays with the one that is on, if that is allowed.
    using PetSpellChoice = std::array<uint32, MAX_PET_SPELL_KINDS>;
    AC_GAME_API PetSpellChoice ChoosePetSpells(Pet const* pet, std::function<bool(SpellInfo const*)> const& isAllowed,
        bool keepsCurrent);

    // For a new pet, which has everything on
    AC_GAME_API void StartWithOneOfAKind(Pet* pet);

    // For a pet that was saved with several of a kind on: the one with the lowest priority stays. True if one went off.
    AC_GAME_API bool KeepOneOfAKind(Pet* pet);
}

#endif
