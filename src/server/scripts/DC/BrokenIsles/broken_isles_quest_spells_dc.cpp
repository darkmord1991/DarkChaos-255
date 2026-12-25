/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU Affero General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Broken Isles (map 1220): spells of single quests that need more than the database can say.
 */

#include "Player.h"
#include "ScriptMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "WorldSession.h"

// 212754 - Eye of Kilrogg (quest 42375, Eye See You)
// The player steers a flying eye until the quest is done. A bot cannot steer it and would stand next to the quest giver
// for good. It walks to the three places instead: their credit also counts for a player who comes near.
class spell_eye_see_you_eye_of_kilrogg_dc : public SpellScript
{
    PrepareSpellScript(spell_eye_see_you_eye_of_kilrogg_dc);

    SpellCastResult CheckCaster()
    {
        Player* player = GetCaster()->ToPlayer();
        if (player && player->GetSession()->IsBot())
            return SPELL_FAILED_DONT_REPORT;

        return SPELL_CAST_OK;
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_eye_see_you_eye_of_kilrogg_dc::CheckCaster);
    }
};

void AddSC_broken_isles_quest_spells_dc()
{
    RegisterSpellScript(spell_eye_see_you_eye_of_kilrogg_dc);
}
