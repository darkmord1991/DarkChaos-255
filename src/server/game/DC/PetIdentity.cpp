#include "PetIdentity.h"
#include "Config.h"
#include "DataMap.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "GameplayTestActor.h"
#include "Pet.h"
#include "Player.h"
#include "WorldSession.h"
#include <string>
#include <unordered_map>

namespace
{
    struct OwnerPetIdentities : public DataMap::Base
    {
        std::unordered_map<uint32, DarkChaos::PetIdentity> rows;    // by pet number
    };

    struct TraitsOfPet : public DataMap::Base
    {
        DarkChaos::PetTraits traits;
    };

    // Short enough to fit into the string itself, so a lookup allocates nothing
    std::string const IDENTITIES_KEY = "DCPetIdentity";
    std::string const TRAITS_KEY = "DCPetTraits";

    std::unordered_map<uint32, DarkChaos::PetIdentity>& GetRows(Player* player)
    {
        return player->CustomData.GetDefault<OwnerPetIdentities>(IDENTITIES_KEY)->rows;
    }

    bool (*isRandomBot)(uint32 accountId) = nullptr;
}

void DarkChaos::SetRandomBotAccountCheck(bool (*isRandomBotAccount)(uint32 accountId))
{
    isRandomBot = isRandomBotAccount;
}

bool DarkChaos::HasStoredPets(Player const* player)
{
    static bool const storeForBots = sConfigMgr->GetOption<bool>("DC.Pets.Identity.StoreForBots", false);

    using DC::GameplayTest::TestActorMark;
    if (TestActorMark const* mark = player->CustomData.Get<TestActorMark>(DC::GameplayTest::TEST_ACTOR_KEY))
        return !mark->hasPetsOfABot;

    WorldSession const* session = player->GetSession();
    if (!session || !session->IsBot() || storeForBots)
        return true;

    return isRandomBot && !isRandomBot(session->GetAccountId());
}

void DarkChaos::LoadPetIdentities(Player* player, PreparedQueryResult result, time_t logoutTime)
{
    if (!result)
        return;

    std::unordered_map<uint32, PetIdentity>& rows = GetRows(player);
    do
    {
        Field const* fields = result->Fetch();

        PetIdentity identity;
        identity.Entry = fields[1].Get<uint32>();
        identity.Nature = fields[2].Get<uint8>();
        identity.Quirk1 = fields[3].Get<uint8>();
        identity.Quirk2 = fields[4].Get<uint8>();
        identity.SizePct = fields[5].Get<uint8>();
        identity.FavouriteFood = fields[6].Get<uint8>();
        identity.Variant = fields[7].Get<uint8>();
        identity.Flags = fields[8].Get<uint8>();
        identity.Bond = fields[9].Get<uint32>();
        identity.BondLevel = fields[10].Get<uint8>();
        identity.Origin = PetOrigin(fields[11].Get<uint8>());
        identity.Kills = fields[12].Get<uint32>();
        identity.BossKills = fields[13].Get<uint32>();
        identity.Deaths = fields[14].Get<uint32>();
        identity.Feedings = fields[15].Get<uint32>();
        identity.SecondsTogether = fields[16].Get<uint32>();
        identity.CreatedAt = fields[17].Get<uint32>();
        identity.TalentSet = fields[18].Get<uint8>();
        identity.OtherTalents = fields[19].Get<std::string>();
        identity.IsStored = true;
        if (identity.Feedings)
            identity.LastMealForBond = logoutTime;  // it may have eaten right before that
        rows[fields[0].Get<uint32>()] = identity;
    } while (result->NextRow());
}

DarkChaos::PetIdentity* DarkChaos::GetPetIdentity(Player* player, uint32 petNumber, uint32 entry)
{
    OwnerPetIdentities* identities = player->CustomData.Get<OwnerPetIdentities>(IDENTITIES_KEY);
    if (!identities)
        return nullptr;

    auto const itr = identities->rows.find(petNumber);
    return itr != identities->rows.end() && itr->second.Entry == entry ? &itr->second : nullptr;
}

DarkChaos::PetIdentity* DarkChaos::GetPetIdentity(Player* player, PetStable::PetInfo const& pet)
{
    return GetPetIdentity(player, pet.PetNumber, pet.CreatureId);
}

DarkChaos::PetIdentity& DarkChaos::NewPetIdentity(Player* player, PetStable::PetInfo const& pet, PetOrigin origin)
{
    PetIdentity& identity = GetRows(player)[pet.PetNumber];
    identity = PetIdentity();
    identity.Entry = pet.CreatureId;
    identity.Origin = origin;
    identity.CreatedAt = uint32(GameTime::GetGameTime().count());
    return identity;
}

DarkChaos::PetIdentity* DarkChaos::GetOrCreatePetIdentity(Player* player, PetStable::PetInfo const& pet,
    PetOrigin origin)
{
    if (!HasStoredPets(player))
        return nullptr;

    PetIdentity* identity = GetPetIdentity(player, pet);
    return identity ? identity : &NewPetIdentity(player, pet, origin);
}

void DarkChaos::SetPetIdentity(Player* player, uint32 petNumber, PetIdentity const& identity)
{
    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_REP_DC_PET_IDENTITY);
    stmt->SetData(0, petNumber);
    stmt->SetData(1, player->GetGUID().GetCounter());
    stmt->SetData(2, identity.Entry);
    stmt->SetData(3, identity.Nature);
    stmt->SetData(4, identity.Quirk1);
    stmt->SetData(5, identity.Quirk2);
    stmt->SetData(6, identity.SizePct);
    stmt->SetData(7, identity.FavouriteFood);
    stmt->SetData(8, identity.Variant);
    stmt->SetData(9, identity.Flags);
    stmt->SetData(10, identity.Bond);
    stmt->SetData(11, identity.BondLevel);
    stmt->SetData(12, uint8(identity.Origin));
    stmt->SetData(13, identity.CreatedAt);
    stmt->SetData(14, identity.TalentSet);
    stmt->SetData(15, identity.OtherTalents);
    CharacterDatabase.Execute(stmt);

    PetIdentity& known = GetRows(player)[petNumber];
    known = identity;
    known.IsStored = true;
}

void DarkChaos::SetPetFlag(Player* player, uint32 petNumber, PetIdentity& identity, PetIdentityFlags flag, bool on)
{
    if (on)
        identity.Flags |= flag;
    else
        identity.Flags &= ~flag;

    if (!identity.IsStored)
    {
        SetPetIdentity(player, petNumber, identity);
        return;
    }

    // Only this column, so an older copy never overwrites the rest
    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_DC_PET_IDENTITY_FLAGS);
    stmt->SetData(0, identity.Flags);
    stmt->SetData(1, petNumber);
    stmt->SetData(2, player->GetGUID().GetCounter());
    CharacterDatabase.Execute(stmt);
}

void DarkChaos::SavePetTraits(Player* player, uint32 petNumber, PetIdentity const& identity)
{
    if (!identity.IsStored)
    {
        SetPetIdentity(player, petNumber, identity);
        return;
    }

    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_DC_PET_IDENTITY_TRAITS);
    stmt->SetData(0, identity.Nature);
    stmt->SetData(1, identity.Quirk1);
    stmt->SetData(2, identity.Quirk2);
    stmt->SetData(3, identity.SizePct);
    stmt->SetData(4, identity.FavouriteFood);
    stmt->SetData(5, petNumber);
    stmt->SetData(6, player->GetGUID().GetCounter());
    CharacterDatabase.Execute(stmt);
}

void DarkChaos::SavePetTalentSets(Player* player, uint32 petNumber, PetIdentity const& identity,
    CharacterDatabaseTransaction trans /*= nullptr*/)
{
    if (!identity.IsStored)
    {
        SetPetIdentity(player, petNumber, identity);
        return;
    }

    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_DC_PET_IDENTITY_TALENTS);
    stmt->SetData(0, identity.TalentSet);
    stmt->SetData(1, identity.OtherTalents);
    stmt->SetData(2, petNumber);
    stmt->SetData(3, player->GetGUID().GetCounter());
    CharacterDatabase.ExecuteOrAppend(trans, stmt);
}

void DarkChaos::SavePetProgress(Player* player, CharacterDatabaseTransaction trans /*= nullptr*/)
{
    // Not GetRows: most characters have no pets, and this runs for each of them
    OwnerPetIdentities* identities = player->CustomData.Get<OwnerPetIdentities>(IDENTITIES_KEY);
    if (!identities)
        return;

    for (auto& [petNumber, identity] : identities->rows)
    {
        if (!identity.HasNewProgress || !identity.IsStored)
            continue;

        identity.HasNewProgress = false;
        CharacterDatabasePreparedStatement* stmt =
            CharacterDatabase.GetPreparedStatement(CHAR_UPD_DC_PET_IDENTITY_PROGRESS);
        stmt->SetData(0, identity.Bond);
        stmt->SetData(1, identity.BondLevel);
        stmt->SetData(2, identity.Kills);
        stmt->SetData(3, identity.BossKills);
        stmt->SetData(4, identity.Deaths);
        stmt->SetData(5, identity.Feedings);
        stmt->SetData(6, identity.SecondsTogether);
        stmt->SetData(7, petNumber);
        stmt->SetData(8, player->GetGUID().GetCounter());
        CharacterDatabase.ExecuteOrAppend(trans, stmt);
    }
}

bool DarkChaos::HasNameFromOwner(Pet* pet)
{
    Player* owner = pet->GetOwner();
    PetIdentity const* identity =
        owner ? GetPetIdentity(owner, pet->GetCharmInfo()->GetPetNumber(), pet->GetEntry()) : nullptr;
    return identity && identity->HasFlag(PET_IDENTITY_FLAG_NAMED);
}

DarkChaos::PetTraits const* DarkChaos::GetPetTraits(Pet const* pet)
{
    TraitsOfPet const* data = pet->CustomData.Get<TraitsOfPet>(TRAITS_KEY);
    return data ? &data->traits : nullptr;
}

void DarkChaos::SetPetTraits(Pet* pet, PetTraits const& traits)
{
    pet->CustomData.GetDefault<TraitsOfPet>(TRAITS_KEY)->traits = traits;
}

void DarkChaos::DeletePetIdentity(Player* player, uint32 petNumber, CharacterDatabaseTransaction trans /*= nullptr*/)
{
    if (!GetRows(player).erase(petNumber))
        return;

    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_DC_PET_IDENTITY);
    stmt->SetData(0, petNumber);
    stmt->SetData(1, player->GetGUID().GetCounter());
    CharacterDatabase.ExecuteOrAppend(trans, stmt);
}

uint32 DarkChaos::CountFavouritePets(Player* player)
{
    PetStable const* stable = player->GetPetStable();
    if (!stable)
        return 0;

    uint32 count = 0;
    for (auto const& [petNumber, identity] : GetRows(player))
        if (identity.IsFavourite() && stable->FindPet(petNumber))
            ++count;

    return count;
}

std::vector<uint32> DarkChaos::GetTamedPets(Player* player)
{
    std::vector<uint32> tamed;
    PetStable const* stable = player->GetPetStable();
    if (!stable)
        return tamed;

    // A stabled pet from before this system has no row until it is taken out once
    auto const addIfTamed = [player, &tamed](PetStable::PetInfo const& pet)
    {
        PetIdentity const* identity = pet.Type == HUNTER_PET ? GetPetIdentity(player, pet) : nullptr;
        if (pet.Type == HUNTER_PET && (!identity || identity->Origin != PetOrigin::Given))
            tamed.push_back(pet.CreatureId);
    };

    if (stable->CurrentPet)
        addIfTamed(*stable->CurrentPet);

    for (Optional<PetStable::PetInfo> const& pet : stable->StabledPets)
        if (pet)
            addIfTamed(*pet);

    for (PetStable::PetInfo const& pet : stable->UnslottedPets)
        addIfTamed(pet);

    return tamed;
}
