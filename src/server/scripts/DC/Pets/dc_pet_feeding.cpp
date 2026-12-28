/*
 * Dark Chaos - food of hunter pets, and what they do for their hunter
 * ===================================================================
 *
 *  - Feed Pet still heals, and now also gives the pet a bonus for an hour: another one for each of the six kinds of
 *    food, half again as much for the pet's favourite. Only one at a time. Nothing is taken from a pet that is not fed.
 *  - Special dishes (spells 970221-970240, items 910001-910020) are items the hunter uses or gives to the pet with Feed
 *    Pet, whatever its diet is. For half an hour they give what no usual food does, in the place of the usual bonus.
 *  - Every family but the wolf, which has Furious Howl, gives its hunter one small aura (970181-970190). It is a
 *    passive of the pet with an effect for its owner, so the hunter sees it as a usual icon.
 *
 * All of them are pure gains, so none works in an arena.
 */

#include "dc_pet_feeding.h"
#include "dc_pet_bond.h"
#include "dc_pet_intro.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "HalfTest.h"
#include "Log.h"
#include "Map.h"
#include "Pet.h"
#include "PetDishes.h"
#include "PetIdentity.h"
#include "PetRolls.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include <algorithm>
#include <atomic>
#include <unordered_map>
#include <vector>

using namespace DarkChaos;

namespace
{
    // A pet with full health eats again when its bonus has less left than this
    constexpr int32 HUNGRY_AGAIN_MS = 10 * MINUTE * IN_MILLISECONDS;

    constexpr uint8 FAVOURITE_FOOD_OFFSET = 10;

    constexpr uint32 FIRST_DISH = PetDishes::FIRST_SPELL;
    constexpr uint32 LAST_DISH = PetDishes::LAST_SPELL;
    constexpr uint8 DISH_OFFSET = 20;

    struct FoodBuff
    {
        uint8 FoodType;
        uint32 Spell;
        uint32 FavouriteSpell;
    };

    // Written once at startup
    std::vector<FoodBuff> foodBuffs;
    std::unordered_map<uint32, uint32> companionSpells;     // by family

    std::atomic<uint32> mealsOfPlayers = 0;
    std::atomic<uint32> mealsOfBots = 0;

    bool IsUsable(char const* table, uint32 id, uint32 spellId, bool wantPassive)
    {
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
        if (spellInfo && spellInfo->IsPassive() == wantPassive)
            return true;

        LOG_ERROR("dc.pets.load", "Table `{}`: row {} left out, spell {} {}", table, id, spellId,
            !spellInfo ? "is not in Spell.dbc" : wantPassive ? "is not passive" : "is passive");
        return false;
    }

    FoodBuff const* GetFoodBuff(Pet const* pet, uint32 foodType)
    {
        if (pet->getPetType() != HUNTER_PET || pet->GetMap()->IsBattleArena())
            return nullptr;

        auto const itr = std::find_if(foodBuffs.begin(), foodBuffs.end(),
            [foodType](FoodBuff const& buff) { return buff.FoodType == foodType; });
        return itr != foodBuffs.end() ? &*itr : nullptr;
    }

    uint32 GetSpell(Pet const* pet, FoodBuff const& buff)
    {
        PetTraits const* traits = GetPetTraits(pet);
        return traits && traits->FavouriteFood == buff.FoodType ? buff.FavouriteSpell : buff.Spell;
    }

    // A pet is full from one meal: the usual food, or a dish
    void TakeOtherMeals(Pet* pet, uint32 spell)
    {
        for (FoodBuff const& buff : foodBuffs)
            for (uint32 other : { buff.Spell, buff.FavouriteSpell })
                if (other != spell)
                    pet->RemoveAurasDueToSpell(other);

        for (uint32 other = FIRST_DISH; other <= LAST_DISH; ++other)
            if (other != spell)
                pet->RemoveAurasDueToSpell(other);
    }

    // For the half/half test: the halves are drawn again every hour, and the one without the rule has to be without the
    // bonus from its first minute on
    bool IsFoodUnderTest(Player const* owner)
    {
        return (GetHalfTestRules() & uint32(HalfTestRule::BotPetFood)) && !HasStoredPets(owner);
    }

    void EndWithTheHour(Aura* aura)
    {
        int64 const secondsLeft = HALF_TEST_PERIOD - GameTime::GetGameTime().count() % HALF_TEST_PERIOD;
        aura->SetDuration(std::min(aura->GetDuration(), int32(secondsLeft * IN_MILLISECONDS)));
    }
}

void DCPets::LoadFeedingData()
{
    foodBuffs.clear();
    companionSpells.clear();

    if (sConfigMgr->GetOption<bool>("DC.Pets.Feeding.Enable", true))
        if (QueryResult result =
            WorldDatabase.Query("SELECT food_type, spell, favourite_spell FROM dc_pet_food_buffs ORDER BY food_type"))
            do
            {
                Field const* fields = result->Fetch();
                FoodBuff const buff{ fields[0].Get<uint8>(), fields[1].Get<uint32>(), fields[2].Get<uint32>() };
                if (!GetFoodName(buff.FoodType))
                    LOG_ERROR("dc.pets.load", "Table `dc_pet_food_buffs`: row {} left out, no such food",
                        buff.FoodType);
                else if (IsUsable("dc_pet_food_buffs", buff.FoodType, buff.Spell, false) &&
                    IsUsable("dc_pet_food_buffs", buff.FoodType, buff.FavouriteSpell, false))
                    foodBuffs.push_back(buff);
            } while (result->NextRow());

    if (sConfigMgr->GetOption<bool>("DC.Pets.CompanionAuras.Enable", true))
        if (QueryResult result = WorldDatabase.Query("SELECT family, spell FROM dc_pet_companion_auras"))
            do
            {
                Field const* fields = result->Fetch();
                uint32 const family = fields[0].Get<uint8>();
                uint32 const spell = fields[1].Get<uint32>();
                if (IsUsable("dc_pet_companion_auras", family, spell, true))
                    companionSpells[family] = spell;
            } while (result->NextRow());

    uint32 dishes = 0;
    for (uint32 spell = FIRST_DISH; spell <= LAST_DISH; ++spell)
        dishes += sSpellMgr->GetSpellInfo(spell) != nullptr;

    LOG_INFO("dc.pets.load", "Class pets: {} kinds of food with a bonus, {} dishes, {} families that help their hunter",
        foodBuffs.size(), dishes, companionSpells.size());
}

bool DCPets::HasFoodBonus()
{
    return !foodBuffs.empty();
}

char const* DCPets::GetFoodName(uint32 foodType)
{
    static constexpr char const* NAMES[PetRolls::FOOD_TYPES] =
        { "meat", "fish", "cheese", "bread", "fungus", "fruit" };
    return foodType && foodType <= PetRolls::FOOD_TYPES ? NAMES[foodType - 1] : nullptr;
}

bool DCPets::CanFeed(Player const* owner, Pet const* pet, uint32 foodType)
{
    FoodBuff const* buff = GetFoodBuff(pet, foodType);
    if (!buff)
        return false;

    bool const isUnderTest = IsFoodUnderTest(owner);
    if (isUnderTest && IsRuleOff(HalfTestRule::BotPetFood, owner->GetGUID().GetCounter()))
        return false;

    Aura const* aura = pet->GetAura(GetSpell(pet, *buff));
    return !aura || (!isUnderTest && aura->GetDuration() < HUNGRY_AGAIN_MS);
}

void DCPets::Feed(Player const* owner, Pet* pet, uint32 foodType)
{
    FoodBuff const* food = GetFoodBuff(pet, foodType);
    if (!food)
        return;

    uint32 const spell = GetSpell(pet, *food);
    TakeOtherMeals(pet, spell);
    pet->CastSpell(pet, spell, true);
    if (IsFoodUnderTest(owner))
        if (Aura* aura = pet->GetAura(spell))
            EndWithTheHour(aura);

    ++(HasStoredPets(owner) ? mealsOfPlayers : mealsOfBots);
    LOG_DEBUG("dc.pets.feed", "{}: pet {} (creature {}) eats {}{}", owner->GetName(), pet->GetName(), pet->GetEntry(),
        GetFoodName(foodType), spell == food->FavouriteSpell ? ", its favourite" : "");
}

bool DCPets::CanEatDish(Pet const* pet, uint32 dishSpell)
{
    if (!HasFoodBonus() || pet->getPetType() != HUNTER_PET || pet->GetMap()->IsBattleArena())
        return false;

    Aura const* aura = pet->GetAura(dishSpell);
    return !aura || aura->GetDuration() < HUNGRY_AGAIN_MS;
}

void DCPets::CheckLoadedFood(Player const* owner, Pet* pet)
{
    if (pet->getPetType() != HUNTER_PET || !IsFoodUnderTest(owner))
        return;

    bool const isOff = IsRuleOff(HalfTestRule::BotPetFood, owner->GetGUID().GetCounter());
    for (FoodBuff const& buff : foodBuffs)
        for (uint32 spell : { buff.Spell, buff.FavouriteSpell })
            if (Aura* aura = pet->GetAura(spell))
            {
                if (isOff)
                    pet->RemoveAurasDueToSpell(spell);
                else
                    EndWithTheHour(aura);
            }
}

uint8 DCPets::GetFood(Pet const* pet)
{
    if (pet->getPetType() != HUNTER_PET)
        return 0;

    for (FoodBuff const& buff : foodBuffs)
    {
        if (pet->HasAura(buff.Spell))
            return buff.FoodType;

        if (pet->HasAura(buff.FavouriteSpell))
            return buff.FoodType + FAVOURITE_FOOD_OFFSET;
    }

    for (uint32 spell = FIRST_DISH; spell <= LAST_DISH; ++spell)
        if (pet->HasAura(spell))
            return DISH_OFFSET + 1 + spell - FIRST_DISH;

    return 0;
}

uint32 DCPets::GetMealCount(bool ofBots)
{
    return ofBots ? mealsOfBots : mealsOfPlayers;
}

uint32 DCPets::GetCompanionSpell(Pet const* pet)
{
    return pet->getPetType() == HUNTER_PET ? GetCompanionSpellOfFamily(pet->GetCreatureTemplate()->family) : 0;
}

uint32 DCPets::GetCompanionSpellOfFamily(uint32 family)
{
    auto const itr = companionSpells.find(family);
    return itr != companionSpells.end() ? itr->second : 0;
}

void DCPets::TeachCompanionSpell(Pet* pet)
{
    // Not saved with the pet, like the passives of its family
    if (uint32 const spell = GetCompanionSpell(pet))
        pet->addSpell(spell, ACT_DECIDE, PETSPELL_NEW, PETSPELL_FAMILY);
}

// 970181-970190 - what a pet does for its hunter. A dead pet keeps its passives, so they have to ask.
class spell_dc_pet_companion_aura : public AuraScript
{
    PrepareAuraScript(spell_dc_pet_companion_aura);

    bool CheckTarget(Unit* /*target*/)
    {
        Unit const* pet = GetUnitOwner();
        return pet->IsAlive() && !pet->GetMap()->IsBattleArena();
    }

    void Register() override
    {
        DoCheckAreaTarget += AuraCheckAreaTargetFn(spell_dc_pet_companion_aura::CheckTarget);
    }
};

// 970221-970240 - special dishes. The hunter casts from the item or feeds it with Feed Pet, the bonus lands on the pet.
class spell_dc_pet_dish : public SpellScript
{
    PrepareSpellScript(spell_dc_pet_dish);

    bool Load() override
    {
        return GetCaster()->IsPlayer();
    }

    SpellCastResult CheckCast()
    {
        Pet const* pet = GetCaster()->ToPlayer()->GetPet();
        if (!pet || pet->isBeingLoaded())
            return SPELL_FAILED_NO_PET;
        if (pet->getPetType() != HUNTER_PET)
            return SPELL_FAILED_WRONG_PET_FOOD;
        if (!pet->IsAlive())
            return SPELL_FAILED_TARGETS_DEAD;
        if (pet->IsInCombat())
            return SPELL_FAILED_AFFECTING_COMBAT;
        if (pet->GetMap()->IsBattleArena())
            return SPELL_FAILED_NOT_IN_ARENA;

        return DCPets::HasFoodBonus() ? SPELL_CAST_OK : SPELL_FAILED_SPELL_UNAVAILABLE;
    }

    void HandleHit()
    {
        Player* player = GetCaster()->ToPlayer();
        Pet* pet = GetHitUnit() ? GetHitUnit()->ToPet() : nullptr;
        if (!pet || pet != player->GetPet())
            return;

        uint32 const spell = GetSpellInfo()->Id;
        TakeOtherMeals(pet, spell);

        // A meal like any other for the bond and the quest, but none of the six kinds
        uint32 const dish = DISH_OFFSET + 1 + spell - FIRST_DISH;
        DCPets::AddMeal(player, pet, dish);
        DCPets::CreditMeal(player, pet, dish);
        ++(HasStoredPets(player) ? mealsOfPlayers : mealsOfBots);
        LOG_DEBUG("dc.pets.feed", "{}: pet {} (creature {}) eats dish {}", player->GetName(), pet->GetName(),
            pet->GetEntry(), spell);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_dc_pet_dish::CheckCast);
        OnHit += SpellHitFn(spell_dc_pet_dish::HandleHit);
    }
};

void AddSC_dc_pet_feeding()
{
    RegisterSpellScript(spell_dc_pet_companion_aura);
    RegisterSpellScript(spell_dc_pet_dish);
}
