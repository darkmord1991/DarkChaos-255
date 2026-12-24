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

// The Emerald Nightmare. Called by AddDCBrokenIslesScripts (BrokenIsles/broken_isles_loader.cpp).

// This is where scripts' loading functions should be declared:
void AddSC_dc_instance_the_emerald_nightmare();
void AddSC_dc_emerald_nightmare();
void AddSC_dc_boss_nythendra();
void AddSC_dc_boss_elerethe_renferal();
void AddSC_dc_boss_ilgynoth();
void AddSC_dc_boss_ursoc();
void AddSC_dc_boss_dragons_of_nightmare();
void AddSC_dc_boss_cenarius();
void AddSC_dc_boss_xavius();

void AddSC_dc_broken_isles_emerald_nightmare()
{
    AddSC_dc_instance_the_emerald_nightmare();
    AddSC_dc_emerald_nightmare();
    AddSC_dc_boss_nythendra();
    AddSC_dc_boss_elerethe_renferal();
    AddSC_dc_boss_ilgynoth();
    AddSC_dc_boss_ursoc();
    AddSC_dc_boss_dragons_of_nightmare();
    AddSC_dc_boss_cenarius();
    AddSC_dc_boss_xavius();
}
