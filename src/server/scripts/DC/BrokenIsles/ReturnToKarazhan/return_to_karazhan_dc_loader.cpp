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
 * Return to Karazhan (map 1651) script loader: the one entry the loader of the Broken Isles calls. Do not also list the
 * AddSC_* entries below in a loader, or every script gets a duplicate registration path.
 */

void AddSC_instance_return_to_karazhan_dc();
void AddSC_return_to_karazhan_dc();
void AddSC_boss_opera_hall_rtk_dc();
void AddSC_boss_maiden_of_virtue_rtk_dc();
void AddSC_boss_attumen_the_huntsman_rtk_dc();
void AddSC_boss_moroes_rtk_dc();
void AddSC_boss_the_curator_rtk_dc();
void AddSC_boss_shade_of_medivh_rtk_dc();
void AddSC_boss_mana_devourer_rtk_dc();
void AddSC_karazhan_chess_rtk_dc();
void AddSC_boss_vizaduum_the_watcher_rtk_dc();
void AddSC_boss_nightbane_rtk_dc();

void AddSC_dc_brokenisles_return_to_karazhan()
{
    AddSC_instance_return_to_karazhan_dc();
    AddSC_return_to_karazhan_dc();
    AddSC_boss_opera_hall_rtk_dc();
    AddSC_boss_maiden_of_virtue_rtk_dc();
    AddSC_boss_attumen_the_huntsman_rtk_dc();
    AddSC_boss_moroes_rtk_dc();
    AddSC_boss_the_curator_rtk_dc();
    AddSC_boss_shade_of_medivh_rtk_dc();
    AddSC_boss_mana_devourer_rtk_dc();
    AddSC_karazhan_chess_rtk_dc();
    AddSC_boss_vizaduum_the_watcher_rtk_dc();
    AddSC_boss_nightbane_rtk_dc();
}
