#ifndef DC_PET_ROLLS_H
#define DC_PET_ROLLS_H

#include "Define.h"
#include <algorithm>
#include <tuple>
#include <vector>

// What a roll means for a pet. Only numbers in and out, so the unit tests can check it (src/test/server/game/DC).
namespace DarkChaos::PetRolls
{
    constexpr uint8 RUNT_SIZE_PCT = 85;
    constexpr uint8 GIANT_SIZE_PCT = 118;
    constexpr uint8 MIN_SIZE_PCT = 90;
    constexpr uint8 MAX_SIZE_PCT = 110;

    // How many of 100 quirks are of this rarity. dc_pet_quirks.weight has the same numbers.
    constexpr uint8 WEIGHT_COMMON = 60;
    constexpr uint8 WEIGHT_UNCOMMON = 30;
    constexpr uint8 WEIGHT_RARE = 10;

    constexpr uint8 MAX_BOND_LEVEL = 10;

    // The bond level at which a pet gets its second quirk
    constexpr uint8 SECOND_QUIRK_BOND_LEVEL = 3;

    // The level for this many points. "needed" has the points of level 1, 2 and so on, each more than the one before.
    inline uint8 GetBondLevel(std::vector<uint32> const& needed, uint32 points)
    {
        uint8 level = 0;
        while (level < needed.size() && points >= needed[level])
            ++level;
        return level;
    }

    // A bot earns nothing, the bond of its pet comes with its own level: 10 at level 250
    constexpr uint8 GetBondLevelOfBot(uint8 characterLevel)
    {
        uint8 const level = characterLevel / 25;
        return level < MAX_BOND_LEVEL ? level : MAX_BOND_LEVEL;
    }

    struct Quirk
    {
        uint8 Id;
        uint8 Weight;
        uint32 Spell;
    };

    // 3 of 100 pets are runts, 3 are giants, the others are close to the usual size of their kind
    constexpr uint8 GetSizePct(uint32 roll)
    {
        uint32 const part = roll % 100;
        if (part < 3)
            return RUNT_SIZE_PCT;
        if (part < 6)
            return GIANT_SIZE_PCT;
        return uint8(MIN_SIZE_PCT + roll / 100 % (MAX_SIZE_PCT - MIN_SIZE_PCT + 1));
    }

    constexpr uint8 GetQuirkWeight(uint32 roll)
    {
        uint32 const part = roll % 100;
        if (part < WEIGHT_COMMON)
            return WEIGHT_COMMON;
        return part < WEIGHT_COMMON + WEIGHT_UNCOMMON ? WEIGHT_UNCOMMON : WEIGHT_RARE;
    }

    // The kinds of food a pet can like best: one it eats (diet is CreatureFamily.dbc petFoodMask). A family that eats only
    // one kind gets another one, or all its pets would always have the same bonus, and always the stronger one.
    constexpr uint32 FOOD_TYPES = 6;
    constexpr uint8 PickFavouriteFood(uint32 diet, uint32 roll)
    {
        uint32 const all = (1 << FOOD_TYPES) - 1;
        diet &= all;
        if (!diet)
            return 0;

        uint32 const pool = (diet & (diet - 1)) ? diet : all & ~diet;
        uint32 count = 0;
        for (uint32 type = 0; type < FOOD_TYPES; ++type)
            count += pool >> type & 1;

        uint32 left = roll % count;
        for (uint32 type = 0; type < FOOD_TYPES; ++type)
            if ((pool >> type & 1) && !left--)
                return uint8(type + 1);

        return 0;
    }

    // The rarity first, then one of its quirks, but none of the two in "without". 0 if nothing is left to pick.
    inline uint8 PickQuirk(std::vector<Quirk> const& quirks, uint32 rarityRoll, uint32 roll, uint8 without1 = 0,
        uint8 without2 = 0)
    {
        std::vector<uint8> ofRarity;
        std::vector<uint8> all;
        uint8 const weight = GetQuirkWeight(rarityRoll);
        for (Quirk const& quirk : quirks)
        {
            if (quirk.Id == without1 || quirk.Id == without2)
                continue;

            all.push_back(quirk.Id);
            if (quirk.Weight == weight)
                ofRarity.push_back(quirk.Id);
        }

        std::vector<uint8> const& pool = ofRarity.empty() ? all : ofRarity;
        return pool.empty() ? 0 : pool[roll % pool.size()];
    }

    // Something special among wild beasts (dc_pet_wild_variants)
    struct Variant
    {
        uint8 Id;
        uint8 Weight;
        uint8 SizePct;
        uint32 Spell;
    };

    // 0 if there is none
    inline uint8 PickVariant(std::vector<Variant> const& variants, uint32 roll)
    {
        uint32 total = 0;
        for (Variant const& variant : variants)
            total += variant.Weight;

        uint32 left = total ? roll % total : 0;
        for (Variant const& variant : variants)
        {
            if (left < variant.Weight)
                return variant.Id;
            left -= variant.Weight;
        }

        return 0;
    }

    // Makes any roll one for GetQuirkWeight that is not common
    constexpr uint32 GetUncommonRarityRoll(uint32 roll)
    {
        return WEIGHT_COMMON + roll % (WEIGHT_UNCOMMON + WEIGHT_RARE);
    }

    // A spell that could be the one of its kind on autocast (PetSpellKinds.h)
    struct Autocast
    {
        uint32 FirstRank;
        uint32 Spell;
        uint8 Priority;                 // dc_pet_spell_kinds.priority
    };

    // From this priority on a spell only makes the pet faster or hides it. Chance never picks one of those.
    constexpr uint8 LAST_CHOICE_PRIORITY = 90;

    // The one with the lowest priority, 0 if there is none
    inline uint32 GetFirstAutocast(std::vector<Autocast> const& spells)
    {
        auto const first = std::min_element(spells.begin(), spells.end(),
            [](Autocast const& left, Autocast const& right)
            {
                return std::tie(left.Priority, left.FirstRank) < std::tie(right.Priority, right.FirstRank);
            });
        return first != spells.end() ? first->Spell : 0;
    }

    // Any of them. The order they come in does not matter, and a new rank does not change the answer.
    inline uint32 PickAutocast(std::vector<Autocast> spells, uint32 roll)
    {
        uint32 const lastChoice = GetFirstAutocast(spells);
        std::erase_if(spells, [](Autocast const& spell) { return spell.Priority >= LAST_CHOICE_PRIORITY; });
        if (spells.empty())
            return lastChoice;

        std::sort(spells.begin(), spells.end(),
            [](Autocast const& left, Autocast const& right) { return left.FirstRank < right.FirstRank; });
        return spells[roll % spells.size()].Spell;
    }
}

#endif
