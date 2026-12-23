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
 * Heart of Fear (map 1009) script loader: the one entry AddDCPandariaScripts() calls. Do not also list the AddSC_*
 * entries below in a loader, or every script gets a duplicate registration path.
 */

void AddSC_instance_heart_of_fear_dc();
void AddSC_boss_zorlok_dc();
void AddSC_boss_tayak_dc();
void AddSC_boss_garalon_dc();
void AddSC_boss_meljarak_dc();
void AddSC_boss_unsok_dc();
void AddSC_boss_shekzeer_dc();
void AddSC_heart_of_fear_dc();

void AddSC_dc_pandaria_heart_of_fear()
{
    AddSC_instance_heart_of_fear_dc();
    AddSC_boss_zorlok_dc();
    AddSC_boss_tayak_dc();
    AddSC_boss_garalon_dc();
    AddSC_boss_meljarak_dc();
    AddSC_boss_unsok_dc();
    AddSC_boss_shekzeer_dc();
    AddSC_heart_of_fear_dc();
}
