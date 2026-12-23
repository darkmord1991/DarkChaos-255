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
 * Mogu'shan Vaults (map 1008) script loader: the one entry AddDCPandariaScripts() calls. Do not also list the AddSC_*
 * entries below in a loader, or every script gets a duplicate registration path.
 */

void AddSC_instance_mogushan_vaults_dc();
void AddSC_boss_stone_guard_dc();
void AddSC_boss_feng_dc();
void AddSC_boss_garajal_dc();
void AddSC_boss_spirit_kings_dc();
void AddSC_boss_elegon_dc();
void AddSC_boss_will_of_emperor_dc();
void AddSC_mogushan_vaults_dc();

void AddSC_dc_pandaria_mogushan_vaults()
{
    AddSC_instance_mogushan_vaults_dc();
    AddSC_boss_stone_guard_dc();
    AddSC_boss_feng_dc();
    AddSC_boss_garajal_dc();
    AddSC_boss_spirit_kings_dc();
    AddSC_boss_elegon_dc();
    AddSC_boss_will_of_emperor_dc();
    AddSC_mogushan_vaults_dc();
}
