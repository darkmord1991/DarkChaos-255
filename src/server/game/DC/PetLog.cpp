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

    // The whole pet, as far as it can be given back after a release
    PetIdentity const* known = GetPetIdentity(player, pet);
    PetIdentity const identity = known ? *known : PetIdentity{};

    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_DC_PET_LOG);
    stmt->SetData(0, player->GetGUID().GetCounter());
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
