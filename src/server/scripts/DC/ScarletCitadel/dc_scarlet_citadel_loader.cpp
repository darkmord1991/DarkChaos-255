/*
 * This file is part of the AzerothCore Project. See AUTHORS file for
 * Copyright information.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
 * for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Loader of the Scarlet Citadel (map 816). dc_script_loader.cpp calls AddDCScarletCitadelScripts() and none of the
// functions below. The instance comes first: the boss scripts look it up by name.

void AddSC_instance_scarlet_citadel_dc();
void AddSC_boss_scarlet_citadel_dc();
void AddSC_npc_scarlet_citadel_dc_portal();

void AddDCScarletCitadelScripts()
{
    AddSC_instance_scarlet_citadel_dc();
    AddSC_boss_scarlet_citadel_dc();
    AddSC_npc_scarlet_citadel_dc_portal();
}
