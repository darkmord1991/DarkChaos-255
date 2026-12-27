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

// Wrapper loader for Gilneas City (map 815). Registered once from dc_script_loader.cpp: do not
// list the AddSC_* entries there as well, or every script is registered twice.

void AddSC_instance_gilneas_city_dc();
void AddSC_boss_harlows_dc();
void AddSC_boss_genn_greymane_dc();

void AddDCGilneasCityScripts()
{
    AddSC_instance_gilneas_city_dc();
    AddSC_boss_harlows_dc();
    AddSC_boss_genn_greymane_dc();
}
