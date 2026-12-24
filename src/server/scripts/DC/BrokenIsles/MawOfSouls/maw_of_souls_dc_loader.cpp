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
// Maw of Souls (map 1492): the one entry of this folder for the loader of the DC scripts.

void AddSC_instance_maw_of_souls_dc();
void AddSC_boss_ymiron_the_fallen_king_dc();
void AddSC_boss_harbaron_dc();
void AddSC_maw_of_souls_skjal_dc();
void AddSC_boss_helya_mos_dc();

void AddSC_dc_broken_isles_maw_of_souls()
{
    AddSC_instance_maw_of_souls_dc();
    AddSC_boss_ymiron_the_fallen_king_dc();
    AddSC_boss_harbaron_dc();
    AddSC_maw_of_souls_skjal_dc();
    AddSC_boss_helya_mos_dc();
}
