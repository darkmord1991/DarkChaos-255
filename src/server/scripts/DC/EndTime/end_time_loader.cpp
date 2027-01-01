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

// End Time, map 938: AddSC_end_time() is the only one that dc_script_loader.cpp calls

void AddSC_instance_end_time();
void AddSC_end_time_ways();
void AddSC_boss_echo_of_sylvanas();
void AddSC_boss_echo_of_tyrande();
void AddSC_boss_echo_of_jaina();
void AddSC_boss_echo_of_baine();
void AddSC_boss_murozond();

void AddSC_end_time()
{
    AddSC_instance_end_time();
    AddSC_end_time_ways();
    AddSC_boss_echo_of_sylvanas();
    AddSC_boss_echo_of_tyrande();
    AddSC_boss_echo_of_jaina();
    AddSC_boss_echo_of_baine();
    AddSC_boss_murozond();
}
