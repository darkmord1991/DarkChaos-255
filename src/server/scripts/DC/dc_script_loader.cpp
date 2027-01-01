/*
 * This file is part of the AzerothCore Project. See AUTHORS file for
 * Copyright information.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
 * for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "Common.h"
#include "Log.h"
#include "ScriptMgr.h"

#include <exception>
#include <utility>

// ============================================================================
// Forward Declarations - DC Script Entry Points
// ============================================================================

// --- Core AC scripts ---
void AddSC_ac_guard_npc();                    // AC/ac_guard_npc.cpp
void AddSC_dc_worgoblin();                    // Races/dc_worgoblin.cpp
void AddSC_dc_dark_iron();                    // Races/dc_dark_iron.cpp
void AddSC_dc_races_28_31();                  // Races/dc_races_28_31.cpp
void AddSC_dc_hunter_pet_abilities();         // Pets/dc_hunter_pet_abilities.cpp
void AddSC_dc_pets();                         // Pets/dc_pets.cpp
void AddSC_dc_pet_identity_scripts();         // Pets/dc_pet_identity_scripts.cpp
void AddSC_dc_pet_feeding();                  // Pets/dc_pet_feeding.cpp
void AddSC_dc_pet_bond();                     // Pets/dc_pet_bond.cpp
void AddSC_dc_pet_intro();                    // Pets/dc_pet_intro.cpp
void AddSC_dc_pet_abilities();                // Pets/dc_pet_abilities.cpp
void AddSC_dc_pet_behaviour();                // Pets/dc_pet_behaviour.cpp
void AddSC_dc_pet_wild_variants();            // Pets/dc_pet_wild_variants.cpp
void AddSC_dc_pet_quests();                   // Pets/dc_pet_quests.cpp
void AddSC_dc_login_announce();               // Progression/FirstStart/dc_login_announce.cpp
void AddSC_ac_quest_npc_800009();             // AC/ac_quest_npc_800009.cpp
void AddSC_flightmasters();                   // AC/ac_flightmasters.cpp
void AddSC_dc_downport_taxi();                // AC/dc_downport_taxi.cpp
void AddSC_dc_downport_teleport_pads();       // AC/dc_downport_teleport_pads.cpp

// --- Jadeforest zone ---
void AddSC_jadeforest_flightmaster();         // Jadeforest/jadeforest_flightmaster.cpp
void AddSC_jadeforest_guards();               // Jadeforest/jadeforest_guards.cpp
void AddSC_jadeforest_training_grounds();     // Jadeforest/jadeforest_training_grounds.cpp

// --- Hyjal Frontier zone (map 1410, levels 80-130) ---
void AddSC_hyjal_frontier_zone();             // HyjalFrontier/hyjal_frontier_zone.cpp
void AddSC_npc_hyjal_flightmaster();          // HyjalFrontier/hyjal_frontier_flightmaster.cpp
void AddSC_npc_hyjal_guard_alliance();        // HyjalFrontier/hyjal_frontier_guards.cpp
void AddSC_npc_hyjal_guard_horde();           // HyjalFrontier/hyjal_frontier_guards.cpp
void AddSC_npc_hyjal_emberwood_vendor();      // HyjalFrontier/hyjal_frontier_currency.cpp
void AddSC_npc_hyjal_innkeeper();             // HyjalFrontier/hyjal_frontier_innkeeper.cpp
void AddSC_hyjal_frontier_consumables();      // HyjalFrontier/hyjal_frontier_consumables.cpp

// --- Giant Isles zone ---
void AddSC_giant_isles_zone();                // GiantIsles/dc_giant_isles_zone.cpp
void AddSC_giant_isles_cannon_quest();        // GiantIsles/dc_giant_isles_cannon_quest.cpp
void AddSC_giant_isles_invasion();            // GiantIsles/dc_giant_isles_invasion.cpp
void AddSC_boss_oondasta();                   // GiantIsles/boss_oondasta.cpp
void AddSC_boss_thok();                       // GiantIsles/boss_thok.cpp
void AddSC_boss_nalak();                      // GiantIsles/boss_nalak.cpp
void AddSC_dc_giant_isles_water_monster();    // GiantIsles/dc_giant_isles_water_monster.cpp
void AddSC_giant_isles_hydra_drum();          // GiantIsles/dc_giant_isles_hydra_drum.cpp
void AddSC_giant_isles_war_economy();         // GiantIsles/dc_giant_isles_war_economy.cpp
void AddSC_dc_giant_isles_fishing();          // GiantIsles/dc_giant_isles_fishing.cpp
void AddSC_giant_isles_sunken_temple();       // GiantIsles/dc_giant_isles_sunken_temple.cpp

// --- Deepholm zone (map 646) ---
void AddSC_deepholm();                         // Deepholm/zone_deepholm.cpp

// --- Blackwing Descent raid (map 669) ---
void AddSC_instance_blackwing_descent();       // BlackwingDescent/instance_blackwing_descent.cpp
void AddSC_blackwing_descent();                // BlackwingDescent/blackwing_descent.cpp (misc/trash/Victor RP)
void AddSC_boss_magmaw();                       // BlackwingDescent/boss_magmaw.cpp
void AddSC_boss_omnotron_defense_system();      // BlackwingDescent/boss_omnotron_defense_system.cpp
void AddSC_boss_maloriak();                     // BlackwingDescent/boss_maloriak.cpp
void AddSC_boss_atramedes();                    // BlackwingDescent/boss_atramedes.cpp
void AddSC_boss_chimaeron();                    // BlackwingDescent/boss_chimaeron.cpp
void AddSC_boss_nefarians_end();                // BlackwingDescent/boss_nefarians_end.cpp

// --- Firelands raid (map 720) ---
void AddSC_instance_firelands();                // Firelands/instance_firelands.cpp
void AddSC_firelands();                         // Firelands/firelands.cpp (trash, shared spells)
void AddSC_boss_shannox();                      // Firelands/boss_shannox.cpp
void AddSC_boss_baleroc();                      // Firelands/boss_baleroc.cpp
void AddSC_boss_majordomo_staghelm();           // Firelands/boss_majordomo_staghelm.cpp
void AddSC_boss_bethtilac();                    // Firelands/boss_bethtilac.cpp
void AddSC_boss_alysrazor();                    // Firelands/boss_alysrazor.cpp
void AddSC_boss_alysrazor_event();              // Firelands/boss_alysrazor_event.cpp
void AddSC_boss_lord_rhyolith();                // Firelands/boss_lord_rhyolith.cpp
void AddSC_boss_ragnaros_firelands();           // Firelands/boss_ragnaros_firelands.cpp

// --- Zul'Aman of Cataclysm (map 826) and Throne of the Tides (map 643) ---
void AddSC_zulaman_cata();                      // ZulAmanCata/zulaman_cata_loader.cpp (calls the whole folder)
void AddSC_zulgurub_cata();                     // ZulGurubCata/zulgurub_cata_loader.cpp (calls the whole folder)
void AddSC_hour_of_twilight();                  // HourOfTwilight/hour_of_twilight_loader.cpp (calls the whole folder)
void AddSC_end_time();                          // EndTime/end_time_loader.cpp (calls the whole folder)
void AddSC_well_of_eternity();                  // WellOfEternity/well_of_eternity_loader.cpp (calls the whole folder)
void AddSC_throne_of_the_tides();               // ThroneOfTheTides/throne_of_the_tides_loader.cpp (calls the whole folder)

// --- The Stonecore dungeon (map 725) ---
void AddSC_instance_stonecore();                // Stonecore/instance_stonecore.cpp
void AddSC_stonecore();                         // Stonecore/stonecore.cpp (Millhouse event, trash spells, intro ATs)
void AddSC_boss_corborus();                     // Stonecore/boss_corborus.cpp
void AddSC_boss_slabhide();                     // Stonecore/boss_slabhide.cpp
void AddSC_boss_ozruk();                        // Stonecore/boss_ozruk.cpp
void AddSC_boss_high_priestess_azil();          // Stonecore/boss_high_priestess_azil.cpp

// --- Lost City of the Tol'vir dungeon (map 755) ---
void AddSC_instance_lost_city_of_the_tolvir();  // LostCityOfTheTolvir/instance_lost_city_of_the_tolvir.cpp
void AddSC_lost_city_of_the_tolvir();           // LostCityOfTheTolvir/lost_city_of_the_tolvir.cpp (Augh, wind tunnels)
void AddSC_boss_general_husam();                // LostCityOfTheTolvir/boss_general_husam.cpp
void AddSC_boss_lockmaw_and_augh();             // LostCityOfTheTolvir/boss_lockmaw_and_augh.cpp
void AddSC_boss_high_prophet_barim();           // LostCityOfTheTolvir/boss_high_prophet_barim.cpp
void AddSC_boss_siamat();                       // LostCityOfTheTolvir/boss_siamat.cpp

// --- Halls of Origination dungeon (map 644) ---
void AddSC_instance_halls_of_origination();     // HallsOfOrigination/instance_halls_of_origination.cpp
void AddSC_halls_of_origination();              // HallsOfOrigination/halls_of_origination.cpp (trash, Brann, travel)
void AddSC_boss_temple_guardian_anhuur();       // HallsOfOrigination/boss_temple_guardian_anhuur.cpp
void AddSC_boss_earthrager_ptah();              // HallsOfOrigination/boss_earthrager_ptah.cpp
void AddSC_boss_anraphet();                     // HallsOfOrigination/boss_anraphet.cpp
void AddSC_boss_isiset();                       // HallsOfOrigination/boss_isiset.cpp
void AddSC_boss_ammunae();                      // HallsOfOrigination/boss_ammunae.cpp
void AddSC_boss_setesh();                       // HallsOfOrigination/boss_setesh.cpp
void AddSC_boss_rajh();                         // HallsOfOrigination/boss_rajh.cpp

// --- Grim Batol dungeon (map 670) ---
void AddSC_instance_grim_batol();               // GrimBatol/instance_grim_batol.cpp
void AddSC_grim_batol();                        // GrimBatol/grim_batol.cpp (Twilight Beguiler, Battered Red Drake)
void AddSC_boss_general_umbriss();              // GrimBatol/boss_general_umbriss.cpp
void AddSC_boss_forgemaster_throngus();         // GrimBatol/boss_forgemaster_throngus.cpp
void AddSC_boss_drahga_shadowburner();          // GrimBatol/boss_drahga_shadowburner.cpp (with Valiona)
void AddSC_boss_erudax();                       // GrimBatol/boss_erudax.cpp

// --- The Vortex Pinnacle dungeon (map 657) ---
void AddSC_instance_vortex_pinnacle();          // VortexPinnacle/instance_vortex_pinnacle.cpp
void AddSC_vortex_pinnacle();                   // VortexPinnacle/vortex_pinnacle.cpp (trash, slipstreams, fall catch)
void AddSC_boss_grand_vizier_ertan();           // VortexPinnacle/boss_grand_vizier_ertan.cpp
void AddSC_boss_altairus();                     // VortexPinnacle/boss_altairus.cpp
void AddSC_boss_asaad();                        // VortexPinnacle/boss_asaad.cpp

// --- Blackrock Caverns dungeon (map 645) ---
void AddSC_instance_blackrock_caverns();        // BlackrockCaverns/instance_blackrock_caverns.cpp
void AddSC_blackrock_caverns();                 // BlackrockCaverns/blackrock_caverns.cpp (trash, Raz, area triggers)
void AddSC_boss_romogg_bonecrusher();           // BlackrockCaverns/boss_romogg_bonecrusher.cpp
void AddSC_boss_corla_herald_of_twilight();     // BlackrockCaverns/boss_corla_herald_of_twilight.cpp
void AddSC_boss_karsh_steelbender();            // BlackrockCaverns/boss_karsh_steelbender.cpp
void AddSC_boss_beauty();                       // BlackrockCaverns/boss_beauty.cpp
void AddSC_boss_ascendant_lord_obsidius();      // BlackrockCaverns/boss_ascendant_lord_obsidius.cpp

// --- Throne of the Four Winds raid (map 754) ---
void AddSC_instance_throne_of_the_four_winds(); // ThroneOfTheFourWinds/instance_throne_of_the_four_winds.cpp
void AddSC_throne_of_the_four_winds();          // ThroneOfTheFourWinds/throne_of_the_four_winds.cpp (slipstreams)
void AddSC_boss_conclave_of_wind();             // ThroneOfTheFourWinds/boss_conclave_of_wind.cpp
void AddSC_boss_alakir();                       // ThroneOfTheFourWinds/boss_alakir.cpp

// --- The Bastion of Twilight raid (map 671) ---
void AddSC_instance_bastion_of_twilight();      // BastionOfTwilight/instance_bastion_of_twilight.cpp
void AddSC_bastion_of_twilight();               // BastionOfTwilight/bastion_of_twilight.cpp (trash, portals)
void AddSC_boss_halfus_wyrmbreaker();           // BastionOfTwilight/boss_halfus_wyrmbreaker.cpp
void AddSC_boss_theralion_and_valiona();        // BastionOfTwilight/boss_theralion_and_valiona.cpp
void AddSC_boss_ascendant_council();            // BastionOfTwilight/boss_ascendant_council.cpp
void AddSC_boss_chogall();                      // BastionOfTwilight/boss_chogall.cpp
void AddSC_boss_sinestra();                     // BastionOfTwilight/boss_sinestra.cpp (heroic only)

// --- Castle Nathria raid (map 2296) ---
void AddSC_instance_castle_nathria();           // CastleNathria/instance_castle_nathria.cpp
void AddSC_zone_castle_nathria();               // CastleNathria/zone_castle_nathria.cpp
void AddSC_boss_shriekwing();                   // CastleNathria/boss_shriekwing.cpp
void AddSC_boss_huntsman_altimor();             // CastleNathria/boss_huntsman_altimor.cpp
void AddSC_boss_hungering_destroyer();          // CastleNathria/boss_hungering_destroyer.cpp
void AddSC_boss_sun_kings_salvation();          // CastleNathria/boss_sun_kings_salvation.cpp
void AddSC_boss_artificer_xymox();              // CastleNathria/boss_artificer_xymox.cpp
void AddSC_boss_lady_inerva_darkvein();         // CastleNathria/boss_lady_inerva_darkvein.cpp
void AddSC_boss_council_of_blood();             // CastleNathria/boss_council_of_blood.cpp
void AddSC_boss_sludgefist();                   // CastleNathria/boss_sludgefist.cpp
void AddSC_boss_stone_legion_generals();        // CastleNathria/boss_stone_legion_generals.cpp
void AddSC_boss_sire_denathrius();              // CastleNathria/boss_sire_denathrius.cpp

// --- Mount Hyjal downport (map 750) ---
void AddSC_dc_mount_hyjal_ported();           // MountHyjal/zone_mount_hyjal.cpp
void AddSC_dc_molten_front();                 // MountHyjal/zone_molten_front.cpp
void AddSC_dc_felwood_cata();                 // MountHyjal/zone_felwood_cata.cpp
void AddSC_dc_darkshore_cata();               // MountHyjal/zone_darkshore_cata.cpp
void AddSC_dc_azshara_cata();                 // MountHyjal/zone_azshara_cata.cpp
void AddSC_dc_ashenvale_cata();               // MountHyjal/zone_ashenvale_cata.cpp

// --- Plaguelands downport (map 751) ---
void AddSC_dc_western_plaguelands();          // Plaguelands/zone_western_plaguelands_dc.cpp
void AddSC_dc_silverpine_high_command();      // Plaguelands/Silverpine/silverpine_dc_high_command.cpp
void AddSC_dc_silverpine_fenris_isle();       // Plaguelands/Silverpine/silverpine_dc_fenris_isle.cpp
void AddSC_dc_silverpine_sepulcher();         // Plaguelands/Silverpine/silverpine_dc_sepulcher.cpp
void AddSC_dc_silverpine_ruins();             // Plaguelands/Silverpine/silverpine_dc_ruins.cpp
void AddSC_dc_silverpine_battlefront();       // Plaguelands/Silverpine/silverpine_dc_battlefront.cpp
void AddSC_dc_silverpine_cities_in_dust();    // Plaguelands/Silverpine/silverpine_dc_cities_in_dust.cpp

// --- Uldum downport (map 752) ---
void AddSC_dc_uldum_quest_items();            // Uldum/zone_uldum_quest_items.cpp

// --- Pandaria port (map 870) ---
// Wrapper loader only - do NOT also declare its internal AddSC_* entries here.
void AddDCPandariaScripts();                  // Pandaria/dc_pandaria_loader.cpp

// --- Broken Isles port (map 1220 and its instances) ---
// Wrapper loader only - do NOT also declare its internal AddSC_* entries here.
void AddDCBrokenIslesScripts();               // BrokenIsles/dc_broken_isles_loader.cpp

// --- Worldforged pickups (maps 750 / 751, ported from Ascension CoA) ---
void AddSC_dc_worldforged_pickups();          // Worldforged/dc_worldforged_pickups.cpp

// --- Blackfathom Deeps (Ashenvale) -- map-48 clone on map 820 ---
void AddSC_instance_bfd_ashenvale();          // BlackfathomAshenvale/instance_bfd_ashenvale.cpp

// --- Turtle-sourced instances reached from map 750 ---
void AddSC_instance_timbermaw_hold();         // TimbermawHold/instance_timbermaw_hold.cpp
// --- Naxxramas 40 (map 2921, "special edition") ---
// Wrapper loader only - do NOT also declare its internal AddSC_* entries here.
void AddDCNaxx40Scripts();                    // Naxx40/dc_naxx40_loader.cpp
void AddDCShadowfangKeepCataScripts();        // ShadowfangKeepCata/dc_sfk_cata_loader.cpp
void AddDCStratholmeScripts();                // StratholmeDC/dc_stratholme_loader.cpp
void AddDCScholomanceScripts();               // ScholomanceDC/dc_scholomance_loader.cpp
void AddDCGilneasCityScripts();               // GilneasCity/dc_gilneas_city_loader.cpp
void AddDCScarletCitadelScripts();            // ScarletCitadel/dc_scarlet_citadel_loader.cpp

void AddSC_instance_crescent_grove();         // CrescentGrove/instance_crescent_grove.cpp
void AddSC_instance_emerald_sanctum();        // EmeraldSanctum/instance_emerald_sanctum.cpp
void AddSC_boss_timbermaw_hold();             // TimbermawHold/boss_timbermaw_hold.cpp
void AddSC_boss_crescent_grove();             // CrescentGrove/boss_crescent_grove.cpp
void AddSC_boss_emerald_sanctum();            // EmeraldSanctum/boss_emerald_sanctum.cpp

// --- Heirloom system ---
void AddSC_heirloom_scaling_255();            // ItemUpgrades/heirloom_scaling_255.cpp
void AddSC_go_heirloom_cache();               // ItemUpgrades/go_heirloom_cache.cpp

// --- AoE loot system ---
void AddSC_dc_aoeloot_unified();              // QOL/dc_aoeloot_unified.cpp

// --- QOL scripts ---
void AddSC_dc_questgiver_status_override_qol(); // QOL/dc_questgiver_status_override.cpp
void AddSC_dc_looter_pet_qol();               // QOL/dc_looter_pet.cpp
void AddSC_dc_breaking_news_qol();           // QOL/dc_breaking_news_qol.cpp
void AddSC_dc_vendor_item_cache_prime_qol();   // QOL/dc_vendor_item_cache_prime.cpp
void AddSC_dc_paged_collection_vendor_qol();   // QOL/dc_paged_collection_vendor.cpp

// --- Rare respawn announcer (maps 750 / 37) ---
void AddSC_dc_rare_spawn_announce();          // RareSpawns/dc_rare_spawn_announce.cpp
void AddSC_dc_rare_loot();                    // RareSpawns/dc_rare_loot.cpp

// --- Hotspots system ---
void AddSC_ac_hotspots();                     // Hotspot/ac_hotspots.cpp
void AddSC_spell_hotspot_buff_800001();       // Hotspot/spell_hotspot_buff_800001.cpp

// --- Battle for Gilneas ---
void AddBattleForGilneasScripts();            // Gilneas/BattlegroundBFG.cpp

// --- Arenas of Cataclysm, Pandaria and Legion ---
void AddSC_dc_arenas();                       // Arenas/dc_arenas.cpp

// --- Hinterland battleground system ---
void AddSC_npc_thrall_hinterlandbg();         // HinterlandBG/hlbg_npc_thrall_warchief.cpp
void AddSC_hinterlandbg_Varian_wrynn();       // HinterlandBG/hlbg_npc_varian.cpp
void AddSC_hl_scoreboard();                   // HinterlandBG/hlbg_scoreboard_npc.cpp
void AddSC_npc_hinterlands_battlemaster();    // HinterlandBG/hlbg_npc_battlemaster.cpp
void AddSC_hlbg_movement_handler();           // HinterlandBG/hlbg_movement_handler.cpp

// --- Prestige system ---
void AddSC_dc_prestige_system();              // Progression/Prestige/dc_prestige_system.cpp
void AddSC_dc_prestige_spells();              // Progression/Prestige/dc_prestige_spells.cpp
void AddSC_dc_prestige_alt_bonus();           // Progression/Prestige/dc_prestige_alt_bonus.cpp
void AddSC_dc_prestige_challenges();          // Progression/Prestige/dc_prestige_challenges.cpp
void AddSC_spell_prestige_alt_bonus_aura();   // Progression/Prestige/spell_prestige_alt_bonus_aura.cpp
void AddSC_dc_prestige_talents();             // Progression/Prestige/dc_prestige_talents.cpp
void AddSC_dc_talent_point_cap();             // Progression/dc_talent_point_cap.cpp
void AddSC_dc_gameplay_test();                // GameplayTest/dc_gameplay_test.cpp
void AddSC_dc_lab_probe();                    // LabTools/dc_lab_probe.cpp
void AddSC_dc_bug_report();                   // LabTools/dc_bug_report.cpp
void AddSC_dc_accountwide_taxi();             // Progression/Accountwide/dc_accountwide_taxi.cpp
void AddSC_dc_third_profession();             // Progression/dc_third_profession.cpp
void AddSC_dc_professions();                  // Professions/dc_professions.cpp
void AddSC_dc_xp_rate();                      // Progression/dc_xp_rate.cpp
void AddSC_dc_release_level_cap();            // Progression/dc_release_level_cap.cpp
void AddSC_dc_well_rested();                  // Progression/dc_well_rested.cpp
void AddSC_dc_flight_license();               // Progression/dc_flight_license.cpp
void AddSC_dc_mount_speed();                  // Progression/dc_mount_speed.cpp
void AddSC_dc_dungeon_qol();                  // DungeonQoL/dc_dungeon_qol.cpp (battle res charges, checkpoint release)
void AddSC_dc_raid_flex();                    // RaidFlex/dc_raid_flex.cpp
void AddSC_dc_boss_kit();                     // BossKit/dc_boss_kit.cpp
void AddSC_dc_combat_meter();                 // Benchmark/dc_combat_meter.cpp

// --- Challenge mode system ---
void AddSC_dc_challenge_modes();              // Progression/ChallengeMode/dc_challenge_modes_customized.cpp
void AddSC_challenge_mode_scripts();          // Progression/ChallengeMode/ChallengeModeScripts.cpp
void AddSC_dc_challenge_mode_equipment_restrictions();
// Progression/ChallengeMode/dc_challenge_mode_equipment_restrictions.cpp
void AddSC_dc_challenge_mode_enforcement();   // Progression/ChallengeMode/dc_challenge_mode_enforcement.cpp
void AddSC_spell_challenge_mode_auras();      // Progression/ChallengeMode/spell_challenge_mode_auras.cpp

// --- Custom achievements ---
void AddSC_dc_achievements();                 // Achievements/dc_achievements.cpp

// --- GOMove system ---
void AddSC_GOMove_commandscript();            // GOMove/GOMoveScripts.cpp

// --- Item upgrade system ---
void AddSC_ItemUpgradeManager();              // ItemUpgrades/ItemUpgradeManager.cpp
void AddSC_ItemUpgradeMechanicsImpl();        // ItemUpgrades/ItemUpgradeMechanicsImpl.cpp
void AddSC_ItemUpgradeVendor();               // ItemUpgrades/ItemUpgradeNPC_Vendor.cpp
void AddSC_ItemUpgradeCurator();              // ItemUpgrades/ItemUpgradeNPC_Curator.cpp
void AddSC_ItemUpgradeSeasonal();             // ItemUpgrades/ItemUpgradeSeasonalImpl.cpp
void AddSC_ItemUpgradeExchange();             // ItemUpgrades/ItemUpgradeExchangeNPC.cpp
void AddSC_ItemUpgradeTokenHooks();           // ItemUpgrades/ItemUpgradeTokenHooks.cpp
void AddSC_ItemUpgradeProcScaling();          // ItemUpgrades/ItemUpgradeProcScaling.cpp
void AddSC_ItemUpgradeStatApplication();      // ItemUpgrades/ItemUpgradeStatApplication.cpp
void AddSC_ItemUpgradeApiProvider();          // ItemUpgrades/ItemUpgradeApiProvider.cpp
void AddSC_dc_cata_itemset_bonuses();         // ItemSets/dc_cata_itemset_bonuses.cpp

// --- Random enchants system ---
void AddSC_dc_random_enchants();              // RandomEnchants/dc_random_enchants.cpp
void AddSC_dc_random_enchants_reroll();       // RandomEnchants/dc_random_enchants_reroll.cpp

// --- Unified spectator core (must load before spectator consumers) ---
void AddSC_dc_spectator_core();               // Spectator/dc_spectator_core.cpp
void AddSC_dc_hlbg_spectator();               // HinterlandBG/dc_hlbg_spectator.cpp

// --- Mythic+ dungeon system ---
void AddMythicPlusScripts();                  // MythicPlus/dc_mythicplus_loader.cpp
void AddSC_dc_mythic_spectator();             // MythicPlus/dc_mythicplus_spectator.cpp

// --- Seasonal reward system ---
void AddSC_SeasonalRewardScripts();           // Seasons/SeasonalRewardScripts.cpp
void AddSC_DCWeeklyResetHub();                // Seasons/DCWeeklyResetHub.cpp

// --- Phased duels system ---
void AddSC_dc_phased_duels();                 // PhasedDuels/dc_phased_duels.cpp

// --- Dungeon quest system ---
void AddSC_DungeonQuestSystem();              // DungeonQuests/DungeonQuestSystem.cpp
void AddSC_DungeonQuestMasterFollower();      // DungeonQuests/DungeonQuestMasterFollower.cpp
void AddSC_npc_universal_quest_master();      // DungeonQuests/npc_universal_quest_master.cpp

// --- Addon extension system ---
void AddDCAddonExtensionScripts();            // AddonExtension/dc_addon_extension_loader.cpp

// --- Integration system (first-start/account-wide) ---
void AddSC_dc_firststart();                   // Progression/FirstStart/dc_firststart.cpp
void AddSC_dc_path();                         // Progression/Path/dc_path_scripts.cpp
void AddSC_dc_accountwide_reputation();       // Progression/Accountwide/dc_accountwide_reputation.cpp
void AddSC_dc_accountwide_friendlist();       // Progression/Accountwide/dc_accountwide_friendlist.cpp
void AddSC_dc_accountwide_achievements();     // Progression/Accountwide/dc_accountwide_achievements.cpp
void AddSC_dc_accountwide_maintenance();      // Progression/Accountwide/dc_accountwide_maintenance.cpp

// --- Collection system ---
void AddSC_dc_collection_rewards();           // CollectionSystem/CollectionRewards.cpp

// --- Cross-system integration framework ---
void AddSC_dc_cross_system_scripts();         // CrossSystem/CrossSystemScripts.cpp
void AddSC_dc_quest_phase_layer();            // CrossSystem/QuestPhaseLayer.cpp
void AddSC_dc_new_client_maps();              // CrossSystem/NewClientMaps.cpp (maps the old client does not have)
void AddSC_dc_teleporter();                   // Teleporters/dc_teleporter.cpp
void AddSC_dc_fake_players();                 // FakePlayers/dc_fake_players.cpp

// --- DC commands (unified command hub) ---
void AddSC_dc_accountwide_commandscript();    // Commands/cs_dc_accountwide.cpp
void AddSC_dc_addons_commandscript();         // Commands/cs_dc_addons.cpp
void AddSC_dc_dungeonquests_commandscript();  // Commands/cs_dc_dungeonquests.cpp
void AddSC_dc_hinterland_bg_commandscript();  // Commands/cs_dc_hinterland_bg.cpp
void AddSC_dc_layer_commandscript();          // Commands/cs_dc_layer.cpp
void AddSC_dc_mythic_plus_commandscript();    // Commands/cs_dc_mythic_plus.cpp
void AddSC_dc_seasonal_rewards_commandscript();
// Commands/cs_dc_seasonal_rewards.cpp
void AddSC_dc_prestige_commandscript();       // Commands/cs_dc_prestige.cpp
void AddSC_dc_item_upgrade_commandscript();   // Commands/cs_dc_item_upgrade.cpp
void AddSC_dc_repair_commandscript();         // Commands/cs_dc_repair.cpp
void AddSC_cs_dc_guildhouse();                // Commands/cs_dc_guildhouse.cpp
void AddSC_dc_stresstest();                   // Commands/cs_dc_stresstest.cpp
void AddSC_dc_challenge_modes_commandscript();
// Commands/cs_dc_challenge_modes.cpp
void AddSC_dc_worldboss_commandscript();       // Commands/cs_dc_worldboss.cpp
void AddSC_dc_collection_commands();          // Commands/cs_dc_collection.cpp
void AddSC_dc_path_commandscript();           // Commands/cs_dc_path.cpp
void AddSC_dc_pets_commandscript();           // Commands/cs_dc_pets.cpp

// --- Guild housing ---
void AddGuildHouseScripts();                  // GuildHousing/dc_guildhouse.cpp
void AddGuildHouseButlerScripts();            // GuildHousing/dc_guildhouse_butler.cpp
void AddSC_dc_guildhouse_decorations();       // GuildHousing/dc_guildhouse_decorations.cpp
void AddSC_dc_guildhouse_instance();          // GuildHousing/dc_guildhouse_instance.cpp
void AddSC_dc_dalaran_guard();                // GuildHousing/dc_dalaran_guard.cpp
void AddSC_dc_dalaran_manabonk();             // GuildHousing/dc_dalaran_manabonk.cpp

// ============================================================================
// Script Loader Helpers
// ============================================================================

template <typename Func>
inline bool TryLoadScript(char const* name, Func&& loader)
{
    try
    {
        loader();
        LOG_INFO("scripts.dc", ">>   [OK] {}", name);
        return true;
    }
    catch (std::exception const& e)
    {
        LOG_ERROR("scripts.dc", ">>   [EXCEPTION] {}: {}", name, e.what());
    }
    catch (...)
    {
        LOG_ERROR("scripts.dc", ">>   [CRASH] {}: unknown exception", name);
    }

    return false;
}

inline void LogSection(char const* title)
{
    LOG_INFO("scripts.dc", ">> ===========================================================");
    LOG_INFO("scripts.dc", ">> {}", title);
    LOG_INFO("scripts.dc", ">> ===========================================================");
}

template <typename Func>
inline void LoadAndCount(
    char const* name,
    Func&& loader,
    uint32& loadedCount,
    uint32& failedCount)
{
    if (TryLoadScript(name, std::forward<Func>(loader)))
        ++loadedCount;
    else
        ++failedCount;
}

// The name of this function should match:
// void Add${NameOfDirectory}Scripts()
void AddDCScripts()
{
    uint32 loadedCount = 0;
    uint32 failedCount = 0;

    auto load = [&](char const* name, auto&& loader)
    {
        LoadAndCount(
            name,
            std::forward<decltype(loader)>(loader),
            loadedCount,
            failedCount);
    };

#define DC_LOAD(script) load(#script, []() { script(); })

    LOG_INFO("scripts.dc", "==============================================================");
    LOG_INFO("scripts.dc", "DarkChaos: DC script loader starting");
    LOG_INFO("scripts.dc", "==============================================================");

    LogSection("Core AC Scripts (overrides and customizations)");
    DC_LOAD(AddSC_ac_guard_npc);
    DC_LOAD(AddSC_ac_quest_npc_800009);
    DC_LOAD(AddSC_flightmasters);
    DC_LOAD(AddSC_dc_downport_taxi);
    DC_LOAD(AddSC_dc_downport_teleport_pads);

    LogSection("DC Core Services");
    DC_LOAD(AddSC_dc_worgoblin);
    DC_LOAD(AddSC_dc_dark_iron);
    DC_LOAD(AddSC_dc_races_28_31);
    DC_LOAD(AddSC_dc_hunter_pet_abilities);
    DC_LOAD(AddSC_dc_pets);
    DC_LOAD(AddSC_dc_pet_identity_scripts);
    DC_LOAD(AddSC_dc_pet_feeding);
    DC_LOAD(AddSC_dc_pet_bond);
    DC_LOAD(AddSC_dc_pet_intro);
    DC_LOAD(AddSC_dc_pet_abilities);
    DC_LOAD(AddSC_dc_pet_behaviour);
    DC_LOAD(AddSC_dc_pet_wild_variants);
    DC_LOAD(AddSC_dc_pet_quests);
    DC_LOAD(AddSC_dc_login_announce);
    DC_LOAD(AddSC_dc_teleporter);

    LogSection("Fake Players System");
    DC_LOAD(AddSC_dc_fake_players);

    LogSection("Jadeforest Zone Scripts");
    DC_LOAD(AddSC_jadeforest_flightmaster);
    DC_LOAD(AddSC_jadeforest_guards);
    DC_LOAD(AddSC_jadeforest_training_grounds);

    LogSection("Hyjal Frontier Zone Scripts");
    DC_LOAD(AddSC_hyjal_frontier_zone);
    DC_LOAD(AddSC_npc_hyjal_flightmaster);
    DC_LOAD(AddSC_npc_hyjal_guard_alliance);
    DC_LOAD(AddSC_npc_hyjal_guard_horde);
    DC_LOAD(AddSC_npc_hyjal_emberwood_vendor);
    DC_LOAD(AddSC_npc_hyjal_innkeeper);
    DC_LOAD(AddSC_hyjal_frontier_consumables);

    LogSection("Giant Isles Zone");
    DC_LOAD(AddSC_giant_isles_zone);
    DC_LOAD(AddSC_giant_isles_cannon_quest);
    DC_LOAD(AddSC_giant_isles_invasion);
    DC_LOAD(AddSC_boss_oondasta);
    DC_LOAD(AddSC_boss_thok);
    DC_LOAD(AddSC_boss_nalak);
    DC_LOAD(AddSC_dc_giant_isles_water_monster);
    DC_LOAD(AddSC_giant_isles_hydra_drum);
    DC_LOAD(AddSC_giant_isles_war_economy);
    DC_LOAD(AddSC_dc_giant_isles_fishing);
    DC_LOAD(AddSC_giant_isles_sunken_temple);

    LogSection("Deepholm Zone (map 646)");
    DC_LOAD(AddSC_deepholm);

    LogSection("Firelands Raid (map 720)");
    DC_LOAD(AddSC_instance_firelands);
    DC_LOAD(AddSC_firelands);
    DC_LOAD(AddSC_boss_shannox);
    DC_LOAD(AddSC_boss_baleroc);
    DC_LOAD(AddSC_boss_majordomo_staghelm);
    DC_LOAD(AddSC_boss_bethtilac);
    DC_LOAD(AddSC_boss_alysrazor);
    DC_LOAD(AddSC_boss_alysrazor_event);
    DC_LOAD(AddSC_boss_lord_rhyolith);
    DC_LOAD(AddSC_boss_ragnaros_firelands);

    LogSection("Zul'Aman, Cataclysm Version (map 826)");
    DC_LOAD(AddSC_zulaman_cata);

    LogSection("Zul'Gurub, Cataclysm Version (map 859)");
    DC_LOAD(AddSC_zulgurub_cata);

    LogSection("Hour of Twilight Dungeon (map 940)");
    DC_LOAD(AddSC_hour_of_twilight);

    LogSection("End Time Dungeon (map 938)");
    DC_LOAD(AddSC_end_time);

    LogSection("Well of Eternity Dungeon (map 939)");
    DC_LOAD(AddSC_well_of_eternity);

    LogSection("Throne of the Tides Dungeon (map 643)");
    DC_LOAD(AddSC_throne_of_the_tides);

    LogSection("Blackwing Descent Raid (map 669)");
    DC_LOAD(AddSC_instance_blackwing_descent);
    DC_LOAD(AddSC_blackwing_descent);
    DC_LOAD(AddSC_boss_magmaw);
    DC_LOAD(AddSC_boss_omnotron_defense_system);
    DC_LOAD(AddSC_boss_maloriak);
    DC_LOAD(AddSC_boss_atramedes);
    DC_LOAD(AddSC_boss_chimaeron);
    DC_LOAD(AddSC_boss_nefarians_end);

    LogSection("The Stonecore Dungeon (map 725)");
    DC_LOAD(AddSC_instance_stonecore);
    DC_LOAD(AddSC_stonecore);
    DC_LOAD(AddSC_boss_corborus);
    DC_LOAD(AddSC_boss_slabhide);
    DC_LOAD(AddSC_boss_ozruk);
    DC_LOAD(AddSC_boss_high_priestess_azil);

    LogSection("Lost City of the Tol'vir Dungeon (map 755)");
    DC_LOAD(AddSC_instance_lost_city_of_the_tolvir);
    DC_LOAD(AddSC_lost_city_of_the_tolvir);
    DC_LOAD(AddSC_boss_general_husam);
    DC_LOAD(AddSC_boss_lockmaw_and_augh);
    DC_LOAD(AddSC_boss_high_prophet_barim);
    DC_LOAD(AddSC_boss_siamat);

    LogSection("Halls of Origination Dungeon (map 644)");
    DC_LOAD(AddSC_instance_halls_of_origination);
    DC_LOAD(AddSC_halls_of_origination);
    DC_LOAD(AddSC_boss_temple_guardian_anhuur);
    DC_LOAD(AddSC_boss_earthrager_ptah);
    DC_LOAD(AddSC_boss_anraphet);
    DC_LOAD(AddSC_boss_isiset);
    DC_LOAD(AddSC_boss_ammunae);
    DC_LOAD(AddSC_boss_setesh);
    DC_LOAD(AddSC_boss_rajh);

    LogSection("Grim Batol Dungeon (map 670)");
    DC_LOAD(AddSC_instance_grim_batol);
    DC_LOAD(AddSC_grim_batol);
    DC_LOAD(AddSC_boss_general_umbriss);
    DC_LOAD(AddSC_boss_forgemaster_throngus);
    DC_LOAD(AddSC_boss_drahga_shadowburner);
    DC_LOAD(AddSC_boss_erudax);

    LogSection("The Vortex Pinnacle Dungeon (map 657)");
    DC_LOAD(AddSC_instance_vortex_pinnacle);
    DC_LOAD(AddSC_vortex_pinnacle);
    DC_LOAD(AddSC_boss_grand_vizier_ertan);
    DC_LOAD(AddSC_boss_altairus);
    DC_LOAD(AddSC_boss_asaad);

    LogSection("Blackrock Caverns Dungeon (map 645)");
    DC_LOAD(AddSC_instance_blackrock_caverns);
    DC_LOAD(AddSC_blackrock_caverns);
    DC_LOAD(AddSC_boss_romogg_bonecrusher);
    DC_LOAD(AddSC_boss_corla_herald_of_twilight);
    DC_LOAD(AddSC_boss_karsh_steelbender);
    DC_LOAD(AddSC_boss_beauty);
    DC_LOAD(AddSC_boss_ascendant_lord_obsidius);

    LogSection("Throne of the Four Winds Raid (map 754)");
    DC_LOAD(AddSC_instance_throne_of_the_four_winds);
    DC_LOAD(AddSC_throne_of_the_four_winds);
    DC_LOAD(AddSC_boss_conclave_of_wind);
    DC_LOAD(AddSC_boss_alakir);

    LogSection("The Bastion of Twilight Raid (map 671)");
    DC_LOAD(AddSC_instance_bastion_of_twilight);
    DC_LOAD(AddSC_bastion_of_twilight);
    DC_LOAD(AddSC_boss_halfus_wyrmbreaker);
    DC_LOAD(AddSC_boss_theralion_and_valiona);
    DC_LOAD(AddSC_boss_ascendant_council);
    DC_LOAD(AddSC_boss_chogall);
    DC_LOAD(AddSC_boss_sinestra);

    LogSection("Castle Nathria Raid (map 2296)");
    DC_LOAD(AddSC_instance_castle_nathria);
    DC_LOAD(AddSC_zone_castle_nathria);
    DC_LOAD(AddSC_boss_shriekwing);
    DC_LOAD(AddSC_boss_huntsman_altimor);
    DC_LOAD(AddSC_boss_hungering_destroyer);
    DC_LOAD(AddSC_boss_sun_kings_salvation);
    DC_LOAD(AddSC_boss_artificer_xymox);
    DC_LOAD(AddSC_boss_lady_inerva_darkvein);
    DC_LOAD(AddSC_boss_council_of_blood);
    DC_LOAD(AddSC_boss_sludgefist);
    DC_LOAD(AddSC_boss_stone_legion_generals);
    DC_LOAD(AddSC_boss_sire_denathrius);

    LogSection("Mount Hyjal Downport (map 750)");
    DC_LOAD(AddSC_dc_mount_hyjal_ported);
    DC_LOAD(AddSC_dc_molten_front);
    DC_LOAD(AddSC_dc_felwood_cata);
    DC_LOAD(AddSC_dc_darkshore_cata);
    DC_LOAD(AddSC_dc_azshara_cata);
    DC_LOAD(AddSC_dc_ashenvale_cata);

    LogSection("Plaguelands Downport (map 751)");
    DC_LOAD(AddSC_dc_western_plaguelands);
    DC_LOAD(AddSC_dc_silverpine_high_command);
    DC_LOAD(AddSC_dc_silverpine_fenris_isle);
    DC_LOAD(AddSC_dc_silverpine_sepulcher);
    DC_LOAD(AddSC_dc_silverpine_ruins);
    DC_LOAD(AddSC_dc_silverpine_battlefront);
    DC_LOAD(AddSC_dc_silverpine_cities_in_dust);

    LogSection("Uldum Downport (map 752)");
    DC_LOAD(AddSC_dc_uldum_quest_items);

    LogSection("Pandaria (map 870)");
    DC_LOAD(AddDCPandariaScripts);

    LogSection("Broken Isles (map 1220)");
    DC_LOAD(AddDCBrokenIslesScripts);

    LogSection("Worldforged Pickups (maps 750 / 751)");
    DC_LOAD(AddSC_dc_worldforged_pickups);

    LogSection("Blackfathom Deeps (Ashenvale) - map 820");
    DC_LOAD(AddSC_instance_bfd_ashenvale);

    LogSection("Turtle instances - Timbermaw 819 / Crescent Grove 823 / Emerald Sanctum 824");
    DC_LOAD(AddSC_instance_timbermaw_hold);
    DC_LOAD(AddDCNaxx40Scripts);
    DC_LOAD(AddDCShadowfangKeepCataScripts);
    DC_LOAD(AddDCStratholmeScripts);
    DC_LOAD(AddDCScholomanceScripts);
    DC_LOAD(AddDCGilneasCityScripts);
    DC_LOAD(AddDCScarletCitadelScripts);
    DC_LOAD(AddSC_instance_crescent_grove);
    DC_LOAD(AddSC_instance_emerald_sanctum);
    DC_LOAD(AddSC_boss_timbermaw_hold);
    DC_LOAD(AddSC_boss_crescent_grove);
    DC_LOAD(AddSC_boss_emerald_sanctum);

    LogSection("Heirloom System");
    DC_LOAD(AddSC_heirloom_scaling_255);
    DC_LOAD(AddSC_go_heirloom_cache);

    LogSection("AoE Loot System");
    DC_LOAD(AddSC_dc_aoeloot_unified);

    LogSection("QOL Scripts");
    DC_LOAD(AddSC_dc_questgiver_status_override_qol);
    DC_LOAD(AddSC_dc_looter_pet_qol);
    DC_LOAD(AddSC_dc_breaking_news_qol);
    DC_LOAD(AddSC_dc_vendor_item_cache_prime_qol);
    DC_LOAD(AddSC_dc_paged_collection_vendor_qol);

    LogSection("Rare Respawn Announcer");
    DC_LOAD(AddSC_dc_rare_spawn_announce);
    DC_LOAD(AddSC_dc_rare_loot);

    LogSection("Hotspots System");
    // AddSC_ac_hotspots also registers hotspot command handlers.
    DC_LOAD(AddSC_ac_hotspots);
    DC_LOAD(AddSC_spell_hotspot_buff_800001);

    LogSection("Battle for Gilneas");
    DC_LOAD(AddBattleForGilneasScripts);

    LogSection("Later Expansion Arenas");
    DC_LOAD(AddSC_dc_arenas);

    LogSection("Hinterland Battleground System");
    DC_LOAD(AddSC_npc_thrall_hinterlandbg);
    DC_LOAD(AddSC_hinterlandbg_Varian_wrynn);
    DC_LOAD(AddSC_hl_scoreboard);
    // NOTE: the HLBG addon handler (AddSC_dc_addon_hlbg) is loaded via
    // AddDCAddonExtensionScripts() below - registering it here as well created
    // two HLBGLiveNativeServerScript instances, double-handling every live
    // snapshot request.
    DC_LOAD(AddSC_npc_hinterlands_battlemaster);
    DC_LOAD(AddSC_hlbg_movement_handler);
    // Registers the HLBG context with the unified spectator core (the
    // registry singleton makes this safe before the core scripts load).
    DC_LOAD(AddSC_dc_hlbg_spectator);

    LogSection("Challenge Mode System");
    DC_LOAD(AddSC_dc_challenge_modes);
    DC_LOAD(AddSC_challenge_mode_scripts);
    DC_LOAD(AddSC_dc_challenge_mode_equipment_restrictions);
    DC_LOAD(AddSC_dc_challenge_mode_enforcement);
    DC_LOAD(AddSC_spell_challenge_mode_auras);

    LogSection("Prestige System");
    DC_LOAD(AddSC_dc_prestige_system);
    DC_LOAD(AddSC_dc_prestige_spells);
    DC_LOAD(AddSC_dc_prestige_alt_bonus);
    DC_LOAD(AddSC_dc_prestige_challenges);
    DC_LOAD(AddSC_spell_prestige_alt_bonus_aura);
    DC_LOAD(AddSC_dc_prestige_talents);
    DC_LOAD(AddSC_dc_talent_point_cap);

    LogSection("Custom Achievements System");
    DC_LOAD(AddSC_dc_achievements);

    LogSection("Cataclysm Item Set Bonuses");
    // Gives the SPELL_AURA_DUMMY set bonuses their behaviour; the rest of the
    // Cata set import is pure data in itemset_dbc / spell_dbc. Bound to spells
    // via `spell_script_names` (14_cata_itemset_script_bindings.sql).
    DC_LOAD(AddSC_dc_cata_itemset_bonuses);

    LogSection("Item Upgrade System");
    DC_LOAD(AddSC_ItemUpgradeManager);
    DC_LOAD(AddSC_ItemUpgradeMechanicsImpl);
    DC_LOAD(AddSC_ItemUpgradeVendor);
    DC_LOAD(AddSC_ItemUpgradeCurator);
    DC_LOAD(AddSC_ItemUpgradeSeasonal);
    DC_LOAD(AddSC_ItemUpgradeExchange);
    DC_LOAD(AddSC_ItemUpgradeTokenHooks);
    DC_LOAD(AddSC_ItemUpgradeProcScaling);
    // Applies ItemUpgradeState::stat_multiplier to equipped items; without
    // this registration upgrades consume currency but grant no stats.
    DC_LOAD(AddSC_ItemUpgradeStatApplication);
    // Publishes the server-side upgrade façade (game lib) that mod-playerbots
    // drives; without it bots earn the currencies but can never spend them.
    DC_LOAD(AddSC_ItemUpgradeApiProvider);

    LogSection("Random Enchants System");
    DC_LOAD(AddSC_dc_random_enchants);
    // Paid reroll / add-a-line for the item upgrade window; its UPG handlers are
    // registered with the other addon modules (dc_addon_enchant_reroll.cpp).
    DC_LOAD(AddSC_dc_random_enchants_reroll);

    LogSection("Unified Spectator Core");
    // Owns the spectator live-snapshot opcode pair and logout cleanup;
    // must register before M+/Duels/HLBG plug their contexts in.
    DC_LOAD(AddSC_dc_spectator_core);

    LogSection("Mythic+ Dungeon System");
    // AddMythicPlusScripts loads core, portal, vault, vendors, and keystone item.
    DC_LOAD(AddMythicPlusScripts);
    DC_LOAD(AddSC_dc_mythic_spectator);

    LogSection("Seasonal Reward System");
    DC_LOAD(AddSC_SeasonalRewardScripts);
    DC_LOAD(AddSC_DCWeeklyResetHub);

    LogSection("Phased Duels System");
    DC_LOAD(AddSC_dc_phased_duels);

    LogSection("Addon Extension System");
    // Includes collection, teleports, QoS, group-finder, and module handlers.
    DC_LOAD(AddDCAddonExtensionScripts);

    LogSection("First-Start and Account-Wide Systems");
    DC_LOAD(AddSC_dc_firststart);
    DC_LOAD(AddSC_dc_path);
    DC_LOAD(AddSC_dc_accountwide_reputation);
    DC_LOAD(AddSC_dc_accountwide_friendlist);
    DC_LOAD(AddSC_dc_accountwide_achievements);
    DC_LOAD(AddSC_dc_accountwide_maintenance);

    LogSection("GOMove System");
    DC_LOAD(AddSC_GOMove_commandscript);

    LogSection("Collection System");
    // The addon handler itself is loaded through AddDCAddonExtensionScripts;
    // this is the data-driven quest/achievement collectible reward layer.
    DC_LOAD(AddSC_dc_collection_rewards);

    LogSection("Cross-System Integration Framework");
    DC_LOAD(AddSC_dc_cross_system_scripts);
    DC_LOAD(AddSC_dc_quest_phase_layer);
    DC_LOAD(AddSC_dc_new_client_maps);

    LogSection("Guild Housing System");
    // AddGuildHouseScripts also loads AddGuildHouseNpcScripts internally.
    DC_LOAD(AddGuildHouseScripts);
    DC_LOAD(AddGuildHouseButlerScripts);
    DC_LOAD(AddSC_dc_guildhouse_decorations);
    DC_LOAD(AddSC_dc_guildhouse_instance);
    DC_LOAD(AddSC_dc_dalaran_guard);
    DC_LOAD(AddSC_dc_dalaran_manabonk);

    LogSection("Dungeon Quest System (late-load stage)");
    DC_LOAD(AddSC_DungeonQuestSystem);
    DC_LOAD(AddSC_DungeonQuestMasterFollower);
    DC_LOAD(AddSC_npc_universal_quest_master);

    LogSection("DC Commands (unified .dc command hub)");
    DC_LOAD(AddSC_dc_accountwide_commandscript);
    DC_LOAD(AddSC_dc_addons_commandscript);
    DC_LOAD(AddSC_dc_dungeonquests_commandscript);
    DC_LOAD(AddSC_dc_hinterland_bg_commandscript);
    DC_LOAD(AddSC_dc_layer_commandscript);
    DC_LOAD(AddSC_dc_mythic_plus_commandscript);
    DC_LOAD(AddSC_dc_seasonal_rewards_commandscript);
    DC_LOAD(AddSC_dc_prestige_commandscript);
    DC_LOAD(AddSC_dc_item_upgrade_commandscript);
    DC_LOAD(AddSC_dc_repair_commandscript);
    DC_LOAD(AddSC_cs_dc_guildhouse);
    // Hotspot commands are loaded in AddSC_ac_hotspots.
    DC_LOAD(AddSC_dc_stresstest);
    DC_LOAD(AddSC_dc_challenge_modes_commandscript);
    DC_LOAD(AddSC_dc_worldboss_commandscript);
    DC_LOAD(AddSC_dc_collection_commands);
    DC_LOAD(AddSC_dc_path_commandscript);
    DC_LOAD(AddSC_dc_pets_commandscript);

    // Gameplay scenario test harness (.dca test run <file.json>); off unless DC.GameplayTest.Enable = 1.
    DC_LOAD(AddSC_dc_gameplay_test);

    // Lab tools: client probe relay (.dca probe) and in-game bug reports to a spool file; both off by default.
    DC_LOAD(AddSC_dc_lab_probe);
    DC_LOAD(AddSC_dc_bug_report);

    // Account-wide flight paths, third profession slot, personal XP rate (.dc xp).
    DC_LOAD(AddSC_dc_accountwide_taxi);
    DC_LOAD(AddSC_dc_third_profession);
    DC_LOAD(AddSC_dc_xp_rate);

    // Release level cap (DC.LevelCap.Max, off by default): experience stops at the current Pandaria release's cap.
    DC_LOAD(AddSC_dc_release_level_cap);

    // Professions above Grand Master (ranks 7-10, skill 750 at level 160): rank rewards, fishing skill-ups.
    DC_LOAD(AddSC_dc_professions);

    // Well Rested (spell 800030): 10 minutes in an inn gives +10% kill and quest XP for 2 hours of play time.
    DC_LOAD(AddSC_dc_well_rested);

    // Map flight licenses for maps 750/751 (DC.FlightLicense.*): fly gate, +50% mount speed, account-wide pool.
    DC_LOAD(AddSC_dc_flight_license);

    // Mount speed from the Riding skill, and every mount speed bonus stacking (DC.MountSpeed.*).
    DC_LOAD(AddSC_dc_mount_speed);

    // Battle resurrection charges and checkpoint release (DC.BattleRes.*, DC.CheckpointRelease.*); registers its
    // internal scripts itself.
    DC_LOAD(AddSC_dc_dungeon_qol);

    // Raid boss health and bonus loot by headcount on DC custom raids (DC.RaidFlex.*).
    DC_LOAD(AddSC_dc_raid_flex);

    // Boss kit (dc_boss_kit table) and the Mythic+ trash spell cap; the cap changes damage, so before the meter.
    DC_LOAD(AddSC_dc_boss_kit);

    // Keep this last: its damage hook must run after every script that changes damage (Mythic+ scaling).
    DC_LOAD(AddSC_dc_combat_meter);

#undef DC_LOAD

    LOG_INFO("scripts.dc", "==============================================================");
    LOG_INFO(
        "scripts.dc",
        "DarkChaos: DC script loader complete (loaded: {}, failed: {})",
        loadedCount,
        failedCount);
    LOG_INFO("scripts.dc", "==============================================================");
}
