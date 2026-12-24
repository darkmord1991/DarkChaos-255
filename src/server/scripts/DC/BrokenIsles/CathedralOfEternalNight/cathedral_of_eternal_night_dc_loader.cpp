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
 * Cathedral of Eternal Night (map 1677) script loader: the one entry of the Broken Isles loader. Do not also list the
 * AddSC_* entries below in a loader, or every script gets a duplicate registration path.
 */

void AddSC_instance_cathedral_of_eternal_night_dc();
void AddSC_boss_agronox_dc();
void AddSC_boss_thrashbite_the_scornful_dc();
void AddSC_boss_domatrax_dc();
void AddSC_boss_mephistroth_dc();
void AddSC_cathedral_of_eternal_night_dc();

void AddSC_dc_brokenisles_cathedral_of_eternal_night()
{
    AddSC_instance_cathedral_of_eternal_night_dc();
    AddSC_boss_agronox_dc();
    AddSC_boss_thrashbite_the_scornful_dc();
    AddSC_boss_domatrax_dc();
    AddSC_boss_mephistroth_dc();
    AddSC_cathedral_of_eternal_night_dc();
}
