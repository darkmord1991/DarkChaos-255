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

#include "PetDefines.h"
#include <algorithm>

// DarkChaos: the places of a character's pets. No database and no world in here, so it can be tested alone.

PetStable::PetInfo const* PetStable::GetHunterPetOutsideStable() const
{
    if (CurrentPet && CurrentPet->Type == HUNTER_PET)
        return &CurrentPet.value();

    return GetUnslottedHunterPet();
}

Optional<uint32> PetStable::FindFreeSlot(uint32 slotCount) const
{
    uint32 const count = std::min<uint32>(slotCount, StabledPets.size());
    for (uint32 index = 0; index < count; ++index)
        if (!StabledPets[index])
            return index;

    return {};
}

Optional<uint32> PetStable::FindStabledPet(uint32 petNumber) const
{
    for (uint32 index = 0; index < StabledPets.size(); ++index)
        if (StabledPets[index] && StabledPets[index]->PetNumber == petNumber)
            return index;

    return {};
}

uint32 PetStable::GetStabledPetCount() const
{
    return std::count_if(StabledPets.begin(), StabledPets.end(),
        [](Optional<PetInfo> const& pet) { return pet.has_value(); });
}

PetStable::PetInfo const* PetStable::FindPet(uint32 petNumber) const
{
    if (CurrentPet && CurrentPet->PetNumber == petNumber)
        return &CurrentPet.value();

    if (Optional<uint32> const index = FindStabledPet(petNumber))
        return &StabledPets[*index].value();

    for (PetInfo const& pet : UnslottedPets)
        if (pet.PetNumber == petNumber)
            return &pet;

    return nullptr;
}

bool PetStable::ErasePet(uint32 petNumber)
{
    if (CurrentPet && CurrentPet->PetNumber == petNumber)
    {
        CurrentPet.reset();
        return true;
    }

    if (Optional<uint32> const index = FindStabledPet(petNumber))
    {
        StabledPets[*index].reset();
        return true;
    }

    return std::erase_if(UnslottedPets,
        [petNumber](PetInfo const& pet) { return pet.PetNumber == petNumber; }) != 0;
}

std::vector<PetStable::MovedPet> PetStable::Fill(std::vector<LoadedPet>&& pets)
{
    std::vector<LoadedPet> homeless;

    for (LoadedPet& pet : pets)
    {
        if (pet.Slot == PET_SAVE_AS_CURRENT)
        {
            // Two current pets: the one saved last is the one the player had out
            if (CurrentPet && CurrentPet->LastSaveTime >= pet.Info.LastSaveTime)
            {
                homeless.push_back(std::move(pet));
                continue;
            }

            if (CurrentPet)
                homeless.push_back({ PET_SAVE_AS_CURRENT, std::move(*CurrentPet) });

            CurrentPet = std::move(pet.Info);
        }
        else if (pet.Slot >= PET_SAVE_FIRST_STABLE_SLOT && pet.Slot <= PET_SAVE_LAST_STABLE_SLOT &&
            !StabledPets[pet.Slot - PET_SAVE_FIRST_STABLE_SLOT])
            StabledPets[pet.Slot - PET_SAVE_FIRST_STABLE_SLOT] = std::move(pet.Info);
        else
            homeless.push_back(std::move(pet));
    }

    // Without a current pet, the hunter pet dismissed last stays the one that Call Pet brings back
    LoadedPet const* dismissed = nullptr;
    if (!CurrentPet)
        for (LoadedPet const& pet : homeless)
            if (pet.Info.Type == HUNTER_PET && pet.Slot > PET_SAVE_LAST_STABLE_SLOT &&
                (!dismissed || pet.Info.LastSaveTime > dismissed->Info.LastSaveTime))
                dismissed = &pet;

    std::vector<MovedPet> moved;
    for (LoadedPet& pet : homeless)
    {
        uint32 const petNumber = pet.Info.PetNumber;
        if (pet.Info.Type == HUNTER_PET && &pet != dismissed)
        {
            if (Optional<uint32> const index = FindFreeSlot(MAX_PET_STABLES))
            {
                StabledPets[*index] = std::move(pet.Info);
                moved.push_back({ petNumber, pet.Slot, uint8(PET_SAVE_FIRST_STABLE_SLOT + *index) });
                continue;
            }
        }

        // Call Pet takes the first one
        if (&pet == dismissed)
            UnslottedPets.insert(UnslottedPets.begin(), std::move(pet.Info));
        else
            UnslottedPets.push_back(std::move(pet.Info));

        if (pet.Slot != PET_SAVE_NOT_IN_SLOT)
            moved.push_back({ petNumber, pet.Slot, PET_SAVE_NOT_IN_SLOT });
    }

    return moved;
}
