/*
 * Dark Chaos - the introduction line of the class pets
 * ====================================================
 *
 * Five quests from level 80 on that show a player what the pets can do: bring the pet to the Beast Handler, feed it,
 * put one into the stable, call a favourite, reach bond level 2. Demons, ghouls and elementals only have the first and
 * the last. Nothing depends on them, everything works without them.
 *
 * The first one is offered to everybody with a lasting pet who enters the Jade Forest (table dc_quest_auto_offer). Who
 * that is, is in the table conditions.
 */

#include "dc_pet_intro.h"
#include "dc_pet_bond.h"
#include "dc_pet_identity.h"
#include "dc_pet_quests.h"
#include "dc_pets.h"
#include "Config.h"
#include "Creature.h"
#include "DBCStores.h"
#include "Pet.h"
#include "PetIdentity.h"
#include "PetRolls.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"

using namespace DarkChaos;

namespace
{
    enum IntroQuests : uint32
    {
        QUEST_SHOW      = 305000,
        QUEST_FEED      = 305001,
        QUEST_STORE     = 305002,
        QUEST_CALL      = 305003,
        QUEST_BOND      = 305004
    };

    constexpr uint8 QUEST_BOND_LEVEL = 2;

    struct BondAchievement
    {
        uint8 BondLevel;
        uint32 Achievement;
    };

    constexpr BondAchievement BOND_ACHIEVEMENTS[] = { { 5, 11005 }, { 10, 11006 } };

    // A random bot would carry these around for good, and nobody can finish one whose part is turned off
    bool CanFinish(Player const* player, uint32 quest)
    {
        if (!HasStoredPets(player))
            return false;

        switch (quest)
        {
            case QUEST_CALL:
                return DCPets::GetMaxFavourites() > 0;
            case QUEST_BOND:
                return DCPets::IsBondEnabled();
            default:
                return true;
        }
    }
}

bool DCPets::HasAchievements()
{
    static bool const isEnabled = sConfigMgr->GetOption<bool>("DC.Achievements.Enable", true);
    return isEnabled;
}

void DCPets::GiveCredit(Player* player, uint32 credit)
{
    if (HasStoredPets(player))
        player->KilledMonsterCredit(credit);
}

void DCPets::ShowPet(Player* player, Creature* handler)
{
    if (player->GetQuestStatus(QUEST_SHOW) != QUEST_STATUS_INCOMPLETE)
        return;

    Pet const* pet = player->GetPet();
    if (!pet && player->GetTemporaryUnsummonedPetNumber())
        handler->Whisper("Get off your mount first, so that your pet can come to you.", LANG_UNIVERSAL, player);

    // One that is still loading has no temperament yet, and one that is only here for a moment has nothing to show
    if (!pet || pet->isBeingLoaded() || !pet->isControlled() || pet->isTemporarySummoned())
        return;

    GiveCredit(player, CREDIT_SHOWN);
    handler->Whisper(DescribePet(pet), LANG_UNIVERSAL, player);
}

void DCPets::CreditMeal(Player* player, Pet const* pet, uint32 foodType)
{
    PetTraits const* traits = GetPetTraits(pet);
    bool const isFavourite = traits && traits->FavouriteFood == foodType;
    GiveCredit(player, CREDIT_FED);
    if (isFavourite)
        CreditFavouriteMeal(player);

    if (!HasAchievements())
        return;

    if (foodType <= PetRolls::FOOD_TYPES)
        GiveCredit(player, CREDIT_FOOD + foodType);

    if (isFavourite)
        GiveCredit(player, CREDIT_FAVOURITE_FOOD);
}

void DCPets::CreditBond(Player* player, uint8 bondLevel)
{
    // Not every time a pet comes: the credit looks through the whole quest log
    if (bondLevel >= QUEST_BOND_LEVEL && player->GetQuestStatus(QUEST_BOND) == QUEST_STATUS_INCOMPLETE)
        GiveCredit(player, CREDIT_BOND);

    CheckQuests(player);
    for (BondAchievement const& row : BOND_ACHIEVEMENTS)
        if (bondLevel >= row.BondLevel)
            GiveAchievement(player, row.Achievement);
}

void DCPets::GiveAchievement(Player* player, uint32 achievementId)
{
    // A game master in GM mode would only get a line in the chat, every time the pet comes
    if (!HasAchievements() || player->IsGameMaster() || player->HasAchieved(achievementId))
        return;

    if (AchievementEntry const* achievement = sAchievementStore.LookupEntry(achievementId))
        player->CompletedAchievement(achievement);
}

class dc_pet_intro_player : public PlayerScript
{
public:
    dc_pet_intro_player() : PlayerScript("dc_pet_intro_player", { PLAYERHOOK_ON_PLAYER_QUEST_ACCEPT }) { }

    void OnPlayerQuestAccept(Player* player, Quest const* quest) override
    {
        uint32 const questId = quest->GetQuestId();
        if (questId < QUEST_SHOW || questId > QUEST_BOND)
            return;

        if (!CanFinish(player, questId))
        {
            player->CompleteQuest(questId);
            return;
        }

        Pet const* pet = questId == QUEST_BOND ? player->GetPet() : nullptr;
        if (PetTraits const* traits = pet ? GetPetTraits(pet) : nullptr)
            DCPets::CreditBond(player, traits->BondLevel);
    }
};

void AddSC_dc_pet_intro()
{
    new dc_pet_intro_player();
}
