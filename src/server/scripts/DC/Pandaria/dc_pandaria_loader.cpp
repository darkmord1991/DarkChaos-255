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

// Wrapper loader for the Pandaria port (map 870, 5.4.8 content). Not to be confused with DC/Jadeforest, the map-745
// services hub. Registered once from dc_script_loader.cpp -- do NOT also list the individual AddSC_* entries there,
// or every script gets a duplicate registration path.

void AddSC_dc_pandaria_jade_forest();
void AddSC_dc_pandaria_jade_forest_arrival();
void AddSC_dc_pandaria_jade_forest_arrival_alliance();
void AddSC_dc_pandaria_four_winds();
void AddSC_dc_pandaria_krasarang_wilds();
void AddSC_dc_pandaria_kun_lai_summit();
void AddSC_dc_pandaria_shared_spells();
void AddSC_dc_pandaria_treasures();

// Temple of the Jade Serpent (map 960), TempleOfTheJadeSerpent/
void AddSC_instance_temple_of_the_jade_serpent();
void AddSC_boss_wise_mari();
void AddSC_boss_lorewalker_stonestep();
void AddSC_boss_liu_flameheart();
void AddSC_boss_sha_of_doubt();

// Stormstout Brewery (map 961), StormstoutBrewery/: one wrapper; its own loader file calls the five AddSC_* entries
void AddSC_dc_pandaria_stormstout_brewery();

// Shado-Pan Monastery (map 959), ShadoPanMonastery/: one wrapper as well
void AddSC_dc_pandaria_shadopan_monastery();

// Siege of Niuzao Temple (map 1011), SiegeOfNiuzaoTemple/
void AddSC_dc_pandaria_siege_of_niuzao_temple();

// Gate of the Setting Sun (map 962), GateOfTheSettingSun/
void AddSC_dc_pandaria_gate_of_the_setting_sun();

// Mogu'shan Palace (map 994), MogushanPalace/
void AddSC_dc_pandaria_mogushan_palace();

// Scarlet Halls (map 1001), ScarletHalls/
void AddSC_dc_pandaria_scarlet_halls();

// Scarlet Monastery of Pandaria (map 1004), ScarletMonastery/
void AddSC_dc_pandaria_scarlet_monastery();

// Scholomance of Pandaria (map 1007), ScholomanceMoP/
void AddSC_dc_pandaria_scholomance_mop();

// Sha of Anger, Galleon, the four Celestials, Ordos, WorldBosses/
void AddSC_dc_pandaria_world_bosses();

// Order of the Cloud Serpent, the Anglers, the Tillers, DailyHubs/
void AddSC_dc_pandaria_daily_hubs();

// The Tillers' farm of each player, TillersFarm/
void AddSC_dc_pandaria_tillers_farm();

// Mogu'shan Vaults (map 1008), MogushanVaults/: one wrapper; its own loader file calls the AddSC_* entries
void AddSC_dc_pandaria_mogushan_vaults();

// Heart of Fear (map 1009), HeartOfFear/: one wrapper; its own loader file calls the AddSC_* entries
void AddSC_dc_pandaria_heart_of_fear();

// Terrace of Endless Spring (map 996), TerraceOfEndlessSpring/: one wrapper; its own loader file calls the AddSC_* entries
void AddSC_dc_pandaria_terrace_of_endless_spring();

// Throne of Thunder (map 1098), ThroneOfThunder/: one wrapper; its own loader file calls the AddSC_* entries
void AddSC_dc_pandaria_throne_of_thunder();

// Timeless Isle (map 870, zone 6757), TimelessIsle/
void AddSC_dc_pandaria_timeless_isle();

// Siege of Orgrimmar (map 1136), SiegeOfOrgrimmar/: one wrapper; its own loader file calls the AddSC_* entries
void AddSC_dc_pandaria_siege_of_orgrimmar();

// Scenarios (maps 1005, 1024, 1031, 1048), Scenarios/: one wrapper; its own loader file calls the AddSC_* entries
void AddSC_dc_pandaria_scenarios();

// The Brawler's Guild (map 1043), BrawlersGuild/: one wrapper; its own loader file calls the AddSC_* entries
void AddSC_dc_pandaria_brawlers_guild();

// Achievements of Pandaria, Achievements/
void AddSC_dc_pandaria_achievements();

void AddDCPandariaScripts()
{
    AddSC_dc_pandaria_jade_forest();
    AddSC_dc_pandaria_jade_forest_arrival();
    AddSC_dc_pandaria_jade_forest_arrival_alliance();
    AddSC_dc_pandaria_four_winds();
    AddSC_dc_pandaria_krasarang_wilds();
    AddSC_dc_pandaria_kun_lai_summit();
    AddSC_dc_pandaria_shared_spells();
    AddSC_dc_pandaria_treasures();

    AddSC_instance_temple_of_the_jade_serpent();
    AddSC_boss_wise_mari();
    AddSC_boss_lorewalker_stonestep();
    AddSC_boss_liu_flameheart();
    AddSC_boss_sha_of_doubt();

    AddSC_dc_pandaria_stormstout_brewery();
    AddSC_dc_pandaria_shadopan_monastery();
    AddSC_dc_pandaria_siege_of_niuzao_temple();
    AddSC_dc_pandaria_gate_of_the_setting_sun();
    AddSC_dc_pandaria_mogushan_palace();
    AddSC_dc_pandaria_scarlet_halls();
    AddSC_dc_pandaria_scarlet_monastery();
    AddSC_dc_pandaria_scholomance_mop();
    AddSC_dc_pandaria_world_bosses();
    AddSC_dc_pandaria_daily_hubs();
    AddSC_dc_pandaria_tillers_farm();
    AddSC_dc_pandaria_mogushan_vaults();
    AddSC_dc_pandaria_heart_of_fear();
    AddSC_dc_pandaria_terrace_of_endless_spring();
    AddSC_dc_pandaria_throne_of_thunder();
    AddSC_dc_pandaria_timeless_isle();
    AddSC_dc_pandaria_siege_of_orgrimmar();
    AddSC_dc_pandaria_scenarios();
    AddSC_dc_pandaria_brawlers_guild();
    AddSC_dc_pandaria_achievements();
}
