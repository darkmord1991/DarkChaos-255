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
 * The daily hubs of Pandaria (map 870, level 230) script loader: the one entry AddDCPandariaScripts() calls. Do not
 * also list the AddSC_* entries below in a loader, or every script gets a duplicate registration path.
 */

void AddSC_dc_pandaria_order_of_the_cloud_serpent();
void AddSC_dc_pandaria_the_anglers();
void AddSC_dc_pandaria_the_tillers();

void AddSC_dc_pandaria_daily_hubs()
{
    AddSC_dc_pandaria_order_of_the_cloud_serpent();
    AddSC_dc_pandaria_the_anglers();
    AddSC_dc_pandaria_the_tillers();
}
