/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "Config.h"
#include "DBCStores.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "Log.h"
#include "ObjectMgr.h"
#include "Pet.h"
#include "PetIdentity.h"
#include "PetLog.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "World.h"
#include <algorithm>
#include <limits>

// DarkChaos: the hunter's stable. One place for the stock window, the addon, bots and game masters.
//
// "Active" is the pet that is out, or the one that Call Pet would bring: dismissed, or current without being summoned.
// A move writes both pets in one transaction. If the pets do not end up where they should, because the server went
// down in between or two moves overtook each other in the database, PetStable::Fill gives each its own place at login.

namespace
{
    constexpr uint8 HUNTER_PET_LEVEL = 10;

    // Attack, Follow, Stay, four empty spells, and the three stances. A pet without a bar would get no command buttons.
    constexpr char const* NEW_PET_ACTION_BAR = "7 2 7 1 7 0 1 0 1 0 1 0 1 0 6 2 6 1 6 0 ";

    uint32 GetSlotLimit()
    {
        static uint32 const limit = sConfigMgr->GetOption<bool>("DC.Pets.Stable.Enable", true) ?
            MAX_PET_STABLES : STOCK_PET_STABLES;
        return limit;
    }

    // What holds for every move, whatever the pets are
    PetStableResult CheckOwner(Player const* player)
    {
        if (!player->IsClass(CLASS_HUNTER, CLASS_CONTEXT_PET))
            return PetStableResult::NotAHunter;

        // The pet that was put away comes back by itself, so it must stay the current one
        if (player->IsPetNeedBeTemporaryUnsummoned() || player->GetTemporaryUnsummonedPetNumber())
            return PetStableResult::PutAway;

        return PetStableResult::Ok;
    }

    // Whether the active pet can go into the stable. NoPet if there is none.
    PetStableResult CheckActivePet(Player const* player, PetStable const& stable)
    {
        PetStable::PetInfo const* active = stable.GetHunterPetOutsideStable();

        if (Pet* pet = player->GetPet())
        {
            // Eyes of the Beast: its end can dismiss the pet in the middle of the move
            if (!active || active->PetNumber != pet->GetCharmInfo()->GetPetNumber() || pet->IsCharmed())
                return PetStableResult::Failed;

            return pet->IsAlive() ? PetStableResult::Ok : PetStableResult::PetDead;
        }

        if (stable.CurrentPet && stable.CurrentPet->Type != HUNTER_PET)
            return PetStableResult::Failed;

        if (!active)
            return PetStableResult::NoPet;

        return active->Health ? PetStableResult::Ok : PetStableResult::PetDead;
    }

    void WriteSlot(Player const* player, uint32 petNumber, uint8 slot, CharacterDatabaseTransaction trans)
    {
        CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_CHAR_PET_SLOT_BY_ID);
        stmt->SetData(0, slot);
        stmt->SetData(1, player->GetGUID().GetCounter());
        stmt->SetData(2, petNumber);
        trans->Append(stmt);
    }

    // Writes the active pet into a stable slot. In memory it is in CurrentPet afterwards, the caller moves it on.
    // Returns the slot it comes from. Only after CheckActivePet said Ok.
    uint8 SendActivePetToSlot(Player* player, PetStable& stable, uint8 slot, CharacterDatabaseTransaction trans)
    {
        if (Pet* pet = player->GetPet())
        {
            player->RemovePet(pet, PetSaveMode(slot), false, trans);
            return PET_SAVE_AS_CURRENT;
        }

        uint8 from = PET_SAVE_AS_CURRENT;
        if (!stable.CurrentPet)
        {
            auto const dismissed = std::find_if(stable.UnslottedPets.begin(), stable.UnslottedPets.end(),
                [](PetStable::PetInfo const& pet) { return pet.Type == HUNTER_PET; });
            stable.CurrentPet = std::move(*dismissed);
            stable.UnslottedPets.erase(dismissed);
            from = PET_SAVE_NOT_IN_SLOT;
        }

        WriteSlot(player, stable.CurrentPet->PetNumber, slot, trans);
        return from;
    }
}

PetStableResult Player::StorePetInStable(uint32 slotCount /*= MAX_PET_STABLES*/)
{
    if (PetStableResult const result = CheckOwner(this); result != PetStableResult::Ok)
        return result;

    if (!m_petStable)
        return PetStableResult::NoPet;

    if (PetStableResult const result = CheckActivePet(this, *m_petStable); result != PetStableResult::Ok)
        return result;

    Optional<uint32> const index = m_petStable->FindFreeSlot(std::min(slotCount, GetSlotLimit()));
    if (!index)
        return PetStableResult::NoFreeSlot;

    uint8 const slot = uint8(PET_SAVE_FIRST_STABLE_SLOT + *index);
    CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
    uint8 const from = SendActivePetToSlot(this, *m_petStable, slot, trans);
    std::swap(m_petStable->StabledPets[*index], m_petStable->CurrentPet);

    uint32 const petNumber = m_petStable->StabledPets[*index]->PetNumber;
    DarkChaos::LogPetEvent(this, DarkChaos::PetLogEvent::Stored, *m_petStable->StabledPets[*index], from, slot, trans);
    CharacterDatabase.CommitTransaction(trans);
    sScriptMgr->OnPetStored(this, petNumber);
    return PetStableResult::Ok;
}

PetStableResult Player::TakePetFromStable(uint32 petNumber, bool calledAsFavourite /*= false*/)
{
    if (PetStableResult const result = CheckOwner(this); result != PetStableResult::Ok)
        return result;

    // A hunter who starts again (prestige) keeps the pets and waits for them
    if (GetLevel() < HUNTER_PET_LEVEL)
        return PetStableResult::TooLow;

    Optional<uint32> const index = m_petStable ? m_petStable->FindStabledPet(petNumber) : Optional<uint32>();
    if (!index)
        return PetStableResult::NotFound;

    Optional<PetStable::PetInfo>& place = m_petStable->StabledPets[*index];
    CreatureTemplate const* creatureInfo = sObjectMgr->GetCreatureTemplate(place->CreatureId);
    if (!creatureInfo || !creatureInfo->IsTameable(CanTameExoticPets()))
        return creatureInfo && creatureInfo->IsTameable(true) ? PetStableResult::Exotic : PetStableResult::Failed;

    if (GameTime::GetGameTime().count() < int64(place->LastSaveTime) + PET_SAVE_SETTLE_SECONDS)
        return PetStableResult::Busy;

    // The two pets change places
    PetStableResult const active = CheckActivePet(this, *m_petStable);
    if (active != PetStableResult::Ok && active != PetStableResult::NoPet)
        return active;

    uint8 const slot = uint8(PET_SAVE_FIRST_STABLE_SLOT + *index);
    CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
    uint8 const oldPetFrom = active == PetStableResult::Ok ?
        SendActivePetToSlot(this, *m_petStable, slot, trans) : DarkChaos::PET_LOG_NOWHERE;

    // Swaps the two in memory if it works, and changes nothing if it does not
    Pet* pet = new Pet(this, HUNTER_PET);
    if (!pet->LoadPetFromDB(this, 0, petNumber, false))
    {
        delete pet;

        // The wanted pet stays where it is, so the other one has no stable slot: it is dismissed
        if (m_petStable->CurrentPet)
        {
            WriteSlot(this, m_petStable->CurrentPet->PetNumber, PET_SAVE_NOT_IN_SLOT, trans);
            m_petStable->UnslottedPets.insert(m_petStable->UnslottedPets.begin(), std::move(*m_petStable->CurrentPet));
            m_petStable->CurrentPet.reset();
        }

        CharacterDatabase.CommitTransaction(trans);
        LOG_WARN("dc.pets.stable", "{} ({}): pet {} stays in slot {}, it could not be summoned", GetName(),
            GetGUID().ToString(), petNumber, slot);
        return PetStableResult::Failed;
    }

    WriteSlot(this, petNumber, PET_SAVE_AS_CURRENT, trans);

    if (place)
        DarkChaos::LogPetEvent(this, DarkChaos::PetLogEvent::Stored, *place, oldPetFrom, slot, trans);
    DarkChaos::LogPetEvent(this,
        calledAsFavourite ? DarkChaos::PetLogEvent::Called : DarkChaos::PetLogEvent::TakenOut,
        *m_petStable->CurrentPet, slot, PET_SAVE_AS_CURRENT, trans);
    uint32 const storedPet = place ? place->PetNumber : 0;
    CharacterDatabase.CommitTransaction(trans);
    if (storedPet)
        sScriptMgr->OnPetStored(this, storedPet);
    return PetStableResult::Ok;
}

uint32 Player::AddPetToStable(PetStable::PetInfo pet)
{
    CreatureTemplate const* creatureInfo = sObjectMgr->GetCreatureTemplate(pet.CreatureId);
    CreatureFamilyEntry const* family = creatureInfo ? sCreatureFamilyStore.LookupEntry(creatureInfo->family) : nullptr;
    if (!family || !creatureInfo->IsTameable(true) || !IsClass(CLASS_HUNTER, CLASS_CONTEXT_PET))
        return 0;

    PetStable& stable = GetOrInitPetStable();
    Optional<uint32> const index = stable.FindFreeSlot(GetSlotLimit());
    if (!index)
        return 0;

    pet.PetNumber = sObjectMgr->GeneratePetNumber();
    pet.Type = HUNTER_PET;
    if (!pet.DisplayId)
        pet.DisplayId = ObjectMgr::ChooseDisplayId(creatureInfo)->CreatureDisplayID;
    if (pet.Name.empty())
        pet.Name = family->Name[sWorld->GetDefaultDbcLocale()];
    pet.Level = std::clamp<uint8>(pet.Level, 1, GetLevel());
    pet.Health = std::numeric_limits<int32>::max();             // full: the load lowers it to the maximum
    pet.Happiness = HAPPINESS_LEVEL_SIZE * 3 + 1000;
    pet.ReactState = REACT_DEFENSIVE;
    pet.ActionBar = NEW_PET_ACTION_BAR;
    pet.LastSaveTime = uint32(GameTime::GetGameTime().count());

    uint8 const slot = uint8(PET_SAVE_FIRST_STABLE_SLOT + *index);
    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_REP_CHAR_PET);
    stmt->SetData(0, pet.PetNumber);
    stmt->SetData(1, pet.CreatureId);
    stmt->SetData(2, GetGUID().GetCounter());
    stmt->SetData(3, pet.DisplayId);
    stmt->SetData(4, pet.CreatedBySpellId);
    stmt->SetData(5, uint8(pet.Type));
    stmt->SetData(6, pet.Level);
    stmt->SetData(7, pet.Experience);
    stmt->SetData(8, uint8(pet.ReactState));
    stmt->SetData(9, pet.Name);
    stmt->SetData(10, uint8(pet.WasRenamed));
    stmt->SetData(11, slot);
    stmt->SetData(12, pet.Health);
    stmt->SetData(13, pet.Mana);
    stmt->SetData(14, pet.Happiness);
    stmt->SetData(15, pet.LastSaveTime);
    stmt->SetData(16, pet.ActionBar);
    CharacterDatabase.Execute(stmt);

    uint32 const petNumber = pet.PetNumber;
    stable.StabledPets[*index] = std::move(pet);
    return petNumber;
}

bool Player::DeletePet(uint32 petNumber)
{
    PetStable::PetInfo const* info = m_petStable ? m_petStable->FindPet(petNumber) : nullptr;
    if (!info)
        return false;

    if (Pet* pet = GetPet(); pet && pet->GetCharmInfo()->GetPetNumber() == petNumber)
    {
        RemovePet(pet, PET_SAVE_AS_DELETED);
        return true;
    }

    uint8 from = PET_SAVE_NOT_IN_SLOT;
    if (Optional<uint32> const index = m_petStable->FindStabledPet(petNumber))
        from = uint8(PET_SAVE_FIRST_STABLE_SLOT + *index);
    else if (m_petStable->CurrentPet && info == &*m_petStable->CurrentPet)
        from = PET_SAVE_AS_CURRENT;

    if (m_temporaryUnsummonedPetNumber == petNumber)
        m_temporaryUnsummonedPetNumber = 0;

    CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
    DarkChaos::LogReleasedPet(this, *info, from, trans);
    Pet::DeleteFromDB(petNumber, trans);
    CharacterDatabase.CommitTransaction(trans);

    m_petStable->ErasePet(petNumber);
    return true;
}
