/*
 * Dark Chaos - class pets
 * =======================
 *
 * What happens around the pets of players apart from the stable itself:
 *  - every new pet gets its identity row (characters.dc_pet_identity), and every pet that appears or stands in the
 *    stable its temperament, quirks and size (dc_pet_identity.cpp),
 *  - a fed pet gets its bonus, and a hunter's pet the passive with which it helps its hunter (dc_pet_feeding.cpp),
 *  - the bond with its owner and its trophies grow (dc_pet_bond.cpp),
 *  - the introduction quests and the achievements for meals and bond (dc_pet_intro.cpp),
 *  - wild traits, signatures, and one of a kind on autocast (dc_pet_abilities.cpp),
 *  - what it does by itself: greets, rests, is proud, worries (dc_pet_behaviour.cpp),
 *  - a tamed Alpha, Elder or Runt stays one (dc_pet_wild_variants.cpp),
 *  - the hunter quests of a map, and what a tamed beast counts for (dc_pet_quests.cpp),
 *  - the achievements for 10, 25 and 50 tamed pets,
 *  - rows of pets that no longer exist are removed at startup, old lines of dc_pet_log every hour,
 *  - one line an hour (dc.pets) says how often pets were tamed, stored, taken out, called, released and fed, how many
 *    wild variants there were and how much the pets had to say.
 *
 * The requests of the addon are in AddonExtension/dc_addon_pets.cpp, the commands in Commands/cs_dc_pets.cpp.
 */

#include "dc_pets.h"
#include "dc_pet_abilities.h"
#include "dc_pet_behaviour.h"
#include "dc_pet_bond.h"
#include "dc_pet_feeding.h"
#include "dc_pet_identity.h"
#include "dc_pet_intro.h"
#include "dc_pet_quests.h"
#include "dc_pet_wild_variants.h"
#include "Config.h"
#include "DC/MythicPlus/dc_mythicplus_run_manager.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "InstanceScript.h"
#include "Log.h"
#include "Map.h"
#include "Pet.h"
#include "PetDishes.h"
#include "PetSpellKinds.h"
#include "PetTalentSets.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellMgr.h"
#include <algorithm>
#include <unordered_map>

namespace
{
    // The window of the addon has room for this many
    constexpr uint32 MAX_FAVOURITES = 8;

    // When a hunter may call the next favourite. World thread only: addon requests, commands and tests.
    std::unordered_map<ObjectGuid::LowType, time_t> nextFavouriteCall;
}

uint32 DCPets::GivePetToStable(Player* player, PetStable::PetInfo pet, DarkChaos::PetIdentity identity,
    DarkChaos::PetLogEvent event)
{
    uint32 const petNumber = player->AddPetToStable(std::move(pet));
    if (!petNumber)
        return 0;

    PetStable const& stable = *player->GetPetStable();
    uint32 const index = *stable.FindStabledPet(petNumber);
    PetStable::PetInfo const& info = *stable.StabledPets[index];
    if (DarkChaos::HasStoredPets(player))
    {
        // First in memory: the roll writes the row, all of it at once
        identity.CreatedAt = uint32(GameTime::GetGameTime().count());
        identity.Entry = info.CreatureId;
        identity.IsStored = false;
        DarkChaos::PetIdentity& known = DarkChaos::NewPetIdentity(player, info, identity.Origin);
        known = identity;
        RollInStable(player, info);
        if (!known.IsStored)
            DarkChaos::SetPetIdentity(player, petNumber, identity);
    }

    DarkChaos::LogPetEvent(player, event, info, DarkChaos::PET_LOG_NOWHERE,
        uint8(PET_SAVE_FIRST_STABLE_SLOT + index));
    return petNumber;
}

void DCPets::RollForStable(Player* player)
{
    PetStable const* stable = player->GetPetStable();
    if (!stable)
        return;

    auto const roll = [player](PetStable::PetInfo const& info)
    {
        if (info.Type == HUNTER_PET)
            RollInStable(player, info);
    };

    if (stable->CurrentPet && !player->GetPet())
        roll(*stable->CurrentPet);
    for (Optional<PetStable::PetInfo> const& pet : stable->StabledPets)
        if (pet)
            roll(*pet);
    for (PetStable::PetInfo const& pet : stable->UnslottedPets)
        roll(pet);
}

uint32 DCPets::GetMaxFavourites()
{
    static uint32 const maximum = sConfigMgr->GetOption<bool>("DC.Pets.Stable.Enable", true) ?
        std::min(sConfigMgr->GetOption<uint32>("DC.Pets.Stable.MaxFavourites", 5), MAX_FAVOURITES) : 0;
    return maximum;
}

uint32 DCPets::GetCallCooldown(Player const* player)
{
    auto const itr = nextFavouriteCall.find(player->GetGUID().GetCounter());
    time_t const now = GameTime::GetGameTime().count();
    return itr != nextFavouriteCall.end() && itr->second > now ? uint32(itr->second - now) : 0;
}

void DCPets::ClearCallCooldown(Player const* player)
{
    nextFavouriteCall.erase(player->GetGUID().GetCounter());
}

uint32 DCPets::SetFavourite(Player* player, uint32 petNumber, bool favourite)
{
    PetStable const* stable = player->GetPetStable();
    PetStable::PetInfo const* info = stable ? stable->FindPet(petNumber) : nullptr;
    if (!info || info->Type != HUNTER_PET)
        return uint32(PetStableResult::NotFound);

    DarkChaos::PetIdentity* identity =
        DarkChaos::GetOrCreatePetIdentity(player, *info, DarkChaos::PetOrigin::Before);
    if (!identity)
        return uint32(PetStableResult::Failed);

    if (identity->IsFavourite() == favourite)
        return STABLE_OK;

    if (favourite && DarkChaos::CountFavouritePets(player) >= GetMaxFavourites())
        return GetMaxFavourites() ? STABLE_TOO_MANY_FAVOURITES : STABLE_DISABLED;

    DarkChaos::SetPetFlag(player, petNumber, *identity, DarkChaos::PET_IDENTITY_FLAG_FAVOURITE, favourite);
    return STABLE_OK;
}

uint32 DCPets::CallFavourite(Player* player, uint32 petNumber)
{
    if (!GetMaxFavourites())
        return STABLE_DISABLED;

    if (player->IsInCombat())
        return STABLE_IN_COMBAT;

    Map* map = player->GetMap();
    if (map->IsBattlegroundOrArena())
        return STABLE_BATTLEGROUND;

    InstanceMap* instance = map->ToInstanceMap();
    InstanceScript* script = instance ? instance->GetInstanceScript() : nullptr;
    if (script && script->IsEncounterInProgress())
        return STABLE_ENCOUNTER;

    if (sMythicRuns->GetKeystoneLevel(map) > 0)
        return STABLE_MYTHIC_PLUS;

    PetStable const* stable = player->GetPetStable();
    PetStable::PetInfo const* info = stable ? stable->FindPet(petNumber) : nullptr;
    DarkChaos::PetIdentity const* identity = info ? DarkChaos::GetPetIdentity(player, *info) : nullptr;
    if (!identity || !identity->IsFavourite())
        return STABLE_NOT_A_FAVOURITE;

    if (GetCallCooldown(player))
        return STABLE_COOLDOWN;

    PetStableResult const result = player->TakePetFromStable(petNumber, true);
    if (result == PetStableResult::Ok)
    {
        nextFavouriteCall[player->GetGUID().GetCounter()] = GameTime::GetGameTime().count() +
            sConfigMgr->GetOption<uint32>("DC.Pets.Stable.CallCooldownSeconds", 300);
        GiveCredit(player, CREDIT_CALLED);
    }

    return uint32(result);
}

uint32 DCPets::ReleaseStabledPet(Player* player, uint32 petNumber)
{
    PetStable const* stable = player->GetPetStable();
    PetStable::PetInfo const* info =
        stable && stable->FindStabledPet(petNumber) ? stable->FindPet(petNumber) : nullptr;
    if (!info)
        return uint32(PetStableResult::NotFound);

    if (GameTime::GetGameTime().count() < int64(info->LastSaveTime) + PET_SAVE_SETTLE_SECONDS)
        return uint32(PetStableResult::Busy);

    return uint32(player->DeletePet(petNumber) ? PetStableResult::Ok : PetStableResult::Failed);
}

namespace
{
    constexpr uint32 REPORT_INTERVAL_MS = HOUR * IN_MILLISECONDS;

    struct PetCountAchievement
    {
        uint32 Pets;
        uint32 Achievement;
    };

    // tools/pets/gen_pet_identity.py writes them into Achievement.dbc
    constexpr PetCountAchievement PET_COUNT_ACHIEVEMENTS[] = { { 10, 11000 }, { 25, 11001 }, { 50, 11002 } };

    // "notCounted" is a pet that was tamed a moment ago and is not in the stable data yet
    void CheckPetCount(Player* player, uint32 notCounted)
    {
        PetStable const* stable = player->GetPetStable();
        if (!stable || !DarkChaos::HasStoredPets(player) ||
            stable->GetStabledPetCount() + 1 < PET_COUNT_ACHIEVEMENTS[0].Pets)
            return;

        uint32 const pets = DarkChaos::GetTamedPets(player).size() + notCounted;
        for (PetCountAchievement const& row : PET_COUNT_ACHIEVEMENTS)
            if (pets >= row.Pets)
                DCPets::GiveAchievement(player, row.Achievement);
    }

    class dc_pets_petscript : public PetScript
    {
    public:
        dc_pets_petscript() : PetScript("dc_pets_petscript",
            { PETHOOK_ON_PET_ADD_TO_WORLD, PETHOOK_ON_PET_CREATED, PETHOOK_ON_PET_LOADED, PETHOOK_CAN_FEED_PET,
                PETHOOK_ON_PET_FED, PETHOOK_ON_PET_STORED }) { }

        void OnPetAddToWorld(Pet* pet) override
        {
            if (Player* owner = pet->GetOwner())
                DCPets::ApplySize(owner, pet);
        }

        // The saved health is set after this, so a pet with more than usual comes back with all of it
        void OnPetLoaded(Pet* pet) override
        {
            Player* owner = pet->GetOwner();
            if (!owner)
                return;

            DCPets::ApplyIdentity(owner, pet);
            DCPets::StartBond(owner, pet);
            DCPets::CheckLoadedFood(owner, pet);
            DCPets::TeachCompanionSpell(pet);
            DCPets::TeachBeastSpell(pet);
            DCPets::KeepOneOfAKind(owner, pet);
            TeachCommands(owner, pet);
            DCPets::StartBehaviour(owner, pet);
            if (pet->getPetType() == HUNTER_PET)
                CheckPetCount(owner, 0);
        }

        void OnPetCreated(Player* player, Pet* pet, Creature* source) override
        {
            using namespace DarkChaos;

            PetStable::PetInfo info;
            pet->FillPetInfo(&info);

            bool const isHunterPet = info.Type == HUNTER_PET;
            PetIdentity* identity = nullptr;
            if (HasStoredPets(player))
            {
                // Always a new one: the number may have belonged to a pet that is gone
                identity = &NewPetIdentity(player, info, source ? PetOrigin::Tamed :
                    isHunterPet ? PetOrigin::Given : PetOrigin::Summoned);
                identity->TalentSet = GetPetTalentSet(player);
                identity->Variant = DCPets::GetWildVariant(source);
                if (identity->Variant)
                    DCPets::CountTamedVariant();
            }

            DCPets::ApplyIdentity(player, pet);
            // The roll has written the row, unless temperaments are turned off
            if (identity && !identity->IsStored)
                SetPetIdentity(player, info.PetNumber, *identity);
            DCPets::StartBond(player, pet);

            if (isHunterPet)
                LogPetEvent(player, source ? PetLogEvent::Tamed : PetLogEvent::Given, info, PET_LOG_NOWHERE,
                    PET_SAVE_AS_CURRENT);

            DCPets::TeachCompanionSpell(pet);
            DCPets::TeachBeastSpell(pet);
            DarkChaos::StartWithOneOfAKind(pet);
            TeachCommands(player, pet);
            DCPets::StartBehaviour(player, pet);
            if (isHunterPet)
                CheckPetCount(player, source ? 1 : 0);

            if (source)
                DCPets::CreditTaming(player, pet, source);
        }

        // Bots ask this as well, before they feed their pet
        bool CanFeedPet(Player* player, Pet* pet, ItemTemplate const* food) override
        {
            if (uint32 const dishSpell = DarkChaos::PetDishes::GetSpell(*food))
                return DCPets::CanEatDish(pet, dishSpell);

            return DCPets::CanFeed(player, pet, food->FoodType);
        }

        void OnPetFed(Player* player, Pet* pet, ItemTemplate const* food) override
        {
            // The spell of a dish does all of this itself
            if (uint32 const dishSpell = DarkChaos::PetDishes::GetSpell(*food))
            {
                player->CastSpell(player, dishSpell, true);
                return;
            }

            DCPets::Feed(player, pet, food->FoodType);
            DCPets::AddMeal(player, pet, food->FoodType);
            DCPets::CreditMeal(player, pet, food->FoodType);
        }

        void OnPetStored(Player* player, uint32 /*petNumber*/) override
        {
            DCPets::GiveCredit(player, DCPets::CREDIT_STORED);
        }

    private:
        static void TeachCommands(Player* owner, Pet const* pet)
        {
            static bool const isMoveToEnabled = sConfigMgr->GetOption<bool>("DC.Pets.MoveTo.Enable", true) &&
                sSpellMgr->GetSpellInfo(DCPets::SPELL_PET_MOVE_TO);
            if (isMoveToEnabled && pet->isControlled() && DarkChaos::HasStoredPets(owner) &&
                !owner->HasSpell(DCPets::SPELL_PET_MOVE_TO))
                owner->learnSpell(DCPets::SPELL_PET_MOVE_TO);
        }
    };

    class dc_pets_worldscript : public WorldScript
    {
    public:
        dc_pets_worldscript() : WorldScript("dc_pets_worldscript", { WORLDHOOK_ON_STARTUP, WORLDHOOK_ON_UPDATE }) { }

        void OnStartup() override
        {
            // A parked pet (tools/pets/park_stable.sql) has the owner number + 2000000000 and keeps its row
            constexpr char const* ORPHANS = "FROM dc_pet_identity i LEFT JOIN character_pet p "
                "ON p.id = i.id AND p.owner IN (i.owner, i.owner + 2000000000) WHERE p.id IS NULL";

            QueryResult result = CharacterDatabase.Query("SELECT COUNT(*) {}", ORPHANS);
            uint64 const orphans = result ? result->Fetch()[0].Get<uint64>() : 0;
            if (orphans)
                CharacterDatabase.DirectExecute("DELETE i {}", ORPHANS);

            LOG_INFO("dc.pets", "Class pets: {} identity rows without a pet removed", orphans);
            DCPets::LoadIdentityData();
            DCPets::LoadFeedingData();
            DCPets::LoadBondData();
            DCPets::LoadAbilityData();
            DCPets::LoadBehaviourData();
            DCPets::LoadQuestData();
            RemoveOldLogRows();
        }

        void OnUpdate(uint32 diff) override
        {
            _reportTimer += diff;
            if (_reportTimer < REPORT_INTERVAL_MS)
                return;

            _reportTimer = 0;
            RemoveOldLogRows();
            Report();
        }

    private:
        static void RemoveOldLogRows()
        {
            uint32 const keepDays = sConfigMgr->GetOption<uint32>("DC.Pets.Log.KeepDays", 90);
            if (keepDays)
                CharacterDatabase.Execute("DELETE FROM dc_pet_log WHERE time < UNIX_TIMESTAMP() - {} LIMIT 10000",
                    uint64(keepDays) * DAY);
        }

        // Since the server started, so two lines tell what happened in between
        static void Report()
        {
            using namespace DarkChaos;

            std::string line;
            for (uint8 i = uint8(PetLogEvent::Tamed); i < uint8(PetLogEvent::Max); ++i)
            {
                PetLogEvent const event = PetLogEvent(i);
                line += Acore::StringFormat("{}{} {} / {}", line.empty() ? "" : ", ", GetPetLogEventName(event),
                    GetPetEventCount(event, false), GetPetEventCount(event, true));
            }

            uint32 linesSaid = 0;
            for (uint8 mood = uint8(DCPets::PetMood::Greets); mood < uint8(DCPets::PetMood::Max); ++mood)
                linesSaid += DCPets::GetLineCount(DCPets::PetMood(mood));

            LOG_INFO("dc.pets", "Class pets, players / bots since the start: {}, fed {} / {}. {}. Lines said: {}", line,
                DCPets::GetMealCount(false), DCPets::GetMealCount(true), DCPets::GetVariantReport(), linesSaid);
        }

        uint32 _reportTimer = 0;
    };
}

void AddSC_dc_pets()
{
    new dc_pets_petscript();
    new dc_pets_worldscript();
}
