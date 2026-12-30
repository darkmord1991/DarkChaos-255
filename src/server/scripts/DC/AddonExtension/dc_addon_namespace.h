/*
 * Dark Chaos - Unified Addon Communication Namespace
 * =====================================================
 *
 * This header defines the unified DCAddon namespace for all client-server
 * addon communication in Dark Chaos.
 *
 * Architecture:
 * - All DC addon messages use the unified "DC" prefix
 * - Subsystems are identified by MODULE byte in the message
 * - Coexists with AIO (SAIO/CAIO) without conflict
 *
 * Message Format:
 * Simple: DC|MODULE|OPCODE|DATA1|DATA2|...
 * JSON:   DC|MODULE|OPCODE|J|{"key":"value",...}
 *
 * Where MODULE is one of:
 * - AOE  (AOE Loot system)
 * - SPEC (Mythic+ Spectator)
 * - UPG  (Item Upgrade)
 * - HLBG (Hinterland BG)
 * - DUEL (Phased Duels)
 * - MPLUS (Mythic+ general)
 * - PRES (Prestige system)
 * - SEAS (Seasonal system)
 *
 * Copyright (C) 2024 Dark Chaos Development Team
 */

#ifndef DC_ADDON_NAMESPACE_H
#define DC_ADDON_NAMESPACE_H

// Core headers expected to be provided by PCH or including file
#include <string>
#include <string_view>
#include <vector>
#include <chrono>
#include <functional>
#include <unordered_map>
#include <sstream>
#include <iomanip>
#include <cmath>

class Player;
class WorldSession;
class WorldPacket;
class QueryCallback;
#include <cctype>
#include <charconv>
#include <cstdlib>
#include <limits>
#include <map>
#include <source_location>
#include <utility>

namespace DCAddon
{
    // ========================================================================
    // CONSTANTS
    // ========================================================================

    // The unified DC addon prefix - ALL DC messages use this
    constexpr char const* DC_PREFIX = "DC";

    // Message delimiter
    constexpr char DELIMITER = '|';

    // JSON marker for detecting JSON payloads
    constexpr char const* JSON_MARKER = "J";

    // WoW 3.3.5a message limits
    constexpr uint32 MAX_CLIENT_MSG_SIZE = 255;
    constexpr uint32 MAX_SERVER_MSG_SIZE = 2560;

    // Module identifiers (first field after prefix)
    namespace Module
    {
        constexpr char const* AOE_LOOT      = "AOE";
        constexpr char const* SPECTATOR     = "SPEC";
        constexpr char const* UPGRADE       = "UPG";
        constexpr char const* HINTERLAND    = "HLBG";
        constexpr char const* HINTERLAND_BG = "HLBG";  // Alias
        constexpr char const* PHASED_DUELS  = "DUEL";
        constexpr char const* MYTHIC_PLUS   = "MPLUS";
        constexpr char const* PRESTIGE      = "PRES";
        constexpr char const* SEASONAL      = "SEAS";
        constexpr char const* CORE          = "CORE";   // Handshake, version check
        constexpr char const* HOTSPOT       = "SPOT";   // Hotspot/XP zones
        constexpr char const* LEADERBOARD   = "LBRD";   // Unified leaderboards
        constexpr char const* WELCOME       = "WELC";   // First-start/welcome system
        constexpr char const* GROUP_FINDER  = "GRPF";   // Group Finder (M+, Raid Finder)
        constexpr char const* GOMOVE        = "GOMV";   // GOMove Object Mover
        constexpr char const* NPCMOVE       = "NPCM";   // NPC Mover
        constexpr char const* TELEPORTS     = "TELE";   // Teleport system
        constexpr char const* EVENTS        = "EVNT";   // Dynamic events (invasions, rifts, etc.)
        constexpr char const* WORLD         = "WRLD";   // World Content (world bosses, hotspots, rares)
        constexpr char const* COLLECTION    = "COLL";   // Collection System (mounts, pets, toys, transmog, etc.)
        constexpr char const* QOS           = "QOS";    // Quality of Service (QoL settings, tooltips, automation)
        constexpr char const* DECORATION    = "DECO";   // Guild house decorations (player-facing placement)
        constexpr char const* GRAVEYARD     = "GRVY";   // Return-to-graveyard button (death helper)
        constexpr char const* QUEST_POPUPS  = "QPOP";   // Auto-quest offer / remote turn-in popups (retail-style)
        constexpr char const* BEASTMASTER   = "BEAST";  // Hunter pet catalog (browse + preview + adopt)
        constexpr char const* MAP_POI       = "MPOI";   // World-map POI markers (flight masters, ...)
        constexpr char const* QUEST_NAV     = "QNAV";   // Quest navigation data (kill-entry highlights, live coord resolve)
        constexpr char const* ENCOUNTERS    = "DENC";   // Dungeon/raid boss tracker (DungeonEncounter.dbc driven)
        constexpr char const* TALENTS       = "TLNT";   // Talent builds (DC-Talents: free retail-style apply/respec)
        constexpr char const* PATH          = "PATH";   // Path of Chaos (account task book paying Shop Points)
        constexpr char const* PROFESSIONS   = "PROF";   // Professions 80-160 (recipe counter, weekly boards, titles)
        constexpr char const* WORLD_QUESTS  = "WQST";   // World quests (DC-WorldQuests: pins, fields, rewards)
        constexpr char const* PETS          = "PETS";   // Class pets (DC-CharacterFrame: the hunter's stable, favourites)
        constexpr char const* LAYERS        = "LAYR";   // Layers of a continent (DC-QOS, DC-InfoBar; DC-GM: server load)
    }

    // ========================================================================
    // OPCODES BY MODULE
    // ========================================================================

    namespace Opcode
    {
        // Core/Handshake opcodes
        namespace Core
        {
            constexpr uint8 CMSG_HANDSHAKE         = 0x01;  // Client says hello
            constexpr uint8 CMSG_VERSION_CHECK     = 0x02;  // Reserved, no handler
            constexpr uint8 CMSG_FEATURE_QUERY     = 0x03;  // Client asks what's enabled

            constexpr uint8 SMSG_HANDSHAKE_ACK     = 0x10;  // Server acknowledges
            constexpr uint8 SMSG_VERSION_RESULT    = 0x11;  // Reserved, never sent
            constexpr uint8 SMSG_FEATURE_LIST      = 0x12;  // Server sends enabled features
            constexpr uint8 SMSG_RELOAD_UI         = 0x13;  // Server tells client to reload
            constexpr uint8 SMSG_SERVER_CONTEXT    = 0x14;  // Season/phase server context
            constexpr uint8 SMSG_CROSS_EVENT       = 0x15;  // CrossSystem event broadcast
            constexpr uint8 SMSG_PERMISSION_DENIED = 0x1E;  // Permission denied specific
            constexpr uint8 SMSG_ERROR             = 0x1F;  // Error response (Generic)
        }

        // AOE Loot opcodes
        namespace AOE
        {
            constexpr uint8 CMSG_TOGGLE_ENABLED    = 0x01;
            constexpr uint8 CMSG_SET_QUALITY       = 0x02;
            constexpr uint8 CMSG_GET_STATS         = 0x03;
            constexpr uint8 CMSG_SET_AUTO_SKIN     = 0x04;
            constexpr uint8 CMSG_SET_RANGE         = 0x05;
            constexpr uint8 CMSG_GET_SETTINGS      = 0x06;
            constexpr uint8 CMSG_IGNORE_ITEM       = 0x07;
            constexpr uint8 CMSG_GET_QUALITY_STATS = 0x08;  // Request quality breakdown
            constexpr uint8 CMSG_SET_SETTING       = 0x09;  // Generic {key, value} setting (incl. looter pet)

            constexpr uint8 SMSG_STATS             = 0x10;
            constexpr uint8 SMSG_SETTINGS_SYNC     = 0x11;
            constexpr uint8 SMSG_LOOT_RESULT       = 0x12;
            constexpr uint8 SMSG_GOLD_COLLECTED    = 0x13;
            constexpr uint8 SMSG_QUALITY_STATS     = 0x14;  // Quality breakdown response
        }

        // GOMove opcodes
        namespace GOMove
        {
            constexpr uint8 CMSG_REQUEST_MOVE      = 0x01; // Standard move/spawn commands
            constexpr uint8 CMSG_REQUEST_SEARCH    = 0x02; // Search for objects
            constexpr uint8 CMSG_REQUEST_TELE_SYNC = 0x03; // Request teleport list

            constexpr uint8 SMSG_MOVE_RESULT       = 0x10; // Result of move/spawn
            constexpr uint8 SMSG_SEARCH_RESULT     = 0x11; // Search results
            constexpr uint8 SMSG_TELE_LIST         = 0x12; // Teleport list data
        }

        // NPCMove opcodes
        namespace NPCMove
        {
            constexpr uint8 CMSG_REQUEST_MOVE      = 0x01; // Standard move/spawn commands

            constexpr uint8 SMSG_MOVE_RESULT       = 0x10; // Result of move/spawn
        }

        // Spectator opcodes
        namespace Spec
        {
            constexpr uint8 CMSG_REQUEST_SPECTATE  = 0x01;
            constexpr uint8 CMSG_STOP_SPECTATE     = 0x02;
            constexpr uint8 CMSG_LIST_RUNS         = 0x03;
            constexpr uint8 CMSG_SET_HUD_OPTION    = 0x04;
            constexpr uint8 CMSG_SWITCH_TARGET     = 0x05;

            constexpr uint8 SMSG_SPECTATE_START    = 0x10;
            constexpr uint8 SMSG_SPECTATE_STOP     = 0x11;
            constexpr uint8 SMSG_RUN_LIST          = 0x12;
            constexpr uint8 SMSG_HUD_UPDATE        = 0x13;
            constexpr uint8 SMSG_PLAYER_STATS      = 0x14;
            constexpr uint8 SMSG_BOSS_UPDATE       = 0x15;
            constexpr uint8 SMSG_TIMER_SYNC        = 0x16;
            constexpr uint8 SMSG_DEATH_COUNT       = 0x17;
        }

        // Item Upgrade opcodes
        namespace Upgrade
        {
            constexpr uint8 CMSG_GET_ITEM_INFO     = 0x01;
            constexpr uint8 CMSG_DO_UPGRADE        = 0x02;
            constexpr uint8 CMSG_LIST_UPGRADEABLE  = 0x03;
            constexpr uint8 CMSG_GET_COSTS         = 0x04;
            constexpr uint8 CMSG_PACKAGE_SELECT    = 0x05;  // Heirloom package selection
            constexpr uint8 CMSG_HEIRLOOM_QUERY    = 0x06;  // Query heirloom state
            constexpr uint8 CMSG_HEIRLOOM_UPGRADE  = 0x07;  // Upgrade heirloom item
            constexpr uint8 CMSG_GET_PACKAGES      = 0x08;  // Request available packages
            constexpr uint8 CMSG_GET_TIER_CONFIG   = 0x09;  // Request authoritative tier cache data

            constexpr uint8 SMSG_ITEM_INFO         = 0x10;
            constexpr uint8 SMSG_UPGRADE_RESULT    = 0x11;
            constexpr uint8 SMSG_UPGRADEABLE_LIST  = 0x12;
            constexpr uint8 SMSG_COST_INFO         = 0x13;
            constexpr uint8 SMSG_CURRENCY_UPDATE   = 0x14;
            constexpr uint8 SMSG_PACKAGE_SELECTED  = 0x15;  // Confirm package selection
            constexpr uint8 SMSG_HEIRLOOM_INFO     = 0x16;  // Heirloom state response
            constexpr uint8 SMSG_HEIRLOOM_RESULT   = 0x17;  // Heirloom upgrade result
            constexpr uint8 SMSG_PACKAGE_LIST      = 0x18;  // List of available packages
            constexpr uint8 SMSG_TIER_CONFIG       = 0x19;  // Authoritative tier cache snapshot

            // Transmutation Opcodes
            constexpr uint8 CMSG_GET_TRANSMUTE_INFO = 0x20; // Get recipes and status
            constexpr uint8 CMSG_DO_TRANSMUTE       = 0x21; // Perform transmutation

            constexpr uint8 SMSG_TRANSMUTE_INFO     = 0x30; // Recipes, rates, status
            constexpr uint8 SMSG_TRANSMUTE_RESULT   = 0x31; // Result of operation
            constexpr uint8 SMSG_OPEN_TRANSMUTE_UI  = 0x32; // Open the UI

            // Random enchant reroll (dc_addon_enchant_reroll.cpp)
            constexpr uint8 CMSG_GET_ENCHANT_INFO   = 0x22; // An item's rolled lines, prices, balance
            constexpr uint8 CMSG_DO_ENCHANT_REROLL  = 0x23; // Reroll a line, reroll all, or add a line

            constexpr uint8 SMSG_ENCHANT_INFO       = 0x33; // Answer to CMSG_GET_ENCHANT_INFO
            constexpr uint8 SMSG_ENCHANT_RESULT     = 0x34; // Answer to CMSG_DO_ENCHANT_REROLL
        }

        // Phased Duels opcodes
        namespace Duel
        {
            constexpr uint8 CMSG_GET_STATS         = 0x01;
            constexpr uint8 CMSG_GET_LEADERBOARD   = 0x02;
            constexpr uint8 CMSG_SPECTATE_DUEL     = 0x03;

            constexpr uint8 SMSG_STATS             = 0x10;
            constexpr uint8 SMSG_LEADERBOARD       = 0x11;
            constexpr uint8 SMSG_DUEL_START        = 0x12;
            constexpr uint8 SMSG_DUEL_END          = 0x13;
            constexpr uint8 SMSG_DUEL_UPDATE       = 0x14;
        }

        // Mythic+ opcodes
        namespace MPlus
        {
            constexpr uint8 CMSG_GET_KEY_INFO      = 0x01;
            constexpr uint8 CMSG_GET_AFFIXES       = 0x02;
            constexpr uint8 CMSG_GET_BEST_RUNS     = 0x03;
            constexpr uint8 CMSG_GET_KEYSTONE_LIST = 0x04;  // Request canonical keystone item IDs
            constexpr uint8 CMSG_REQUEST_HUD       = 0x05;  // Request HUD snapshot (force refresh)
            constexpr uint8 CMSG_GET_VAULT_INFO    = 0x06;  // Request Great Vault info
            constexpr uint8 CMSG_CLAIM_VAULT_REWARD = 0x07; // Claim a vault reward
            constexpr uint8 CMSG_KEYSTONE_RESPONSE = 0x08;  // Ready/decline pending Font of Power activation
            constexpr uint8 CMSG_KEYSTONE_CANCEL   = 0x09;  // Cancel pending Font of Power activation

            constexpr uint8 SMSG_KEY_INFO          = 0x10;
            constexpr uint8 SMSG_AFFIXES           = 0x11;
            constexpr uint8 SMSG_BEST_RUNS         = 0x12;
            constexpr uint8 SMSG_RUN_START         = 0x13;
            constexpr uint8 SMSG_RUN_END           = 0x14;
            constexpr uint8 SMSG_TIMER_UPDATE      = 0x15;  // HUD updates (periodic + on-demand)
            constexpr uint8 SMSG_OBJECTIVE_UPDATE  = 0x16;
            constexpr uint8 SMSG_KEYSTONE_LIST     = 0x17;  // Server -> Client: JSON list of keystone item IDs
            constexpr uint8 SMSG_VAULT_INFO        = 0x18;  // Great Vault info (JSON)
            constexpr uint8 SMSG_CLAIM_VAULT_RESULT = 0x19; // Claim result
            constexpr uint8 SMSG_VAULT_AVAILABLE   = 0x1A;  // Login reminder: unclaimed Vault reward
            constexpr uint8 SMSG_KEYSTONE_ACTIVATE = 0x50;  // Open keystone activation / ready-check UI
            constexpr uint8 SMSG_KEYSTONE_STATUS   = 0x51;  // Pending activation ready-state update
            constexpr uint8 SMSG_KEYSTONE_COUNTDOWN = 0x52; // Pending activation countdown started
            constexpr uint8 SMSG_KEYSTONE_CANCEL   = 0x53;  // Pending activation cancelled

            // =================================================================
            // Mythic+ Token Vendor UI (NPC-driven)
            // =================================================================
            // Note: These are UI helpers around dc_mythicplus_token_vendor.cpp
            constexpr uint8 SMSG_TOKEN_VENDOR_OPEN   = 0x80; // Server -> Client: open vendor UI + initial state
            constexpr uint8 CMSG_TOKEN_VENDOR_CHOICES = 0x81; // Client -> Server: request item choices for ilvl+slot
            constexpr uint8 SMSG_TOKEN_VENDOR_CHOICES = 0x82; // Server -> Client: item choices response
            constexpr uint8 CMSG_TOKEN_VENDOR_BUY     = 0x83; // Client -> Server: purchase selected item
            constexpr uint8 SMSG_TOKEN_VENDOR_RESULT  = 0x84; // Server -> Client: purchase result + refreshed counts
            constexpr uint8 CMSG_TOKEN_VENDOR_EXCHANGE = 0x85; // Client -> Server: token<->essence exchange
            constexpr uint8 SMSG_TOKEN_VENDOR_STATE   = 0x86; // Server -> Client: refreshed essence/tokens counts

            // =================================================================
            // Seasonal Dungeon Teleporter UI (NPC-driven)
            // =================================================================
            // Note: These are UI helpers around dc_mythicplus_portal_selector.cpp
            constexpr uint8 SMSG_SEASONAL_PORTAL_OPEN  = 0x90; // Server -> Client: open seasonal teleporter UI
            constexpr uint8 CMSG_SEASONAL_PORTAL_TELEPORT = 0x91; // Client -> Server: teleport request
            constexpr uint8 SMSG_SEASONAL_PORTAL_RESULT = 0x92; // Server -> Client: teleport result
        }

        // Prestige opcodes
        namespace Prestige
        {
            constexpr uint8 CMSG_GET_INFO          = 0x01;
            constexpr uint8 CMSG_GET_BONUSES       = 0x02;
            constexpr uint8 CMSG_GET_TALENTS       = 0x03;
            constexpr uint8 CMSG_LEARN_TALENT      = 0x04; // {id}
            constexpr uint8 CMSG_RESET_TALENTS     = 0x05;
            constexpr uint8 CMSG_GET_CHALLENGES    = 0x06;
            constexpr uint8 CMSG_GET_REWARDS       = 0x07;
            constexpr uint8 CMSG_CLAIM_REWARD      = 0x08; // {threshold}
            constexpr uint8 CMSG_APPLY_TALENTS     = 0x09; // {ranks:[{id,rank}]}

            constexpr uint8 SMSG_INFO              = 0x10;
            constexpr uint8 SMSG_BONUSES           = 0x11;
            constexpr uint8 SMSG_LEVEL_UP          = 0x12;
            constexpr uint8 SMSG_TALENTS           = 0x13;
            constexpr uint8 SMSG_TALENT_RESULT     = 0x14; // {ok, action, error}
            constexpr uint8 SMSG_CHALLENGES        = 0x15;
            constexpr uint8 SMSG_REWARDS           = 0x16;
            constexpr uint8 SMSG_CHALLENGE_EARNED  = 0x17; // {id, points, accountPoints}
        }

        // Seasonal opcodes
        namespace Season
        {
            constexpr uint8 CMSG_GET_CURRENT       = 0x01;
            constexpr uint8 CMSG_GET_REWARDS       = 0x02;
            constexpr uint8 CMSG_GET_PROGRESS      = 0x03;

            constexpr uint8 SMSG_CURRENT_SEASON    = 0x10;
            constexpr uint8 SMSG_REWARDS           = 0x11;
            constexpr uint8 SMSG_PROGRESS          = 0x12;
            constexpr uint8 SMSG_SEASON_END        = 0x13;
        }

        // Hotspot opcodes (XP bonus zones)
        namespace Hotspot
        {
            // Client-side reference: Custom/Client addons needed/DC-AddonProtocol/DCAddonProtocol.lua
            // Keep these aligned with the Lua wrapper opcodes.
            constexpr uint8 CMSG_GET_LIST          = 0x01;
            constexpr uint8 CMSG_GET_INFO          = 0x02;
            constexpr uint8 CMSG_TELEPORT          = 0x03;
            constexpr uint8 CMSG_TOGGLE_PINS       = 0x04;

            constexpr uint8 SMSG_HOTSPOT_LIST      = 0x10;
            constexpr uint8 SMSG_HOTSPOT_INFO      = 0x11;
            constexpr uint8 SMSG_HOTSPOT_SPAWN     = 0x12;
            constexpr uint8 SMSG_HOTSPOT_EXPIRE    = 0x13;
            constexpr uint8 SMSG_TELEPORT_RESULT   = 0x14;
        }

        // Hinterland BG opcodes
        namespace HLBG
        {
            constexpr uint8 CMSG_REQUEST_STATUS    = 0x01;
            constexpr uint8 CMSG_REQUEST_RESOURCES = 0x02;
            constexpr uint8 CMSG_REQUEST_OBJECTIVE = 0x03;
            constexpr uint8 CMSG_QUICK_QUEUE       = 0x04;
            constexpr uint8 CMSG_LEAVE_QUEUE       = 0x05;
            constexpr uint8 CMSG_REQUEST_STATS     = 0x06;
            constexpr uint8 CMSG_SPECTATE          = 0x07;  // join/leave HLBG spectating

            constexpr uint8 SMSG_STATUS            = 0x10;
            constexpr uint8 SMSG_RESOURCES         = 0x11;
            constexpr uint8 SMSG_OBJECTIVE         = 0x12;
            constexpr uint8 SMSG_QUEUE_UPDATE      = 0x13;
            constexpr uint8 SMSG_TIMER_SYNC        = 0x14;
            constexpr uint8 SMSG_TEAM_SCORE        = 0x15;
            constexpr uint8 SMSG_STATS             = 0x16;
            constexpr uint8 SMSG_AFFIX_INFO        = 0x17;
            constexpr uint8 SMSG_MATCH_END         = 0x18;
        }

        // Guild house decoration opcodes
        namespace Decoration
        {
            constexpr uint8 CMSG_GET_CATALOG       = 0x01;  // paged catalog browse
            constexpr uint8 CMSG_PLACE             = 0x02;  // buy + place (player pos or explicit coords)
            constexpr uint8 CMSG_MOVE              = 0x03;  // here / rotate / to / nudge
            constexpr uint8 CMSG_REMOVE            = 0x04;  // remove + partial refund
            constexpr uint8 CMSG_GET_BUDGET        = 0x05;  // budget/permissions query
            constexpr uint8 CMSG_SELECT            = 0x06;  // resolve cursor-picked GO guid
            constexpr uint8 CMSG_LIST              = 0x07;  // list this guild's placed decorations
            constexpr uint8 CMSG_RESET_ALL         = 0x08;  // remove all guild decorations + refund all

            constexpr uint8 SMSG_CATALOG           = 0x10;
            constexpr uint8 SMSG_PLACE_RESULT      = 0x11;
            constexpr uint8 SMSG_MOVE_RESULT       = 0x12;
            constexpr uint8 SMSG_REMOVE_RESULT     = 0x13;
            constexpr uint8 SMSG_BUDGET            = 0x14;
            constexpr uint8 SMSG_SELECT_RESULT     = 0x15;
            constexpr uint8 SMSG_OPEN_UI           = 0x16;  // decorator NPC opens the addon
            constexpr uint8 SMSG_LIST              = 0x17;  // placed-decoration list
            constexpr uint8 SMSG_RESET_ALL_RESULT  = 0x18;  // bulk-remove result: removed count + total refund
        }

        // Unified Leaderboard opcodes
        namespace Leaderboard
        {
            constexpr uint8 CMSG_GET_LEADERBOARD   = 0x01;  // Request leaderboard data
            constexpr uint8 CMSG_GET_CATEGORIES    = 0x02;  // Request available categories
            constexpr uint8 CMSG_GET_MY_RANK       = 0x03;  // Request player's rank
            constexpr uint8 CMSG_REFRESH           = 0x04;  // Force refresh
            constexpr uint8 CMSG_TEST_TABLES       = 0x05;  // Test database tables (debug)
            constexpr uint8 CMSG_GET_SEASONS       = 0x06;  // Get available seasons
            constexpr uint8 CMSG_GET_MPLUS_DUNGEONS = 0x07; // Get M+ dungeon list for filtering

            constexpr uint8 SMSG_LEADERBOARD_DATA  = 0x10;  // Leaderboard response
            constexpr uint8 SMSG_CATEGORIES        = 0x11;  // Available categories
            constexpr uint8 SMSG_MY_RANK           = 0x12;  // Player's rank info
            constexpr uint8 SMSG_TEST_RESULTS      = 0x15;  // Database test results
            constexpr uint8 SMSG_SEASONS_LIST      = 0x16;  // Available seasons list
            constexpr uint8 SMSG_MPLUS_DUNGEONS    = 0x17;  // M+ dungeon list response
            constexpr uint8 SMSG_ERROR             = 0x1F;  // Error response
        }

        // Welcome/First-Start opcodes
        namespace Welcome
        {
            constexpr uint8 CMSG_GET_SERVER_INFO   = 0x01;  // Request server configuration
            constexpr uint8 CMSG_GET_FAQ           = 0x02;  // Request FAQ data
            constexpr uint8 CMSG_DISMISS_WELCOME   = 0x03;  // User dismissed welcome
            constexpr uint8 CMSG_MARK_FEATURE_SEEN = 0x04;  // User saw feature intro
            constexpr uint8 CMSG_GET_WHATS_NEW     = 0x05;  // Request what's new content
            constexpr uint8 CMSG_GET_PROGRESS      = 0x06;  // Request progress data
            constexpr uint8 CMSG_GET_NPC_INFO      = 0x07;  // Request NPC info (DB GUID)

            constexpr uint8 SMSG_SHOW_WELCOME      = 0x10;  // Trigger welcome popup
            constexpr uint8 SMSG_SERVER_INFO       = 0x11;  // Server configuration
            constexpr uint8 SMSG_FAQ_DATA          = 0x12;  // FAQ content
            constexpr uint8 SMSG_FEATURE_UNLOCK    = 0x13;  // Feature unlocked notification
            constexpr uint8 SMSG_WHATS_NEW         = 0x14;  // What's new content
            constexpr uint8 SMSG_LEVEL_MILESTONE   = 0x15;  // Level milestone reached
            constexpr uint8 SMSG_PROGRESS_DATA     = 0x16;  // Progress data response
            constexpr uint8 SMSG_NPC_INFO          = 0x17;  // NPC info response
        }

        // Group Finder opcodes (M+, Raid Finder, Scheduled Events)
        namespace GroupFinder
        {
            // Client -> Server: Listings
            constexpr uint8 CMSG_CREATE_LISTING      = 0x10;  // Create a new group listing
            constexpr uint8 CMSG_SEARCH_LISTINGS     = 0x11;  // Search for groups
            constexpr uint8 CMSG_APPLY_TO_GROUP      = 0x12;  // Apply to join a group
            constexpr uint8 CMSG_CANCEL_APPLICATION  = 0x13;  // Cancel pending application
            constexpr uint8 CMSG_ACCEPT_APPLICATION  = 0x14;  // Leader accepts an applicant
            constexpr uint8 CMSG_DECLINE_APPLICATION = 0x15;  // Leader declines an applicant
            constexpr uint8 CMSG_DELIST_GROUP        = 0x16;  // Remove group listing
            constexpr uint8 CMSG_UPDATE_LISTING      = 0x17;  // Update group listing
            constexpr uint8 CMSG_GET_MY_APPLICATIONS = 0x18;  // Get my active applications

            // Client -> Server: Auto-matchmaking queue (LFG-style)
            constexpr uint8 CMSG_QUEUE_JOIN              = 0x19;  // Join the matchmaking queue
            constexpr uint8 CMSG_QUEUE_LEAVE             = 0x1A;  // Leave the matchmaking queue
            constexpr uint8 CMSG_QUEUE_STATUS_REQUEST    = 0x1B;  // Request current queue status
            constexpr uint8 CMSG_QUEUE_PROPOSAL_RESPONSE = 0x1C;  // Accept/decline a proposal
            constexpr uint8 CMSG_GET_QUEUE_CATALOG       = 0x1D;  // Request mythic dungeon + raid catalog

            // Client -> Server: Keystone & Difficulty
            constexpr uint8 CMSG_GET_MY_KEYSTONE     = 0x20;  // Request player's keystone info
            constexpr uint8 CMSG_SET_DIFFICULTY      = 0x21;  // Request difficulty change
            constexpr uint8 CMSG_GET_DUNGEON_LIST    = 0x22;  // Get M+ dungeon list from DB
            constexpr uint8 CMSG_GET_RAID_LIST       = 0x23;  // Get raid list from DB
            constexpr uint8 CMSG_GET_SYSTEM_INFO     = 0x24;  // Get system config (rewards, etc)

            // Client -> Server: Spectating
            constexpr uint8 CMSG_START_SPECTATE      = 0x25;  // Request to spectate a run
            constexpr uint8 CMSG_STOP_SPECTATE       = 0x26;  // Stop spectating
            constexpr uint8 CMSG_GET_SPECTATE_LIST   = 0x27;  // Get available runs to spectate

            // Client -> Server: Vote kick (matchmade groups only)
            constexpr uint8 CMSG_QUEUE_BOOT_START    = 0x28;  // Propose kicking a group member
            constexpr uint8 CMSG_QUEUE_BOOT_VOTE     = 0x29;  // Vote on the active kick

            // Client -> Server: Scheduled Events
            constexpr uint8 CMSG_CREATE_EVENT        = 0x60;  // Create scheduled event
            constexpr uint8 CMSG_SIGNUP_EVENT        = 0x61;  // Sign up for event
            constexpr uint8 CMSG_CANCEL_SIGNUP       = 0x62;  // Cancel event signup
            constexpr uint8 CMSG_GET_SCHEDULED_EVENTS= 0x63;  // Get upcoming events
            constexpr uint8 CMSG_GET_MY_SIGNUPS      = 0x64;  // Get my event signups
            constexpr uint8 CMSG_CANCEL_EVENT        = 0x65;  // Cancel event (leader only)

            // Server -> Client: Listings
            constexpr uint8 SMSG_LISTING_CREATED     = 0x30;  // Confirm listing created
            constexpr uint8 SMSG_SEARCH_RESULTS      = 0x31;  // Search results
            constexpr uint8 SMSG_APPLICATION_STATUS  = 0x32;  // Application accepted/declined
            constexpr uint8 SMSG_NEW_APPLICATION     = 0x33;  // Leader: new applicant
            constexpr uint8 SMSG_GROUP_UPDATED       = 0x34;  // Group composition changed
            constexpr uint8 SMSG_MY_APPLICATIONS     = 0x35;  // List of my active applications

            // Server -> Client: Auto-matchmaking queue (LFG-style)
            constexpr uint8 SMSG_QUEUE_JOINED          = 0x36;  // Confirm joined the queue
            constexpr uint8 SMSG_QUEUE_LEFT            = 0x37;  // Confirm left the queue
            constexpr uint8 SMSG_QUEUE_STATUS          = 0x38;  // Queue status (counts/role needs)
            constexpr uint8 SMSG_QUEUE_PROPOSAL        = 0x39;  // Match found -> ready check
            constexpr uint8 SMSG_QUEUE_PROPOSAL_UPDATE = 0x3A;  // Proposal accept progress
            constexpr uint8 SMSG_QUEUE_PROPOSAL_FAILED = 0x3B;  // Proposal failed (declined/timeout)
            constexpr uint8 SMSG_QUEUE_CATALOG         = 0x3C;  // Mythic dungeon + raid catalog

            // Server -> Client: Keystone & Difficulty
            constexpr uint8 SMSG_KEYSTONE_INFO       = 0x40;  // Player's keystone data
            constexpr uint8 SMSG_DIFFICULTY_CHANGED  = 0x41;  // Confirm difficulty changed
            constexpr uint8 SMSG_DUNGEON_LIST        = 0x42;  // M+ dungeon list from DB
            constexpr uint8 SMSG_RAID_LIST           = 0x43;  // Raid list from DB
            constexpr uint8 SMSG_SYSTEM_INFO         = 0x44;  // System config (rewards, etc)

            // Server -> Client: Spectating
            constexpr uint8 SMSG_SPECTATE_DATA       = 0x45;  // Spectator live data
            constexpr uint8 SMSG_SPECTATE_LIST       = 0x47;  // Available runs to spectate
            constexpr uint8 SMSG_SPECTATE_STARTED    = 0x48;  // Spectating started
            constexpr uint8 SMSG_SPECTATE_ENDED      = 0x49;  // Spectating ended

            // Server -> Client: Vote kick
            constexpr uint8 SMSG_QUEUE_BOOT_UPDATE   = 0x4A;  // Vote kick state / result

            // Server -> Client: Scheduled Events
            constexpr uint8 SMSG_EVENT_CREATED       = 0x70;  // Event created confirmation
            constexpr uint8 SMSG_EVENT_SIGNUP_RESULT = 0x71;  // Signup result
            constexpr uint8 SMSG_SCHEDULED_EVENTS    = 0x72;  // List of events
            constexpr uint8 SMSG_MY_SIGNUPS          = 0x73;  // My event signups

            // Server -> Client: UI Control
            constexpr uint8 SMSG_OPEN_UI             = 0x50;  // Open the Group Finder UI

            // Server -> Client: Errors
            constexpr uint8 SMSG_ERROR               = 0x5F;  // Error response
        }

        // Events opcodes (global event feeds for UI/addons)
        namespace Events
        {
            constexpr uint8 CMSG_SUBSCRIBE      = 0x01;  // Subscribe to event feed
            constexpr uint8 CMSG_UNSUBSCRIBE    = 0x02;  // Unsubscribe from feed

            constexpr uint8 SMSG_EVENT_UPDATE   = 0x10;  // Event state/status update (JSON)
            constexpr uint8 SMSG_EVENT_SPAWN    = 0x11;  // Event spawn notification (JSON)
            constexpr uint8 SMSG_EVENT_REMOVE   = 0x12;  // Event removed/expired (JSON)
        }

        // Teleport opcodes
        namespace Teleports
        {
            constexpr uint8 CMSG_REQUEST_LIST      = 0x01; // Client requests list
            constexpr uint8 SMSG_SEND_LIST         = 0x10; // Server sends list (JSON)
        }

        // Map POI opcodes (world-map markers such as flight masters on custom
        // maps without a taxi map; see dc_addon_mappois.cpp)
        namespace MapPOI
        {
            constexpr uint8 CMSG_REQUEST_LIST      = 0x01; // Client requests POI list (JSON: offset/limit/reset[/type])
            constexpr uint8 CMSG_REQUEST_KNOWN_TAXI = 0x02; // {} Client asks which flight POIs it has discovered
            constexpr uint8 SMSG_SEND_LIST         = 0x10; // Server sends paged POI list (JSON)
            constexpr uint8 SMSG_KNOWN_TAXI        = 0x11; // {nodes:[taxiNodeId,...]} discovered flight POIs (per player)
        }

        // World quests (dc_addon_world_quests.cpp). rep: [[faction, amount]], items: [[item, count]],
        // st: 0 open, 1 in the log, 2 finished and waiting for the choice, 3 done
        namespace WorldQuests
        {
            constexpr uint8 CMSG_REQUEST_LIST     = 0x01; // {v, off} version held (0 none), first quest of the page
            constexpr uint8 CMSG_COMPLETE         = 0x02; // {q, c} choice counted from 0

            // {v, off, total, done, next, lvl, q:[quest], wk, as}, or with the version the client holds
            // {v, up:1, st:[[quest, state, seconds left]], ..., wk, as}
            // quest: {q, t, k, m, a, x, y, z, r, s, p, o, n, g, rep, it, ch, st}
            // wk, the weekly quest: {q, t, have, need, s, ch, st}
            // as, the Legion Assault: {a, s, q, t, have, need, st, g, ch, nx:[zone, seconds until it starts]}
            constexpr uint8 SMSG_LIST             = 0x10;
            constexpr uint8 SMSG_ENTER            = 0x11; // {q, s} given by its field; {q, full:1} no room in the log
            constexpr uint8 SMSG_LEAVE            = 0x12; // {q, why} why: "left" or "over"
            constexpr uint8 SMSG_DONE             = 0x13; // {q, t, g, rep, it, wk, as} rewarded, what arrived
            constexpr uint8 SMSG_CHOOSE           = 0x14; // {q, t, ch} finished, pick one
            constexpr uint8 SMSG_CHANGED          = 0x15; // {} the round changed, ask for the list again
            constexpr uint8 SMSG_ERROR            = 0x1F; // {q, e} text for the player
        }

        // Layers of a continent (see dc_addon_layers.cpp). Layers and their number count from 1 in every message.
        namespace Layers
        {
            constexpr uint8 CMSG_WATCH            = 0x01; // {n} n: the client shows the changes itself; may be left out
            constexpr uint8 CMSG_GO_NOW           = 0x02; // {} end the countdown
            constexpr uint8 CMSG_GM_WATCH         = 0x03; // {i} seconds between two records; again within two minutes
            constexpr uint8 CMSG_GM_STOP          = 0x04; // {}

            // {m, n, l, o, x, c, to, r, b, t, g, e, why} map, its name, layer of the player, open layers, how many the
            // map may have (1: no layers), c: the layer closes.
            // Only while a change is coming: to, reason, what it waits for, countdown in ms, g: go now is allowed.
            // e: "done" with the reason in why, or "off" when the change is not needed any more
            constexpr uint8 SMSG_STATE            = 0x10;
            constexpr uint8 SMSG_GO_RESULT        = 0x11; // {ok, b} b: what the change waits for now

            // {m, l, i, dt, w, w95, p, b, e, a, ct, maps:[{m, n, x, o, c:{reason: changes}, l:[[players, bots, tick ms,
            //  updates per second, guids used in percent, open]]}]}
            // m, l: map and layer of the game master; i: interval in s, dt: ms since the last record;
            // w, w95: world update, mean and 95th percentile in ms;
            // p, b: players and bots online; e: layers are in use, a: they open and close by themselves;
            // ct: ms spent on changes; c and ct since the last record
            constexpr uint8 SMSG_GM_LOAD          = 0x12;
            constexpr uint8 SMSG_GM_WARNINGS      = 0x13; // {w:[[seconds ago, text]], all} oldest first; all: every one
        }

        // Auto-quest popup opcodes (retail-style zone quest offers + remote turn-in;
        // see dc_addon_questflow.cpp)
        namespace QuestPopups
        {
            constexpr uint8 CMSG_ACCEPT_QUEST     = 0x01; // {q} accept an offered quest
            constexpr uint8 CMSG_COMPLETE_QUEST   = 0x02; // {q, c} remote turn-in (c = 0-based reward choice)
            constexpr uint8 CMSG_REQUEST_OFFERS   = 0x03; // {} re-evaluate current zone offers (client ready / login race)
            constexpr uint8 SMSG_OFFER            = 0x10; // {q, t, l} quest offer popup (JSON)
            constexpr uint8 SMSG_COMPLETE_READY   = 0x11; // {q, t, ch:[itemId,..]} quest ready for remote turn-in (JSON)
        }

        // Return-to-graveyard opcodes (death helper; see dc_addon_graveyard.cpp)
        namespace Graveyard
        {
            constexpr uint8 CMSG_RETURN         = 0x01; // Client: teleport my released ghost to nearest graveyard
            constexpr uint8 CMSG_REQUEST_CORPSE = 0x02; // {} Client asks for its corpse location (login/reload while ghost)
            constexpr uint8 SMSG_CORPSE         = 0x11; // {m,x,y,z} corpse world position; {clear:1} when gone (JSON)
        }

        // Quest navigation opcodes (retail-style nav support data; see
        // dc_addon_questnav.cpp). Complements the baked QuestMapData.lua:
        // kill-entry lists drive the WotLKExtensions native selection circles,
        // the coord resolve is a live fallback for quests missing from the
        // generated table (new content before a regeneration).
        namespace QuestNav
        {
            constexpr uint8 CMSG_KILL_ENTRIES  = 0x01; // {q} request kill/loot-source creature entries for a quest
            constexpr uint8 CMSG_RESOLVE_QUEST = 0x02; // {q} request live coordinates (POIs + spawns) for a quest
            constexpr uint8 SMSG_KILL_ENTRIES  = 0x10; // {q, c, e:[...]} c=1 turn-in set; {q, x:1} quest left log
            constexpr uint8 SMSG_QUEST_COORDS  = 0x11; // {q, o:[{m,x,y,z,i}], s:[...], r:[...]} world coords (JSON)
        }

        // Dungeon/raid boss tracker opcodes (retail-style encounter checklist).
        // Keyed throughout by DungeonEncounter.dbc entry id, so the client never
        // has to know creature entries or per-instance script data ids.
        namespace Encounters
        {
            constexpr uint8 CMSG_REQUEST   = 0x01; // Client: (re)send the current instance's boss list

            constexpr uint8 SMSG_LIST      = 0x10; // {m,d,n,b:[{e,t,k}]} full list + completion state (JSON)
            constexpr uint8 SMSG_ENCOUNTER = 0x11; // {m,d,e,k} one encounter changed state (JSON)
            constexpr uint8 SMSG_CLEAR     = 0x12; // {} nothing to track here - hide the block (JSON)
        }

        // Talent build opcodes (DC-Talents; see dc_addon_talents.cpp). A build is sent
        // whole - Talent.dbc id -> 1-based rank, unlisted = rank 0 - and applied at once:
        // validated against Player::LearnTalent's own rules first, then learned as deltas,
        // or relearned after a free reset of the active spec when it removes points.
        namespace Talents
        {
            constexpr uint8 CMSG_HELLO            = 0x01; // {} does the server have TLNT, and what may a build do
            constexpr uint8 CMSG_APPLY_BUILD      = 0x02; // {req, spec, t:[{id, r}]} build for the active spec
            constexpr uint8 CMSG_APPLY_PET_BUILD  = 0x03; // {req, t:[{id, r}]} build for the current hunter pet

            constexpr uint8 SMSG_HELLO            = 0x11; // {v, enabled, freeRespec, pet, max}
            constexpr uint8 SMSG_APPLY_RESULT     = 0x12; // {req, ok, code, msg, spent, failed:[id]}
            constexpr uint8 SMSG_APPLY_PET_RESULT = 0x13; // same shape as SMSG_APPLY_RESULT
        }

        // Path of Chaos opcodes (see DC/Progression/Path). The book is static data the client
        // caches by revision; progress travels as [id, progress, flags] triples, flags being
        // 1 = completed, 2 = claimed.
        namespace Path
        {
            constexpr uint8 CMSG_GET_CATALOG     = 0x01; // {rev} send the book unless the client holds this revision
            constexpr uint8 CMSG_GET_STATE       = 0x02; // {} this account's progress and balance
            constexpr uint8 CMSG_CLAIM           = 0x03; // {id} collect one completed task
            constexpr uint8 CMSG_CLAIM_ALL       = 0x04; // {} collect every completed task

            constexpr uint8 SMSG_CATALOG         = 0x10; // {rev, page, pages, c:[...], t:[...]} one page of the book
            constexpr uint8 SMSG_CATALOG_CURRENT = 0x11; // {rev} the revision the client asked about is current
            constexpr uint8 SMSG_STATE           = 0x12; // {enabled, points, earned, t:[[id, p, f]]}
            constexpr uint8 SMSG_TASK_UPDATE     = 0x13; // {points, u:[[id, p, f]]} pushed as progress is made
            constexpr uint8 SMSG_CLAIM_RESULT    = 0x14; // {ok, msg, points, ids:[id], paid}
        }

        // Professions opcodes (see Professions/dc_professions.cpp; the crafting orders board is
        // Professions/dc_professions_orders.cpp).
        namespace Professions
        {
            constexpr uint8 CMSG_GET_STATUS     = 0x01; // {} this character's recipe counts, titles and week
            constexpr uint8 CMSG_ORDER_RECIPES  = 0x02; // {skill, rev} what may be ordered of a profession
            constexpr uint8 CMSG_ORDER_LIST     = 0x03; // {f, skill, page} f: 0 all, 1 I can fill, 2 mine
            constexpr uint8 CMSG_ORDER_POST     = 0x04; // {req, spell, tip} tip in copper
            constexpr uint8 CMSG_ORDER_FILL     = 0x05; // {req, id}
            constexpr uint8 CMSG_ORDER_CANCEL   = 0x06; // {req, id}

            // {v, enabled, p:[[skill, known, total]], t:[[skill, bit, owned]],
            //  w:{c, g, o, cr, gr, or, ends, prize:[tokens by place]}} - w only with the weekly boards on,
            //  cr/gr/or 0 while the character has no count on that board.
            constexpr uint8 SMSG_STATUS         = 0x10;
            // {skill, rev, current} when the client holds rev, else one page of
            // {skill, rev, page, pages, r:[[spell, item, min, max, [reagent, count, ...]]],
            //  n:[[item, name, quality]]} - n names the products and reagents of the page.
            constexpr uint8 SMSG_ORDER_RECIPES  = 0x11;
            // {enabled, f, skill, page, pages, total, board, now, mine, max, fee, maxTip, skills:[skill],
            //  o:[[id, spell, skill, item, tip, expires, flags, requester]]} flags: 1 mine, 2 can fill
            constexpr uint8 SMSG_ORDER_LIST     = 0x12;
            // {req, op, ok, code, msg, id} op: post, fill, cancel
            constexpr uint8 SMSG_ORDER_RESULT   = 0x13;
            // {id, what, item, by} pushed to the requester: what = filled or expired
            constexpr uint8 SMSG_ORDER_NOTICE   = 0x14;
            // {board} the board's clerk opens the orders page (never sent without a payload: the native
            // bridge drops an empty body)
            constexpr uint8 SMSG_ORDERS_OPEN    = 0x15;
        }

        // Class pet opcodes (see dc_addon_pets.cpp). `npc` is UnitGUID("npc") of the open stable window, "" away from
        // a stable master.
        namespace Pets
        {
            constexpr uint8 CMSG_GET_STABLE     = 0x01; // {npc}
            constexpr uint8 CMSG_STORE          = 0x02; // {npc} the active pet into the first free slot
            constexpr uint8 CMSG_TAKE           = 0x03; // {npc, id} a stabled pet, the active one goes to its slot
            constexpr uint8 CMSG_RELEASE        = 0x04; // {npc, id} a stabled pet, for good
            constexpr uint8 CMSG_SET_FAVOURITE  = 0x05; // {npc, id, on}
            constexpr uint8 CMSG_CALL_FAVOURITE = 0x06; // {id} away from a stable master
            constexpr uint8 CMSG_GET_TRAITS     = 0x07; // {guid} any pet in sight, "" for the own one
            constexpr uint8 CMSG_REROLL         = 0x08; // {} the own pet drinks a tonic from the bags
            constexpr uint8 CMSG_SET_NAME       = 0x09; // {name} the own pet: a hunter's always, others from bond level 5
            constexpr uint8 CMSG_SET_GLOW       = 0x0A; // {on} the glow of the own pet from bond level 7

            // {v, at, max, maxFav, cd, f:[[family, name, tree]],
            //  p:[[id, slot, entry, display, level, family, flags, name, nature, quirk1, quirk2, size, food, bond]]}
            // at: at a stable master, cd: seconds until the next call, tree: 0 Ferocity, 1 Tenacity, 2 Cunning, -1 none
            // slot: 0 active, 1-50 stable, 100 dismissed; flags: 1 favourite, 2 needs Beast Mastery, 4 out, 8 dead
            constexpr uint8 SMSG_STABLE         = 0x10;
            // {op, id, code, cd} op: the request's opcode, code: DCPets::StableAnswer (DC/Pets/dc_pets.h) or
            // DCPets::RerollAnswer (DC/Pets/dc_pet_identity.h) or DCPets::BondAnswer (DC/Pets/dc_pet_bond.h), 0 = done
            constexpr uint8 SMSG_RESULT         = 0x11;
            // {guid, n, q1, q2, s, b, f, c, own} temperament and quirks as spell ids (0 = none), size in percent, bond
            // level, favourite food, spell for the hunter. own: only for the own pet, with a bond:
            // {p, lo, hi, k, bk, d, m, t, o, at, glow, name} points, those of this level and of the next, kills, bosses,
            // deaths, meals, seconds together, DarkChaos::PetOrigin, since when, glow (0 not yet, 1 off, 2 on), whether
            // it can be named
            constexpr uint8 SMSG_TRAITS         = 0x12;
        }

        // Beastmaster opcodes (hunter pet catalog: browse, preview, adopt)
        namespace Beastmaster
        {
            constexpr uint8 CMSG_GET_CATALOG  = 0x01; // Client: request the adoptable pet catalog
            constexpr uint8 CMSG_ADOPT        = 0x02; // Client: adopt a pet by creatureId (JSON)

            constexpr uint8 SMSG_CATALOG      = 0x10; // Server: full catalog payload (JSON array)
            constexpr uint8 SMSG_ADOPT_RESULT = 0x11; // Server: result of an adopt attempt (JSON)
        }

        // World Content opcodes (hotspots, world bosses, events aggregated)
        namespace World
        {
            constexpr uint8 CMSG_GET_CONTENT = 0x01; // Request all world content
            constexpr uint8 CMSG_RESOLVE_SPAWN = 0x02; // Resolve spawn position by spawnId/entry (JSON)
            constexpr uint8 SMSG_CONTENT     = 0x10; // Full content (JSON)
            constexpr uint8 SMSG_UPDATE      = 0x11; // Partial update/push
            constexpr uint8 SMSG_RESOLVE_RESULT = 0x12; // Resolve result (JSON)
        }

        // Collection System opcodes (mounts, pets, toys, transmog, titles, heirlooms)
        namespace Collection
        {
            // Client -> Server: Sync/Request
            constexpr uint8 CMSG_HANDSHAKE           = 0x01;  // Client handshake with delta hash
            constexpr uint8 CMSG_GET_FULL_COLLECTION = 0x02;  // Request full collection data
            constexpr uint8 CMSG_SYNC_COLLECTION     = 0x03;  // Request delta sync
            constexpr uint8 CMSG_GET_STATS           = 0x04;  // Request stats (totals, bonuses)
            constexpr uint8 CMSG_GET_BONUSES         = 0x05;  // Request active bonuses

            // Client -> Server: Definitions / Per-type data
            constexpr uint8 CMSG_GET_DEFINITIONS      = 0x06;  // Request definitions for a type
            constexpr uint8 CMSG_GET_COLLECTION       = 0x07;  // Request collection for a type
            constexpr uint8 CMSG_GET_ITEM_SETS        = 0x08;  // Request item sets

            // Client -> Server: Shop
            constexpr uint8 CMSG_GET_SHOP            = 0x10;  // Request shop items
            constexpr uint8 CMSG_BUY_ITEM            = 0x11;  // Purchase from shop
            constexpr uint8 CMSG_GET_CURRENCIES      = 0x12;  // Request currency balances
            constexpr uint8 CMSG_GET_SHOP_HISTORY    = 0x13;  // Request shop purchase history

            // Client -> Server: Wishlist
            constexpr uint8 CMSG_GET_WISHLIST        = 0x20;  // Request wishlist
            constexpr uint8 CMSG_ADD_WISHLIST        = 0x21;  // Add to wishlist
            constexpr uint8 CMSG_REMOVE_WISHLIST     = 0x22;  // Remove from wishlist

            // Client -> Server: Actions
            constexpr uint8 CMSG_USE_ITEM            = 0x30;  // Use/summon from collection
            constexpr uint8 CMSG_SET_FAVORITE        = 0x31;  // Set item as favorite
            constexpr uint8 CMSG_TOGGLE_UNLOCK       = 0x32;  // Toggle account-wide (heirlooms)

            // Client -> Server: Shapeshift forms (alternate form appearances)
            constexpr uint8 CMSG_GET_FORMS            = 0x23;  // Request customizable forms (catalog + unlocks + current picks)
            constexpr uint8 CMSG_SET_FORM             = 0x24;  // Apply a creature display to a shapeshift form
            constexpr uint8 CMSG_RESET_FORM           = 0x25;  // Revert a shapeshift form to its automatic default

            constexpr uint8 CMSG_SET_TRANSMOG         = 0x33;  // Apply/clear transmog appearance for an equipment slot

            // Client -> Server: Transmog-specific (slot-based UI like Transmogrification addon)
            constexpr uint8 CMSG_GET_TRANSMOG_SLOT_ITEMS = 0x34;  // Get appearances for a slot (paginated)
            constexpr uint8 CMSG_SEARCH_TRANSMOG_ITEMS   = 0x35;  // Search appearances by name
            constexpr uint8 CMSG_GET_COLLECTED_APPEARANCES = 0x36; // Get all collected displayIds (for tooltip)
            constexpr uint8 CMSG_GET_TRANSMOG_STATE      = 0x37;  // Request current per-slot state
            constexpr uint8 CMSG_APPLY_TRANSMOG_PREVIEW  = 0x38;  // Apply all pending preview slots at once

            // Client -> Server: Weapon enchant visuals (cosmetic only; grants no stats or procs)
            constexpr uint8 CMSG_SET_ENCHANT_VISUAL  = 0x3E; // Choose/clear a weapon enchant glow
            constexpr uint8 CMSG_GET_ENCHANT_VISUALS = 0x3F; // Request current choices + allowed list

            // Client -> Server: Outfits
            constexpr uint8 CMSG_SAVE_OUTFIT         = 0x39; // Save current equipment set
            constexpr uint8 CMSG_DELETE_OUTFIT       = 0x3A; // Delete saved outfit
            constexpr uint8 CMSG_GET_SAVED_OUTFITS   = 0x3B; // Request saved outfits

            // Server -> Client: Transmog-specific
            constexpr uint8 SMSG_TRANSMOG_SLOT_ITEMS   = 0x49;  // Appearances for a slot response
            constexpr uint8 SMSG_COLLECTED_APPEARANCES = 0x4A;  // All collected displayIds
            constexpr uint8 SMSG_ITEM_SETS             = 0x4B;  // Item Sets definition payload
            constexpr uint8 SMSG_SAVED_OUTFITS         = 0x4C;
    constexpr uint8 SMSG_ENCHANT_VISUALS       = 0x4D;  // Saved Outfits payload

            // Server -> Client: Sync/Data
            constexpr uint8 SMSG_HANDSHAKE_ACK       = 0x40;  // Handshake response
            constexpr uint8 SMSG_FULL_COLLECTION     = 0x41;  // Full collection data (JSON)
            constexpr uint8 SMSG_DELTA_SYNC          = 0x42;  // Delta update (JSON)
            constexpr uint8 SMSG_STATS               = 0x43;  // Stats response
            constexpr uint8 SMSG_BONUSES             = 0x44;  // Active bonuses response
            constexpr uint8 SMSG_ITEM_LEARNED        = 0x45;  // New item learned notification

            // Server -> Client: Definitions / Per-type data
            constexpr uint8 SMSG_DEFINITIONS          = 0x46;  // Definitions payload
            constexpr uint8 SMSG_COLLECTION           = 0x47;  // Collection payload

            constexpr uint8 SMSG_TRANSMOG_STATE       = 0x48;  // Current per-slot transmog state for the character

            // Server -> Client: Shapeshift forms
            constexpr uint8 SMSG_FORMS_DATA           = 0x69;  // Forms catalog + unlocks + current selections (JSON)
            constexpr uint8 SMSG_FORM_RESULT          = 0x6A;  // Result of a single set/reset form action

            // Server -> Client: Grants
            // Richer successor to SMSG_ITEM_LEARNED: carries the granting source
            // ("Quest: ...") and can batch many items into one push, so an
            // account-wide back-fill costs one packet and one UI refresh.
            // SMSG_ITEM_LEARNED (0x45) stays for older addon builds.
            constexpr uint8 SMSG_COLLECTIBLE_GRANTED  = 0x6B;  // Collectible(s) granted (JSON)

            // Server -> Client: Shop
            constexpr uint8 SMSG_SHOP_DATA           = 0x50;  // Shop items (JSON)
            constexpr uint8 SMSG_PURCHASE_RESULT     = 0x51;  // Purchase result
            constexpr uint8 SMSG_CURRENCIES          = 0x52;  // Currency balances
            constexpr uint8 SMSG_SHOP_HISTORY        = 0x5B;  // Shop purchase history (JSON)

            // Community Outfits (Platform) - NOTE: Use 0x53+ range to avoid collision with Outfit opcodes
            constexpr uint8 CMSG_COMMUNITY_GET_LIST   = 0x53; // Get list of community outfits
            constexpr uint8 CMSG_COMMUNITY_PUBLISH    = 0x54; // Publish an outfit
            constexpr uint8 CMSG_COMMUNITY_RATE       = 0x55; // Rate an outfit
            constexpr uint8 CMSG_COMMUNITY_FAVORITE   = 0x56; // Toggle favorite
            constexpr uint8 CMSG_COMMUNITY_VIEW       = 0x57; // View/Preview outfit (impressions)
            constexpr uint8 CMSG_COPY_COMMUNITY_OUTFIT = 0x58; // Copy community outfit to account
            constexpr uint8 CMSG_COMMUNITY_UPDATE     = 0x59; // Update community outfit (owner only)
            constexpr uint8 CMSG_COMMUNITY_DELETE     = 0x5A; // Delete community outfit (owner only)
            constexpr uint8 SMSG_COMMUNITY_LIST       = 0x63; // List of community outfits
            constexpr uint8 SMSG_COMMUNITY_PUBLISH_RESULT = 0x64; // Publish result
            constexpr uint8 SMSG_COMMUNITY_FAVORITE_RESULT = 0x65; // Favorite result
            constexpr uint8 SMSG_COMMUNITY_UPDATE_RESULT = 0x67; // Update result
            constexpr uint8 SMSG_COMMUNITY_DELETE_RESULT = 0x68; // Delete result

            // Client -> Server: Inspection
            constexpr uint8 CMSG_INSPECT_TRANSMOG     = 0x3D; // Inspect target transmog

            // Server -> Client: Inspection
            constexpr uint8 SMSG_INSPECT_TRANSMOG     = 0x66; // Inspection data (JSON)

            // Server -> Client: Wishlist
            constexpr uint8 SMSG_WISHLIST_DATA       = 0x60;  // Wishlist items (JSON)
            constexpr uint8 SMSG_WISHLIST_AVAILABLE  = 0x61;  // Item on wishlist now available
            constexpr uint8 SMSG_WISHLIST_UPDATED    = 0x62;  // Wishlist updated

            // Server -> Client: UI Control
            constexpr uint8 SMSG_OPEN_UI             = 0x70;  // Open collection UI
            constexpr uint8 SMSG_ERROR               = 0x7F;  // Error response
        }
    }

    // Standard addon error codes
    namespace ErrorCode
    {
        constexpr uint32 PERMISSION_DENIED = 1;
        constexpr uint32 MODULE_DISABLED   = 2;
        constexpr uint32 BAD_FORMAT        = 3;
        constexpr uint32 VERSION_MISMATCH  = 4;
        constexpr uint32 CAP_NOT_SUPPORTED = 5;
        constexpr uint32 UNKNOWN          = 255;
    }

    // ========================================================================
    // PROTOCOL VERSIONING & CAPABILITY NEGOTIATION
    // ========================================================================

    namespace ProtocolVersion
    {
        // Semantic version components
        constexpr uint8 MAJOR = 2;       // Breaking changes
        constexpr uint8 MINOR = 0;       // New features (backwards compatible)
        constexpr uint8 PATCH = 0;       // Bug fixes

        // Combined version for comparison
        constexpr uint32 VERSION = (MAJOR << 16) | (MINOR << 8) | PATCH;

        // Capability flags - bitfield for feature negotiation
        namespace Capability
        {
            constexpr uint32 NONE           = 0x00000000;
            constexpr uint32 JSON_MESSAGES  = 0x00000001;  // JSON payload support
            constexpr uint32 BATCH_MESSAGES = 0x00000002;  // Reserved: client addons know this bit, nothing batches
            // The native x64 client shows the reagent bag (Player.h REAGENT_BAG_SLOT)
            // as container 12 from SMSG_DC_REAGENT_BAG. Advertised by the DLL
            // through GetDCClientCapabilities; it was the never-used COMPRESSION
            // placeholder. Player::EnableReagentBag.
            constexpr uint32 REAGENT_BAG_NATIVE = 0x00000004;
            constexpr uint32 BINARY_PROTO   = 0x00000008;  // Binary protocol option
            constexpr uint32 ASYNC_QUERIES  = 0x00000010;  // Async DB query responses
            constexpr uint32 DELTA_SYNC     = 0x00000020;  // Delta sync for collections
            // The native x64 client shows spell charges from SMSG_DC_SPELL_CHARGES
            // (dc_addon_spellcharges.cpp). Advertised by the DLL through
            // GetDCClientCapabilities; it was the never-used HOT_RELOAD placeholder.
            constexpr uint32 SPELL_CHARGES_NATIVE = 0x00000040;
            // Generic-bridge modules added 2026-09-23 (WRLD pushes, MPOI, DECO,
            // DENC, QNAV, GRVY, BEAST; TLNT joined 2026-09-30). Advertised by the
            // Lua library (no DLL bit), so both sides only route these natively
            // when the peer is new enough: an older server drops generic requests
            // for modules it does not know, and a client without this bit keeps
            // getting them by chat.
            constexpr uint32 NATIVE_MODULES_EXT = 0x00000080;
            constexpr uint32 TOOLTIP_NATIVE_RESPONSE = 0x00000100; // Native SMSG tooltip enrichment bridge
            constexpr uint32 BREAKING_NEWS_NATIVE = 0x00000200; // Native Glue breaking-news payload bridge
            constexpr uint32 ITEM_UPGRADE_NATIVE = 0x00000400; // Native item-upgrade tooltip bridge
            constexpr uint32 NPC_TOOLTIP_NATIVE = 0x00000800; // Native NPC tooltip bridge
            constexpr uint32 MYTHICPLUS_HUD_NATIVE = 0x00001000; // Native Mythic+ HUD snapshot bridge
            constexpr uint32 COLLECTION_TRANSMOG_STATE_NATIVE = 0x00002000; // Native collection transmog-state snapshot bridge
            constexpr uint32 COLLECTION_ITEM_SETS_NATIVE = 0x00004000; // Native collection item-set paging bridge
            constexpr uint32 PING_RELAY_NATIVE = 0x00008000; // Native QoS ping relay bridge
            constexpr uint32 CLIENT_METADATA = 0x00010000; // Client reports native build fingerprint and data revisions during handshake
            constexpr uint32 HLBG_LIVE_NATIVE = 0x00020000; // Native HLBG live snapshot bridge
            constexpr uint32 SPECTATOR_LIVE_NATIVE = 0x00040000; // Native Mythic+ spectator live snapshot bridge
            constexpr uint32 COLLECTION_WAVE1_NATIVE = 0x00080000; // Native collection wave-1 sync bridge (handshake/full/stats/bonuses/base collections/saved outfits/community responses)
            constexpr uint32 GENERIC_NATIVE_ENVELOPE = 0x00100000; // Generic DC native push/invalidate envelope bridge
            constexpr uint32 ITEM_TOOLTIP_REPLACEMENT_NATIVE = 0x00200000; // Native item tooltip snapshot bridge for full stat-line replacement
            constexpr uint32 SEASONAL_NATIVE = 0x00400000; // Native seasonal request/response bridge (current/progress/rewards/leaderboard)
            constexpr uint32 HOTSPOT_NATIVE = 0x00800000; // Native hotspot request/response bridge (list/info/teleport)
            constexpr uint32 PRESTIGE_NATIVE = 0x01000000; // Native prestige request/response bridge (info/bonuses)
            constexpr uint32 WORLD_NATIVE = 0x02000000; // Native world-content request/response bridge (content/resolve)
            constexpr uint32 GENERIC_MESSAGE_NATIVE = 0x04000000; // Generic DC native message bridge: any module in the GetModuleNativeCapability registry (GRPF/UPG/AOE/MPLUS/TELE/EVNT/DUEL/LBRD/WELC/SPEC/GOMV/NPCM) routes its JsonMessage/Message::Send over SMSG_DC_NATIVE_MESSAGE
            // The client DLL reads every native string payload sized from the
            // packet, so bodies may exceed the old fixed-buffer limits up to
            // DC.AddonProtocol.Native.LargeBodyMaxBytes (see NativePayloadFits).
            constexpr uint32 LARGE_NATIVE_PAYLOAD = 0x08000000;
            // The client DLL signals the DC_NATIVE_DATA FrameXML event when a
            // native store changes. Client-local; negotiated only so the caps
            // telemetry records which clients have it.
            constexpr uint32 NATIVE_PUSH_EVENTS = 0x10000000;
            // The server answers QOS CMSG_PREFETCH_ITEMS. Advertised by the Lua
            // library (no DLL bit); an older server leaves it out, so the client
            // primes items one by one instead.
            constexpr uint32 ITEM_PREFETCH = 0x20000000;
            // The native client keeps quest log slots past the 25 of the player
            // update fields, which the server sends in SMSG_DC_QUEST_SLOTS. That
            // first packet is the client's answer, so a server without this leaves
            // it at 25 (Player::EnableExtendedQuestLog). The same bit enables the
            // explored-zone words past the update fields (SMSG_DC_EXPLORED_ZONES,
            // Player::EnableExtendedExploredZones).
            constexpr uint32 EXTENDED_QUEST_LOG = 0x40000000;

            // Default capabilities for current server version
            constexpr uint32 SERVER_DEFAULT = JSON_MESSAGES | BATCH_MESSAGES |
                TOOLTIP_NATIVE_RESPONSE | BREAKING_NEWS_NATIVE |
                ITEM_UPGRADE_NATIVE | NPC_TOOLTIP_NATIVE |
                MYTHICPLUS_HUD_NATIVE |
                COLLECTION_TRANSMOG_STATE_NATIVE |
                COLLECTION_ITEM_SETS_NATIVE |
                PING_RELAY_NATIVE |
                CLIENT_METADATA |
                HLBG_LIVE_NATIVE |
                SPECTATOR_LIVE_NATIVE |
                COLLECTION_WAVE1_NATIVE |
                GENERIC_NATIVE_ENVELOPE |
                ITEM_TOOLTIP_REPLACEMENT_NATIVE |
                SEASONAL_NATIVE |
                HOTSPOT_NATIVE |
                PRESTIGE_NATIVE |
                WORLD_NATIVE |
                GENERIC_MESSAGE_NATIVE |
                NATIVE_MODULES_EXT |
                LARGE_NATIVE_PAYLOAD |
                NATIVE_PUSH_EVENTS |
                ITEM_PREFETCH |
                EXTENDED_QUEST_LOG |
                SPELL_CHARGES_NATIVE |
                REAGENT_BAG_NATIVE;
        }

        // Version info structure for handshake
        struct VersionInfo
        {
            uint8 major;
            uint8 minor;
            uint8 patch;
            uint32 capabilities;

            uint32 GetVersion() const { return (major << 16) | (minor << 8) | patch; }

            bool IsCompatible(VersionInfo const& other) const
            {
                // Major version must match, minor can be >=
                return (major == other.major);
            }

            bool HasCapability(uint32 cap) const { return (capabilities & cap) != 0; }
        };

        // Get server version info
        inline VersionInfo GetServerVersion()
        {
            return { MAJOR, MINOR, PATCH, Capability::SERVER_DEFAULT };
        }

        // Parse client version string "MAJOR.MINOR.PATCH" or "MAJOR.MINOR.PATCH|CAPS"
        inline VersionInfo ParseClientVersion(std::string const& versionStr)
        {
            VersionInfo info = { 0, 0, 0, 0 };
            size_t pipePos = versionStr.find('|');
            std::string version = (pipePos != std::string::npos)
                                  ? versionStr.substr(0, pipePos)
                                  : versionStr;

            // Parse "MAJOR.MINOR.PATCH"
            sscanf(version.c_str(), "%hhu.%hhu.%hhu", &info.major, &info.minor, &info.patch);

            // Parse capabilities if present
            if (pipePos != std::string::npos)
            {
                try {
                    info.capabilities = std::stoul(versionStr.substr(pipePos + 1));
                } catch (...) {
                    info.capabilities = 0;
                }
            }

            return info;
        }

        // Build version string for client
        inline std::string BuildVersionString(VersionInfo const& info)
        {
            return std::to_string(info.major) + "." +
                   std::to_string(info.minor) + "." +
                   std::to_string(info.patch) + "|" +
                   std::to_string(info.capabilities);
        }
    }

    struct ClientDataRevisionState
    {
        uint32 collectionCategories = 0;
        uint32 collectionSources = 0;
        uint32 collectionShop = 0;
        uint32 collectionSets = 0;
        uint32 collectionTransmog = 0;

        bool HasAny() const
        {
            return collectionCategories != 0 || collectionSources != 0
                || collectionShop != 0 || collectionSets != 0
                || collectionTransmog != 0;
        }
    };

    struct ClientHandshakeMetadata
    {
        std::string nativeBuildFingerprint;
        ClientDataRevisionState dataRevisions;
        std::string metadataJson;

        bool HasAny() const
        {
            return !nativeBuildFingerprint.empty() || dataRevisions.HasAny();
        }
    };

    struct SessionCapabilityState
    {
        std::string clientVersionString;
        uint32 clientCapabilities = 0;
        uint32 negotiatedCapabilities = 0;
        bool versionCompatible = false;
        bool loadedFromPersistedFallback = false;
        uint64 lastCharacterGuid = 0;
        std::string lastCharacterName;
        uint64 lastSeenUnix = 0;
        std::string nativeBuildFingerprint;
        ClientDataRevisionState dataRevisions;
        std::string metadataJson;

        bool HasClientCapability(uint32 cap) const
        {
            return (clientCapabilities & cap) != 0;
        }

        bool HasNegotiatedCapability(uint32 cap) const
        {
            return versionCompatible && (negotiatedCapabilities & cap) != 0;
        }
    };

    enum class TransportMode
    {
        AddonProtocol,
        NativeBridge,
        Unavailable,
    };

    struct TransportPolicyRequest
    {
        char const* featureName = nullptr;
        uint32 nativeCapability = 0;
        bool allowAddonFallback = true;
        bool forceNative = false;
        bool forceAddon = false;
        bool nativeEligible = true;
        // Reason labels are static literals (or long-lived char const*), not
        // std::string: a TransportPolicyRequest is constructed inside every
        // Message/JsonMessage::Send per recipient, and eight defaulted strings
        // meant eight heap allocations per send for constants.
        char const* forceNativeReason = "forced-native";
        char const* forceAddonReason = "forced-addon";
        char const* noCapabilityStateReason = "no-capability-state";
        char const* versionIncompatibleReason = "version-incompatible";
        char const* clientCapabilityMissingReason =
            "client-capability-missing";
        char const* negotiatedCapabilityMissingReason =
            "native-capability-missing";
        char const* nativeIneligibleReason = "native-ineligible";
        char const* nativeReadyReason = "negotiated-native";
    };

    // The slice of SessionCapabilityState that transport-policy consumers
    // actually read. The full state carries strings, a revision map and
    // metadata JSON; copying it into every decision (per send, per recipient)
    // was pure allocation churn.
    struct TransportCapabilitySummary
    {
        uint32 clientCapabilities = 0;
        uint32 negotiatedCapabilities = 0;
        bool versionCompatible = false;
        std::string nativeBuildFingerprint;
    };

    struct TransportPolicyDecision
    {
        TransportMode transport = TransportMode::AddonProtocol;
        std::string reason = "default-addon";
        TransportCapabilitySummary capabilityState;
        bool hasCapabilityState = false;
        bool capabilityFromPersistedFallback = false;
        std::string capabilitySource = "none";

        bool UsesNative() const
        {
            return transport == TransportMode::NativeBridge;
        }

        bool UsesAddon() const
        {
            return transport == TransportMode::AddonProtocol;
        }
    };

    struct CapabilityHistoryEntry
    {
        std::string source;
        std::string clientVersionString;
        uint32 clientCapabilities = 0;
        uint32 negotiatedCapabilities = 0;
        bool versionCompatible = false;
        uint64 characterGuid = 0;
        std::string characterName;
        uint64 seenUnix = 0;
        std::string nativeBuildFingerprint;
        ClientDataRevisionState dataRevisions;
        std::string metadataJson;
    };

    inline bool IsSafeRequestId(std::string const& id)
    {
        if (id.empty() || id.size() > 64)
            return false;
        for (unsigned char c : id)
        {
            if (!(std::isalnum(c) || c == '-' || c == '_' || c == ':' || c == '.'))
                return false;
        }
        return true;
    }

    // ========================================================================
    // ParsedMessage - Core parser for incoming DC addon messages
    // ========================================================================

    class ParsedMessage
    {
    public:
        ParsedMessage(std::string const& raw)
        {
            Parse(raw);
        }

        bool IsValid() const { return _valid; }
        std::string const& GetModule() const { return _module; }
        uint8 GetOpcode() const { return _opcode; }
        size_t GetDataCount() const { return _data.size(); }
        bool HasRequestId() const { return !_requestId.empty(); }
        std::string const& GetRequestId() const { return _requestId; }
        bool HasMore() const { return _currentIndex < _data.size(); }

        // Total size of the data fields (for a JSON message, the JSON body)
        size_t GetDataBytes() const
        {
            size_t bytes = 0;
            for (std::string const& field : _data)
                bytes += field.size();
            return bytes;
        }

        // Get data at index with type conversion
        std::string GetString(size_t index) const
        {
            return (index < _data.size()) ? _data[index] : "";
        }

        // Sequential read methods for parser-style access
        std::string NextString()
        {
            return HasMore() ? _data[_currentIndex++] : "";
        }

        int32 GetInt32(size_t index) const
        {
            try {
                return (index < _data.size()) ? std::stoi(_data[index]) : 0;
            } catch (...) {
                return 0;
            }
        }

        uint32 GetUInt32(size_t index) const
        {
            try {
                return (index < _data.size()) ? static_cast<uint32>(std::stoul(_data[index])) : 0;
            } catch (...) {
                return 0;
            }
        }

        float GetFloat(size_t index) const
        {
            try {
                // std::stof reads "nan" and "inf" too; a non-finite value passes every clamp (NaN
                // compares false) and reaches SQL unquoted as a column name, which aborts the server
                float const value = (index < _data.size()) ? std::stof(_data[index]) : 0.0f;
                return std::isfinite(value) ? value : 0.0f;
            } catch (...) {
                return 0.0f;
            }
        }

        bool GetBool(size_t index) const
        {
            return GetString(index) == "1";
        }

        uint64 GetUInt64(size_t index) const
        {
            try {
                return (index < _data.size()) ? std::stoull(_data[index]) : 0;
            } catch (...) {
                return 0;
            }
        }

    private:
        void Parse(std::string const& raw)
        {
            std::stringstream ss(raw);
            std::string token;
            std::vector<std::string> tokens;

            while (std::getline(ss, token, DELIMITER))
            {
                tokens.push_back(token);
            }

            if (tokens.size() < 2)
            {
                _valid = false;
                return;
            }

            _module = tokens[0];
            if (_module.empty() || _module.size() > 8)
            {
                _valid = false;
                return;
            }

            for (unsigned char c : _module)
            {
                if (!(std::isalnum(c) || c == '_'))
                {
                    _valid = false;
                    return;
                }
            }

            try {
                int32 parsedOpcode = std::stoi(tokens[1]);
                if (parsedOpcode < 0 || parsedOpcode > 255)
                {
                    _valid = false;
                    return;
                }

                _opcode = static_cast<uint8>(parsedOpcode);
            } catch (...) {
                _valid = false;
                return;
            }

            // Optional request ID token (RID:<id>) as first data field
            size_t dataStart = 2;
            if (tokens.size() > 2)
            {
                std::string const& maybeRid = tokens[2];
                if (maybeRid.rfind("RID:", 0) == 0 || maybeRid.rfind("RID=", 0) == 0)
                {
                    _requestId = maybeRid.substr(4);
                    if (!IsSafeRequestId(_requestId))
                        _requestId.clear();
                    dataStart = 3;
                }
            }

            // Remaining tokens are data
            if (dataStart < tokens.size() && tokens[dataStart] == JSON_MARKER)
            {
                _data.push_back(tokens[dataStart]);

                std::string jsonPayload;
                for (size_t i = dataStart + 1; i < tokens.size(); ++i)
                {
                    if (!jsonPayload.empty())
                        jsonPayload.push_back(DELIMITER);

                    jsonPayload += tokens[i];
                }

                _data.push_back(std::move(jsonPayload));
            }
            else
            {
                for (size_t i = dataStart; i < tokens.size(); ++i)
                {
                    _data.push_back(tokens[i]);
                }
            }

            _valid = true;
        }

        bool _valid = false;
        std::string _module;
        uint8 _opcode = 0;
        std::vector<std::string> _data;
        mutable size_t _currentIndex = 0;
        std::string _requestId;
    };

    // Parser - alias for ParsedMessage with sequential read support
    class Parser
    {
    public:
        Parser(ParsedMessage const& msg) : _msg(msg), _index(0) {}

        uint8 GetOpcode() const { return _msg.GetOpcode(); }
        bool HasMore() const { return _index < _msg.GetDataCount(); }

        std::string GetString() { return _msg.GetString(_index++); }
        int32 GetInt32() { return _msg.GetInt32(_index++); }
        uint32 GetUInt32() { return _msg.GetUInt32(_index++); }
        float GetFloat() { return _msg.GetFloat(_index++); }
        bool GetBool() { return _msg.GetBool(_index++); }
        uint64 GetUInt64() { return _msg.GetUInt64(_index++); }

        // Peek at next without consuming
        std::string PeekString() const { return HasMore() ? _msg.GetString(_index) : ""; }

        // Skip N fields
        void Skip(size_t count = 1) { _index += count; }

        // Reset to beginning of data
        void Reset() { _index = 0; }

    private:
        ParsedMessage const& _msg;
        size_t _index;
    };

    // ========================================================================
    // MESSAGE UTILITIES
    // ========================================================================

    class Message
    {
    public:
        Message() = default;
        Message(std::string const& module, uint8 opcode)
            : _module(module), _opcode(opcode) {}

        Message& SetRequestId(std::string const& requestId)
        {
            _requestId = IsSafeRequestId(requestId) ? requestId : std::string();
            return *this;
        }

        // Build message for sending
        Message& Add(std::string const& value)
        {
            _data.push_back(value);
            return *this;
        }

        Message& Add(int32 value)
        {
            _data.push_back(std::to_string(value));
            return *this;
        }

        Message& Add(uint32 value)
        {
            _data.push_back(std::to_string(value));
            return *this;
        }

        Message& Add(float value)
        {
            _data.push_back(std::to_string(value));
            return *this;
        }

        Message& Add(bool value)
        {
            _data.push_back(value ? "1" : "0");
            return *this;
        }

        Message& Add(ObjectGuid guid)
        {
            _data.push_back(std::to_string(guid.GetRawValue()));
            return *this;
        }

        // Build final message string
        std::string Build() const
        {
            return BuildWithRequestId(_requestId);
        }

        // Build with a caller-supplied request id (the response path substitutes
        // the routing context's id); avoids the old deep-copy-then-Build.
        std::string BuildWithRequestId(std::string const& requestId) const
        {
            std::string const opcode = std::to_string(_opcode);

            std::size_t size = _module.size() + 1 + opcode.size()
                + (requestId.empty() ? 0 : 5 + requestId.size());
            for (auto const& d : _data)
                size += 1 + d.size();

            std::string result;
            result.reserve(size);

            result = _module;
            result += DELIMITER;
            result += opcode;

            if (!requestId.empty())
            {
                result += DELIMITER;
                result += "RID:";
                result += requestId;
            }

            for (auto const& d : _data)
            {
                result += DELIMITER;
                result += d;
            }

            return result;
        }

        // Send to player
        void Send(Player* player) const;

        // Alias for Send (convenience method)
        void SendTo(Player* player) const { Send(player); }

        // Send to multiple players
        void SendToList(std::vector<Player*> const& players) const
        {
            for (Player* p : players)
            {
                if (p)
                    Send(p);
            }
        }

    private:
        std::string _module;
        uint8 _opcode;
        std::vector<std::string> _data;
        std::string _requestId;
    };

    // Forward declarations for helpers used by MessageRouter::Route
    inline void SendError(Player* player, std::string const& module, std::string const& errorMsg, uint32 errorCode, uint8 opcode);
    inline void SendPermissionDenied(Player* player, std::string const& module, std::string const& errorMsg);

    // Request context helpers (defined in dc_addon_protocol.cpp)
    void SetCurrentRequestContext(std::string const& requestId);
    void ClearCurrentRequestContext();
    std::string const& GetCurrentRequestId();
    void NotifyResponseSent(Player* player, std::string const& requestId);

    // Async DB helpers (defined in dc_addon_protocol.cpp).
    // A QueryCallback that is created and then discarded never runs its
    // .WithCallback() continuation (see QueryCallback::~QueryCallback): the
    // query still executes, but the response-building lambda is silently
    // dropped. Hand the callback to EnqueueQueryCallback() instead -- it is
    // thread-safe (addon handlers may run off the world thread) and the queued
    // callbacks are invoked on the world thread by ProcessPendingQueryCallbacks(),
    // which the addon WorldScript ticks every update. Example:
    //   DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql)
    //       .WithCallback([guid](QueryResult r) { /* build + send response */ }));
    // `site` records the caller, so a slow tick of continuations can name the code that queued them.
    void EnqueueQueryCallback(QueryCallback&& callback,
        std::source_location site = std::source_location::current());
    void ProcessPendingQueryCallbacks();

    bool IsS2CProtocolLoggingEnabled();
    uint32 GetPendingRequestElapsedMs(Player* player, std::string const& requestId);
    void LogS2CMessage(Player* player, std::string const& module, uint8 opcode,
        size_t dataSize, bool updateStats, std::string const& payloadPreview,
        uint32 processingTimeMs);

    // Records an error sent to a player in dc_addon_protocol_errors. Both Send functions call this before they
    // choose a transport, so a native client's errors are recorded too.
    void LogServerError(Player* player, std::string const& module, uint8 opcode, bool json,
        std::string const& message);

    // The client treats these two values as errors for every module, whatever the module calls them.
    inline bool IsErrorOpcode(std::string const& module, uint8 opcode)
    {
        if (opcode == Opcode::Core::SMSG_ERROR || opcode == Opcode::Core::SMSG_PERMISSION_DENIED)
            return true;

        return (module == Module::COLLECTION && opcode == Opcode::Collection::SMSG_ERROR)
            || (module == Module::GROUP_FINDER && opcode == Opcode::GroupFinder::SMSG_ERROR);
    }

    enum class ProtocolLogDirection : uint8
    {
        ClientToServer = 0,
        ServerToClient = 1,
    };
    void LogNativeC2SMessage(Player* player, std::string const& module,
        uint8 logicalOpcode, uint16 nativeOpcode, size_t dataSize,
        std::string const& payloadPreview, bool handled = true,
        std::string const& errorMsg = "");
    void LogNativeC2SMessageWithStatus(Player* player,
        std::string const& module, uint8 logicalOpcode,
        uint16 nativeOpcode, size_t dataSize,
        std::string const& payloadPreview, std::string const& status,
        std::string const& errorMsg = "", bool countAsError = false);
    void LogNativeS2CMessage(Player* player, std::string const& module,
        uint8 logicalOpcode, uint16 nativeOpcode, size_t dataSize,
        std::string const& payloadPreview, bool updateStats,
        uint32 processingTimeMs);
    void LogNativeS2CMessage(WorldSession* session,
        std::string const& module, uint8 logicalOpcode, uint16 nativeOpcode,
        size_t dataSize, std::string const& payloadPreview,
        uint32 processingTimeMs);
    void LogNativeProtocolError(Player* player,
        ProtocolLogDirection direction, std::string const& module,
        uint8 logicalOpcode, uint16 nativeOpcode,
        std::string const& eventType, std::string const& message,
        std::string const& payloadPreview = "");
    void LogNativeProtocolError(WorldSession* session,
        ProtocolLogDirection direction, std::string const& module,
        uint8 logicalOpcode, uint16 nativeOpcode,
        std::string const& eventType, std::string const& message,
        std::string const& payloadPreview = "");
    void AuditNativeC2SRequest(Player* player, std::string const& module,
        uint8 logicalOpcode, uint16 nativeOpcode, size_t dataSize,
        std::string const& payloadPreview, bool handled = true,
        std::string const& errorMsg = "",
        std::string const& eventType = "",
        std::string const& eventMessage = "");
    // Shared receive-side bridge for dedicated native CMSG opcodes. Decodes the
    // packet (uint32 logicalOpcode + JSON string), rebuilds the canonical
    // MODULE|op|J|payload message, routes it through MessageRouter (so native
    // and addon clients hit identical handlers), audits it, and returns false so
    // the caller's CanPacketReceive consumes the packet. Caller must first check
    // packet.GetOpcode() == nativeOpcode.
    bool HandleNativeModuleRequest(WorldSession* session,
        WorldPacket const& packet, uint16 nativeOpcode, char const* module);
    // Generic native message bridge: modules with a registered native capability
    // have their JsonMessage/Message::Send transparently routed over the single
    // SMSG_DC_NATIVE_MESSAGE opcode (body = canonical addon body, "J|<json>" or
    // "<f1>|<f2>..."), and CMSG_DC_NATIVE_REQUEST is decoded back through the
    // MessageRouter. Returns 0 when the module has no native bridge.
    uint32 GetModuleNativeCapability(std::string const& module);
    // Playerbots are ordinary Player objects on a session flagged IsBot(), but
    // they have no client and no addon: every S2C frame aimed at one is built,
    // serialized, pushed at a socket-less session and logged for nobody. On a
    // populated bot realm that is the overwhelming majority of all protocol
    // traffic (measured: 95.6% of dc_addon_protocol_log), so the send paths
    // drop it at the door rather than paying for it and then discarding it.
    bool IsBotRecipient(Player* player);

    // Cheap eligibility probe (capability + negotiated transport policy, no
    // body needed). Send paths call this BEFORE serializing the native body so
    // recipients on the addon transport never pay for a speculative encode.
    bool CanUseModuleNativeMessage(Player* player, std::string const& module);
    bool TrySendModuleNativeMessage(Player* player, std::string const& module,
        uint8 opcode, std::string const& body);

    // Largest payload an older client DLL reads whole on each native path: it
    // read them into fixed buffers (WotLKExtensions CNetClient.cpp) and cut
    // anything longer, so the JSON arrived unparseable.
    namespace LegacyNativePayloadMax
    {
        constexpr size_t GENERIC_BODY = 60000;  // 64 KB buffer, kept with margin
        constexpr size_t ENVELOPE = 15000;      // 16 KB buffer, kept with margin
        constexpr size_t SEASONAL = 32767;      // 32768-byte buffer incl. NUL
        constexpr size_t HOTSPOT = 32767;
        constexpr size_t PRESTIGE = 16383;
        constexpr size_t WORLD = 65534;
    }

    // Whether a native payload of `payloadBytes` can reach this player in one
    // packet: within `legacyMaxBytes` for any client, or within
    // DC.AddonProtocol.Native.LargeBodyMaxBytes once the session negotiated
    // LARGE_NATIVE_PAYLOAD. Callers fall back to the chunked addon transport
    // otherwise.
    bool NativePayloadFits(Player* player, size_t payloadBytes,
        size_t legacyMaxBytes);
    bool HandleNativeGenericRequest(WorldSession* session,
        WorldPacket const& packet);

    // Token bucket counted in thousandths of a token and refilled from real
    // time (getMSTime): `burst` requests at once, then `perSecond`. Not locked;
    // the owner keeps it under its own mutex.
    struct RequestTokenBucket
    {
        uint32 milliTokens = 0;
        uint32 lastRefillMs = 0;
        bool primed = false;

        bool TryConsume(uint32 burst, uint32 perSecond, uint32 nowMs)
        {
            uint64 const capacity = static_cast<uint64>(burst) * 1000;
            uint64 level = capacity;
            if (primed)
                level = milliTokens
                    + static_cast<uint64>(getMSTimeDiff(lastRefillMs, nowMs)) * perSecond;

            primed = true;
            lastRefillMs = nowMs;
            milliTokens = static_cast<uint32>(level < capacity ? level : capacity);
            if (milliTokens < 1000)
                return false;

            milliTokens -= 1000;
            return true;
        }
    };

    // Per-account budget shared by every DC native request opcode
    // (CMSG 0x521-0x541). Those transports have no client-side throttle, and
    // antidos_opcode_policies counts each opcode on its own, so this is the one
    // cap on their sum. Returns false when the request must be dropped: the
    // caller consumes the packet without handling or auditing it.
    // dc_addon_protocol.cpp applies it ahead of every CanPacketReceive consumer
    // registered after AddSC_dc_addon_protocol; one registered earlier (the
    // spectator core) has to call it itself.
    bool ConsumeNativeRequestBudget(WorldSession* session, uint16 nativeOpcode);

    bool SendNativeEnvelope(Player* player, std::string const& module,
        uint8 logicalOpcode, std::string const& feature,
        std::string const& action, uint32 revision,
        std::string const& payload = "",
        std::string const& context = "");
    void SetSessionCapabilityState(Player* player,
        std::string const& clientVersionStr, uint32 clientCaps,
        uint32 negotiatedCaps, bool versionCompatible,
        ClientHandshakeMetadata const& metadata = ClientHandshakeMetadata());
    bool TryGetLiveSessionCapabilityState(uint32 accountId,
        SessionCapabilityState& out);
    bool TryGetPersistedCapabilityState(uint32 accountId,
        SessionCapabilityState& out);
    bool GetRecentCapabilityHistory(uint32 accountId, uint32 limit,
        std::vector<CapabilityHistoryEntry>& out);
    bool TryGetSessionCapabilityState(Player* player,
        SessionCapabilityState& out);
    bool TryGetSessionCapabilityState(WorldSession* session,
        SessionCapabilityState& out);
    SessionCapabilityState GetSessionCapabilityState(Player* player);
    SessionCapabilityState GetSessionCapabilityState(WorldSession* session);
    void ClearSessionCapabilityState(Player* player);
    // Fire-and-forget: primes the live registry from dc_addon_client_caps on
    // login so the first TryGetSessionCapabilityState() lookup for this
    // account (e.g. a pre-handshake transport-policy decision) doesn't have
    // to fall back to a blocking CharacterDatabase.Query() on the world
    // thread. No-op if the account already has a live entry.
    void WarmSessionCapabilityStateAsync(Player* player);
    uint32 GetSessionNegotiatedCapabilities(Player* player);
    uint32 GetSessionNegotiatedCapabilities(WorldSession* session);
    bool SessionSupportsCapability(Player* player, uint32 capability);
    bool SessionSupportsCapability(WorldSession* session, uint32 capability);
    TransportPolicyDecision ResolveTransportPolicy(Player* player,
        TransportPolicyRequest const& request);
    TransportPolicyDecision ResolveTransportPolicy(WorldSession* session,
        TransportPolicyRequest const& request);
    TransportPolicyDecision ResolveTransportPolicy(
        SessionCapabilityState const* capabilityState,
        TransportPolicyRequest const& request);

    // Quick permission helper: ensure module enabled and player has minimum security
    // (Moved below MessageRouter declaration to avoid forward-declare/ordering issues)

    // ========================================================================
    // MESSAGE HANDLER REGISTRATION
    // ========================================================================

    using MessageHandler = std::function<void(Player*, ParsedMessage const&)>;

    // Routing table: module name -> { handlers by opcode, enabled, min security }.
    //
    // This used to be three parallel std::string-keyed maps probed separately,
    // with a "MODULE_OPCODE" key string built by concatenation on every single
    // inbound packet. One entry lookup now answers all three questions, and
    // heterogeneous lookup (StringHash + std::equal_to<>) lets Route() search
    // with a std::string_view so no temporary key is allocated per message.
    class MessageRouter
    {
    public:
        // Handlers running longer than this stall the world tick for everyone;
        // log loudly enough that the spike is attributable without forensics.
        static constexpr int64 SLOW_HANDLER_WARN_MS = 100;

        static MessageRouter& Instance()
        {
            static MessageRouter instance;
            return instance;
        }

        // Register a handler for a module + opcode combination
        void RegisterHandler(std::string const& module, uint8 opcode, MessageHandler handler)
        {
            _modules[module].handlers[opcode] = std::move(handler);
        }

        bool HasHandler(std::string_view module, uint8 opcode) const
        {
            ModuleEntry const* entry = FindModule(module);
            return entry && entry->handlers.find(opcode) != entry->handlers.end();
        }

        // Route an incoming message to the appropriate handler
        bool Route(Player* player, std::string const& rawMessage)
        {
            ParsedMessage msg(rawMessage);
            if (!msg.IsValid())
                return false;

            // Debug: log all routed messages
            LOG_DEBUG("module.dc", "[MessageRouter] Route: player={}, module={}, opcode=0x{:02X}",
                player ? player->GetName() : "NULL", msg.GetModule(), msg.GetOpcode());

            // Set current request context so SendError can echo request ID
            struct RequestContextScope
            {
                RequestContextScope(std::string const& reqId) { DCAddon::SetCurrentRequestContext(reqId); }
                ~RequestContextScope() { DCAddon::ClearCurrentRequestContext(); }
            } scope(msg.GetRequestId());

            ModuleEntry const* entry = FindModule(msg.GetModule());

            // Unknown or disabled module: send a structured addon error.
            // An unregistered module counts as disabled, as it always has.
            if (!entry || !entry->enabled)
            {
                LOG_DEBUG("module.dc", "[MessageRouter] Module '{}' is DISABLED, rejecting opcode {}", msg.GetModule(), msg.GetOpcode());
                if (player && player->GetSession())
                    SendError(player, msg.GetModule(), "Module is disabled on server", ErrorCode::MODULE_DISABLED, Opcode::Core::SMSG_ERROR);
                return false;
            }

            auto const handlerItr = entry->handlers.find(msg.GetOpcode());

            LOG_DEBUG("module.dc", "[MessageRouter] Looking for handler {}|0x{:02X}, found={}",
                msg.GetModule(), msg.GetOpcode(), (handlerItr != entry->handlers.end()));

            if (handlerItr == entry->handlers.end())
                return false;  // No handler registered

            if (player && player->GetSession() && player->GetSession()->GetSecurity() < entry->minSecurity)
            {
                // Inform the player they lack sufficient permission via structured addon error
                DCAddon::SendPermissionDenied(player, msg.GetModule(), "Insufficient GM level to execute addon commands for this module");
                return false;
            }

            try
            {
                // Slow-handler watchdog: handlers run synchronously on the
                // world thread, so any long one stalls the whole world tick.
                auto const handlerStart = std::chrono::steady_clock::now();

                handlerItr->second(player, msg);

                auto const handlerMs =
                    std::chrono::duration_cast<std::chrono::milliseconds>(
                        std::chrono::steady_clock::now() - handlerStart).count();
                if (handlerMs >= SLOW_HANDLER_WARN_MS)
                {
                    LOG_WARN("module.dc",
                        "[MessageRouter] SLOW handler {}|0x{:02X} took {} ms (player={})",
                        msg.GetModule(), msg.GetOpcode(), handlerMs,
                        player ? player->GetName() : "NULL");
                }
            }
            catch (...)
            {
                LOG_ERROR(
                    "module.dc",
                    "[MessageRouter] Handler exception: player={}, module={}, opcode=0x{:02X}",
                    player ? player->GetName() : "NULL",
                    msg.GetModule(),
                    msg.GetOpcode());

                if (player && player->GetSession())
                {
                    SendError(
                        player,
                        msg.GetModule(),
                        "Internal handler error",
                        ErrorCode::UNKNOWN,
                        Opcode::Core::SMSG_ERROR);
                }

                return false;
            }

            return true;
        }

        // Check if a module is enabled
        bool IsModuleEnabled(std::string_view module) const
        {
            ModuleEntry const* entry = FindModule(module);
            return entry && entry->enabled;
        }

        // True for a module code the server registered (a handler, an enable flag or a security level),
        // enabled or not. A code the client made up is not known.
        bool IsModuleKnown(std::string_view module) const
        {
            return FindModule(module) != nullptr;
        }

        void SetModuleEnabled(std::string const& module, bool enabled)
        {
            _modules[module].enabled = enabled;
        }

        void SetModuleMinSecurity(std::string const& module, uint32 minSecurity)
        {
            _modules[module].minSecurity = minSecurity;
        }

    private:
        MessageRouter() = default;

        struct ModuleEntry
        {
            std::unordered_map<uint8, MessageHandler> handlers;
            uint32 minSecurity = 0;
            bool enabled = false;   // registering a handler does not enable a module
        };

        // Transparent hashing so find() accepts a string_view without
        // materialising a std::string key.
        struct StringHash
        {
            using is_transparent = void;

            std::size_t operator()(std::string_view sv) const noexcept
            {
                return std::hash<std::string_view>{}(sv);
            }
        };

        ModuleEntry const* FindModule(std::string_view module) const
        {
            auto const itr = _modules.find(module);
            return itr != _modules.end() ? &itr->second : nullptr;
        }

        std::unordered_map<std::string, ModuleEntry, StringHash, std::equal_to<>> _modules;
    };

    // Quick permission helper: ensure module enabled and player has minimum security
    inline bool CheckAddonPermission(Player* player, std::string const& module, uint32 minSecurity = SEC_MODERATOR)
    {
        if (!MessageRouter::Instance().IsModuleEnabled(module))
            return false;
        if (!player || !player->GetSession())
            return false;
        return (player->GetSession()->GetSecurity() >= minSecurity);
    }

    // Send a standard error response via addon protocol for module
    inline void SendError(Player* player, std::string const& module, std::string const& errorMsg, uint32 errorCode = 1, uint8 opcode = Opcode::Core::SMSG_ERROR)
    {
        if (!player || !player->GetSession())
            return;
        Message errorMsgObj(module, opcode);
        std::string const& reqId = GetCurrentRequestId();
        if (!reqId.empty())
            errorMsgObj.SetRequestId(reqId);
        errorMsgObj.Add(std::to_string(errorCode));
        errorMsgObj.Add(errorMsg);
        errorMsgObj.Send(player);
    }

    inline void SendPermissionDenied(Player* player, std::string const& module, std::string const& errorMsg = "Permission denied")
    {
        SendError(player, module, errorMsg, ErrorCode::PERMISSION_DENIED, Opcode::Core::SMSG_PERMISSION_DENIED);
    }

    // ========================================================================
    // HELPER MACROS FOR HANDLER REGISTRATION
    // ========================================================================

    #define DC_REGISTER_HANDLER(module, opcode, handler) \
        DCAddon::MessageRouter::Instance().RegisterHandler(module, opcode, handler)

    #define DC_SEND_MESSAGE(player, module, opcode) \
        DCAddon::Message(module, opcode)

    // ========================================================================
    // CHUNKING SUPPORT (for messages > 255 bytes)
    // ========================================================================

    class ChunkedMessage
    {
    public:
        // Split a large message into chunks
        static std::vector<std::string> Chunk(std::string const& message, uint32 maxSize = MAX_CLIENT_MSG_SIZE - 10)
        {
            std::vector<std::string> chunks;

            if (message.size() <= maxSize)
            {
                // No chunking needed, but mark as single chunk
                chunks.push_back("0|1|" + message);
                return chunks;
            }

            uint32 totalChunks = (message.size() + maxSize - 1) / maxSize;

            for (uint32 i = 0; i < totalChunks; ++i)
            {
                std::string chunk = std::to_string(i) + "|" + std::to_string(totalChunks) + "|";
                chunk += message.substr(i * maxSize, maxSize);
                chunks.push_back(chunk);
            }

            return chunks;
        }

        // Reassemble chunks (call per incoming chunk, returns complete message when done)
        bool AddChunk(std::string const& chunk)
        {
            // Parse chunk header: INDEX|TOTAL|DATA. Header parsing runs once
            // per inbound chunk of every large client upload, so it avoids the
            // old stringstream + exception-based std::stoul. (This also fixes
            // payload truncation at the first '\n', which the old getline-based
            // tail read silently caused.)
            size_t const firstSep = chunk.find('|');
            if (firstSep == std::string::npos)
                return false;

            size_t const secondSep = chunk.find('|', firstSep + 1);
            if (secondSep == std::string::npos)
                return false;

            auto parseUint = [](char const* begin, char const* end, uint32& out)
            {
                auto [ptr, ec] = std::from_chars(begin, end, out);
                return ec == std::errc() && ptr == end && begin != end;
            };

            uint32 index = 0;
            uint32 total = 0;
            if (!parseUint(chunk.data(), chunk.data() + firstSep, index)
                || !parseUint(chunk.data() + firstSep + 1, chunk.data() + secondSep, total))
                return false;

            if (total == 0 || index >= total)
                return false;

            if (_totalChunks == 0)
            {
                _totalChunks = total;
                _chunks.resize(total);
                _received.resize(total, false);
            }

            if (index >= _totalChunks || total != _totalChunks)
                return false;

            _chunks[index] = chunk.substr(secondSep + 1);
            if (!_received[index])
            {
                _received[index] = true;
                _receivedCount++;
            }

            return _receivedCount == _totalChunks;
        }

        std::string GetCompleteMessage() const
        {
            std::size_t size = 0;
            for (auto const& chunk : _chunks)
                size += chunk.size();

            std::string result;
            result.reserve(size);
            for (auto const& chunk : _chunks)
                result += chunk;
            return result;
        }

        bool IsComplete() const { return _receivedCount == _totalChunks; }
        void Reset()
        {
            _chunks.clear();
            _received.clear();
            _totalChunks = 0;
            _receivedCount = 0;
        }

    private:
        std::vector<std::string> _chunks;
        std::vector<bool> _received;
        uint32 _totalChunks = 0;
        uint32 _receivedCount = 0;
    };

    // ========================================================================
    // JSON SUPPORT
    // ========================================================================

    // Simple JSON value class for addon communication
    class JsonValue
    {
    public:
        enum Type { Null, Bool, Number, String, Array, Object };

        JsonValue() : _type(Null) {}
        JsonValue(bool v) : _type(Bool), _bool(v) {}
        JsonValue(int32 v) : _type(Number), _number(static_cast<double>(v)) {}
        JsonValue(uint32 v) : _type(Number), _number(static_cast<double>(v)) {}
        JsonValue(double v) : _type(Number), _number(v) {}
        JsonValue(std::string const& v) : _type(String), _string(v) {}
        JsonValue(char const* v) : _type(String), _string(v) {}

        Type GetType() const { return _type; }
        bool IsNull() const { return _type == Null; }
        bool IsBool() const { return _type == Bool; }
        bool IsNumber() const { return _type == Number; }
        bool IsString() const { return _type == String; }
        bool IsArray() const { return _type == Array; }
        bool IsObject() const { return _type == Object; }

        bool AsBool() const { return _bool; }
        double AsNumber() const { return _number; }
        int32 AsInt32() const { return static_cast<int32>(_number); }
        uint32 AsUInt32() const { return static_cast<uint32>(_number); }
        std::string const& AsString() const { return _string; }
        std::vector<JsonValue> const& AsArray() const { return _array; }
        std::map<std::string, JsonValue> const& AsObject() const { return _object; }

        // Object access
        bool HasKey(std::string const& key) const
        {
            return _type == Object && _object.find(key) != _object.end();
        }

        JsonValue const& operator[](std::string const& key) const
        {
            static JsonValue null;
            if (_type != Object) return null;
            auto it = _object.find(key);
            return (it != _object.end()) ? it->second : null;
        }

        // Array access
        JsonValue const& operator[](size_t index) const
        {
            static JsonValue null;
            return (_type == Array && index < _array.size()) ? _array[index] : null;
        }

        size_t Size() const
        {
            if (_type == Array) return _array.size();
            if (_type == Object) return _object.size();
            return 0;
        }

        // Building JSON
        void SetNull() { _type = Null; }
        void Set(bool v) { _type = Bool; _bool = v; }
        void Set(double v) { _type = Number; _number = v; }
        void Set(std::string const& v) { _type = String; _string = v; }

        void SetArray() { _type = Array; _array.clear(); }
        void SetArray(size_t reserveCount)
        {
            _type = Array;
            _array.clear();
            _array.reserve(reserveCount);
        }
        void Push(JsonValue const& v) { if (_type == Array) _array.push_back(v); }
        void Push(JsonValue&& v) { if (_type == Array) _array.push_back(std::move(v)); }

        void SetObject() { _type = Object; _object.clear(); }
        void Set(std::string const& key, JsonValue const& v)
        {
            if (_type == Object) _object[key] = v;
        }
        void Set(std::string const& key, JsonValue&& v)
        {
            if (_type == Object) _object[key] = std::move(v);
        }

        std::size_t EstimateEncodedSize() const
        {
            switch (_type)
            {
                case Null:
                    return 4;
                case Bool:
                    return _bool ? 4 : 5;
                case Number: {
                    // Integer values dominate addon payloads; reserve for the
                    // fast path and keep a safe fallback budget for doubles.
                    long long integralValue = 0;
                    if (TryGetIntegralValue(_number, integralValue))
                        return CountIntegerChars(integralValue);

                    return 24;
                }
                case String: {
                    std::size_t size = 2;
                    for (char c : _string)
                    {
                        if (c == '"' || c == '\\' || c == '\n'
                            || c == '\r' || c == '\t')
                        {
                            size += 2;
                        }
                        else
                        {
                            ++size;
                        }
                    }

                    return size;
                }
                case Array: {
                    std::size_t size = 2;
                    if (!_array.empty())
                        size += (_array.size() - 1);

                    for (JsonValue const& value : _array)
                        size += value.EstimateEncodedSize();

                    return size;
                }
                case Object: {
                    std::size_t size = 2;
                    bool first = true;
                    for (auto const& [k, v] : _object)
                    {
                        if (!first)
                            ++size;
                        first = false;

                        size += 3;
                        for (char c : k)
                        {
                            if (c == '"' || c == '\\' || c == '\n'
                                || c == '\r' || c == '\t')
                            {
                                size += 2;
                            }
                            else
                            {
                                ++size;
                            }
                        }

                        size += v.EstimateEncodedSize();
                    }
                    return size;
                }
            }
            return 4;
        }

        void AppendEncodedTo(std::string& out) const
        {
            switch (_type)
            {
                case Null:
                    out += "null";
                    return;
                case Bool:
                    out += _bool ? "true" : "false";
                    return;
                case Number: {
                    // IMPORTANT: Preserve integer fidelity for large IDs (e.g. spawnId ~= 9,000,000).
                    // Default iostream precision (6) would round 9000189/9000191 to 9.00019e+06.
                    // JSON has no nan or inf; one of them would make the whole message unreadable.
                    if (!std::isfinite(_number))
                    {
                        out += "null";
                        return;
                    }

                    long long integralValue = 0;
                    if (TryGetIntegralValue(_number, integralValue))
                    {
                        AppendInteger(integralValue, out);
                        return;
                    }

                    std::ostringstream ss;
                    ss << std::setprecision(15) << _number;
                    out += ss.str();
                    return;
                }
                case String: {
                    out.push_back('"');
                    AppendEscapedString(_string, out);
                    out.push_back('"');
                    return;
                }
                case Array: {
                    out.push_back('[');
                    for (size_t i = 0; i < _array.size(); ++i)
                    {
                        if (i > 0)
                            out.push_back(',');
                        _array[i].AppendEncodedTo(out);
                    }
                    out.push_back(']');
                    return;
                }
                case Object: {
                    out.push_back('{');
                    bool first = true;
                    for (auto const& [k, v] : _object)
                    {
                        if (!first)
                            out.push_back(',');
                        first = false;
                        out.push_back('"');
                        AppendEscapedString(k, out);
                        out.push_back('"');
                        out.push_back(':');
                        v.AppendEncodedTo(out);
                    }
                    out.push_back('}');
                    return;
                }
            }
        }

        // Encode to JSON string
        std::string Encode() const
        {
            std::string result;
            result.reserve(EstimateEncodedSize());
            AppendEncodedTo(result);
            return result;
        }

    private:
        static bool TryGetIntegralValue(double value, long long& out)
        {
            if (!std::isfinite(value))
                return false;

            double intPart = 0.0;
            if (std::modf(value, &intPart) != 0.0)
                return false;

            if (intPart < static_cast<double>(std::numeric_limits<long long>::min())
                || intPart > static_cast<double>(std::numeric_limits<long long>::max()))
            {
                return false;
            }

            out = static_cast<long long>(intPart);
            return true;
        }

        static std::size_t CountIntegerChars(long long value)
        {
            char buffer[32];
            auto [ptr, ec] = std::to_chars(buffer, buffer + sizeof(buffer), value);
            if (ec != std::errc())
                return 24;

            return static_cast<std::size_t>(ptr - buffer);
        }

        static void AppendInteger(long long value, std::string& out)
        {
            char buffer[32];
            auto [ptr, ec] = std::to_chars(buffer, buffer + sizeof(buffer), value);
            if (ec != std::errc())
            {
                out += std::to_string(value);
                return;
            }

            out.append(buffer, static_cast<std::size_t>(ptr - buffer));
        }

        static void AppendEscapedString(std::string const& source,
            std::string& out)
        {
            for (char c : source)
            {
                if (c == '"')
                    out += "\\\"";
                else if (c == '\\')
                    out += "\\\\";
                else if (c == '\n')
                    out += "\\n";
                else if (c == '\r')
                    out += "\\r";
                else if (c == '\t')
                    out += "\\t";
                else
                    out.push_back(c);
            }
        }

        Type _type = Null;
        bool _bool = false;
        double _number = 0.0;
        std::string _string;
        std::vector<JsonValue> _array;
        std::map<std::string, JsonValue> _object;
    };

    // Simple JSON parser
    class JsonParser
    {
    public:
        static JsonValue Parse(std::string const& json)
        {
            size_t pos = 0;
            return ParseValue(json, pos, 0);
        }

    private:
        // Inbound payloads come straight from the client, so nesting is capped
        // the same as the outbound validator (MAX_DEPTH in dc_addon_utils.h).
        // Without it a 512 KB chunked "[[[[..." recurses until the stack runs out.
        static constexpr uint32 MAX_PARSE_DEPTH = 64;

        static void SkipWhitespace(std::string const& s, size_t& pos)
        {
            while (pos < s.size() && (s[pos] == ' ' || s[pos] == '\t' || s[pos] == '\n' || s[pos] == '\r'))
                ++pos;
        }

        // Returns Null WITHOUT advancing pos on a token it does not recognise
        // (e.g. "nan", "x"); the array/object loops rely on that to stop.
        static JsonValue ParseValue(std::string const& s, size_t& pos, uint32 depth)
        {
            SkipWhitespace(s, pos);
            if (pos >= s.size()) return JsonValue();

            char c = s[pos];
            if (c == '"') return ParseString(s, pos);
            if (c == '{' || c == '[')
            {
                if (depth >= MAX_PARSE_DEPTH)
                {
                    // Consume the rest so every enclosing loop terminates too.
                    pos = s.size();
                    return JsonValue();
                }

                return (c == '{') ? ParseObject(s, pos, depth + 1) : ParseArray(s, pos, depth + 1);
            }
            if (c == 't' && s.compare(pos, 4, "true") == 0) { pos += 4; return JsonValue(true); }
            if (c == 'f' && s.compare(pos, 5, "false") == 0) { pos += 5; return JsonValue(false); }
            if (c == 'n' && s.compare(pos, 4, "null") == 0) { pos += 4; return JsonValue(); }
            if (c == '-' || (c >= '0' && c <= '9')) return ParseNumber(s, pos);

            return JsonValue();
        }

        static JsonValue ParseString(std::string const& s, size_t& pos)
        {
            if (s[pos] != '"') return JsonValue();
            ++pos;
            std::string result;
            while (pos < s.size() && s[pos] != '"')
            {
                if (s[pos] == '\\' && pos + 1 < s.size())
                {
                    ++pos;
                    char esc = s[pos];
                    if (esc == '"') result += '"';
                    else if (esc == '\\') result += '\\';
                    else if (esc == 'n') result += '\n';
                    else if (esc == 'r') result += '\r';
                    else if (esc == 't') result += '\t';
                    else if (esc == 'u') { pos += 4; result += '?'; }  // Skip unicode
                    ++pos;
                }
                else
                {
                    result += s[pos++];
                }
            }
            if (pos < s.size()) ++pos;  // Skip closing "
            return JsonValue(result);
        }

        static JsonValue ParseNumber(std::string const& s, size_t& pos)
        {
            size_t start = pos;
            bool negative = false;
            if (s[pos] == '-')
            {
                negative = true;
                ++pos;
            }

            uint64 integerValue = 0;
            bool hasDigits = false;
            bool integerOverflow = false;

            while (pos < s.size() && s[pos] >= '0' && s[pos] <= '9')
            {
                hasDigits = true;
                uint32 digit = static_cast<uint32>(s[pos] - '0');
                if (!integerOverflow)
                {
                    if (integerValue > ((std::numeric_limits<uint64>::max() - digit) / 10))
                        integerOverflow = true;
                    else
                        integerValue = (integerValue * 10) + digit;
                }

                ++pos;
            }

            bool isFloating = false;
            if (pos < s.size() && s[pos] == '.')
            {
                isFloating = true;
                ++pos;
                while (pos < s.size() && s[pos] >= '0' && s[pos] <= '9')
                    ++pos;
            }
            if (pos < s.size() && (s[pos] == 'e' || s[pos] == 'E'))
            {
                isFloating = true;
                ++pos;
                if (pos < s.size() && (s[pos] == '+' || s[pos] == '-'))
                    ++pos;
                while (pos < s.size() && s[pos] >= '0' && s[pos] <= '9')
                    ++pos;
            }

            // "-" with no digits: strtod on the rest would read "-nan" or "-inf"
            if (!hasDigits)
                return JsonValue(0.0);

            if (!isFloating && !integerOverflow)
            {
                double value = static_cast<double>(integerValue);
                return JsonValue(negative ? -value : value);
            }

            // Only the span scanned above, and finite: "1e999" is infinity, and a non-finite number
            // passes every clamp (NaN compares false) and reaches SQL unquoted, which aborts the server
            double const value = std::strtod(s.substr(start, pos - start).c_str(), nullptr);
            return JsonValue(std::isfinite(value) ? value : 0.0);
        }

        // Every loop iteration must either consume a ',' or leave the loop:
        // ParseValue does not advance on an unknown token, so continuing on
        // anything else (the old behaviour) spun forever pushing Nulls --
        // one "[x]" in a client whisper hung the world thread.
        static JsonValue ParseArray(std::string const& s, size_t& pos, uint32 depth)
        {
            if (s[pos] != '[') return JsonValue();
            ++pos;
            JsonValue arr;
            arr.SetArray();
            SkipWhitespace(s, pos);
            if (pos < s.size() && s[pos] == ']') { ++pos; return arr; }
            while (pos < s.size()) {
                arr.Push(ParseValue(s, pos, depth));
                SkipWhitespace(s, pos);
                if (pos >= s.size()) break;
                if (s[pos] == ']') { ++pos; break; }
                if (s[pos] != ',') break;
                ++pos;
            }
            return arr;
        }

        static JsonValue ParseObject(std::string const& s, size_t& pos, uint32 depth)
        {
            if (s[pos] != '{') return JsonValue();
            ++pos;
            JsonValue obj;
            obj.SetObject();
            SkipWhitespace(s, pos);
            if (pos < s.size() && s[pos] == '}') { ++pos; return obj; }
            while (pos < s.size()) {
                SkipWhitespace(s, pos);
                JsonValue keyVal = ParseString(s, pos);
                if (!keyVal.IsString()) break;
                SkipWhitespace(s, pos);
                if (pos >= s.size() || s[pos] != ':') break;
                ++pos;
                obj.Set(keyVal.AsString(), ParseValue(s, pos, depth));
                SkipWhitespace(s, pos);
                if (pos >= s.size()) break;
                if (s[pos] == '}') { ++pos; break; }
                if (s[pos] != ',') break;
                ++pos;
            }
            return obj;
        }
    };

    // JSON Message builder
    class JsonMessage
    {
    public:
        JsonMessage(std::string const& module, uint8 opcode, JsonValue const& json)
            : _module(module), _opcode(opcode), _json(json) {}

        JsonMessage(std::string const& module, uint8 opcode)
            : _module(module), _opcode(opcode)
        {
            _json.SetObject();
        }

        JsonMessage& SetRequestId(std::string const& requestId)
        {
            _requestId = IsSafeRequestId(requestId) ? requestId : std::string();
            return *this;
        }

        JsonMessage& Set(std::string const& key, bool v)
        {
            ClearPreEncodedJson();
            _json.Set(key, JsonValue(v));
            return *this;
        }
        JsonMessage& Set(std::string const& key, int32 v)
        {
            ClearPreEncodedJson();
            _json.Set(key, JsonValue(v));
            return *this;
        }
        JsonMessage& Set(std::string const& key, uint32 v)
        {
            ClearPreEncodedJson();
            _json.Set(key, JsonValue(v));
            return *this;
        }
        JsonMessage& Set(std::string const& key, double v)
        {
            ClearPreEncodedJson();
            _json.Set(key, JsonValue(v));
            return *this;
        }
        JsonMessage& Set(std::string const& key, std::string const& v)
        {
            ClearPreEncodedJson();
            _json.Set(key, JsonValue(v));
            return *this;
        }
        JsonMessage& Set(std::string const& key, char const* v)
        {
            ClearPreEncodedJson();
            _json.Set(key, JsonValue(v));
            return *this;
        }
        JsonMessage& Set(std::string const& key, JsonValue const& v)
        {
            ClearPreEncodedJson();
            _json.Set(key, v);
            return *this;
        }
        JsonMessage& Set(std::string const& key, JsonValue&& v)
        {
            ClearPreEncodedJson();
            _json.Set(key, std::move(v));
            return *this;
        }
        JsonMessage& SetPreEncodedJson(std::string const& json)
        {
            _preEncodedJson = json;
            _hasPreEncodedJson = true;
            return *this;
        }
        JsonMessage& SetPreEncodedJson(std::string&& json)
        {
            _preEncodedJson = std::move(json);
            _hasPreEncodedJson = true;
            return *this;
        }

        // Public accessor for the encoded JSON payload, used by dual-send
        // helpers that emit the same JSON via SMSG_DC_NATIVE_ENVELOPE.
        std::string Encode() const
        {
            return EncodeJson();
        }

        // Public accessor for the logical opcode, used by dual-send helpers
        // that forward the same message over a native dedicated opcode.
        uint8 GetOpcode() const { return _opcode; }

        std::string Build() const
        {
            std::string const opcode = std::to_string(_opcode);
            std::string result;
            result.reserve(_module.size() + opcode.size() + GetEncodedJsonSize()
                + (_requestId.empty() ? 3 : (8 + _requestId.size())));

            result = _module;
            result += DELIMITER;
            result += opcode;
            result += DELIMITER;
            if (!_requestId.empty())
            {
                result += "RID:";
                result += _requestId;
                result += DELIMITER;
            }
            result += JSON_MARKER;
            result += DELIMITER;
            AppendEncodedJsonTo(result);
            return result;
        }

        void Send(Player* player) const
        {
            if (!player || !player->GetSession())
                return;

            // Same gate as Message::Send. Bots have no client, and without it
            // each send ran the transport probe (a capability warm-up query on
            // a registry miss) and a JSON encode before SendRaw dropped it.
            if (IsBotRecipient(player))
                return;

            if (IsErrorOpcode(_module, _opcode))
            {
                char const* key = _json.HasKey("error") ? "error" : "message";
                LogServerError(player, _module, _opcode, true,
                    _json.HasKey(key) ? _json[key].AsString() : EncodeJson());
            }

            // Generic native bridge: route over the dedicated native opcode when
            // this module has a negotiated native capability. Body carries the
            // JSON marker so the client reconstructs an identical addon message.
            // The eligibility probe runs first so recipients on the addon
            // transport never pay for building the native body; EncodeJson()
            // memoizes, so broadcast loops sending the same message to many
            // players serialize the JSON once, not per recipient.
            if (CanUseModuleNativeMessage(player, _module)
                && TrySendModuleNativeMessage(player, _module, _opcode,
                       std::string(JSON_MARKER) + DELIMITER + EncodeJson()))
            {
                return;
            }

            uint32 sendStartMs = getMSTime();

            std::string effectiveRequestId = _requestId;
            if (effectiveRequestId.empty())
            {
                std::string const& ctxReqId = GetCurrentRequestId();
                if (IsSafeRequestId(ctxReqId))
                    effectiveRequestId = ctxReqId;
            }

            std::string payload;
            if (!effectiveRequestId.empty() && effectiveRequestId != _requestId)
            {
                payload = _module;
                payload += DELIMITER;
                payload += std::to_string(_opcode);
                payload += DELIMITER;
                payload += "RID:";
                payload += effectiveRequestId;
                payload += DELIMITER;
                payload += JSON_MARKER;
                payload += DELIMITER;
                payload += EncodeJson();
            }
            else
            {
                payload = Build();
            }

            if (IsS2CProtocolLoggingEnabled())
            {
                std::string preview = payload.length() > 255 ? payload.substr(0, 255) : payload;
                uint32 processingTimeMs = effectiveRequestId.empty() ? 0 : GetPendingRequestElapsedMs(player, effectiveRequestId);
                if (processingTimeMs == 0)
                {
                    processingTimeMs = getMSTimeDiff(sendStartMs, getMSTime());
                    if (processingTimeMs == 0)
                        processingTimeMs = 1;
                }
                LogS2CMessage(player, _module, _opcode, payload.length(), effectiveRequestId.empty(), preview, processingTimeMs);
            }

            // If the payload is large, split it into chunk frames.
            // Client-side DCAddonProtocol reassembles INDEX|TOTAL|DATA before parsing.
            if (payload.length() > MAX_CLIENT_MSG_SIZE - 10)
            {
                auto chunks = ChunkedMessage::Chunk(payload);
                for (auto const& chunk : chunks)
                {
                    std::string fullMsg = std::string(DC_PREFIX) + "\t" + chunk;
                    WorldPacket data;
                    ChatHandler::BuildChatPacket(data, CHAT_MSG_WHISPER, LANG_ADDON, player, player, fullMsg);
                    player->SendDirectMessage(&data);
                }
                if (!effectiveRequestId.empty())
                    NotifyResponseSent(player, effectiveRequestId);
                return;
            }

            // Build the full message with DC prefix and tab separator
            std::string fullMsg = std::string(DC_PREFIX) + "\t" + payload;

            // Use proper ChatHandler to build addon message packet
            WorldPacket data;
            ChatHandler::BuildChatPacket(data, CHAT_MSG_WHISPER, LANG_ADDON, player, player, fullMsg);
            player->SendDirectMessage(&data);

            if (!effectiveRequestId.empty())
                NotifyResponseSent(player, effectiveRequestId);
        }

    private:
        void ClearPreEncodedJson()
        {
            _hasPreEncodedJson = false;
            _preEncodedJson.clear();
        }

        std::size_t GetEncodedJsonSize() const
        {
            return _hasPreEncodedJson ? _preEncodedJson.size()
                : _json.EstimateEncodedSize();
        }

        void AppendEncodedJsonTo(std::string& out) const
        {
            if (_hasPreEncodedJson)
            {
                out += _preEncodedJson;
                return;
            }

            _json.AppendEncodedTo(out);
        }

        // Memoizing: the first call caches the encoded form, so repeated sends
        // of the same message (broadcast loops) and the Build()/native double
        // use within one Send() serialize once. Any Set() invalidates via
        // ClearPreEncodedJson(), which keeps the memo coherent.
        std::string const& EncodeJson() const
        {
            if (!_hasPreEncodedJson)
            {
                _preEncodedJson = _json.Encode();
                _hasPreEncodedJson = true;
            }
            return _preEncodedJson;
        }

        std::string _module;
        uint8 _opcode;
        JsonValue _json;
        std::string _requestId;
        mutable std::string _preEncodedJson;
        mutable bool _hasPreEncodedJson = false;
    };

    // Check if a parsed message contains JSON
    inline bool IsJsonMessage(ParsedMessage const& msg)
    {
        return msg.GetDataCount() > 0 && msg.GetString(0) == JSON_MARKER;
    }

    // Get JSON data from a message (returns empty JsonValue if not JSON)
    inline JsonValue GetJsonData(ParsedMessage const& msg)
    {
        if (!IsJsonMessage(msg) || msg.GetDataCount() < 2)
            return JsonValue();

        return JsonParser::Parse(msg.GetString(1));
    }

}  // namespace DCAddon

#endif // DC_ADDON_NAMESPACE_H
