#include "PetLog.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "PetIdentity.h"
#include "Player.h"
#include <array>
#include <atomic>

namespace
{
    // Every map thread counts here
    std::array<std::array<std::atomic<uint64>, uint8(DarkChaos::PetLogEvent::Max)>, 2> eventCounts{};

    // The whole pet, as far as it can be given back after a release
    void WriteRow(ObjectGuid::LowType owner, DarkChaos::PetLogEvent event, PetStable::PetInfo const& pet,
        DarkChaos::PetIdentity const& identity, uint8 fromSlot, uint8 toSlot, CharacterDatabaseTransaction trans)
    {
        CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_DC_PET_LOG);
        stmt->SetData(0, owner);
        stmt->SetData(1, pet.PetNumber);
        stmt->SetData(2, pet.CreatureId);
        stmt->SetData(3, uint8(event));
        stmt->SetData(4, fromSlot);
        stmt->SetData(5, toSlot);
        stmt->SetData(6, pet.Level);
        stmt->SetData(7, pet.Name);
        stmt->SetData(8, pet.DisplayId);
        stmt->SetData(9, identity.Nature);
        stmt->SetData(10, identity.Quirk1);
        stmt->SetData(11, identity.Quirk2);
        stmt->SetData(12, identity.SizePct);
        stmt->SetData(13, identity.FavouriteFood);
        stmt->SetData(14, identity.Variant);
        stmt->SetData(15, identity.Bond);
        stmt->SetData(16, identity.BondLevel);
        stmt->SetData(17, uint8(identity.Origin));
        CharacterDatabase.ExecuteOrAppend(trans, stmt);
    }
}

char const* DarkChaos::GetPetLogEventName(PetLogEvent event)
{
    switch (event)
    {
        case PetLogEvent::Tamed:
            return "tamed";
        case PetLogEvent::Given:
            return "given";
        case PetLogEvent::Stored:
            return "stored";
        case PetLogEvent::TakenOut:
            return "taken out";
        case PetLogEvent::Called:
            return "called";
        case PetLogEvent::Released:
            return "released";
        case PetLogEvent::Repaired:
            return "repaired";
        case PetLogEvent::Restored:
            return "restored";
        case PetLogEvent::Rerolled:
            return "rerolled";
        default:
            return "unknown";
    }
}

void DarkChaos::LogReleasedPet(Player* player, PetStable::PetInfo const& pet, uint8 fromSlot,
    CharacterDatabaseTransaction trans /*= nullptr*/)
{
    LogPetEvent(player, PetLogEvent::Released, pet, fromSlot, PET_LOG_NOWHERE, trans);
    DeletePetIdentity(player, pet.PetNumber, trans);
}

void DarkChaos::LogReleasedOfflinePet(ObjectGuid::LowType owner, uint32 petNumber)
{
    QueryResult result = CharacterDatabase.Query(
        "SELECT p.entry, p.modelid, p.level, p.name, p.slot, i.nature, i.quirk1, i.quirk2, i.size_pct, "
        "i.favourite_food, i.variant, i.bond, i.bond_level, i.origin FROM character_pet p "
        "LEFT JOIN dc_pet_identity i ON i.id = p.id AND i.owner = p.owner AND i.entry = p.entry "
        "WHERE p.id = {} AND p.owner = {}", petNumber, owner);
    if (!result)
        return;

    Field const* fields = result->Fetch();
    PetStable::PetInfo pet;
    pet.PetNumber = petNumber;
    pet.CreatureId = fields[0].Get<uint32>();
    pet.DisplayId = fields[1].Get<uint32>();
    pet.Level = uint8(fields[2].Get<uint16>());
    pet.Name = fields[3].Get<std::string>();
    uint8 const slot = fields[4].Get<uint8>();

    // A pet that was never out since the identities came has none
    PetIdentity identity;
    if (!fields[5].IsNull())
    {
        identity.Nature = fields[5].Get<uint8>();
        identity.Quirk1 = fields[6].Get<uint8>();
        identity.Quirk2 = fields[7].Get<uint8>();
        identity.SizePct = fields[8].Get<uint8>();
        identity.FavouriteFood = fields[9].Get<uint8>();
        identity.Variant = fields[10].Get<uint8>();
        identity.Bond = fields[11].Get<uint32>();
        identity.BondLevel = fields[12].Get<uint8>();
        identity.Origin = PetOrigin(fields[13].Get<uint8>());
    }

    LOG_INFO("dc.pets.stable", "Character {} (offline): pet {} (creature {}, level {}) {}, slot {} -> {}", owner,
        petNumber, pet.CreatureId, pet.Level, GetPetLogEventName(PetLogEvent::Released), slot, PET_LOG_NOWHERE);

    CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
    WriteRow(owner, PetLogEvent::Released, pet, identity, slot, PET_LOG_NOWHERE, trans);

    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_DC_PET_IDENTITY);
    stmt->SetData(0, petNumber);
    stmt->SetData(1, owner);
    trans->Append(stmt);
    CharacterDatabase.CommitTransaction(trans);
}

uint64 DarkChaos::GetPetEventCount(PetLogEvent event, bool bot)
{
    return eventCounts[bot][uint8(event)].load(std::memory_order_relaxed);
}

void DarkChaos::LogPetEvent(Player* player, PetLogEvent event, PetStable::PetInfo const& pet, uint8 fromSlot,
    uint8 toSlot, CharacterDatabaseTransaction trans /*= nullptr*/)
{
    bool const stored = HasStoredPets(player);
    eventCounts[!stored][uint8(event)].fetch_add(1, std::memory_order_relaxed);
    if (!stored)
        return;

    LOG_INFO("dc.pets.stable", "{} ({}): pet {} (creature {}, level {}) {}, slot {} -> {}", player->GetName(),
        player->GetGUID().ToString(), pet.PetNumber, pet.CreatureId, pet.Level, GetPetLogEventName(event), fromSlot,
        toSlot);

    PetIdentity const* known = GetPetIdentity(player, pet);
    WriteRow(player->GetGUID().GetCounter(), event, pet, known ? *known : PetIdentity{}, fromSlot, toSlot, trans);
}
