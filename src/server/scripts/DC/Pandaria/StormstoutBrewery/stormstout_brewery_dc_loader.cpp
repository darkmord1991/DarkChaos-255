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

// Stormstout Brewery (map 961), StormstoutBrewery/: the one entry AddDCPandariaScripts() calls. Do not also list the
// AddSC_* entries below in a loader, or every script gets a duplicate registration path.

void AddSC_instance_stormstout_brewery_dc();
void AddSC_boss_ook_ook_dc();
void AddSC_boss_hoptallus_dc();
void AddSC_boss_yanzhu_dc();
void AddSC_stormstout_brewery_dc();

void AddSC_dc_pandaria_stormstout_brewery()
{
    AddSC_instance_stormstout_brewery_dc();
    AddSC_boss_ook_ook_dc();
    AddSC_boss_hoptallus_dc();
    AddSC_boss_yanzhu_dc();
    AddSC_stormstout_brewery_dc();
}
