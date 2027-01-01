/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Zul'Aman 4.1 on map 826: this file is the only one that dc_script_loader.cpp calls

void AddSC_instance_zulaman_za826();
void AddSC_boss_akilzon_za826();
void AddSC_boss_nalorakk_za826();
void AddSC_boss_janalai_za826();
void AddSC_boss_halazzi_za826();
void AddSC_boss_hexlord_za826();
void AddSC_boss_daakara_za826();
void AddSC_zulaman_trash_za826();

void AddSC_zulaman_cata()
{
    AddSC_instance_zulaman_za826();
    AddSC_boss_akilzon_za826();
    AddSC_boss_nalorakk_za826();
    AddSC_boss_janalai_za826();
    AddSC_boss_halazzi_za826();
    AddSC_boss_hexlord_za826();
    AddSC_boss_daakara_za826();
    AddSC_zulaman_trash_za826();
}
