/*
 * This file is part of the AzerothCore Project. See AUTHORS file for
 * Copyright information.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
 * for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Uldum (map 752) quest-item spell scripts.
 *
 * The Uldum quest-item spells are Cata 4.3.4 rows appended to our Spell.dbc. Most of them work from data alone,
 * with conditions and SmartAI on the creatures they hit (Custom/Custom feature SQLs/worlddb/Uldum/
 * 25_quest_item_spells.sql). This file holds the one that needs code:
 *
 *   spell_uldum_orb_of_the_stars   89314 Orb of the Stars (item 62054, quest 27669 Do the Honors). Used at the
 *                                  mechanism in the Chamber of the Stars, it puts a one-second aura on the player.
 *                                  When that aura runs out, the player casts 89317 Uldum - Siphon Stars, whose hit
 *                                  on the Chamber of Stars Kill Credit (46283) runs its SmartAI list 4628300
 *                                  (quest credit, then back up to Harrison Jones).
 */

#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "Unit.h"

namespace Uldum
{
enum OrbOfTheStars
{
    SPELL_SIPHON_STARS = 89317
};

// 89314 - Orb of the Stars
class spell_uldum_orb_of_the_stars : public AuraScript
{
    PrepareAuraScript(spell_uldum_orb_of_the_stars);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SIPHON_STARS });
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        // Only a full channel powers the mechanism; a cancelled or interrupted orb does nothing.
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Unit* target = GetTarget();
        target->CastSpell(target, SPELL_SIPHON_STARS, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_uldum_orb_of_the_stars::AfterRemove, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
    }
};
}

void AddSC_dc_uldum_quest_items()
{
    using namespace Uldum;
    RegisterSpellScript(spell_uldum_orb_of_the_stars);
}
