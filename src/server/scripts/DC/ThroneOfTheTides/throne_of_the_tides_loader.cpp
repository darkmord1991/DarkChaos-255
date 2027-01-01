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

// Throne of the Tides, map 643: this file is the only one that dc_script_loader.cpp calls

void AddSC_instance_throne_of_the_tides();
void AddSC_throne_of_the_tides_events();
void AddSC_boss_lady_nazjar();
void AddSC_boss_commander_ulthok();
void AddSC_boss_mindbender_ghursha();
void AddSC_boss_ozumat();

void AddSC_throne_of_the_tides()
{
    AddSC_instance_throne_of_the_tides();
    AddSC_throne_of_the_tides_events();
    AddSC_boss_lady_nazjar();
    AddSC_boss_commander_ulthok();
    AddSC_boss_mindbender_ghursha();
    AddSC_boss_ozumat();
}
