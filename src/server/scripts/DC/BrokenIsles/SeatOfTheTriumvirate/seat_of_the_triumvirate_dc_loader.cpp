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
 * Seat of the Triumvirate (map 1753) script loader: the one entry of the Broken Isles loader. Do not also list the
 * AddSC_* entries below in a loader, or every script gets a duplicate registration path.
 */

void AddSC_instance_seat_of_the_triumvirate_dc();
void AddSC_boss_zuraal_the_ascended_dc();
void AddSC_boss_saprish_dc();
void AddSC_boss_viceroy_nezhar_dc();
void AddSC_boss_lura_dc();
void AddSC_seat_of_the_triumvirate_dc();

void AddSC_dc_brokenisles_seat_of_the_triumvirate()
{
    AddSC_instance_seat_of_the_triumvirate_dc();
    AddSC_boss_zuraal_the_ascended_dc();
    AddSC_boss_saprish_dc();
    AddSC_boss_viceroy_nezhar_dc();
    AddSC_boss_lura_dc();
    AddSC_seat_of_the_triumvirate_dc();
}
