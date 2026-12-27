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

#ifndef SCRIPT_OBJECT_PET_SCRIPT_H_
#define SCRIPT_OBJECT_PET_SCRIPT_H_

#include "ScriptObject.h"
#include <vector>

enum PetHook
{
    PETHOOK_ON_INIT_STATS_FOR_LEVEL,
    PETHOOK_ON_CALCULATE_MAX_TALENT_POINTS_FOR_LEVEL,
    PETHOOK_CAN_UNLEARN_SPELL_SET,
    PETHOOK_CAN_UNLEARN_SPELL_DEFAULT,
    PETHOOK_CAN_RESET_TALENTS,
    PETHOOK_ON_PET_ADD_TO_WORLD,
    PETHOOK_ON_PET_CREATED,
    PETHOOK_ON_PET_LOADED,
    PETHOOK_CAN_FEED_PET,
    PETHOOK_ON_PET_FED,
    PETHOOK_ON_PET_STORED,
    PETHOOK_END
};

class PetScript : public ScriptObject
{
protected:
    PetScript(char const* name, std::vector<uint16> enabledHooks = std::vector<uint16>());

public:
    [[nodiscard]] bool IsDatabaseBound() const override { return false; }

    virtual void OnInitStatsForLevel(Guardian* /*guardian*/, uint8 /*petlevel*/) { }

    virtual void OnCalculateMaxTalentPointsForLevel(Pet* /*pet*/, uint8 /*level*/, uint8& /*points*/) { }

    [[nodiscard]] virtual bool CanUnlearnSpellSet(Pet* /*pet*/, uint32 /*level*/, uint32 /*spell*/) { return true; }

    [[nodiscard]] virtual bool CanUnlearnSpellDefault(Pet* /*pet*/, SpellInfo const* /*spellInfo*/) { return true; }

    [[nodiscard]] virtual bool CanResetTalents(Pet* /*pet*/) { return true; }

    /**
     * @brief This hook called after add pet in world
     *
     * @param pet Contains information about the Pet
     */
    virtual void OnPetAddToWorld(Pet* /*pet*/) { }

    /**
     * @brief DarkChaos: called once for a new permanent pet, after it got its first spells and before it is saved
     *
     * @param player Contains information about the owner
     * @param pet Contains information about the Pet
     * @param source The tamed creature, nullptr for a pet that was summoned or given
     */
    virtual void OnPetCreated(Player* /*player*/, Pet* /*pet*/, Creature* /*source*/) { }

    /**
     * @brief DarkChaos: called when a stored pet has its spells, talents and auras back, before its saved health is set
     *
     * @param pet Contains information about the Pet
     */
    virtual void OnPetLoaded(Pet* /*pet*/) { }

    /**
     * @brief DarkChaos: called for Feed Pet on a pet with full health
     *
     * @return True if the pet can eat all the same
     */
    [[nodiscard]] virtual bool CanFeedPet(Player* /*player*/, Pet* /*pet*/, ItemTemplate const* /*food*/)
    {
        return false;
    }

    /**
     * @brief DarkChaos: called when a pet has eaten
     *
     * @param player Contains information about the owner
     * @param pet Contains information about the Pet
     * @param food The item it ate
     */
    virtual void OnPetFed(Player* /*player*/, Pet* /*pet*/, ItemTemplate const* /*food*/) { }

    /**
     * @brief DarkChaos: called when a player has put a pet into the stable, also in exchange for another one
     *
     * @param player Contains information about the owner
     * @param petNumber The pet, which is no longer in the world
     */
    virtual void OnPetStored(Player* /*player*/, uint32 /*petNumber*/) { }
};

#endif
