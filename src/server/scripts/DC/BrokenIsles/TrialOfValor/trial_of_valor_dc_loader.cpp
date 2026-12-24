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

// Trial of Valor (map 1648): the one entry of this folder for the script loader of the Broken Isles.

void AddSC_instance_trial_of_valor_dc();
void AddSC_boss_odyn_tov_dc();
void AddSC_boss_guarm_tov_dc();
void AddSC_boss_helya_tov_dc();

void AddSC_dc_broken_isles_trial_of_valor()
{
    AddSC_instance_trial_of_valor_dc();
    AddSC_boss_odyn_tov_dc();
    AddSC_boss_guarm_tov_dc();
    AddSC_boss_helya_tov_dc();
}
