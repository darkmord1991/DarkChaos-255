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
 * Suramar City (map 1220): the disguise a player wears there from the quest Masquerade (42079) on.
 *
 * The world database does most of it: spell_area puts the aura on in every part of the city and takes it off outside,
 * its two forced reactions make the Duskwatch and the Legion neutral, and guards that see through it dispel it with
 * their own SmartAI. This file adds the look, takes the aura away in a fight with either of the two, and gives it back
 * when the fight is over.
 */

#include "DBCStructure.h"
#include "Player.h"
#include "PlayerScript.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"

enum SuramarDisguise
{
    MAP_BROKEN_ISLES      = 1220,

    SPELL_MASQUERADE      = 202477,

    // two citizens of the city: these looks are in the client because the citizens wear them
    DISPLAY_CITIZEN_MAN   = 70025,
    DISPLAY_CITIZEN_WOMAN = 70043,

    FACTION_ID_LEGION     = 73,
    FACTION_ID_NIGHTBORNE = 1913
};

// 202477 - Masquerade
class spell_suramar_masquerade_dc : public AuraScript
{
    PrepareAuraScript(spell_suramar_masquerade_dc);

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        target->SetDisplayId(target->getGender() == GENDER_FEMALE ? DISPLAY_CITIZEN_WOMAN : DISPLAY_CITIZEN_MAN);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_suramar_masquerade_dc::HandleApply, EFFECT_0, SPELL_AURA_TRANSFORM,
            AURA_EFFECT_HANDLE_SEND_FOR_CLIENT_MASK);
    }
};

class suramar_disguise_player_dc : public PlayerScript
{
public:
    suramar_disguise_player_dc() : PlayerScript("suramar_disguise_player_dc",
        { PLAYERHOOK_ON_PLAYER_ENTER_COMBAT, PLAYERHOOK_ON_PLAYER_LEAVE_COMBAT }) { }

    void OnPlayerEnterCombat(Player* player, Unit* enemy) override
    {
        if (!enemy || player->GetMapId() != MAP_BROKEN_ISLES || !player->HasAura(SPELL_MASQUERADE))
            return;

        FactionTemplateEntry const* faction = enemy->GetFactionTemplateEntry();
        if (faction && (faction->faction == FACTION_ID_NIGHTBORNE || faction->faction == FACTION_ID_LEGION))
            player->RemoveAurasDueToSpell(SPELL_MASQUERADE);
    }

    void OnPlayerLeaveCombat(Player* player) override
    {
        // spell_area knows where, and from which quest on
        if (player->GetMapId() == MAP_BROKEN_ISLES && player->IsAlive() && player->IsInWorld() &&
            !player->HasAura(SPELL_MASQUERADE))
            player->UpdateAreaDependentAuras(player->GetAreaId());
    }
};

void AddSC_suramar_disguise_dc()
{
    RegisterSpellScript(spell_suramar_masquerade_dc);
    new suramar_disguise_player_dc();
}
