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
 * Gate of the Setting Sun (map 962) script loader: the one entry AddDCPandariaScripts() calls. Do not also list the
 * AddSC_* entries below in a loader, or every script gets a duplicate registration path.
 */

void AddSC_instance_gate_of_the_setting_sun_dc();
void AddSC_boss_saboteur_kiptilak_dc();
void AddSC_boss_striker_gadok_dc();
void AddSC_boss_commander_rimok_dc();
void AddSC_boss_raigonn_dc();
void AddSC_gate_of_the_setting_sun_dc();

void AddSC_dc_pandaria_gate_of_the_setting_sun()
{
    AddSC_instance_gate_of_the_setting_sun_dc();
    AddSC_boss_saboteur_kiptilak_dc();
    AddSC_boss_striker_gadok_dc();
    AddSC_boss_commander_rimok_dc();
    AddSC_boss_raigonn_dc();
    AddSC_gate_of_the_setting_sun_dc();
}
