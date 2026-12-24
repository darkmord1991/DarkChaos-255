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
 * The Nighthold (map 1530) script loader: the one entry the loader of the Broken Isles calls. Do not also list the
 * AddSC_* entries below in a loader, or every script gets a duplicate registration path.
 */

void AddSC_dc_instance_the_nighthold();
void AddSC_dc_the_nighthold();
void AddSC_dc_trash_the_nighthold();
void AddSC_dc_boss_skorpyron();
void AddSC_dc_boss_chronomatic_anomaly();
void AddSC_dc_boss_trilliax();
void AddSC_dc_boss_spellblade_aluriel();
void AddSC_dc_boss_star_augur_etraeus();
void AddSC_dc_boss_high_botanist_telarn();
void AddSC_dc_boss_krosus();
void AddSC_dc_boss_tichondrius();
void AddSC_dc_boss_elisande();
void AddSC_dc_boss_guldan();

void AddSC_dc_broken_isles_the_nighthold()
{
    AddSC_dc_instance_the_nighthold();
    AddSC_dc_the_nighthold();
    AddSC_dc_trash_the_nighthold();
    AddSC_dc_boss_skorpyron();
    AddSC_dc_boss_chronomatic_anomaly();
    AddSC_dc_boss_trilliax();
    AddSC_dc_boss_spellblade_aluriel();
    AddSC_dc_boss_star_augur_etraeus();
    AddSC_dc_boss_high_botanist_telarn();
    AddSC_dc_boss_krosus();
    AddSC_dc_boss_tichondrius();
    AddSC_dc_boss_elisande();
    AddSC_dc_boss_guldan();
}
