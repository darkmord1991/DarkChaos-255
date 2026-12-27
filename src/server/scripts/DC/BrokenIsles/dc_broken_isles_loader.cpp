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

// Wrapper loader for the Broken Isles port (map 1220 and its instances, Legion content). Registered once from
// dc_script_loader.cpp as AddDCBrokenIslesScripts() -- do NOT also list the individual AddSC_* entries there, or every
// script gets a duplicate registration path. A part whose SQL is not in yet does no harm: the core only reports its
// script names as not assigned.

// Zones and open world (map 1220)
void AddSC_suramar_disguise_dc();                              // suramar_disguise_dc.cpp
void AddSC_broken_isles_quest_spells_dc();                     // broken_isles_quest_spells_dc.cpp
void AddSC_dc_broken_isles_treasures();                        // broken_isles_treasures_dc.cpp
void AddSC_world_quests_broken_isles_dc();                     // WorldQuests/
void AddSC_dc_broken_isles_world_bosses();                     // WorldBosses/
void AddSC_dc_broken_isles_assaults();                         // LegionAssaults/

// Five-mans, in the order of the levels
void AddSC_dc_brokenisles_eye_of_azshara();                    // map 1456
void AddSC_dc_brokenisles_vault_of_the_wardens();              // map 1493
void AddSC_dc_brokenisles_darkheart_thicket();                 // map 1466
void AddSC_dc_brokenisles_black_rook_hold();                   // map 1501
void AddSC_dc_broken_isles_violet_hold_legion();               // map 1544
void AddSC_dc_broken_isles_neltharions_lair();                 // map 1458
void AddSC_dc_broken_isles_halls_of_valor();                   // map 1477
void AddSC_dc_broken_isles_maw_of_souls();                     // map 1492
void AddSC_dc_court_of_stars();                                // map 1571
void AddSC_dc_the_arcway();                                    // map 1516
void AddSC_dc_brokenisles_return_to_karazhan();                // map 1651
void AddSC_dc_brokenisles_cathedral_of_eternal_night();        // map 1677
void AddSC_dc_brokenisles_seat_of_the_triumvirate();           // map 1753

// Raids, in the order of the releases
void AddSC_dc_broken_isles_emerald_nightmare();                // map 1520
void AddSC_dc_broken_isles_trial_of_valor();                   // map 1648
void AddSC_dc_broken_isles_the_nighthold();                    // map 1530
void AddSC_dc_brokenisles_tomb_of_sargeras();                  // map 1676
void AddSC_dc_brokenisles_antorus();                           // map 1712

void AddDCBrokenIslesScripts()
{
    AddSC_suramar_disguise_dc();
    AddSC_broken_isles_quest_spells_dc();
    AddSC_dc_broken_isles_treasures();
    AddSC_world_quests_broken_isles_dc();
    AddSC_dc_broken_isles_world_bosses();
    AddSC_dc_broken_isles_assaults();

    AddSC_dc_brokenisles_eye_of_azshara();
    AddSC_dc_brokenisles_vault_of_the_wardens();
    AddSC_dc_brokenisles_darkheart_thicket();
    AddSC_dc_brokenisles_black_rook_hold();
    AddSC_dc_broken_isles_violet_hold_legion();
    AddSC_dc_broken_isles_neltharions_lair();
    AddSC_dc_broken_isles_halls_of_valor();
    AddSC_dc_broken_isles_maw_of_souls();
    AddSC_dc_court_of_stars();
    AddSC_dc_the_arcway();
    AddSC_dc_brokenisles_return_to_karazhan();
    AddSC_dc_brokenisles_cathedral_of_eternal_night();
    AddSC_dc_brokenisles_seat_of_the_triumvirate();

    AddSC_dc_broken_isles_emerald_nightmare();
    AddSC_dc_broken_isles_trial_of_valor();
    AddSC_dc_broken_isles_the_nighthold();
    AddSC_dc_brokenisles_tomb_of_sargeras();
    AddSC_dc_brokenisles_antorus();
}
