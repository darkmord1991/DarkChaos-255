#include "ScriptMgr.h"
#include "Chat.h"
#include "CommandScript.h"
#include "Config.h"
#include "Player.h"
#include "WorldSession.h"
#include "Guild.h"
#include "GuildMgr.h"
#include "DC/GuildHousing/dc_guildhouse.h"
#include "Maps/MapMgr.h"
#include "Map.h"
#include "StringConvert.h"
#include "Tokenize.h"

using namespace Acore::ChatCommands;

class GuildHouseCommandScript : public CommandScript
{
public:
    GuildHouseCommandScript() : CommandScript("GuildHouseCommandScript") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable GuildHouseCommandTable =
        {
            { "teleport", HandleGuildHouseTeleCommand, SEC_PLAYER, Console::No },
            { "butler",   HandleSpawnButlerCommand,    SEC_PLAYER, Console::No },
            { "info",     HandleGuildHouseInfoCommand, SEC_PLAYER, Console::No },
            { "members",  HandleGuildHouseMembersCommand, SEC_PLAYER, Console::No },
            { "rank",     HandleRankCommand,            SEC_PLAYER, Console::No },
            { "undo",     HandleUndoCommand,            SEC_PLAYER, Console::No },
            { "move",     HandleMoveCommand,            SEC_PLAYER, Console::No },
            { "admin",    GetAdminCommands() },
        };

        static ChatCommandTable commandTable =
        {
            { "guildhouse", GuildHouseCommandTable },
            { "gh",         GuildHouseCommandTable }
        };

        return commandTable;
    }

    static ChatCommandTable const& GetAdminCommands()
    {
        static ChatCommandTable AdminCommandTable =
        {
            { "teleport", HandleAdminTeleportCommand, SEC_GAMEMASTER, Console::No },
            { "delete",   HandleAdminDeleteCommand,   SEC_GAMEMASTER, Console::Yes },
            { "buy",      HandleAdminBuyCommand,      SEC_GAMEMASTER, Console::Yes },
            { "reset",    HandleAdminResetCommand,    SEC_GAMEMASTER, Console::Yes },
            { "level",    HandleAdminLevelCommand,    SEC_GAMEMASTER, Console::Yes }
        };

        return AdminCommandTable;
    }

    static bool HandleGuildHouseTeleCommand(ChatHandler* handler)
    {
        Player* player = handler->GetSession()->GetPlayer();
        if (!player)
            return false;

        if (player->IsInCombat())
        {
            handler->SendSysMessage("You can't use this command while in combat!");
            handler->SetSentErrorMessage(true);
            return false;
        }

        // Dead (unreleased) players would be revived at the house on release: a free rez out of any instance.
        // BG/arena, vehicles, taxis, duels and falls get the same refusal as a hearthstone.
        Map const* map = player->GetMap();
        if (!player->IsAlive() || player->InBattleground() || player->InArena()
            || (map && map->IsBattlegroundOrArena()) || player->GetVehicle() || player->IsInFlight()
            || player->duel || player->IsFalling())
        {
            handler->SendSysMessage("You can't use this command right now.");
            handler->SetSentErrorMessage(true);
            return false;
        }

        if (!player->GetGuildId())
        {
            handler->SendSysMessage("You are not in a guild!");
            handler->SetSentErrorMessage(true);
            return false;
        }

        if (!GuildHouseManager::TeleportToGuildHouse(player, player->GetGuildId()))
        {
            handler->SendSysMessage("Your guild does not own a Guild House!");
            handler->SetSentErrorMessage(true);
            return false;
        }

        return true;
    }

    static bool HandleSpawnButlerCommand(ChatHandler* handler)
    {
        Player* player = handler->GetSession()->GetPlayer();
        if (!player)
            return false;

        if (!player->GetGuild() || (player->GetGuild()->GetLeaderGUID() != player->GetGUID()))
        {
            handler->SendSysMessage("You must be the Guild Master of a guild to use this command!");
            handler->SetSentErrorMessage(true);
            return false;
        }

        // Check if player is near the guild house arrival point or in correct zone
        // For multi-map, we check if they are in the guild house map/phase
        GuildHouseData* data = GuildHouseManager::GetGuildHouseData(player->GetGuildId());
        if (!data)
        {
            handler->SendSysMessage("Your guild does not own a Guild House!");
            handler->SetSentErrorMessage(true);
            return false;
        }

        if (!GuildHouseManager::IsInOwnGuildHouse(player))
        {
            handler->SendSysMessage("You must be in your Guild House to use this command!");
            handler->SetSentErrorMessage(true);
            return false;
        }

        if (player->FindNearestCreature(95104, VISIBLE_RANGE, true))
        {
            handler->SendSysMessage("You already have the Guild House Butler!");
            handler->SetSentErrorMessage(true);
            return false;
        }

        // Legacy phased butler spawning is gone: the butler is a static spawn
        // on the guild-house map under the per-instance model. If he is
        // missing here, the static spawn data needs fixing, not a command.
        handler->SendSysMessage("The Butler is a built-in spawn of the guild house. If he is missing, report it to an administrator.");
        return true;
    }

    static bool HandleGuildHouseInfoCommand(ChatHandler* handler)
    {
        Player* player = handler->GetSession()->GetPlayer();
        if (!player)
            return false;

        if (!player->GetGuildId())
        {
            handler->SendSysMessage("You are not in a guild!");
            return true;
        }

        GuildHouseData* data = GuildHouseManager::GetGuildHouseData(player->GetGuildId());
        if (!data)
        {
            handler->SendSysMessage("Your guild does not own a Guild House.");
            return true;
        }

        handler->PSendSysMessage("Guild House Information:");
        handler->PSendSysMessage("- Phase: {}", data->phase);
        handler->PSendSysMessage("- Map ID: {}", data->map);
        handler->PSendSysMessage("- Arrival Position: X:{:.3f} Y:{:.3f} Z:{:.3f}", data->posX, data->posY, data->posZ);
        handler->PSendSysMessage("- Level: {}", data->level);

        return true;
    }

    static bool HandleGuildHouseMembersCommand(ChatHandler* handler)
    {
        Player* player = handler->GetSession()->GetPlayer();
        if (!player)
            return false;

        if (!player->GetGuildId())
        {
            handler->SendSysMessage("You are not in a guild!");
            return true;
        }

        GuildHouseData* data = GuildHouseManager::GetGuildHouseData(player->GetGuildId());
        if (!data)
        {
            handler->SendSysMessage("Your guild does not own a Guild House.");
            return true;
        }

        handler->PSendSysMessage("Members currently in the Guild House:");
        uint32 count = 0;

        uint32 instanceId = GuildHouseManager::GetGuildInstanceId(player->GetGuildId());
        // Look up the instance on the guild's chosen house map (1409, 1413, ...), not a fixed id.
        uint32 const ghMap = IsGuildHouseMap(data->map) ? data->map : GUILD_HOUSE_MAP_ID;
        Map* map = instanceId ? sMapMgr->FindMap(ghMap, instanceId) : nullptr;
        if (map)
        {
             // Everyone in the guild's instance is a guild member here; no phase filter.
             Map::PlayerList const& players = map->GetPlayers();
             for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
             {
                 if (Player* p = itr->GetSource())
                 {
                     handler->PSendSysMessage("- {}", p->GetName());
                     count++;
                 }
             }
        }

        if (count == 0)
            handler->SendSysMessage("No members found.");
        else
            handler->PSendSysMessage("Total: {} members", count);

        return true;
    }

    static bool HandleAdminResetCommand(ChatHandler* handler, char const* args)
    {
        if (!*args)
            return false;

        std::string guildName = args;
        Guild* guild = sGuildMgr->GetGuildByName(guildName);

        if (!guild)
        {
             handler->SendSysMessage("Guild not found.");
             return false;
        }

        GuildHouseData* data = GuildHouseManager::GetGuildHouseData(guild->GetId());
        if (!data)
        {
            handler->SendSysMessage("That guild does not own a Guild House.");
            return true;
        }

        // Wipe the guild's dynamic instance content. Legacy phased world-spawn
        // cleanup + core-NPC respawns removed (per-instance model: core NPCs
        // are static map spawns).
        GuildHouseManager::ClearGuildContent(guild->GetId());

        handler->PSendSysMessage("Reset dynamic content for guild '{}'.", guild->GetName());
        return true;
    }

    static bool HandleAdminTeleportCommand(ChatHandler* handler, char const* args)
    {
        if (!*args)
            return false;

        std::string guildName = args;
        Guild* guild = sGuildMgr->GetGuildByName(guildName);

        if (!guild)
        {
             handler->SendSysMessage("Guild not found.");
             handler->SetSentErrorMessage(true);
             return false;
        }

        Player* player = handler->GetSession()->GetPlayer();
        if (!GuildHouseManager::TeleportToGuildHouse(player, guild->GetId()))
        {
            handler->SendSysMessage("That guild does not own a Guild House.");
            handler->SetSentErrorMessage(true);
            return false;
        }

        return true;
    }

    static bool HandleAdminDeleteCommand(ChatHandler* handler, char const* args)
    {
        if (!*args)
            return false;

        std::string guildName = args;
        Guild* guild = sGuildMgr->GetGuildByName(guildName);

        if (!guild)
        {
             handler->SendSysMessage("Guild not found.");
             handler->SetSentErrorMessage(true);
             return false;
        }

        if (GuildHouseManager::RemoveGuildHouse(guild))
        {
            handler->SendSysMessage("Guild House deleted successfully.");
        }
        else
        {
            handler->SendSysMessage("Failed to delete Guild House (or they didn't have one).");
        }

        return true;
    }

    static bool HandleAdminLevelCommand(ChatHandler* handler, char const* args)
    {
        // Works from the console too: neither the guild nor the house comes from the caller.
        if (!handler)
            return false;

        if (!args || !*args)
        {
            handler->SendSysMessage("Usage: .gh admin level <guildName|guildId> [level 0-5]");
            return false;
        }

        std::string input = args;
        TrimString(input);
        if (input.empty())
            return false;

        uint32 guildId = 0;
        Guild* guild = nullptr;
        bool hasLevel = false;
        // Held as uint32 so the "must be 0..5" check below sees the value the user typed.
        // Narrowing to uint8 at parse time let 256 wrap to 0 and pass validation.
        uint32 level = 1;

        std::string firstToken;
        std::string remainder;
        size_t spacePos = input.find_first_of(" \t");
        if (spacePos == std::string::npos)
        {
            firstToken = input;
        }
        else
        {
            firstToken = input.substr(0, spacePos);
            remainder = input.substr(spacePos + 1);
            TrimString(remainder);
        }

        uint32 parsed = 0;
        if (TryParseUInt32(firstToken, parsed))
        {
            guildId = parsed;
            guild = sGuildMgr->GetGuildById(guildId);
            if (!remainder.empty() && TryParseUInt32(remainder, parsed))
            {
                level = parsed;
                hasLevel = true;
            }
        }
        else
        {
            std::string guildName = input;
            size_t lastSpace = guildName.find_last_of(" \t");
            if (lastSpace != std::string::npos)
            {
                std::string maybeLevel = guildName.substr(lastSpace + 1);
                if (TryParseUInt32(maybeLevel, parsed))
                {
                    level = parsed;
                    hasLevel = true;
                    guildName = guildName.substr(0, lastSpace);
                    TrimString(guildName);
                }
            }

            guild = sGuildMgr->GetGuildByName(guildName);
            if (guild)
                guildId = guild->GetId();
        }

        if (!guild || !guildId)
        {
            handler->SendSysMessage("Guild not found.");
            handler->SetSentErrorMessage(true);
            return false;
        }

        GuildHouseData* data = GuildHouseManager::GetGuildHouseData(guildId);
        if (!data)
        {
            handler->SendSysMessage("That guild does not own a Guild House.");
            handler->SetSentErrorMessage(true);
            return false;
        }

        if (!hasLevel)
        {
            handler->PSendSysMessage("Guild House level for '{}' is {}.", guild->GetName(), data->level);
            return true;
        }

        if (level > GuildHouseManager::HIGHEST_LEVEL)
        {
            handler->PSendSysMessage("Level must be between 0 and {}.", uint32(GuildHouseManager::HIGHEST_LEVEL));
            handler->SetSentErrorMessage(true);
            return false;
        }

        if (!GuildHouseManager::SetGuildHouseLevel(guildId, static_cast<uint8>(level)))
        {
            handler->SendSysMessage("Failed to update guild house level.");
            handler->SetSentErrorMessage(true);
            return false;
        }

        handler->PSendSysMessage("Guild House level for '{}' set to {}.", guild->GetName(), level);
        return true;
    }

    static void TrimString(std::string& str)
    {
        auto notSpace = [](unsigned char ch) { return !std::isspace(ch); };
        str.erase(str.begin(), std::find_if(str.begin(), str.end(), notSpace));
        str.erase(std::find_if(str.rbegin(), str.rend(), notSpace).base(), str.end());
    }

    static bool IsAllDigits(std::string const& str)
    {
        return !str.empty() && std::all_of(str.begin(), str.end(), [](unsigned char ch) { return std::isdigit(ch); });
    }

    // Digit-and-range checked parse. IsAllDigits alone does not bound length, so feeding
    // its output to std::stoul throws std::out_of_range on an over-long run of digits --
    // and nothing between here and WorldSession::Update catches that, so a mistyped
    // argument would take the realm down. Accumulates in uint64 and rejects on overflow
    // instead of throwing.
    static bool TryParseUInt32(std::string const& str, uint32& out)
    {
        if (!IsAllDigits(str))
            return false;

        uint64 parsed = 0;
        for (unsigned char ch : str)
        {
            parsed = parsed * 10 + uint64(ch - '0');
            if (parsed > 0xFFFFFFFFull)
                return false;
        }

        out = static_cast<uint32>(parsed);
        return true;
    }

    static bool HandleAdminBuyCommand(ChatHandler* handler, char const* args)
    {
        // Works from the console too: neither the guild nor the house comes from the caller.
        if (!handler)
            return false;

        if (!args || !*args)
            return false;

        std::string input = args;
        TrimString(input);
        if (input.empty())
            return false;

        uint32 guildId = 0;
        uint32 locationId = 0;
        Guild* guild = nullptr;

        std::string firstToken;
        std::string remainder;
        size_t spacePos = input.find_first_of(" \t");
        if (spacePos == std::string::npos)
        {
            firstToken = input;
            remainder.clear();
        }
        else
        {
            firstToken = input.substr(0, spacePos);
            remainder = input.substr(spacePos + 1);
            TrimString(remainder);
        }

        uint32 parsed = 0;
        if (TryParseUInt32(firstToken, parsed))
        {
            guildId = parsed;
            guild = sGuildMgr->GetGuildById(guildId);
            if (!remainder.empty() && TryParseUInt32(remainder, parsed))
                locationId = parsed;
        }
        else
        {
            std::string guildName = input;
            size_t lastSpace = guildName.find_last_of(" \t");
            if (lastSpace != std::string::npos)
            {
                std::string maybeId = guildName.substr(lastSpace + 1);
                if (TryParseUInt32(maybeId, parsed))
                {
                    locationId = parsed;
                    guildName = guildName.substr(0, lastSpace);
                    TrimString(guildName);
                }
            }
            guild = sGuildMgr->GetGuildByName(guildName);
            if (guild)
                guildId = guild->GetId();
        }

        if (!guild || !guildId)
        {
            handler->SendSysMessage("Guild not found.");
            handler->SetSentErrorMessage(true);
            return false;
        }

        // Logic to buy it for them (admin command)
        // Check if already has
        QueryResult alreadyHas = CharacterDatabase.Query("SELECT `id` FROM `dc_guild_house` WHERE `guild` = {}", guildId);
        if (alreadyHas)
        {
            handler->SendSysMessage("That guild already owns a Guild House.");
            handler->SetSentErrorMessage(true);
            return false;
        }

        // Load location
        QueryResult locationResult;
        if (locationId)
            locationResult = WorldDatabase.Query("SELECT `id`, `map`, `posX`, `posY`, `posZ`, `orientation` FROM `dc_guild_house_locations` WHERE `id` = {}", locationId);
        else
            locationResult = WorldDatabase.Query("SELECT `id`, `map`, `posX`, `posY`, `posZ`, `orientation` FROM `dc_guild_house_locations` ORDER BY `id` ASC LIMIT 1");

        if (!locationResult)
        {
            handler->SendSysMessage("Guild House location not found.");
            handler->SetSentErrorMessage(true);
            return false;
        }

        Field* fields = locationResult->Fetch();
        locationId = fields[0].Get<uint32>();
        uint32 map = fields[1].Get<uint32>();
        float posX = fields[2].Get<float>();
        float posY = fields[3].Get<float>();
        float posZ = fields[4].Get<float>();
        float ori = fields[5].Get<float>();

        // phase column is a legacy artifact; isolation is per-instance now.
        CharacterDatabase.Query("INSERT INTO `dc_guild_house` (guild, phase, map, positionX, positionY, positionZ, orientation, guildhouse_level) VALUES ({}, {}, {}, {}, {}, {}, {}, {})",
            guildId, PHASEMASK_NORMAL, map, posX, posY, posZ, ori, uint32(GuildHouseManager::STARTING_LEVEL));

        // Update Cache
        GuildHouseManager::UpdateGuildHouseData(guildId,
            GuildHouseData(PHASEMASK_NORMAL, map, posX, posY, posZ, ori, GuildHouseManager::STARTING_LEVEL));

        handler->PSendSysMessage("Purchased Guild House for guild '{}' at location {} (no cost).", guild->GetName(), locationId);
        return true;
    }

    static bool HandleRankCommand(ChatHandler* handler, char const* args)
    {
        Player* player = handler->GetSession()->GetPlayer();
        if (!player || !player->GetGuildId()) return false;

        if (!*args)
        {
            handler->SendSysMessage("Usage: .gh rank <rankId> <add/remove> <spawn/delete/move/admin>");
            return false;
        }

        // Only Guild Master or Admin can change permissions
        // Note: We check if they have ADMIN permission bit or are rank 0
        if (player->GetRank() != 0 && !GuildHouseManager::HasPermission(player, GH_PERM_ADMIN))
        {
             handler->SendSysMessage("You do not have permission to manage ranks.");
             return false;
        }

        // Parse args: rankId (0-9), action (add/remove), flagging
        std::vector<std::string_view> tokens = Acore::Tokenize(args, ' ', false);
        if (tokens.size() < 3)
        {
             handler->SendSysMessage("Usage: .gh rank <rankId> <add/remove> <spawn/delete/move/admin>");
             return false;
        }

        Optional<uint8> const rank = Acore::StringTo<uint8>(tokens[0]);
        if (!rank)
        {
            handler->SendSysMessage("Usage: .gh rank <rankId> <add/remove> <spawn/delete/move/admin>");
            return false;
        }

        uint8 const rankId = *rank;
        std::string_view action = tokens[1];
        std::string_view flagName = tokens[2];

        uint32 flag = 0;
        if (flagName == "spawn") flag = GH_PERM_SPAWN;
        else if (flagName == "delete") flag = GH_PERM_DELETE;
        else if (flagName == "move") flag = GH_PERM_MOVE;
        else if (flagName == "admin") flag = GH_PERM_ADMIN;
        else if (flagName == "workshop") flag = GH_PERM_WORKSHOP;
        else
        {
            handler->SendSysMessage("Unknown flag. valid: spawn, delete, move, admin, workshop");
            return false;
        }

        // Fetch current perm
        uint32 currentPerm = 0;
        QueryResult result = CharacterDatabase.Query("SELECT `permission` FROM `dc_guild_house_permissions` WHERE `guildId`={} AND `rankId`={}", player->GetGuildId(), rankId);
        if (result) currentPerm = result->Fetch()[0].Get<uint32>();

        if (action == "add")
            currentPerm |= flag;
        else if (action == "remove")
            currentPerm &= ~flag;
        else
        {
            handler->SendSysMessage("Unknown action. Use add or remove.");
            return false;
        }

        GuildHouseManager::SetPermission(player->GetGuildId(), rankId, currentPerm);
        handler->PSendSysMessage("Updated permissions for Rank {}. New Mask: {}", rankId, currentPerm);
        return true;
    }

    static bool HandleUndoCommand(ChatHandler* handler, char const* args)
    {
        Player* player = handler->GetSession()->GetPlayer();
        if (!player || !player->GetGuildId()) return false;

        // Check permission (Spawn/Delete implies ability to undo it, or specific admin?)
        // Let's require ADMIN or matching permission. For simplicity, SPAWN allowed spawning, so they can maybe undo?
        // Safest is to restrict to ADMIN permission or Rank 0.
        if (!GuildHouseManager::HasPermission(player, GH_PERM_ADMIN))
        {
             handler->SendSysMessage("You do not have permission to undo actions.");
             return false;
        }

        uint32 logId = 0;
        if (*args) logId = (uint32)atoi(args);

        if (GuildHouseManager::UndoAction(player, logId))
        {
            handler->SendSysMessage("Action reverted successfully.");
        }
        else
        {
            handler->SendSysMessage("Failed to undo action (log not found or error).");
        }
        return true;
    }

    static bool HandleMoveCommand(ChatHandler* handler, char const* args)
    {
        Player* player = handler->GetSession()->GetPlayer();
        if (!player || !player->GetGuildId()) return false;

        if (!*args)
        {
            handler->SendSysMessage("Usage: .gh move <locationId>");
            return false;
        }

        // Permission Check: Guild Master or Admin
        if (player->GetRank() != 0 && !GuildHouseManager::HasPermission(player, GH_PERM_ADMIN))
        {
             handler->SendSysMessage("You do not have permission to move the Guild House.");
             return false;
        }

        uint32 locationId = (uint32)atoi(args);

        // Free + disabled locations for staff only: account security, not the GM flag (M+ spectators get GM mode).
        bool const free = handler->GetSession()->GetSecurity() >= SEC_GAMEMASTER;
        uint32 moveCost = sConfigMgr->GetOption<uint32>("GuildHouse.MoveCost", 0);

        if (!free && moveCost && player->GetMoney() < moveCost)
        {
            handler->SendSysMessage("You do not have enough money to move your Guild House.");
            return false;
        }

        if (GuildHouseManager::MoveGuildHouse(player->GetGuildId(), locationId, free))
        {
            if (!free && moveCost) player->ModifyMoney(-static_cast<int64>(moveCost));
            handler->SendSysMessage("Guild House has been moved.");
        }
        else
        {
            handler->SendSysMessage("Error moving Guild House (invalid location or guild has no house).");
        }
        return true;
    }
};

void AddSC_cs_dc_guildhouse()
{
    new GuildHouseCommandScript();
}
