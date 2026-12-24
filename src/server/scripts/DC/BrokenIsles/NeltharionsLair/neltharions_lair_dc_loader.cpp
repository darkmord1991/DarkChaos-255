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
 * Neltharion's Lair (map 1458) script loader: the one entry the loader of the Broken Isles calls. Do not also list the
 * AddSC_* entries below in a loader, or every script gets a duplicate registration path.
 */

void AddSC_instance_neltharions_lair_dc();
void AddSC_neltharions_lair_dc();
void AddSC_boss_rokmora_dc();
void AddSC_boss_ularogg_cragshaper_dc();
void AddSC_boss_naraxas_dc();
void AddSC_boss_dargrul_the_underking_dc();

void AddSC_dc_broken_isles_neltharions_lair()
{
    AddSC_instance_neltharions_lair_dc();
    AddSC_neltharions_lair_dc();
    AddSC_boss_rokmora_dc();
    AddSC_boss_ularogg_cragshaper_dc();
    AddSC_boss_naraxas_dc();
    AddSC_boss_dargrul_the_underking_dc();
}
