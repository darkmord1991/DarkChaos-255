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

// Well of Eternity, map 939: AddSC_well_of_eternity() is the only one that dc_script_loader.cpp calls

void AddSC_instance_well_of_eternity();
void AddSC_well_of_eternity_ways();
void AddSC_woe_companions();
void AddSC_boss_perotharn();
void AddSC_boss_queen_azshara();
void AddSC_boss_mannoroth_woe();

void AddSC_well_of_eternity()
{
    AddSC_instance_well_of_eternity();
    AddSC_well_of_eternity_ways();
    AddSC_woe_companions();
    AddSC_boss_perotharn();
    AddSC_boss_queen_azshara();
    AddSC_boss_mannoroth_woe();
}
