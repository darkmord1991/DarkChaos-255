/*
 * Dark Chaos - AOE Loot Addon Module Handler
 * ===========================================
 *
 * Handles DC|AOE|... messages for AOE loot settings sync.
 * Integrates with dc_aoeloot_extensions.cpp
 *
 * Copyright (C) 2024 Dark Chaos Development Team
 */

#include "dc_addon_namespace.h"
#include "ScriptMgr.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "DatabaseEnv.h"
#include "Config.h"
#include "Log.h"
#include "Chat.h"
#include "StringFormat.h"
#include "DC/CrossSystem/CrossSystemCommon.h"
#include "ObjectGuid.h"
#include "DC/dc_aoeloot_schema.h"
#include <algorithm>
#include <cctype>
#include <mutex>
#include <sstream>

// Forward declaration from dc_aoeloot_extensions.cpp to get live in-memory stats
namespace DCAoELootExt
{
    void GetDetailedStats(ObjectGuid playerGuid, uint32& itemsLooted, uint64& goldLooted, uint32& upgradesFound);
    bool GetPlayerShowMessages(ObjectGuid playerGuid);
    bool IsPlayerAoELootEnabled(ObjectGuid playerGuid);
    uint8 GetPlayerMinQuality(ObjectGuid playerGuid);
    bool GetPlayerAutoSkin(ObjectGuid playerGuid);
    bool GetPlayerSmartLoot(ObjectGuid playerGuid);
    bool GetPlayerAutoVendorPoor(ObjectGuid playerGuid);
    bool GetPlayerGoldOnly(ObjectGuid playerGuid);
    float GetPlayerLootRange(ObjectGuid playerGuid);
    uint32 GetPlayerIgnoredCount(ObjectGuid playerGuid);
    void GetQualityStats(ObjectGuid playerGuid,
                         uint32& poor, uint32& common, uint32& uncommon,
                         uint32& rare, uint32& epic, uint32& legendary,
                         uint32& filtPoor, uint32& filtCommon, uint32& filtUncommon,
                         uint32& filtRare, uint32& filtEpic, uint32& filtLegendary);

    // In-memory preference setters (for real-time updates)
    void SetPlayerMinQuality(ObjectGuid playerGuid, uint8 quality);
    void SetPlayerAoELootEnabled(ObjectGuid playerGuid, bool enabled);
    void SetPlayerShowMessages(ObjectGuid playerGuid, bool value);
    void SetPlayerAutoSkin(ObjectGuid playerGuid, bool value);
    void SetPlayerSmartLoot(ObjectGuid playerGuid, bool value);
    void SetPlayerAutoVendorPoor(ObjectGuid playerGuid, bool value);
    void SetPlayerGoldOnly(ObjectGuid playerGuid, bool value);
    void SetPlayerLootRange(ObjectGuid playerGuid, float value);
    void TogglePlayerIgnoredItem(ObjectGuid playerGuid, uint32 itemId);

    // Looter-pet pathfinding flags (server-wide, mirrors .lpet path* commands)
    void SetLooterPetPathfindingEnabled(bool value);
    void SetLooterPetPathAllowIncomplete(bool value);
    void SetLooterPetPathRejectShortcut(bool value);
}

// Forward declarations from dc_looter_pet.cpp (QOL) so addon opcodes drive the
// same state as the .lpet chat commands. Only the enable is per-player; the
// rest mutates the server-wide looter-pet config (same as the commands).
namespace DCLooterPet
{
    void SetEnabledForPlayer(Player* player, bool enabled);
    void SetFallbackToPlayerAnchor(bool value);
    void SetCompanionLeashEnabled(bool value);
    void SetCompanionLeashDistance(float value);
}

namespace DCAddon
{
namespace AOELoot
{
    // Player settings storage (in-memory cache, synced to DB)
    struct PlayerAOESettings
    {
        bool enabled = true;
        bool showMessages = true;
        uint8 minQuality = 0;
        bool autoSkin = false;
        bool smartLoot = true;
        bool autoVendorPoor = false;
        bool goldOnly = false;
        float lootRange = 30.0f;
    };

    static std::unordered_map<uint32, PlayerAOESettings> s_PlayerSettings;
    static std::mutex s_SettingsMutex;  // Thread safety for settings access

    // Shared with the gameplay path via DC/dc_aoeloot_schema.h. That descriptor
    // also carries hasIgnoredItems / hasActivePreset, which this path does not
    // select: the ignore list and the active preset reach the client through the
    // DCAoELootExt in-memory accessors, not through this SELECT.
    using DCAoELoot::PreferenceSchemaInfo;

    static PreferenceSchemaInfo const& GetPreferenceSchemaInfo()
    {
        return DCAoELoot::GetPreferenceSchema();
    }

    static bool JsonGetBool(JsonValue const& json, std::string const& key, bool defaultValue = false)
    {
        JsonValue const& value = json[key];
        if (value.IsBool())
            return value.AsBool();
        if (value.IsNumber())
            return value.AsInt32() != 0;
        if (value.IsString())
        {
            std::string lower = value.AsString();
            std::transform(lower.begin(), lower.end(), lower.begin(),
                [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            return lower == "1" || lower == "true" || lower == "yes" || lower == "on";
        }
        return defaultValue;
    }

    static uint32 JsonGetUInt(JsonValue const& json, std::string const& key, uint32 defaultValue = 0)
    {
        JsonValue const& value = json[key];
        if (value.IsNumber())
            return value.AsUInt32();
        if (value.IsString())
        {
            try
            {
                return static_cast<uint32>(std::stoul(value.AsString()));
            }
            catch (...)
            {
                return defaultValue;
            }
        }
        return defaultValue;
    }

    static float JsonGetFloat(JsonValue const& json, std::string const& key, float defaultValue = 0.0f)
    {
        JsonValue const& value = json[key];
        if (value.IsNumber())
            return static_cast<float>(value.AsNumber());
        if (value.IsString())
        {
            try
            {
                // "nan" and "inf" parse; they pass every clamp and reach SQL unquoted
                float const parsed = std::stof(value.AsString());
                return std::isfinite(parsed) ? parsed : defaultValue;
            }
            catch (...)
            {
                return defaultValue;
            }
        }
        return defaultValue;
    }

    static void SendSettingsSync(Player* player);

    // Load settings from DB for player (async -- this used to run a synchronous
    // CharacterDatabase query on the world thread on every login)
    // Uses dc_aoeloot_preferences (same table as dc_aoeloot_extensions.cpp)
    static void LoadPlayerSettingsAsync(Player* player, bool sendSyncAfter)
    {
        PreferenceSchemaInfo const schema = GetPreferenceSchemaInfo();

        std::vector<std::string> columns =
        {
            "aoe_enabled",
            "min_quality",
            "auto_skin",
            "smart_loot"
        };

        if (schema.hasShowMessages)
            columns.push_back("show_messages");
        if (schema.hasAutoVendorPoor)
            columns.push_back("auto_vendor_poor");
        if (schema.hasGoldOnly)
            columns.push_back("gold_only");
        if (schema.hasLootRange)
            columns.push_back("loot_range");

        ObjectGuid const playerGuid = player->GetGUID();
        std::string query = Acore::StringFormat(
            "SELECT {} FROM dc_aoeloot_preferences WHERE player_guid = {}",
            DCUtils::JoinStringList(columns), playerGuid.GetCounter());

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(query)
            .WithCallback([playerGuid, schema, sendSyncAfter](QueryResult result)
        {
            Player* player = ObjectAccessor::FindPlayer(playerGuid);
            if (!player || !player->GetSession())
                return;

            PlayerAOESettings settings;
            settings.enabled = DCAoELootExt::IsPlayerAoELootEnabled(playerGuid);
            settings.showMessages = DCAoELootExt::GetPlayerShowMessages(playerGuid);
            settings.minQuality = DCAoELootExt::GetPlayerMinQuality(playerGuid);
            settings.autoSkin = DCAoELootExt::GetPlayerAutoSkin(playerGuid);
            settings.smartLoot = DCAoELootExt::GetPlayerSmartLoot(playerGuid);
            settings.autoVendorPoor = DCAoELootExt::GetPlayerAutoVendorPoor(playerGuid);
            settings.goldOnly = DCAoELootExt::GetPlayerGoldOnly(playerGuid);
            settings.lootRange = DCAoELootExt::GetPlayerLootRange(playerGuid);

            if (result)
            {
                Field* fields = result->Fetch();
                uint8 idx = 0;
                settings.enabled = fields[idx++].Get<bool>();
                settings.minQuality = fields[idx++].Get<uint8>();
                settings.autoSkin = fields[idx++].Get<bool>();
                settings.smartLoot = fields[idx++].Get<bool>();

                if (schema.hasShowMessages)
                    settings.showMessages = fields[idx++].Get<bool>();

                if (schema.hasAutoVendorPoor)
                    settings.autoVendorPoor = fields[idx++].Get<bool>();

                if (schema.hasGoldOnly)
                    settings.goldOnly = fields[idx++].Get<bool>();

                if (schema.hasLootRange)
                {
                    settings.lootRange = fields[idx++].Get<float>();
                    if (settings.lootRange < 5.0f || settings.lootRange > 100.0f)
                        settings.lootRange = DCAoELootExt::GetPlayerLootRange(playerGuid);
                }
            }

            DCAoELootExt::SetPlayerAoELootEnabled(playerGuid, settings.enabled);
            DCAoELootExt::SetPlayerShowMessages(playerGuid, settings.showMessages);
            DCAoELootExt::SetPlayerMinQuality(playerGuid, settings.minQuality);
            DCAoELootExt::SetPlayerAutoSkin(playerGuid, settings.autoSkin);
            DCAoELootExt::SetPlayerSmartLoot(playerGuid, settings.smartLoot);
            DCAoELootExt::SetPlayerAutoVendorPoor(playerGuid, settings.autoVendorPoor);
            DCAoELootExt::SetPlayerGoldOnly(playerGuid, settings.goldOnly);
            DCAoELootExt::SetPlayerLootRange(playerGuid, settings.lootRange);

            {
                std::lock_guard<std::mutex> lock(s_SettingsMutex);
                s_PlayerSettings[playerGuid.GetCounter()] = settings;
            }

            if (sendSyncAfter)
                SendSettingsSync(player);
        }));
    }

    // Save settings to DB
    // Uses dc_aoeloot_preferences (same table as dc_aoeloot_extensions.cpp)
    static void SavePlayerSettings(Player* player)
    {
        uint32 guid = player->GetGUID().GetCounter();
        PlayerAOESettings snapshot;
        {
            std::lock_guard<std::mutex> lock(s_SettingsMutex);
            auto it = s_PlayerSettings.find(guid);
            if (it == s_PlayerSettings.end())
                return;
            snapshot = it->second;
        }

        snapshot.enabled = DCAoELootExt::IsPlayerAoELootEnabled(player->GetGUID());
        snapshot.showMessages = DCAoELootExt::GetPlayerShowMessages(player->GetGUID());
        snapshot.minQuality = DCAoELootExt::GetPlayerMinQuality(player->GetGUID());
        snapshot.autoSkin = DCAoELootExt::GetPlayerAutoSkin(player->GetGUID());
        snapshot.smartLoot = DCAoELootExt::GetPlayerSmartLoot(player->GetGUID());
        snapshot.autoVendorPoor = DCAoELootExt::GetPlayerAutoVendorPoor(player->GetGUID());
        snapshot.goldOnly = DCAoELootExt::GetPlayerGoldOnly(player->GetGUID());
        snapshot.lootRange = DCAoELootExt::GetPlayerLootRange(player->GetGUID());

        PreferenceSchemaInfo const& schema = GetPreferenceSchemaInfo();

        std::vector<std::string> columns =
        {
            "player_guid",
            "aoe_enabled",
            "min_quality",
            "auto_skin",
            "smart_loot"
        };

        std::vector<std::string> values =
        {
            std::to_string(guid),
            snapshot.enabled ? "1" : "0",
            std::to_string(snapshot.minQuality),
            snapshot.autoSkin ? "1" : "0",
            snapshot.smartLoot ? "1" : "0"
        };

        // new.col = the incoming row (alias below); VALUES(col) is deprecated and warns once per column
        std::vector<std::string> updates =
        {
            "aoe_enabled = new.aoe_enabled",
            "min_quality = new.min_quality",
            "auto_skin = new.auto_skin",
            "smart_loot = new.smart_loot"
        };

        if (schema.hasShowMessages)
        {
            columns.push_back("show_messages");
            values.push_back(snapshot.showMessages ? "1" : "0");
            updates.push_back("show_messages = new.show_messages");
        }

        if (schema.hasAutoVendorPoor)
        {
            columns.push_back("auto_vendor_poor");
            values.push_back(snapshot.autoVendorPoor ? "1" : "0");
            updates.push_back("auto_vendor_poor = new.auto_vendor_poor");
        }

        if (schema.hasGoldOnly)
        {
            columns.push_back("gold_only");
            values.push_back(snapshot.goldOnly ? "1" : "0");
            updates.push_back("gold_only = new.gold_only");
        }

        if (schema.hasLootRange)
        {
            // Formatted unquoted into the statement: anything non-finite would be read as a column
            // name ("nan", "inf"), an unknown-column error that aborts the worldserver
            float persistedRange = snapshot.lootRange;
            if (!std::isfinite(persistedRange) || persistedRange < 5.0f || persistedRange > 100.0f)
                persistedRange = DCAoELootExt::GetPlayerLootRange(player->GetGUID());
            if (!std::isfinite(persistedRange) || persistedRange < 5.0f || persistedRange > 100.0f)
                persistedRange = 30.0f;

            columns.push_back("loot_range");
            values.push_back(Acore::StringFormat("{}", persistedRange));
            updates.push_back("loot_range = new.loot_range");
        }

        CharacterDatabase.Execute(Acore::StringFormat(
            "INSERT INTO dc_aoeloot_preferences ({}) VALUES ({}) AS new ON DUPLICATE KEY UPDATE {}",
            DCUtils::JoinStringList(columns), DCUtils::JoinStringList(values), DCUtils::JoinStringList(updates)));
    }

    // Send current settings to client
    static void SendSettingsSync(Player* player)
    {
        uint32 guid = player->GetGUID().GetCounter();
        PlayerAOESettings snapshot;
        bool needsLoad = false;
        {
            std::lock_guard<std::mutex> lock(s_SettingsMutex);
            auto it = s_PlayerSettings.find(guid);
            if (it == s_PlayerSettings.end())
                needsLoad = true;
            else
                snapshot = it->second;
        }

        if (needsLoad)
        {
            // Async load repopulates the cache, then re-enters this function.
            LoadPlayerSettingsAsync(player, true);
            return;
        }

        snapshot.enabled = DCAoELootExt::IsPlayerAoELootEnabled(player->GetGUID());
        snapshot.showMessages = DCAoELootExt::GetPlayerShowMessages(player->GetGUID());
        snapshot.minQuality = DCAoELootExt::GetPlayerMinQuality(player->GetGUID());
        snapshot.autoSkin = DCAoELootExt::GetPlayerAutoSkin(player->GetGUID());
        snapshot.smartLoot = DCAoELootExt::GetPlayerSmartLoot(player->GetGUID());
        snapshot.autoVendorPoor = DCAoELootExt::GetPlayerAutoVendorPoor(player->GetGUID());
        snapshot.goldOnly = DCAoELootExt::GetPlayerGoldOnly(player->GetGUID());
        snapshot.lootRange = DCAoELootExt::GetPlayerLootRange(player->GetGUID());

        {
            std::lock_guard<std::mutex> lock(s_SettingsMutex);
            s_PlayerSettings[guid] = snapshot;
        }

        Message(Module::AOE_LOOT, Opcode::AOE::SMSG_SETTINGS_SYNC)
                .Add(snapshot.enabled)
                .Add(snapshot.showMessages)
                .Add(snapshot.minQuality)
                .Add(snapshot.autoSkin)
                .Add(snapshot.smartLoot)
                .Add(snapshot.autoVendorPoor)
                .Add(snapshot.goldOnly)
                .Add(snapshot.lootRange)
            .Send(player);
    }

    static bool GetRequestBool(ParsedMessage const& msg, std::string const& key, bool defaultValue = false)
    {
        if (IsJsonMessage(msg))
            return JsonGetBool(GetJsonData(msg), key, defaultValue);
        return msg.GetDataCount() > 0 ? msg.GetBool(0) : defaultValue;
    }

    static uint32 GetRequestUInt(ParsedMessage const& msg, std::string const& key, uint32 defaultValue = 0)
    {
        if (IsJsonMessage(msg))
            return JsonGetUInt(GetJsonData(msg), key, defaultValue);
        return msg.GetDataCount() > 0 ? msg.GetUInt32(0) : defaultValue;
    }

    static float GetRequestFloat(ParsedMessage const& msg, std::string const& key, float defaultValue = 0.0f)
    {
        if (IsJsonMessage(msg))
            return JsonGetFloat(GetJsonData(msg), key, defaultValue);
        return msg.GetDataCount() > 0 ? msg.GetFloat(0) : defaultValue;
    }

    // Handler: Toggle AOE loot enabled
    static void HandleToggleEnabled(Player* player, ParsedMessage const& msg)
    {
        uint32 guid = player->GetGUID().GetCounter();
        bool enabled = GetRequestBool(msg, "enabled", true);

        {
            std::lock_guard<std::mutex> lock(s_SettingsMutex);
            s_PlayerSettings[guid].enabled = enabled;
        }

        // Update in-memory prefs used by ac_aoeloot.cpp (critical for real-time effect)
        DCAoELootExt::SetPlayerAoELootEnabled(player->GetGUID(), enabled);

        SavePlayerSettings(player);
        SendSettingsSync(player);

        LOG_DEBUG("dc.addon.aoe", "Player {} {} AOE loot", player->GetName(), enabled ? "enabled" : "disabled");
    }

    // Handler: Set quality filter
    static void HandleSetQuality(Player* player, ParsedMessage const& msg)
    {
        uint32 guid = player->GetGUID().GetCounter();
        uint32 qualityValue = GetRequestUInt(msg, "quality", 0);
        if (IsJsonMessage(msg))
        {
            JsonValue json = GetJsonData(msg);
            if (!json["quality"].IsNumber())
                qualityValue = JsonGetUInt(json, "minQuality", qualityValue);
        }

        uint8 quality = qualityValue > 6 ? 0 : static_cast<uint8>(qualityValue);

        {
            std::lock_guard<std::mutex> lock(s_SettingsMutex);
            s_PlayerSettings[guid].minQuality = quality;
        }

        // Update in-memory prefs used by ac_aoeloot.cpp (critical for real-time effect)
        DCAoELootExt::SetPlayerMinQuality(player->GetGUID(), quality);

        SavePlayerSettings(player);
        SendSettingsSync(player);

        LOG_DEBUG("dc.addon.aoe", "Player {} set min quality to {}", player->GetName(), quality);
    }

    // Handler: Get loot stats - uses live in-memory stats from dc_aoeloot_extensions
    // first, falls back to DB (async) for persisted data from previous sessions
    static void HandleGetStats(Player* player, ParsedMessage const& /*msg*/)
    {
        // Live in-memory stats (updated in real-time by ac_aoeloot.cpp) answer
        // without touching the database
        uint32 memItems = 0;
        uint64 memGold = 0;
        uint32 memUpgrades = 0;
        DCAoELootExt::GetDetailedStats(player->GetGUID(), memItems, memGold, memUpgrades);

        if (memItems > 0 || memGold > 0)
        {
            Message(Module::AOE_LOOT, Opcode::AOE::SMSG_STATS)
                .Add(memItems)
                .Add(std::to_string(memGold))
                .Add(memUpgrades) // upgradesFound maps to skinned in legacy schema
                .Send(player);
            return;
        }

        ObjectGuid const playerGuid = player->GetGUID();
        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(Acore::StringFormat(
            "SELECT COALESCE(total_items, 0), COALESCE(total_gold, 0), "
            "COALESCE(skinned, 0) FROM dc_aoeloot_detailed_stats WHERE player_guid = {}",
            playerGuid.GetCounter()))
            .WithCallback([playerGuid](QueryResult result)
        {
            Player* player = ObjectAccessor::FindPlayer(playerGuid);
            if (!player || !player->GetSession())
                return;

            uint32 items = 0;
            uint64 gold = 0;
            uint32 skinned = 0;
            if (result)
            {
                Field* fields = result->Fetch();
                items = fields[0].Get<uint32>();
                gold = fields[1].Get<uint64>();
                skinned = fields[2].Get<uint32>();
            }

            Message(Module::AOE_LOOT, Opcode::AOE::SMSG_STATS)
                .Add(items)
                .Add(std::to_string(gold))
                .Add(skinned)
                .Send(player);
        }));
    }

    // Handler: Set auto-skin
    static void HandleSetAutoSkin(Player* player, ParsedMessage const& msg)
    {
        uint32 guid = player->GetGUID().GetCounter();
        bool enabled = GetRequestBool(msg, "enabled", false);

        {
            std::lock_guard<std::mutex> lock(s_SettingsMutex);
            s_PlayerSettings[guid].autoSkin = enabled;
        }

        DCAoELootExt::SetPlayerAutoSkin(player->GetGUID(), enabled);
        SavePlayerSettings(player);
        SendSettingsSync(player);

        LOG_DEBUG("dc.addon.aoe", "Player {} {} auto-skin", player->GetName(), enabled ? "enabled" : "disabled");
    }

    // Handler: Set loot range
    static void HandleSetRange(Player* player, ParsedMessage const& msg)
    {
        uint32 guid = player->GetGUID().GetCounter();
        float range = GetRequestFloat(msg, "range", 30.0f);
        if (!std::isfinite(range)) range = 30.0f;
        if (range < 5.0f) range = 5.0f;
        if (range > 100.0f) range = 100.0f;

        {
            std::lock_guard<std::mutex> lock(s_SettingsMutex);
            s_PlayerSettings[guid].lootRange = range;
        }

        DCAoELootExt::SetPlayerLootRange(player->GetGUID(), range);
        SavePlayerSettings(player);
        SendSettingsSync(player);

        LOG_DEBUG("dc.addon.aoe", "Player {} set loot range to {}", player->GetName(), range);
    }

    // Handler: Toggle ignored item filter
    static void HandleIgnoreItem(Player* player, ParsedMessage const& msg)
    {
        uint32 itemId = GetRequestUInt(msg, "itemId", 0);
        if (itemId == 0)
        {
            LOG_DEBUG("dc.addon.aoe", "Player {} sent invalid ignore item id", player->GetName());
            return;
        }

        DCAoELootExt::TogglePlayerIgnoredItem(player->GetGUID(), itemId);
        SendSettingsSync(player);

        LOG_DEBUG("dc.addon.aoe", "Player {} toggled ignored item {}", player->GetName(), itemId);
    }

    // Handler: Get settings
    static void HandleGetSettings(Player* player, ParsedMessage const& /*msg*/)
    {
        SendSettingsSync(player);
    }

    // Every looter-pet key except "looterPet" itself writes the realm-wide
    // looter-pet config that all players share.
    static bool IsServerWideLooterSetting(std::string const& key)
    {
        return key == "looterFallbackToPlayer" || key == "looterCompanionLeash" ||
            key == "looterCompanionLeashDistance" || key == "looterPathfinding" ||
            key == "looterPathAllowIncomplete" || key == "looterPathRejectShortcut";
    }

    // Handler: Generic {key, value} setting. Covers the toggles that
    // previously only existed as .lp/.lpet chat commands, including the
    // looter-pet settings.
    static void HandleSetSetting(Player* player, ParsedMessage const& msg)
    {
        if (!IsJsonMessage(msg))
            return;

        JsonValue json = GetJsonData(msg);
        if (!json["key"].IsString())
            return;

        std::string const key = json["key"].AsString();

        // Any player could switch the pathfinding safety or the leash off for the
        // whole realm from the settings panel.
        if (IsServerWideLooterSetting(key) && player->GetSession()->GetSecurity() < SEC_GAMEMASTER)
        {
            SendPermissionDenied(player, Module::AOE_LOOT, "Server-wide looter pet settings require GM access");
            return;
        }

        uint32 guid = player->GetGUID().GetCounter();
        bool const boolValue = JsonGetBool(json, "value", false);

        bool perPlayerAoePref = false;

        if (key == "showMessages")
        {
            {
                std::lock_guard<std::mutex> lock(s_SettingsMutex);
                s_PlayerSettings[guid].showMessages = boolValue;
            }
            DCAoELootExt::SetPlayerShowMessages(player->GetGUID(), boolValue);
            perPlayerAoePref = true;
        }
        else if (key == "smartLoot")
        {
            {
                std::lock_guard<std::mutex> lock(s_SettingsMutex);
                s_PlayerSettings[guid].smartLoot = boolValue;
            }
            DCAoELootExt::SetPlayerSmartLoot(player->GetGUID(), boolValue);
            perPlayerAoePref = true;
        }
        else if (key == "autoVendorPoor")
        {
            {
                std::lock_guard<std::mutex> lock(s_SettingsMutex);
                s_PlayerSettings[guid].autoVendorPoor = boolValue;
            }
            DCAoELootExt::SetPlayerAutoVendorPoor(player->GetGUID(), boolValue);
            perPlayerAoePref = true;
        }
        else if (key == "goldOnly")
        {
            {
                std::lock_guard<std::mutex> lock(s_SettingsMutex);
                s_PlayerSettings[guid].goldOnly = boolValue;
            }
            DCAoELootExt::SetPlayerGoldOnly(player->GetGUID(), boolValue);
            perPlayerAoePref = true;
        }
        else if (key == "looterPet")
            DCLooterPet::SetEnabledForPlayer(player, boolValue);
        else if (key == "looterFallbackToPlayer")
            DCLooterPet::SetFallbackToPlayerAnchor(boolValue);
        else if (key == "looterCompanionLeash")
            DCLooterPet::SetCompanionLeashEnabled(boolValue);
        else if (key == "looterCompanionLeashDistance")
            DCLooterPet::SetCompanionLeashDistance(JsonGetFloat(json, "value", 45.0f));
        else if (key == "looterPathfinding")
            DCAoELootExt::SetLooterPetPathfindingEnabled(boolValue);
        else if (key == "looterPathAllowIncomplete")
            DCAoELootExt::SetLooterPetPathAllowIncomplete(boolValue);
        else if (key == "looterPathRejectShortcut")
            DCAoELootExt::SetLooterPetPathRejectShortcut(boolValue);
        else
        {
            LOG_DEBUG("dc.addon.aoe", "Player {} sent unknown AOE setting key '{}'", player->GetName(), key);
            return;
        }

        if (perPlayerAoePref)
        {
            SavePlayerSettings(player);
            SendSettingsSync(player);
        }

        LOG_DEBUG("dc.addon.aoe", "Player {} set AOE setting '{}'", player->GetName(), key);
    }

    // Handler: Get quality breakdown stats
    static void HandleGetQualityStats(Player* player, ParsedMessage const& /*msg*/)
    {
        uint32 poor, common, uncommon, rare, epic, legendary;
        uint32 filtPoor, filtCommon, filtUncommon, filtRare, filtEpic, filtLegendary;

        DCAoELootExt::GetQualityStats(player->GetGUID(),
            poor, common, uncommon, rare, epic, legendary,
            filtPoor, filtCommon, filtUncommon, filtRare, filtEpic, filtLegendary);

        // Send quality breakdown: looted counts then filtered counts
        Message(Module::AOE_LOOT, Opcode::AOE::SMSG_QUALITY_STATS)
            .Add(poor)
            .Add(common)
            .Add(uncommon)
            .Add(rare)
            .Add(epic)
            .Add(legendary)
            .Add(filtPoor)
            .Add(filtCommon)
            .Add(filtUncommon)
            .Add(filtRare)
            .Add(filtEpic)
            .Add(filtLegendary)
            .Send(player);

        LOG_DEBUG("dc.addon.aoe", "Player {} quality stats: Poor:{} Common:{} Uncommon:{} Rare:{} Epic:{} Legendary:{}",
            player->GetName(), poor, common, uncommon, rare, epic, legendary);
    }

    // Register all handlers
    void RegisterHandlers()
    {
        DC_REGISTER_HANDLER(Module::AOE_LOOT, Opcode::AOE::CMSG_TOGGLE_ENABLED, HandleToggleEnabled);
        DC_REGISTER_HANDLER(Module::AOE_LOOT, Opcode::AOE::CMSG_SET_QUALITY, HandleSetQuality);
        DC_REGISTER_HANDLER(Module::AOE_LOOT, Opcode::AOE::CMSG_GET_STATS, HandleGetStats);
        DC_REGISTER_HANDLER(Module::AOE_LOOT, Opcode::AOE::CMSG_SET_AUTO_SKIN, HandleSetAutoSkin);
        DC_REGISTER_HANDLER(Module::AOE_LOOT, Opcode::AOE::CMSG_SET_RANGE, HandleSetRange);
        DC_REGISTER_HANDLER(Module::AOE_LOOT, Opcode::AOE::CMSG_GET_SETTINGS, HandleGetSettings);
        DC_REGISTER_HANDLER(Module::AOE_LOOT, Opcode::AOE::CMSG_IGNORE_ITEM, HandleIgnoreItem);
        DC_REGISTER_HANDLER(Module::AOE_LOOT, Opcode::AOE::CMSG_GET_QUALITY_STATS, HandleGetQualityStats);
        DC_REGISTER_HANDLER(Module::AOE_LOOT, Opcode::AOE::CMSG_SET_SETTING, HandleSetSetting);

        LOG_INFO("dc.addon", "AOE Loot module handlers registered");
    }

    // Player login hook - load settings and send sync
    void OnPlayerLogin(Player* player)
    {
        // The sync goes to the addon only; dc_aoeloot_unified loads the same row for the loot itself.
        if (IsBotRecipient(player) || !MessageRouter::Instance().IsModuleEnabled(Module::AOE_LOOT))
            return;

        LoadPlayerSettingsAsync(player, /*sendSyncAfter*/ true);
    }

    // Player logout hook - cleanup
    void OnPlayerLogout(Player* player)
    {
        uint32 guid = player->GetGUID().GetCounter();
        std::lock_guard<std::mutex> lock(s_SettingsMutex);
        s_PlayerSettings.erase(guid);
    }

    // Public API for other scripts to query settings
    bool IsEnabledForPlayer(Player* player)
    {
        uint32 guid = player->GetGUID().GetCounter();
        std::lock_guard<std::mutex> lock(s_SettingsMutex);
        auto it = s_PlayerSettings.find(guid);
        return (it != s_PlayerSettings.end()) ? it->second.enabled : true;
    }

    float GetLootRangeForPlayer(Player* player)
    {
        uint32 guid = player->GetGUID().GetCounter();
        std::lock_guard<std::mutex> lock(s_SettingsMutex);
        auto it = s_PlayerSettings.find(guid);
        return (it != s_PlayerSettings.end()) ? it->second.lootRange : 30.0f;
    }

    uint8 GetMinQualityForPlayer(Player* player)
    {
        uint32 guid = player->GetGUID().GetCounter();
        std::lock_guard<std::mutex> lock(s_SettingsMutex);
        auto it = s_PlayerSettings.find(guid);
        return (it != s_PlayerSettings.end()) ? it->second.minQuality : 0;
    }

}  // namespace AOELoot
}  // namespace DCAddon

// Script class for player hooks
class DCAddonAOELootScript : public PlayerScript
{
public:
    DCAddonAOELootScript() : PlayerScript("DCAddonAOELootScript", { PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_LOGOUT }) {}

    void OnPlayerLogin(Player* player) override
    {
        DCAddon::AOELoot::OnPlayerLogin(player);
    }

    void OnPlayerLogout(Player* player) override
    {
        DCAddon::AOELoot::OnPlayerLogout(player);
    }
};

void AddSC_dc_addon_aoeloot()
{
    DCAddon::AOELoot::RegisterHandlers();
    new DCAddonAOELootScript();
}
