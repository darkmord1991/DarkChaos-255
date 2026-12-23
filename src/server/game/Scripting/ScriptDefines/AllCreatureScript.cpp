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

#include "AllCreatureScript.h"
#include "ScriptMgr.h"
#include "ScriptMgrMacros.h"

void ScriptMgr::OnCreatureAddWorld(Creature* creature)
{
    ASSERT(creature);

    CALL_ENABLED_HOOKS(AllCreatureScript, ALLCREATUREHOOK_ON_CREATURE_ADD_WORLD, script->OnCreatureAddWorld(creature));
}

void ScriptMgr::OnCreatureRemoveWorld(Creature* creature)
{
    ASSERT(creature);

    CALL_ENABLED_HOOKS(AllCreatureScript, ALLCREATUREHOOK_ON_CREATURE_REMOVE_WORLD,
        script->OnCreatureRemoveWorld(creature));
}

void ScriptMgr::OnCreatureSaveToDB(Creature* creature)
{
    ASSERT(creature);

    CALL_ENABLED_HOOKS(AllCreatureScript, ALLCREATUREHOOK_ON_CREATURE_SAVE_TO_DB, script->OnCreatureSaveToDB(creature));
}

void ScriptMgr::OnBeforeCreatureSelectLevel(CreatureTemplate const* cinfo, Creature* creature, uint8& level)
{
    CALL_ENABLED_HOOKS(AllCreatureScript, ALLCREATUREHOOK_ON_BEFORE_CREATURE_SELECT_LEVEL,
        script->OnBeforeCreatureSelectLevel(cinfo, creature, level));
}

void ScriptMgr::OnCreatureSelectLevel(CreatureTemplate const* cinfo, Creature* creature)
{
    CALL_ENABLED_HOOKS(AllCreatureScript, ALLCREATUREHOOK_ON_CREATURE_SELECT_LEVEL,
        script->OnCreatureSelectLevel(cinfo, creature));
}

//bool ScriptMgr::CanCreatureSendListInventory(Player* player, Creature* creature, uint32 vendorEntry)
//{
//    auto ret = IsValidBoolScript<AllCreatureScript>([&](AllCreatureScript* script)
//    {
//        return !script->CanCreatureSendListInventory(player, creature, vendorEntry);
//    });
//
//    if (ret && *ret)
//        return false;
//
//    return true;
//}

AllCreatureScript::AllCreatureScript(char const* name, std::vector<uint16> enabledHooks)
    : ScriptObject(name, ALLCREATUREHOOK_END)
{
    // If empty - enable all available hooks.
    if (enabledHooks.empty())
        for (uint16 i = 0; i < ALLCREATUREHOOK_END; ++i)
            enabledHooks.emplace_back(i);

    ScriptRegistry<AllCreatureScript>::AddScript(this, std::move(enabledHooks));
}

template class AC_GAME_API ScriptRegistry<AllCreatureScript>;
