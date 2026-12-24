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
 * Darkheart Thicket (map 1466) script loader: the one entry the loader of the Broken Isles calls. Do not also list
 * the AddSC_* entries below in a loader, or every script gets a duplicate registration path.
 */

void AddSC_instance_darkheart_thicket_dc();
void AddSC_boss_archdruid_glaidalis_dc();
void AddSC_boss_oakheart_dc();
void AddSC_boss_dresaron_dc();
void AddSC_boss_shade_of_xavius_dc();
void AddSC_darkheart_thicket_dc();

void AddSC_dc_brokenisles_darkheart_thicket()
{
    AddSC_instance_darkheart_thicket_dc();
    AddSC_boss_archdruid_glaidalis_dc();
    AddSC_boss_oakheart_dc();
    AddSC_boss_dresaron_dc();
    AddSC_boss_shade_of_xavius_dc();
    AddSC_darkheart_thicket_dc();
}
