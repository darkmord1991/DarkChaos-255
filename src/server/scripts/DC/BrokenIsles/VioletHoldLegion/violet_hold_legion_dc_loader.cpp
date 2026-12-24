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
 * Assault on Violet Hold (map 1544) script loader: the one entry the loader of the Broken Isles calls. Do not also list
 * the AddSC_* entries below in a loader, or every script gets a duplicate registration path.
 */

void AddSC_instance_violet_hold_legion_dc();
void AddSC_violet_hold_legion_dc();
void AddSC_boss_shivermaw_dc();
void AddSC_boss_mindflayer_kaahrj_dc();
void AddSC_boss_millificent_manastorm_dc();
void AddSC_boss_festerface_dc();
void AddSC_boss_saelorn_dc();
void AddSC_boss_anubesset_dc();
void AddSC_boss_blood_princess_thalena_dc();
void AddSC_boss_fel_lord_betrug_dc();

void AddSC_dc_broken_isles_violet_hold_legion()
{
    AddSC_instance_violet_hold_legion_dc();
    AddSC_violet_hold_legion_dc();
    AddSC_boss_shivermaw_dc();
    AddSC_boss_mindflayer_kaahrj_dc();
    AddSC_boss_millificent_manastorm_dc();
    AddSC_boss_festerface_dc();
    AddSC_boss_saelorn_dc();
    AddSC_boss_anubesset_dc();
    AddSC_boss_blood_princess_thalena_dc();
    AddSC_boss_fel_lord_betrug_dc();
}
