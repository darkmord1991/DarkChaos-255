/*
 * CollectionCore.cpp - DarkChaos Collection System Core
 *
 * Schema lookups and wishlist type names, declared in dc_addon_collection.h.
 */

#include "DC/AddonExtension/dc_addon_collection.h"
#include "DC/CrossSystem/CrossSystemDbSchema.h"
#include "Log.h"

#include <string>
#include <unordered_map>
#include <utility>

namespace DCCollection
{
    // =======================================================================
    // Database Helpers (forward to the canonical DC::DbSchema implementations)
    // =======================================================================

    bool WorldTableExists(std::string const& tableName)
    {
        return DC::DbSchema::WorldTableExists(tableName);
    }

    bool WorldColumnExists(std::string const& tableName, std::string const& columnName)
    {
        return DC::DbSchema::WorldColumnExists(tableName, columnName);
    }

    bool CharacterTableExists(std::string const& tableName)
    {
        return DC::DbSchema::CharacterTableExists(tableName);
    }

    bool CharacterColumnExists(std::string const& tableName, std::string const& columnName)
    {
        return DC::DbSchema::CharacterColumnExists(tableName, columnName);
    }

    std::string const& GetWorldEntryColumn(std::string const& tableName)
    {
        static std::unordered_map<std::string, std::string> cache;
        auto it = cache.find(tableName);
        if (it != cache.end())
            return it->second;

        std::string col;
        if (WorldColumnExists(tableName, "entry_id"))
            col = "entry_id";
        else if (WorldColumnExists(tableName, "entry"))
            col = "entry";

        if (col.empty())
            LOG_ERROR("server.loading", "DC-Collection: World DB table '{}' missing 'entry_id'/'entry' column.", tableName);

        auto res = cache.emplace(tableName, std::move(col));
        return res.first->second;
    }

    std::string const& GetCharEntryColumn(std::string const& tableName)
    {
        static std::unordered_map<std::string, std::string> cache;
        auto it = cache.find(tableName);
        if (it != cache.end())
            return it->second;

        std::string col;
        if (CharacterColumnExists(tableName, "entry_id"))
            col = "entry_id";
        else if (CharacterColumnExists(tableName, "entry"))
            col = "entry";

        if (col.empty())
            LOG_ERROR("server.loading", "DC-Collection: Character DB table '{}' missing 'entry_id'/'entry' column.", tableName);

        auto res = cache.emplace(tableName, std::move(col));
        return res.first->second;
    }

    // =======================================================================
    // Wishlist Type Helpers
    // =======================================================================

    std::string WishlistTypeToString(uint8 type)
    {
        switch (static_cast<CollectionType>(type))
        {
            case CollectionType::MOUNT: return "mount";
            case CollectionType::PET: return "pet";
            case CollectionType::TOY: return "toy";
            case CollectionType::HEIRLOOM: return "heirloom";
            case CollectionType::TITLE: return "title";
            case CollectionType::TRANSMOG: return "transmog";
            default: return std::string();
        }
    }

    uint8 WishlistTypeFromString(std::string const& type)
    {
        if (type == "mount") return static_cast<uint8>(CollectionType::MOUNT);
        if (type == "pet") return static_cast<uint8>(CollectionType::PET);
        if (type == "toy") return static_cast<uint8>(CollectionType::TOY);
        if (type == "heirloom") return static_cast<uint8>(CollectionType::HEIRLOOM);
        if (type == "title") return static_cast<uint8>(CollectionType::TITLE);
        if (type == "transmog") return static_cast<uint8>(CollectionType::TRANSMOG);
        return 0;
    }

}  // namespace DCCollection
