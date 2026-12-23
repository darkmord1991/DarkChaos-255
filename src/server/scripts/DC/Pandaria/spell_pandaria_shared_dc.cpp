/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Pandaria spell scripts that every zone and dungeon shares.
 * The rows in `spell_script_names` come from gen_pandaria_spells.py (05_spell_dbc.sql).
 */

#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "Unit.h"

// MoP's effect 165 (damage in percent of the target's maximum health) does not exist in 3.3.5. The spell generator writes
// it as SCHOOL_DAMAGE with the percent as its points and this number as its misc value.
int32 const HEALTH_PCT_DAMAGE_MARK = 165;

class spell_dc_pandaria_health_pct_damage : public SpellScript
{
    PrepareSpellScript(spell_dc_pandaria_health_pct_damage);

    void HandleLaunch(SpellEffIndex effIndex)
    {
        SpellEffectInfo const& effect = GetSpellInfo()->Effects[effIndex];
        if (effect.MiscValue != HEALTH_PCT_DAMAGE_MARK)
            return;

        // The points of the row, without the caster: no level or damage bonus may change the percent.
        if (Unit* target = GetHitUnit())
            SetEffectValue(target->CountPctFromMaxHealth(effect.CalcValue()));
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_dc_pandaria_health_pct_damage::HandleLaunch, EFFECT_ALL,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

void AddSC_dc_pandaria_shared_spells()
{
    RegisterSpellScript(spell_dc_pandaria_health_pct_damage);
}
