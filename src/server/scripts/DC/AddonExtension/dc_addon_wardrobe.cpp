/*
 * Dark Chaos - Collection System Addon (Wardrobe Extension)
 * =========================================================
 *
 * This file handles the Transmogrification system and Community Outfits platform.
 * Split from dc_addon_collection.cpp.
 */

#include "../../ScriptPCH.h"
#include "dc_addon_collection.h"
#include "dc_addon_namespace.h"
#include "dc_addon_utils.h"
#include "dc_wardrobe_visuals.h"
#include "DC/CrossSystem/EventBus.h"
#include "ScriptMgr.h"
#include "Player.h"
#include "DBCStores.h"
#include "MapMgr.h"
#include "ObjectAccessor.h"
#include "DatabaseEnv.h"
#include "Item.h"
#include "ItemTemplate.h"
#include "World.h"
#include "Chat.h"
#include "WorldPacket.h"
#include "Config.h"
#include "SpellMgr.h"
#include "Bag.h"
#include "CryptoHash.h"
#include "StringConvert.h"
#include "Util.h"
#include <optional>
#include <vector>
#include <charconv>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <map>
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <memory>
#include <mutex>
#include <chrono>

namespace DCCollection
{
    namespace BridgeOpcode
    {
        enum : uint16
        {
            CMSG_REQUEST_TRANSMOG_STATE =
                ::CMSG_REQUEST_COLLECTION_TRANSMOG_STATE,
            SMSG_TRANSMOG_STATE =
                ::SMSG_COLLECTION_TRANSMOG_STATE,
            CMSG_REQUEST_ITEM_SETS =
                ::CMSG_REQUEST_COLLECTION_ITEM_SETS,
            SMSG_ITEM_SETS =
                ::SMSG_COLLECTION_ITEM_SETS,
        };
    }

    // =======================================================================
    // Configuration
    // =======================================================================

    // Transmog constants
    constexpr char const* TRANSMOG_MIN_QUALITY = "DCCollection.Transmog.MinQuality";
    constexpr char const* TRANSMOG_SLOT_ITEMS_PAGE_SIZE = "DCCollection.Transmog.SlotItemsPageSize";
    constexpr char const* TRANSMOG_SESSION_NOTIFICATION_DEDUP = "DCCollection.Transmog.SessionNotificationDedup";
    // When true, skip the "is this appearance unlocked for this account?" check.
    // Useful for servers that want open/free transmog for all appearances.
    constexpr char const* TRANSMOG_SKIP_UNLOCK_CHECK = "DCCollection.Transmog.SkipUnlockCheck";
    // When true, skip the armor type/weapon type compatibility check.
    // Allows transmogs across armor types (e.g., cloth appearance on plate armor).
    constexpr char const* TRANSMOG_SKIP_COMPAT_CHECK = "DCCollection.Transmog.SkipCompatCheck";

    // When true, emit verbose per-request logging for batch preview apply.
    constexpr char const* TRANSMOG_DEBUG_APPLY_PREVIEW = "DCCollection.Transmog.Debug.ApplyPreview";

    // When true, group appearances by base name to generate "Virtual Sets" on the fly.
    constexpr char const* TRANSMOG_VIRTUAL_SETS_ENABLED = "DCCollection.Transmog.VirtualSets.Enabled";

    // Cosmetic weapon enchant glows. These only rewrite the permanent half of the visible-item
    // enchantment field for observers; the item's real enchantment is never touched, so no
    // stats, procs or charges are granted.
    constexpr char const* ENCHANT_VISUAL_ENABLE = "DCCollection.EnchantVisual.Enable";
    // CSV of allowed SpellItemEnchantment IDs. Empty means "every enchant with a visual",
    // derived from the DBC.
    constexpr char const* ENCHANT_VISUAL_ALLOWED_IDS = "DCCollection.EnchantVisual.AllowedEnchantIds";

    // Text a request stores in dc_account_outfits (name 50, icon 100) and
    // dc_collection_community_outfits (name 100, tags 255). The item lists are TEXT
    // columns, but a whole outfit is a few hundred bytes.
    constexpr std::size_t OUTFIT_NAME_MAX_CHARS = 50;
    constexpr std::size_t OUTFIT_ICON_MAX_CHARS = 100;
    constexpr std::size_t COMMUNITY_NAME_MAX_CHARS = 100;
    constexpr std::size_t COMMUNITY_TAGS_MAX_CHARS = 255;
    constexpr std::size_t OUTFIT_ITEMS_MAX_BYTES = 4096;

    // Whether text fits a column of maxChars characters, counted as MySQL counts
    // them (UTF-8 code points), so a crafted request cannot hand the database a
    // half-megabyte name.
    static bool FitsTextColumn(std::string const& text, std::size_t maxChars)
    {
        if (text.size() > maxChars * 4) // no UTF-8 character is wider than 4 bytes
            return false;

        std::size_t chars = 0;
        for (unsigned char const c : text)
            if ((c & 0xC0) != 0x80)
                ++chars;

        return chars <= maxChars;
    }

    // =======================================================================
    // Transmog Helper Implementations
    // =======================================================================

    bool IsBetterTransmogRepresentative(uint32 newEntry, bool newIsNonCustom, uint32 newQuality, uint32 newItemLevel,
        uint32 oldEntry, bool oldIsNonCustom, uint32 oldQuality, uint32 oldItemLevel)
    {
        if (newIsNonCustom != oldIsNonCustom)
            return newIsNonCustom;

        if (newQuality != oldQuality)
            return newQuality > oldQuality;

        if (newItemLevel != oldItemLevel)
            return newItemLevel > oldItemLevel;

        return newEntry < oldEntry;
    }

    static std::string BuildTransmogVariantKey(uint32 displayId, uint32 inventoryType, uint32 itemClass, uint32 itemSubClass)
    {
        return std::to_string(displayId) + ":" + std::to_string(inventoryType) + ":" + std::to_string(itemClass) + ":" + std::to_string(itemSubClass);
    }

    using PublicAppearanceIndex = std::map<uint32, std::vector<TransmogAppearanceVariant>>;

    PublicAppearanceIndex BuildTransmogAppearanceIndexMap()
    {
        PublicAppearanceIndex defs;

        LOG_DEBUG("module.dc", "[DCWardrobe] Building transmog appearance index from item_template...");

        QueryResult result = WorldDatabase.Query(
            "SELECT entry, displayid, name, class, subclass, InventoryType, Quality, ItemLevel "
            "FROM item_template "
            "WHERE displayid <> 0 "
            "  AND class IN (2, 4) " // weapon, armor
            "  AND InventoryType <> 0");

        if (!result)
        {
            uint64 totalRows = 0;
            uint64 filteredRows = 0;
            bool hasTotal = false;
            bool hasFiltered = false;

            if (QueryResult total = WorldDatabase.Query("SELECT COUNT(*) FROM item_template"))
            {
                totalRows = total->Fetch()[0].Get<uint64>();
                hasTotal = true;
            }

            if (QueryResult filtered = WorldDatabase.Query(
                "SELECT COUNT(*) FROM item_template "
                "WHERE displayid <> 0 AND class IN (2, 4) AND InventoryType <> 0"))
            {
                filteredRows = filtered->Fetch()[0].Get<uint64>();
                hasFiltered = true;
            }

            LOG_ERROR("module.dc", "[DCWardrobe] Transmog index build: item_template query returned no rows (or failed). "
                "This can happen very early at startup; the server will retry later. "
                "WorldDB item_template total={} (available={}), filtered={} (available={}). "
                "Check WorldDatabaseInfo points to the right schema and that item_template exists with expected columns.",
                totalRows, hasTotal ? 1 : 0, filteredRows, hasFiltered ? 1 : 0);
            return defs;
        }

        uint32 rowCount = 0;
        do
        {
            rowCount++;
            Field* fields = result->Fetch();
            uint32 entry = fields[0].Get<uint32>();
            uint32 displayId = fields[1].Get<uint32>();
            std::string name = fields[2].Get<std::string>();
            uint32 itemClass = fields[3].Get<uint32>();
            uint32 itemSubClass = fields[4].Get<uint32>();
            uint32 inventoryType = fields[5].Get<uint32>();
            uint32 quality = fields[6].Get<uint32>();
            uint32 itemLevel = fields[7].Get<uint32>();

            if (!displayId) continue;

            auto& variants = defs[displayId];
            TransmogAppearanceVariant* bucket = nullptr;
            for (auto& v : variants)
            {
                if (v.inventoryType == inventoryType && v.itemClass == itemClass && v.itemSubClass == itemSubClass)
                {
                    bucket = &v;
                    break;
                }
            }

            if (!bucket)
            {
                TransmogAppearanceVariant v;
                v.canonicalItemId = entry;
                v.displayId = displayId;
                v.inventoryType = inventoryType;
                v.itemClass = itemClass;
                v.itemSubClass = itemSubClass;
                v.quality = quality;
                v.itemLevel = itemLevel;
                v.name = name;
                v.itemIds.push_back(entry);
                variants.push_back(std::move(v));
                continue;
            }
            bucket->itemIds.push_back(entry);

            bool entryIsNonCustom = entry < TRANSMOG_CANONICAL_ITEMID_THRESHOLD;
            bool existingIsNonCustom = bucket->canonicalItemId < TRANSMOG_CANONICAL_ITEMID_THRESHOLD;
            if (IsBetterTransmogRepresentative(entry, entryIsNonCustom, quality, itemLevel,
                bucket->canonicalItemId, existingIsNonCustom, bucket->quality, bucket->itemLevel))
            {
                bucket->canonicalItemId = entry;
                bucket->quality = quality;
                bucket->itemLevel = itemLevel;
                bucket->name = name;
            }
        } while (result->NextRow());

        for (auto& [_, variants] : defs)
        {
            for (auto& v : variants)
            {
                std::sort(v.itemIds.begin(), v.itemIds.end());
                v.itemIds.erase(std::unique(v.itemIds.begin(), v.itemIds.end()), v.itemIds.end());
            }
        }

        LOG_DEBUG("module.dc", "[DCWardrobe] Transmog index build complete: {} item_template rows -> {} unique displayIds",
            rowCount, static_cast<uint32>(defs.size()));

        return defs;
    }

    struct TransmogIndexCache
    {
        PublicAppearanceIndex appearances;
        std::vector<std::string> variantKeys;
        uint32 syncVersion = 0;
        bool initialized = false;
        std::mutex mutex;
    };

    static TransmogIndexCache& GetTransmogIndexCache()
    {
        static TransmogIndexCache cache;
        return cache;
    }

    static void EnsureTransmogIndexCache()
    {
        auto& cache = GetTransmogIndexCache();
        std::lock_guard<std::mutex> lock(cache.mutex);

        // If we successfully built a non-empty index already, keep it.
        if (cache.initialized && !cache.appearances.empty())
            return;

        PublicAppearanceIndex defs = BuildTransmogAppearanceIndexMap();
        if (defs.empty())
        {
            // Do NOT mark as initialized: the OnAfterConfigLoad pre-warm can run before
            // the World DB is fully available. We want later requests to retry.
            cache.initialized = false;
            cache.appearances.clear();
            cache.variantKeys.clear();
            cache.syncVersion = 0;
            return;
        }

        cache.appearances = std::move(defs);

        // Build stable variant key list.
        std::vector<std::tuple<uint32, uint32, uint32, uint32, std::string>> tmp;
        tmp.reserve(cache.appearances.size());

        for (auto const& [displayId, variants] : cache.appearances)
        {
            for (auto const& v : variants)
            {
                tmp.emplace_back(displayId, v.inventoryType, v.itemClass, v.itemSubClass,
                    BuildTransmogVariantKey(displayId, v.inventoryType, v.itemClass, v.itemSubClass));
            }
        }

        std::sort(tmp.begin(), tmp.end(), [](auto const& a, auto const& b)
        {
            return std::tie(std::get<0>(a), std::get<1>(a), std::get<2>(a), std::get<3>(a))
                < std::tie(std::get<0>(b), std::get<1>(b), std::get<2>(b), std::get<3>(b));
        });

        cache.variantKeys.clear();
        cache.variantKeys.reserve(tmp.size());
        for (auto const& t : tmp)
            cache.variantKeys.push_back(std::get<4>(t));

        // Compute sync version (FNV-1a over a subset of definition fields).
        uint32 h = 2166136261u;
        auto fnvMixU32 = [&](uint32 v)
        {
            for (int i = 0; i < 4; ++i)
            {
                h ^= (v & 0xFFu);
                h *= 16777619u;
                v >>= 8;
            }
        };

        for (auto const& [displayId, variants] : cache.appearances)
        {
            for (auto const& v : variants)
            {
                fnvMixU32(displayId);
                fnvMixU32(v.inventoryType);
                fnvMixU32(v.canonicalItemId);
            }
        }

        cache.syncVersion = h;
        cache.initialized = true;
    }

    std::map<uint32, std::vector<TransmogAppearanceVariant>> const& GetTransmogAppearanceIndexCached()
    {
        EnsureTransmogIndexCache();
        return GetTransmogIndexCache().appearances;
    }

    std::vector<std::string> const& GetTransmogAppearanceVariantKeysCached()
    {
        EnsureTransmogIndexCache();
        return GetTransmogIndexCache().variantKeys;
    }

    uint32 GetTransmogDefinitionsSyncVersionCached()
    {
        EnsureTransmogIndexCache();
        return GetTransmogIndexCache().syncVersion;
    }

    // =======================================================================
    // Helpers
    // =======================================================================

    static inline bool IsDigitsOnly(std::string const& s)
    {
        if (s.empty())
            return false;
        for (unsigned char c : s)
            if (c < '0' || c > '9')
                return false;
        return true;
    }

    static inline bool ContainsCaseInsensitive(std::string const& haystack, std::string const& needleLower)
    {
        if (needleLower.empty())
            return true;

        // Simple ASCII case-insensitive substring search without allocations.
        size_t const n = needleLower.size();
        size_t const h = haystack.size();
        if (n > h)
            return false;

        for (size_t i = 0; i + n <= h; ++i)
        {
            bool match = true;
            for (size_t j = 0; j < n; ++j)
            {
                unsigned char c = static_cast<unsigned char>(haystack[i + j]);
                c = static_cast<unsigned char>(std::tolower(c));
                if (c != static_cast<unsigned char>(needleLower[j]))
                {
                    match = false;
                    break;
                }
            }
            if (match)
                return true;
        }
        return false;
    }

    // dc_collection_community_outfits, dc_collection_community_favorites,
    // dc_collection_community_votes, dc_account_outfits and dc_character_transmog
    // are created by the characters-DB migration
    // (data/sql/updates/pending_db_characters), not at runtime.

    // dc_character_enchant_visual is created by the characters-DB migration
    // (data/sql/updates/pending_db_characters), not at runtime.

    uint8 VisualSlotToEquipmentSlot(uint32 visualSlot)
    {
        switch (visualSlot)
        {
            case 283: return EQUIPMENT_SLOT_HEAD;
            case 287: return EQUIPMENT_SLOT_SHOULDERS;
            case 289: return EQUIPMENT_SLOT_BODY;
            case 291: return EQUIPMENT_SLOT_CHEST;
            case 293: return EQUIPMENT_SLOT_WAIST;
            case 295: return EQUIPMENT_SLOT_LEGS;
            case 297: return EQUIPMENT_SLOT_FEET;
            case 299: return EQUIPMENT_SLOT_WRISTS;
            case 301: return EQUIPMENT_SLOT_HANDS;
            case 311: return EQUIPMENT_SLOT_BACK;
            case 313: return EQUIPMENT_SLOT_MAINHAND;
            case 315: return EQUIPMENT_SLOT_OFFHAND;
            case 317: return EQUIPMENT_SLOT_RANGED;
            case 319: return EQUIPMENT_SLOT_TABARD;
            default:  return 255;
        }
    }

    std::vector<uint32> GetInvTypesForVisualSlot(uint32 visualSlot)
    {
        switch (visualSlot)
        {
            case 283: return { INVTYPE_HEAD };
            case 287: return { INVTYPE_SHOULDERS };
            case 289: return { INVTYPE_BODY };
            case 291: return { INVTYPE_CHEST, INVTYPE_ROBE };
            case 293: return { INVTYPE_WAIST };
            case 295: return { INVTYPE_LEGS };
            case 297: return { INVTYPE_FEET };
            case 299: return { INVTYPE_WRISTS };
            case 301: return { INVTYPE_HANDS };
            case 311: return { INVTYPE_CLOAK };
            case 313: return { INVTYPE_WEAPON, INVTYPE_2HWEAPON, INVTYPE_WEAPONMAINHAND };
            case 315: return { INVTYPE_WEAPON, INVTYPE_WEAPONOFFHAND, INVTYPE_SHIELD, INVTYPE_HOLDABLE, INVTYPE_2HWEAPON };
            case 317: return { INVTYPE_RANGED, INVTYPE_RANGEDRIGHT, INVTYPE_THROWN, INVTYPE_RELIC };
            case 319: return { INVTYPE_TABARD };
            default:  return {};
        }
    }

    bool IsInvTypeCompatibleForSlot(uint8 slot, uint32 invType)
    {
        switch (slot)
        {
            case EQUIPMENT_SLOT_HEAD: return invType == INVTYPE_HEAD;
            case EQUIPMENT_SLOT_SHOULDERS: return invType == INVTYPE_SHOULDERS;
            case EQUIPMENT_SLOT_BODY: return invType == INVTYPE_BODY;
            case EQUIPMENT_SLOT_CHEST: return invType == INVTYPE_CHEST || invType == INVTYPE_ROBE;
            case EQUIPMENT_SLOT_WAIST: return invType == INVTYPE_WAIST;
            case EQUIPMENT_SLOT_LEGS: return invType == INVTYPE_LEGS;
            case EQUIPMENT_SLOT_FEET: return invType == INVTYPE_FEET;
            case EQUIPMENT_SLOT_WRISTS: return invType == INVTYPE_WRISTS;
            case EQUIPMENT_SLOT_HANDS: return invType == INVTYPE_HANDS;
            case EQUIPMENT_SLOT_BACK: return invType == INVTYPE_CLOAK;
            case EQUIPMENT_SLOT_MAINHAND:
                return invType == INVTYPE_WEAPON || invType == INVTYPE_WEAPONMAINHAND || invType == INVTYPE_2HWEAPON;
            case EQUIPMENT_SLOT_OFFHAND:
                return invType == INVTYPE_WEAPON || invType == INVTYPE_WEAPONOFFHAND || invType == INVTYPE_SHIELD || invType == INVTYPE_HOLDABLE;
            case EQUIPMENT_SLOT_RANGED:
                return invType == INVTYPE_RANGED || invType == INVTYPE_RANGEDRIGHT || invType == INVTYPE_THROWN || invType == INVTYPE_RELIC;
            case EQUIPMENT_SLOT_TABARD: return invType == INVTYPE_TABARD;
            default:
                return false;
        }
    }

    bool IsWeaponCompatible(uint32 subClass1, uint32 subClass2)
    {
        if (subClass1 == subClass2) return true;
        auto is1H = [](uint32 s) { return s == ITEM_SUBCLASS_WEAPON_AXE || s == ITEM_SUBCLASS_WEAPON_MACE || s == ITEM_SUBCLASS_WEAPON_SWORD; };
        auto is2H = [](uint32 s) { return s == ITEM_SUBCLASS_WEAPON_AXE2 || s == ITEM_SUBCLASS_WEAPON_MACE2 || s == ITEM_SUBCLASS_WEAPON_SWORD2; };
        auto isRanged = [](uint32 s) { return s == ITEM_SUBCLASS_WEAPON_BOW || s == ITEM_SUBCLASS_WEAPON_GUN || s == ITEM_SUBCLASS_WEAPON_CROSSBOW; };
        if (is1H(subClass1) && is1H(subClass2)) return true;
        if (is2H(subClass1) && is2H(subClass2)) return true;
        if (isRanged(subClass1) && isRanged(subClass2)) return true;
        if ((subClass1 == ITEM_SUBCLASS_WEAPON_POLEARM || subClass1 == ITEM_SUBCLASS_WEAPON_STAFF) &&
            (subClass2 == ITEM_SUBCLASS_WEAPON_POLEARM || subClass2 == ITEM_SUBCLASS_WEAPON_STAFF))
            return true;
        return false;
    }

    bool IsAppearanceCompatible(uint8 slot, ItemTemplate const* equipped, TransmogAppearanceVariant const& appearance)
    {
        if (!equipped) return false;

        // Some custom servers allow equipping items with non-standard Class values.
        // Treat such items as wildcards for class/subclass matching, but still enforce invType/slot.
        bool equippedIsStandard = (equipped->Class == ITEM_CLASS_ARMOR || equipped->Class == ITEM_CLASS_WEAPON);
        if (equippedIsStandard)
        {
            if (appearance.itemClass != equipped->Class) return false;

            if (appearance.itemSubClass != equipped->SubClass)
            {
                if (equipped->Class == ITEM_CLASS_WEAPON)
                {
                    if (!IsWeaponCompatible(equipped->SubClass, appearance.itemSubClass)) return false;
                }
                else
                {
                    // Many custom/cosmetic armor items are classified as ARMOR_MISC (0).
                    // Treat ARMOR_MISC as a wildcard to avoid blocking transmogs for those items.
                    if (equipped->SubClass != ITEM_SUBCLASS_ARMOR_MISC && appearance.itemSubClass != ITEM_SUBCLASS_ARMOR_MISC)
                        return false;
                }
            }
        }

        if (!IsInvTypeCompatibleForSlot(slot, appearance.inventoryType)) return false;
        if (!IsInvTypeCompatibleForSlot(slot, equipped->InventoryType)) return false;

        if (slot == EQUIPMENT_SLOT_CHEST)
        {
            auto isChestLike = [](uint32 inv) { return inv == INVTYPE_CHEST || inv == INVTYPE_ROBE; };
            return isChestLike(equipped->InventoryType) && isChestLike(appearance.inventoryType);
        }

        if (equipped->InventoryType != appearance.inventoryType)
        {
            if (slot == EQUIPMENT_SLOT_MAINHAND || slot == EQUIPMENT_SLOT_OFFHAND) return true;
            return false;
        }

        return true;
    }

    TransmogAppearanceVariant const* FindBestVariantForSlot(uint32 displayId, uint8 slot, ItemTemplate const* equippedProto)
    {
        auto const& idx = GetTransmogAppearanceIndexCached();
        auto it = idx.find(displayId);
        if (it == idx.end()) return nullptr;

        TransmogAppearanceVariant const* best = nullptr;
        for (auto const& v : it->second)
        {
            if (!IsAppearanceCompatible(slot, equippedProto, v)) continue;
            if (!best) { best = &v; continue; }

            bool newIsNonCustom = v.canonicalItemId < TRANSMOG_CANONICAL_ITEMID_THRESHOLD;
            bool oldIsNonCustom = best->canonicalItemId < TRANSMOG_CANONICAL_ITEMID_THRESHOLD;
            if (IsBetterTransmogRepresentative(v.canonicalItemId, newIsNonCustom, v.quality, v.itemLevel,
                best->canonicalItemId, oldIsNonCustom, best->quality, best->itemLevel))
            {
                best = &v;
            }
        }
        return best;
    }

    TransmogAppearanceVariant const* FindAnyVariant(uint32 displayId)
    {
        auto const& idx = GetTransmogAppearanceIndexCached();
        auto it = idx.find(displayId);
        if (it != idx.end() && !it->second.empty())
            return &it->second[0];
        return nullptr;
    }

    TransmogAppearanceVariant const* FindAnyVariantForSlot(uint32 displayId, uint8 slot)
    {
        auto const& idx = GetTransmogAppearanceIndexCached();
        auto it = idx.find(displayId);
        if (it == idx.end())
            return nullptr;

        TransmogAppearanceVariant const* best = nullptr;
        for (auto const& v : it->second)
        {
            if (!IsInvTypeCompatibleForSlot(slot, v.inventoryType))
                continue;

            if (slot == EQUIPMENT_SLOT_CHEST)
            {
                auto isChestLike = [](uint32 inv) { return inv == INVTYPE_CHEST || inv == INVTYPE_ROBE; };
                if (!isChestLike(v.inventoryType))
                    continue;
            }

            if (!best)
            {
                best = &v;
                continue;
            }

            bool newIsNonCustom = v.canonicalItemId < TRANSMOG_CANONICAL_ITEMID_THRESHOLD;
            bool oldIsNonCustom = best->canonicalItemId < TRANSMOG_CANONICAL_ITEMID_THRESHOLD;
            if (IsBetterTransmogRepresentative(v.canonicalItemId, newIsNonCustom, v.quality, v.itemLevel,
                best->canonicalItemId, oldIsNonCustom, best->quality, best->itemLevel))
            {
                best = &v;
            }
        }

        return best;
    }

    // Unlocking Logic
    struct CachedCollectedAppearancesPayload
    {
        std::shared_ptr<std::unordered_set<uint32> const> snapshot;
        std::shared_ptr<std::string const> payload;
        uint32 count = 0;
        uint32 syncVersion = 0;
    };

    static std::unordered_map<uint32, std::shared_ptr<std::unordered_set<uint32> const>> s_AccountUnlockedTransmogAppearances;
    static std::unordered_map<uint32, CachedCollectedAppearancesPayload> s_AccountCollectedAppearancesPayloads;
    constexpr size_t MAX_NOTIFIED_APPEARANCES_PER_PLAYER = 10000;
    static std::unordered_map<uint32, std::unordered_set<uint32>> sessionNotifiedAppearances;
    static std::mutex s_WardrobeMutex;  // Thread safety for wardrobe caches
    // Per account, bumped by every invalidation: a background load started before one must not refill the
    // entry it cleared. Per account because every logout invalidates, bots' included.
    static std::unordered_map<uint32, uint64> s_AppearanceCacheGenerations;
    static std::unordered_set<uint32> s_AppearanceCacheWarmsInFlight;

    // Centralized in DCAddon::Utils; thin forwarder keeps local call sites intact.
    static void AppendUnsignedJsonNumber(std::string& out, uint32 value)
    {
        DCAddon::Utils::AppendUnsignedJsonNumber(out, value);
    }

    static uint32 ComputeCollectedAppearancesSyncVersion(
        std::vector<uint32> const& sortedAppearances)
    {
        if (sortedAppearances.empty())
            return 0;

        uint32 hash = 2166136261u;
        auto fnvMixU32 = [&](uint32 value)
        {
            hash ^= value;
            hash *= 16777619u;
        };

        fnvMixU32(static_cast<uint32>(sortedAppearances.size()));
        for (uint32 displayId : sortedAppearances)
            fnvMixU32(displayId);

        return hash == 0 ? 1u : hash;
    }

    static std::shared_ptr<std::string const> BuildCollectedAppearancesPayload(
        std::vector<uint32> const& sortedAppearances, uint32 syncVersion)
    {
        std::vector<uint32> const& sorted = sortedAppearances;

        auto payload = std::make_shared<std::string>();
        payload->reserve(48 + (sorted.size() * 8));
        payload->append("{\"count\":");
        AppendUnsignedJsonNumber(*payload,
            static_cast<uint32>(sorted.size()));
        payload->append(",\"syncVersion\":");
        AppendUnsignedJsonNumber(*payload, syncVersion);
        payload->append(",\"appearances\":[");

        for (std::size_t index = 0; index < sorted.size(); ++index)
        {
            if (index > 0)
                payload->push_back(',');

            AppendUnsignedJsonNumber(*payload, sorted[index]);
        }

        payload->append("]}");
        return payload;
    }

    void InvalidateAccountUnlockedTransmogAppearances(uint32 accountId)
    {
        std::lock_guard<std::mutex> lock(s_WardrobeMutex);
        s_AccountUnlockedTransmogAppearances.erase(accountId);
        s_AccountCollectedAppearancesPayloads.erase(accountId);
        ++s_AppearanceCacheGenerations[accountId];
    }

    // Session notification helpers: keep the actual storage private to this translation unit.
    void ClearSessionNotifiedAppearances(uint32 guid)
    {
        std::lock_guard<std::mutex> lock(s_WardrobeMutex);
        sessionNotifiedAppearances[guid].clear();
    }

    void EraseSessionNotifiedAppearances(uint32 guid)
    {
        std::lock_guard<std::mutex> lock(s_WardrobeMutex);
        sessionNotifiedAppearances.erase(guid);
    }

    std::string BuildAccountAppearancesQuery(uint32 accountId)
    {
        return Acore::StringFormat("SELECT display_id FROM dc_transmog_collection WHERE account_id = {}", accountId);
    }

    static std::shared_ptr<std::unordered_set<uint32> const> ReadAccountAppearances(QueryResult const& result)
    {
        auto unlocked = std::make_shared<std::unordered_set<uint32>>();
        if (!result)
            return unlocked;

        do
        {
            uint32 const displayId = result->Fetch()[0].Get<uint32>();
            if (displayId)
                unlocked->insert(displayId);
        } while (result->NextRow());

        return unlocked;
    }

    static std::shared_ptr<std::unordered_set<uint32> const> GetAccountUnlockedTransmogAppearances(uint32 accountId)
    {
        {
            std::lock_guard<std::mutex> lock(s_WardrobeMutex);
            auto it = s_AccountUnlockedTransmogAppearances.find(accountId);
            if (it != s_AccountUnlockedTransmogAppearances.end())
                return it->second;
        }

        // Synchronous only on a cache miss: logins load the entry in the background
        // (WarmAccountAppearanceCacheAsync) and the collection reads load it with their own statements.
        auto unlocked = ReadAccountAppearances(CharacterDatabase.Query(BuildAccountAppearancesQuery(accountId)));

        std::lock_guard<std::mutex> lock(s_WardrobeMutex);
        auto it = s_AccountUnlockedTransmogAppearances.find(accountId);
        if (it != s_AccountUnlockedTransmogAppearances.end())
            return it->second;

        s_AccountUnlockedTransmogAppearances[accountId] = unlocked;
        return unlocked;
    }

    bool IsAccountAppearanceCacheLoaded(uint32 accountId)
    {
        std::lock_guard<std::mutex> lock(s_WardrobeMutex);
        return s_AccountUnlockedTransmogAppearances.count(accountId) != 0;
    }

    uint64 GetAppearanceCacheGeneration(uint32 accountId)
    {
        std::lock_guard<std::mutex> lock(s_WardrobeMutex);
        auto const it = s_AppearanceCacheGenerations.find(accountId);
        return it != s_AppearanceCacheGenerations.end() ? it->second : 0;
    }

    void SeedAccountAppearanceCache(uint32 accountId, QueryResult const& result, uint64 generation)
    {
        auto unlocked = ReadAccountAppearances(result);

        std::lock_guard<std::mutex> lock(s_WardrobeMutex);
        // An entry cached meanwhile is at least as new (recording an appearance loads it first), and an
        // invalidation since the statement was queued makes this result stale
        auto const current = s_AppearanceCacheGenerations.find(accountId);
        if (generation != (current != s_AppearanceCacheGenerations.end() ? current->second : 0) ||
            s_AccountUnlockedTransmogAppearances.count(accountId))
            return;

        s_AccountUnlockedTransmogAppearances[accountId] = unlocked;
    }

    void WarmAccountAppearanceCacheAsync(uint32 accountId)
    {
        if (!accountId)
            return;

        uint64 generation = 0;
        {
            std::lock_guard<std::mutex> lock(s_WardrobeMutex);
            if (s_AccountUnlockedTransmogAppearances.count(accountId) ||
                !s_AppearanceCacheWarmsInFlight.insert(accountId).second)
                return;

            auto const current = s_AppearanceCacheGenerations.find(accountId);
            generation = current != s_AppearanceCacheGenerations.end() ? current->second : 0;
        }

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(BuildAccountAppearancesQuery(accountId))
            .WithCallback([accountId, generation](QueryResult result)
        {
            SeedAccountAppearanceCache(accountId, result, generation);

            std::lock_guard<std::mutex> lock(s_WardrobeMutex);
            s_AppearanceCacheWarmsInFlight.erase(accountId);
        }));
    }

    static CachedCollectedAppearancesPayload GetCollectedAppearancesPayload(
        uint32 accountId)
    {
        auto unlocked = GetAccountUnlockedTransmogAppearances(accountId);
        if (!unlocked)
        {
            CachedCollectedAppearancesPayload emptyPayload;
            emptyPayload.payload = std::make_shared<std::string>(
                "{\"count\":0,\"syncVersion\":0,\"appearances\":[]}");
            return emptyPayload;
        }

        {
            std::lock_guard<std::mutex> lock(s_WardrobeMutex);
            auto it = s_AccountCollectedAppearancesPayloads.find(accountId);
            if (it != s_AccountCollectedAppearancesPayloads.end()
                && it->second.snapshot == unlocked
                && it->second.payload)
            {
                return it->second;
            }
        }

        CachedCollectedAppearancesPayload builtPayload;
        builtPayload.snapshot = unlocked;
        std::vector<uint32> sortedAppearances(unlocked->begin(), unlocked->end());
        std::sort(sortedAppearances.begin(), sortedAppearances.end());

        builtPayload.count = static_cast<uint32>(sortedAppearances.size());
        builtPayload.syncVersion = ComputeCollectedAppearancesSyncVersion(sortedAppearances);
        builtPayload.payload = BuildCollectedAppearancesPayload(sortedAppearances,
            builtPayload.syncVersion);

        std::lock_guard<std::mutex> lock(s_WardrobeMutex);
        auto& cached = s_AccountCollectedAppearancesPayloads[accountId];
        cached = builtPayload;
        return cached;
    }

    uint32 GetCollectedAppearancesSyncVersion(uint32 accountId)
    {
        return GetCollectedAppearancesPayload(accountId).syncVersion;
    }

    bool HasTransmogAppearanceUnlocked(uint32 accountId, uint32 displayId)
    {
        if (!accountId || !displayId) return false;
        auto unlocked = GetAccountUnlockedTransmogAppearances(accountId);
        return unlocked && unlocked->find(displayId) != unlocked->end();
    }

    bool IsItemEligibleForTransmogUnlock(ItemTemplate const* proto)
    {
        if (!proto || !proto->DisplayInfoID) return false;
        if (proto->Class != ITEM_CLASS_WEAPON && proto->Class != ITEM_CLASS_ARMOR) return false;
        if (proto->InventoryType == INVTYPE_NON_EQUIP) return false;
        return true;
    }

    uint32 GetItemDisplayId(ItemTemplate const* proto)
    {
        return proto ? proto->DisplayInfoID : 0;
    }

    bool UnlockTransmogAppearance(Player* player, ItemTemplate const* proto, std::string const& source,
        bool notifyPlayer)
    {
        if (!player || !player->GetSession() || !proto) return false;

        // Playerbots have no wardrobe to show it in. Every item a bot is geared with or loots came
        // through here: a blocking read of the account's appearance list the first time (often on a
        // map thread) and an INSERT per new appearance.
        if (DCAddon::IsBotRecipient(player)) return false;

        if (!IsItemEligibleForTransmogUnlock(proto)) return false;

        uint32 minQuality = sConfigMgr->GetOption<uint32>(TRANSMOG_MIN_QUALITY, 0);
        if (proto->Quality < minQuality) return false;

        uint32 accountId = GetAccountId(player);
        if (!accountId) return false;

        uint32 displayId = GetItemDisplayId(proto);
        if (!displayId) return false;

        AppearanceUnlock const unlock{ displayId, proto->ItemId, player->GetGUID().GetCounter() };
        if (RecordTransmogAppearances(accountId, { unlock }, source).empty()) return false;

        bool shouldNotify = notifyPlayer;
        if (sConfigMgr->GetOption<bool>(TRANSMOG_SESSION_NOTIFICATION_DEDUP, true))
        {
             uint32 guid = player->GetGUID().GetCounter();
             std::lock_guard<std::mutex> lock(s_WardrobeMutex);
             auto& playerNotifications = sessionNotifiedAppearances[guid];
             if (playerNotifications.count(displayId)) shouldNotify = false;
             else if (playerNotifications.size() < MAX_NOTIFIED_APPEARANCES_PER_PLAYER)
                 playerNotifications.insert(displayId);
        }

        if (shouldNotify)
        {
            if (WorldSession* session = player->GetSession())
            {
                 ChatHandler handler(session);
                 handler.PSendSysMessage("DC-Collection: Appearance collected: {} (appearance {}).", proto->Name1, displayId);
            }
        }

        return true;
    }

    std::vector<uint32> GetCollectedAppearances(uint32 accountId)
    {
        std::vector<uint32> appearances;
        if (!accountId)
            return appearances;

        auto unlocked = GetAccountUnlockedTransmogAppearances(accountId);
        appearances.assign(unlocked->begin(), unlocked->end());
        std::sort(appearances.begin(), appearances.end());
        return appearances;
    }

    std::vector<AppearanceUnlock> RecordTransmogAppearances(uint32 accountId,
        std::vector<AppearanceUnlock> const& unlocks, std::string const& source, CharacterDatabaseTransaction trans)
    {
        std::vector<AppearanceUnlock> recorded;
        if (!accountId || unlocks.empty())
            return recorded;

        auto unlocked = GetAccountUnlockedTransmogAppearances(accountId);
        std::unordered_set<uint32> inBatch;
        for (AppearanceUnlock const& unlock : unlocks)
        {
            if (unlock.displayId && !unlocked->count(unlock.displayId) && inBatch.insert(unlock.displayId).second)
                recorded.push_back(unlock);
        }

        if (recorded.empty())
            return recorded;

        // Kept to the column's [A-Z0-9_]{0,16}, which also makes it safe to put in the statement as-is.
        std::string safeSource;
        for (char c : source)
        {
            unsigned char const uc = static_cast<unsigned char>(c);
            if (safeSource.size() < 16 && (std::isupper(uc) || std::isdigit(uc) || c == '_'))
                safeSource.push_back(c);
        }

        // obtained_via arrived with a later schema update; a database without it still gets the row.
        bool const hasVia = CharacterColumnExists("dc_transmog_collection", "obtained_via");

        bool const ownTransaction = !trans;
        if (ownTransaction)
            trans = CharacterDatabase.BeginTransaction();

        // The quest back-fill can add thousands of rows at once; multi-row statements keep that cheap.
        constexpr std::size_t ROWS_PER_STATEMENT = 500;
        std::string values;
        std::size_t rows = 0;

        auto flush = [&]()
        {
            trans->Append("INSERT IGNORE INTO dc_transmog_collection "
                "(account_id, display_id, slot, obtained_by, obtained_from, {}obtained_date) VALUES {}",
                hasVia ? "obtained_via, " : "", values);
            values.clear();
            rows = 0;
        };

        for (AppearanceUnlock const& unlock : recorded)
        {
            if (!values.empty())
                values += ',';

            values += Acore::StringFormat("({}, {}, 0, {}, {}, ", accountId, unlock.displayId, unlock.characterGuid,
                unlock.itemId ? std::to_string(unlock.itemId) : "NULL");
            if (hasVia)
                values += Acore::StringFormat("'{}', ", safeSource);
            values += "NOW())";

            if (++rows == ROWS_PER_STATEMENT)
                flush();
        }

        if (rows)
            flush();

        if (ownTransaction)
            CharacterDatabase.CommitTransaction(trans);

        {
            std::lock_guard<std::mutex> lock(s_WardrobeMutex);
            auto cacheIt = s_AccountUnlockedTransmogAppearances.find(accountId);
            if (cacheIt != s_AccountUnlockedTransmogAppearances.end())
            {
                auto updated = std::make_shared<std::unordered_set<uint32>>(*cacheIt->second);
                for (AppearanceUnlock const& unlock : recorded)
                    updated->insert(unlock.displayId);
                cacheIt->second = updated;
            }

            s_AccountCollectedAppearancesPayloads.erase(accountId);
        }

        return recorded;
    }

    void RemoveTransmogAppearance(uint32 accountId, uint32 displayId)
    {
        if (!accountId || !displayId)
            return;

        CharacterDatabase.Execute("DELETE FROM dc_transmog_collection WHERE account_id = {} AND display_id = {}",
            accountId, displayId);

        std::lock_guard<std::mutex> lock(s_WardrobeMutex);
        auto cacheIt = s_AccountUnlockedTransmogAppearances.find(accountId);
        if (cacheIt != s_AccountUnlockedTransmogAppearances.end() && cacheIt->second->count(displayId))
        {
            auto updated = std::make_shared<std::unordered_set<uint32>>(*cacheIt->second);
            updated->erase(displayId);
            cacheIt->second = updated;
        }

        s_AccountCollectedAppearancesPayloads.erase(accountId);
    }

    // =======================================================================
    // Handlers
    // =======================================================================

    namespace
    {
        DCAddon::TransportPolicyDecision ResolveTransmogStateTransport(
            Player* player)
        {
            DCAddon::TransportPolicyRequest request;
            request.featureName = "collection-transmog-state";
            request.nativeCapability =
                DCAddon::ProtocolVersion::Capability::
                    COLLECTION_TRANSMOG_STATE_NATIVE;
            return DCAddon::ResolveTransportPolicy(player, request);
        }

        DCAddon::TransportPolicyDecision ResolveItemSetsTransport(
            Player* player)
        {
            DCAddon::TransportPolicyRequest request;
            request.featureName = "collection-item-sets";
            request.nativeCapability =
                DCAddon::ProtocolVersion::Capability::
                    COLLECTION_ITEM_SETS_NATIVE;
            return DCAddon::ResolveTransportPolicy(player, request);
        }

        void SendNativeTransmogState(Player* player,
            std::string const& payload)
        {
            if (!player || !player->GetSession() || payload.empty())
                return;

            WorldPacket data(BridgeOpcode::SMSG_TRANSMOG_STATE,
                payload.size() + 1);
            data << payload;
            player->GetSession()->SendPacket(&data);
            std::string preview = "bytes=" + std::to_string(payload.size());
            DCAddon::LogNativeS2CMessage(player, MODULE,
                DCAddon::Opcode::Collection::SMSG_TRANSMOG_STATE,
                BridgeOpcode::SMSG_TRANSMOG_STATE, data.size(), preview, true,
                0);
        }

        void SendNativeItemSetsPayload(Player* player,
            std::string const& payload)
        {
            if (!player || !player->GetSession() || payload.empty())
                return;

            WorldPacket data(BridgeOpcode::SMSG_ITEM_SETS,
                payload.size() + 1);
            data << payload;
            player->GetSession()->SendPacket(&data);
            std::string preview = "bytes=" + std::to_string(payload.size());
            DCAddon::LogNativeS2CMessage(player, MODULE,
                DCAddon::Opcode::Collection::SMSG_ITEM_SETS,
                BridgeOpcode::SMSG_ITEM_SETS, data.size(), preview, true, 0);
        }

        void SendAddonItemSetsPayload(Player* player,
            std::string const& payload)
        {
            if (!player || payload.empty())
                return;

            DCAddon::Message res(DCAddon::Module::COLLECTION,
                DCAddon::Opcode::Collection::SMSG_ITEM_SETS);
            res.Add("J");
            res.Add(payload);
            res.Send(player);
        }

        void SendItemSetsPayload(Player* player,
            std::string const& payload, bool useNativeResponse)
        {
            if (useNativeResponse && ResolveItemSetsTransport(player).UsesNative())
            {
                SendNativeItemSetsPayload(player, payload);
                return;
            }

            SendAddonItemSetsPayload(player, payload);
        }

        void BuildTransmogStatePayload(QueryResult const& result,
            DCAddon::JsonValue& state, DCAddon::JsonValue& itemIds)
        {
            state.SetObject();
            itemIds.SetObject();

            if (!result)
                return;

            do
            {
                Field* fields = result->Fetch();
                uint32 slot = fields[0].Get<uint32>();
                uint32 fakeEntry = fields[1].Get<uint32>();
                uint32 displayId = 0;
                ItemTemplate const* fakeProto =
                    sObjectMgr->GetItemTemplate(fakeEntry);
                if (fakeProto)
                    displayId = fakeProto->DisplayInfoID;

                state.Set(std::to_string(slot), displayId);
                itemIds.Set(std::to_string(slot), fakeEntry);

                // The appearance is no longer written into the wearer's visible-item
                // fields here -- those stay truthful and WardrobeVisuals substitutes the
                // transmog per observer. This builder only reports state to the UI.
            } while (result->NextRow());
        }
    }

    void SendTransmogState(Player* player)
    {
        if (!player || !player->GetSession()) return;

        // Async read: every callsite treats this as a fire-and-forget tail
        // call, so building the payload (and re-applying the visible item
        // fields) can safely happen once the query result arrives.
        ObjectGuid playerGuid = player->GetGUID();
        std::string sql = Acore::StringFormat(
            "SELECT slot, fake_entry FROM dc_character_transmog WHERE guid = {}",
            playerGuid.GetCounter());

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql)
            .WithCallback([playerGuid](QueryResult result)
        {
            Player* player = ObjectAccessor::FindPlayer(playerGuid);
            if (!player || !player->GetSession())
                return;

            DCAddon::JsonValue state;
            DCAddon::JsonValue itemIds;
            BuildTransmogStatePayload(result, state, itemIds);

            if (ResolveTransmogStateTransport(player).UsesNative())
            {
                DCAddon::JsonValue payload;
                payload.SetObject();
                payload.Set("state", state);
                payload.Set("itemIds", itemIds);
                SendNativeTransmogState(player, payload.Encode());
                return;
            }

            DCAddon::JsonMessage msg(MODULE, DCAddon::Opcode::Collection::SMSG_TRANSMOG_STATE);
            msg.Set("state", state);
            msg.Set("itemIds", itemIds);
            msg.Send(player);
        }));
    }

    uint32 NormalizeSavedOutfitSlotValue(uint32 rawValue)
    {
        if (!rawValue)
            return 0;

        auto const& idx = GetTransmogAppearanceIndexCached();
        if (idx.find(rawValue) != idx.end())
            return rawValue;

        if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(rawValue))
        {
            uint32 displayId = proto->DisplayInfoID;
            if (displayId)
                return displayId;
        }

        return rawValue;
    }

    // An outfit's items as a flat object of slot name -> number, rebuilt from what was parsed. The text goes
    // into other players' messages unquoted, so nothing of the original may pass through. Empty when it is no
    // such object. toDisplayIds turns item entries into the display ids the wardrobe stores today.
    std::optional<std::string> ParseOutfitItems(std::string const& items, bool toDisplayIds)
    {
        constexpr std::size_t MAX_SLOT_KEY_CHARS = 32;

        if (items.empty())
            return "{}";

        DCAddon::JsonValue const parsed = DCAddon::JsonParser::Parse(items);
        // Lua encodes an empty table as an array.
        if (parsed.IsArray() && parsed.AsArray().empty())
            return "{}";
        if (!parsed.IsObject())
            return std::nullopt;

        DCAddon::JsonValue rebuilt;
        rebuilt.SetObject();
        for (auto const& [slotKey, value] : parsed.AsObject())
        {
            if (!value.IsNumber() || slotKey.empty() || slotKey.size() > MAX_SLOT_KEY_CHARS ||
                !std::all_of(slotKey.begin(), slotKey.end(), [](unsigned char c) { return std::isalnum(c) != 0; }))
                continue;

            uint32 const rawValue = value.AsUInt32();
            rebuilt.Set(slotKey, toDisplayIds ? NormalizeSavedOutfitSlotValue(rawValue) : rawValue);
        }

        return rebuilt.Encode();
    }

    // Replies that read back a write wait for it: the database has several workers, so a read queued behind
    // Execute() can still run first and answer with the old rows.
    static void WriteThenReply(Player* player, std::string const& sql, std::function<void(Player*)> reply)
    {
        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql)
            .WithCallback([playerGuid = player->GetGUID(), reply = std::move(reply)](QueryResult)
        {
            if (Player* target = ObjectAccessor::FindPlayer(playerGuid))
                reply(target);
        }));
    }

    static void ReplyAfterTransmogWrite(ObjectGuid playerGuid)
    {
        // Again, now that the rows are written: a gear change in between may have cached the old ones.
        InvalidateCharacterTransmogCache(playerGuid.GetCounter());

        if (Player* target = ObjectAccessor::FindPlayer(playerGuid))
            SendTransmogState(target);
    }

    static void SaveTransmog(Player* player, std::string const& sql)
    {
        ObjectGuid const playerGuid = player->GetGUID();
        InvalidateCharacterTransmogCache(playerGuid.GetCounter());

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql)
            .WithCallback([playerGuid](QueryResult) { ReplyAfterTransmogWrite(playerGuid); }));
    }

    static void SaveTransmog(Player* player, CharacterDatabaseTransaction trans)
    {
        ObjectGuid const playerGuid = player->GetGUID();
        InvalidateCharacterTransmogCache(playerGuid.GetCounter());

        player->GetSession()->AddTransactionCallback(CharacterDatabase.AsyncCommitTransaction(trans))
            .AfterComplete([playerGuid](bool /*success*/) { ReplyAfterTransmogWrite(playerGuid); });
    }

    void HandleSetTransmogMessage(Player* player, DCAddon::ParsedMessage const& msg)
    {
         if (!player || !player->GetSession()) return;
         if (!DCAddon::IsJsonMessage(msg)) return;

         DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
         // Range-checked before it is narrowed: 256 is not the head slot.
         uint32 const requestedSlot = json["slot"].AsUInt32();
         uint8 slot = requestedSlot < EQUIPMENT_SLOT_END ? static_cast<uint8>(requestedSlot) : EQUIPMENT_SLOT_END;
         bool clear = json.HasKey("clear") ? json["clear"].AsBool() : false;
         // Client sends appearanceId as a displayId.
         // Some older clients/outfit payloads may send an item entry instead;
         // to avoid displayId/item-entry ID collisions, only attempt entry->displayId
         // derivation when the value is not unlocked as-is.
         uint32 displayId = json.HasKey("appearanceId") ? json["appearanceId"].AsUInt32() : 0;

         auto sendSetError = [&](char const* reason, uint32 code)
         {
             DCAddon::JsonMessage err(MODULE, DCAddon::Opcode::Collection::SMSG_ERROR);
             err.Set("error", std::string("Transmog apply rejected: ") + reason);
             err.Set("code", code);

             // Provide per-slot detail so the client can print a useful message.
             DCAddon::JsonValue perSlot;
             perSlot.SetObject();
             perSlot.Set(std::to_string(slot), DCAddon::JsonValue(reason));
             err.Set("perSlot", perSlot);
             err.Send(player);
         };

         if (slot >= EQUIPMENT_SLOT_END)
         {
             LOG_DEBUG("module.dc", "[DCWardrobe] SetTransmog: player={}, slot={} INVALID (>= EQUIPMENT_SLOT_END)",
                 player->GetName(), static_cast<uint32>(slot));
             sendSetError("invalid_slot", 1100);
             return;
         }

         // An empty slot can hold a saved look, so clearing needs no item.
         Item* equippedItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
         if (!equippedItem && !clear)
         {
             LOG_DEBUG("module.dc", "[DCWardrobe] SetTransmog: player={}, slot={} NO_ITEM_EQUIPPED",
                 player->GetName(), static_cast<uint32>(slot));
             sendSetError("no_item_equipped", 1101);
             return;
         }

         uint32 guid = player->GetGUID().GetCounter();
         uint32 accountId = GetAccountId(player);

         if (clear)
         {
             SaveTransmog(player, Acore::StringFormat(
                 "DELETE FROM dc_character_transmog WHERE guid = {} AND slot = {}", guid, static_cast<uint32>(slot)));
             WardrobeVisuals::ClearSlot(player, slot);
             return;
         }

         // Handle hide slot (displayId = 0)
         if (displayId == 0)
         {
             SaveTransmog(player, Acore::StringFormat(
                 "REPLACE INTO dc_character_transmog (guid, slot, fake_entry, real_entry) VALUES ({}, {}, 0, {})",
                 guid, static_cast<uint32>(slot), equippedItem->GetEntry()));
             WardrobeVisuals::SetSlot(player, slot, 0);
             return;
         }

         if (!displayId)
             return;

         bool skipUnlockCheck = sConfigMgr->GetOption<bool>(TRANSMOG_SKIP_UNLOCK_CHECK, false);

         // If it's not unlocked as a displayId, try treating it as an item entry and derive.
         if (!skipUnlockCheck && displayId && !HasTransmogAppearanceUnlocked(accountId, displayId))
         {
             uint32 originalValue = displayId;
             if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(originalValue))
             {
                 uint32 derived = proto->DisplayInfoID;
                 if (derived)
                 {
                     displayId = derived;
                     LOG_DEBUG("module.dc", "[DCWardrobe] SetTransmog: player={}, slot={} derived displayId {} from item entry {}",
                         player->GetName(), static_cast<uint32>(slot), displayId, originalValue);
                 }
             }
         }

         if (!skipUnlockCheck && !HasTransmogAppearanceUnlocked(accountId, displayId))
         {
             LOG_INFO("module.dc", "[DCWardrobe] SetTransmog: player={}, slot={} displayId={} NOT_UNLOCKED (skipCheck={})",
                 player->GetName(), static_cast<uint32>(slot), displayId, skipUnlockCheck);
             sendSetError("not_unlocked", 1102);
             return;
         }

         ItemTemplate const* equippedProto = equippedItem->GetTemplate();
         bool skipCompatCheck = sConfigMgr->GetOption<bool>(TRANSMOG_SKIP_COMPAT_CHECK, false);
         TransmogAppearanceVariant const* appearance = skipCompatCheck
             ? FindAnyVariantForSlot(displayId, slot)
             : FindBestVariantForSlot(displayId, slot, equippedProto);
         if (!appearance)
         {
             auto const& idx = GetTransmogAppearanceIndexCached();
             LOG_INFO("module.dc", "[DCWardrobe] SetTransmog: player={}, slot={} displayId={} NO_COMPATIBLE_VARIANT (indexHasKey={}, equippedClass={}, equippedSubClass={}, equippedInvType={}, skipCompat={})",
                 player->GetName(), static_cast<uint32>(slot), displayId,
                 (idx.find(displayId) != idx.end()),
                 equippedProto ? equippedProto->Class : 0,
                 equippedProto ? equippedProto->SubClass : 0,
                 equippedProto ? equippedProto->InventoryType : 0,
                 skipCompatCheck);
             sendSetError("no_compatible_variant", 1103);
             return;
         }

         uint32 fakeEntry = appearance->canonicalItemId;
         SaveTransmog(player, Acore::StringFormat(
             "REPLACE INTO dc_character_transmog (guid, slot, fake_entry, real_entry) VALUES ({}, {}, {}, {})",
             guid, static_cast<uint32>(slot), fakeEntry, equippedItem->GetEntry()));

         WardrobeVisuals::SetSlot(player, slot, fakeEntry);
         LOG_INFO("module.dc", "[DCWardrobe] SetTransmog: player={}, slot={} displayId={} APPLIED fakeEntry={}",
             player->GetName(), static_cast<uint32>(slot), displayId, fakeEntry);
         DarkChaos::CrossSystem::EventBus::instance()->PublishFeatureUsed(player,
             DarkChaos::CrossSystem::FeatureKind::Transmog);
    }

    void HandleGetTransmogState(Player* player, DCAddon::ParsedMessage const& /*msg*/)
    {
        SendTransmogState(player);
    }

    // =======================================================================
    // Weapon enchant visuals
    //
    // Purely cosmetic. The chosen SpellItemEnchantment id replaces the permanent half of the
    // wearer's visible-item enchantment field for observers only (see dc_wardrobe_visuals);
    // Item::SetEnchantment is never called, so nothing is granted mechanically.
    // =======================================================================

    /** Weapon slots that can carry a visible enchant glow. */
    bool IsEnchantVisualSlot(uint8 slot)
    {
        return slot == EQUIPMENT_SLOT_MAINHAND
            || slot == EQUIPMENT_SLOT_OFFHAND
            || slot == EQUIPMENT_SLOT_RANGED;
    }

    /**
     * An enchant is only offerable when the client can actually render it: it must exist in
     * the DBC, carry a non-zero item visual, and fit in the 16 bits the update field gives it.
     */
    bool IsRenderableEnchant(uint32 enchantId)
    {
        if (!enchantId || enchantId > 0xFFFF)
            return false;

        SpellItemEnchantmentEntry const* entry = sSpellItemEnchantmentStore.LookupEntry(enchantId);

        return entry && entry->aura_id != 0;
    }

    /**
     * Allowed ids, from config when set, otherwise every renderable enchant in the DBC.
     * Rebuilt on demand and cached; config changes take effect on the next server start,
     * matching how the rest of this module reads its options.
     */
    std::vector<uint32> const& GetAllowedEnchantVisuals()
    {
        static std::vector<uint32> allowed;
        static std::once_flag once;

        std::call_once(once, []()
        {
            std::string const csv = sConfigMgr->GetOption<std::string>(ENCHANT_VISUAL_ALLOWED_IDS, "");

            if (!csv.empty())
            {
                size_t start = 0;
                while (start <= csv.size())
                {
                    size_t const comma = csv.find(',', start);
                    std::string token = csv.substr(start, comma == std::string::npos ? std::string::npos : comma - start);

                    // Trim surrounding whitespace so "1, 2 ,3" parses.
                    size_t const first = token.find_first_not_of(" \t\r\n");
                    size_t const last = token.find_last_not_of(" \t\r\n");
                    if (first != std::string::npos)
                        token = token.substr(first, last - first + 1);
                    else
                        token.clear();

                    if (!token.empty())
                    {
                        uint32 value = 0;
                        auto const result = std::from_chars(token.data(), token.data() + token.size(), value);

                        if (result.ec == std::errc() && IsRenderableEnchant(value))
                            allowed.push_back(value);
                        else
                            LOG_WARN("module.dc", "[DCWardrobe] EnchantVisual: ignoring unusable configured enchant id '{}'", token);
                    }

                    if (comma == std::string::npos)
                        break;

                    start = comma + 1;
                }
            }
            else
            {
                for (uint32 id = 1; id < sSpellItemEnchantmentStore.GetNumRows(); ++id)
                    if (IsRenderableEnchant(id))
                        allowed.push_back(id);
            }

            LOG_INFO("module.dc", "[DCWardrobe] EnchantVisual: {} selectable enchant visual(s) ({})",
                allowed.size(), csv.empty() ? "derived from DBC" : "from config whitelist");
        });

        return allowed;
    }

    bool IsEnchantVisualAllowed(uint32 enchantId)
    {
        auto const& allowed = GetAllowedEnchantVisuals();

        return std::find(allowed.begin(), allowed.end(), enchantId) != allowed.end();
    }

    void SendEnchantVisuals(Player* player)
    {
        if (!player || !player->GetSession())
            return;

        ObjectGuid const playerGuid = player->GetGUID();
        std::string const sql = Acore::StringFormat(
            "SELECT slot, enchant_id FROM dc_character_enchant_visual WHERE guid = {}",
            playerGuid.GetCounter());

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql)
            .WithCallback([playerGuid](QueryResult result)
        {
            Player* owner = ObjectAccessor::FindPlayer(playerGuid);
            if (!owner || !owner->GetSession())
                return;

            DCAddon::JsonValue state;
            state.SetObject();

            if (result)
            {
                do
                {
                    Field* fields = result->Fetch();
                    uint32 const slot = fields[0].Get<uint32>();
                    uint32 const enchantId = fields[1].Get<uint32>();

                    state.Set(std::to_string(slot), enchantId);
                } while (result->NextRow());
            }

            // The picker needs id + name; the client has no DBC access for these.
            DCAddon::JsonValue available;
            available.SetArray();

            for (uint32 enchantId : GetAllowedEnchantVisuals())
            {
                SpellItemEnchantmentEntry const* entry = sSpellItemEnchantmentStore.LookupEntry(enchantId);
                if (!entry)
                    continue;

                DCAddon::JsonValue option;
                option.SetObject();
                option.Set("id", enchantId);

                char const* name = entry->description[LOCALE_enUS];
                option.Set("name", std::string(name ? name : ""));

                available.Push(option);
            }

            DCAddon::JsonMessage msg(MODULE, DCAddon::Opcode::Collection::SMSG_ENCHANT_VISUALS);
            msg.Set("state", state);
            msg.Set("available", available);
            msg.Set("enabled", sConfigMgr->GetOption<bool>(ENCHANT_VISUAL_ENABLE, true));
            msg.Send(owner);
        }));
    }

    void HandleGetEnchantVisuals(Player* player, DCAddon::ParsedMessage const& /*msg*/)
    {
        SendEnchantVisuals(player);
    }

    void HandleSetEnchantVisual(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player || !player->GetSession())
            return;

        if (!DCAddon::IsJsonMessage(msg))
            return;

        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        uint32 const requestedSlot = json["slot"].AsUInt32();
        uint8 const slot = requestedSlot < EQUIPMENT_SLOT_END ? static_cast<uint8>(requestedSlot) : EQUIPMENT_SLOT_END;
        bool const clear = json.HasKey("clear") ? json["clear"].AsBool() : false;
        uint32 const enchantId = json.HasKey("enchantId") ? json["enchantId"].AsUInt32() : 0;

        auto sendError = [&](char const* reason, uint32 code)
        {
            DCAddon::JsonMessage err(MODULE, DCAddon::Opcode::Collection::SMSG_ERROR);
            err.Set("error", std::string("Enchant visual rejected: ") + reason);
            err.Set("code", code);

            DCAddon::JsonValue perSlot;
            perSlot.SetObject();
            perSlot.Set(std::to_string(slot), DCAddon::JsonValue(reason));
            err.Set("perSlot", perSlot);
            err.Send(player);
        };

        if (!sConfigMgr->GetOption<bool>(ENCHANT_VISUAL_ENABLE, true))
        {
            sendError("feature_disabled", 1200);
            return;
        }

        if (!IsEnchantVisualSlot(slot))
        {
            sendError("invalid_slot", 1201);
            return;
        }

        uint32 const guid = player->GetGUID().GetCounter();

        if (clear || enchantId == 0)
        {
            WardrobeVisuals::ClearEnchant(player, slot);
            WriteThenReply(player, Acore::StringFormat(
                "DELETE FROM dc_character_enchant_visual WHERE guid = {} AND slot = {}",
                guid, static_cast<uint32>(slot)), SendEnchantVisuals);
            return;
        }

        // A glow with no weapon under it would render on an empty hand.
        Item* equippedItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
        if (!equippedItem)
        {
            sendError("no_item_equipped", 1202);
            return;
        }

        if (equippedItem->GetTemplate()->Class != ITEM_CLASS_WEAPON)
        {
            sendError("not_a_weapon", 1203);
            return;
        }

        if (!IsRenderableEnchant(enchantId))
        {
            sendError("no_visual", 1204);
            return;
        }

        if (!IsEnchantVisualAllowed(enchantId))
        {
            sendError("not_allowed", 1205);
            return;
        }

        WardrobeVisuals::SetEnchant(player, slot, enchantId);

        LOG_INFO("module.dc", "[DCWardrobe] SetEnchantVisual: player={}, slot={} enchantId={}",
            player->GetName(), static_cast<uint32>(slot), enchantId);

        WriteThenReply(player, Acore::StringFormat(
            "REPLACE INTO dc_character_enchant_visual (guid, slot, enchant_id) VALUES ({}, {}, {})",
            guid, static_cast<uint32>(slot), enchantId), SendEnchantVisuals);
    }

    /** Repopulates the resident enchant cache on login, mirroring the transmog login path. */
    void LoadEnchantVisualsOnLogin(Player* player)
    {
        if (!player)
            return;

        ObjectGuid const playerGuid = player->GetGUID();
        std::string const sql = Acore::StringFormat(
            "SELECT slot, enchant_id FROM dc_character_enchant_visual WHERE guid = {}",
            playerGuid.GetCounter());

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql)
            .WithCallback([playerGuid](QueryResult result)
        {
            if (!result)
                return;

            Player* owner = ObjectAccessor::FindPlayer(playerGuid);
            if (!owner)
                return;

            do
            {
                Field* fields = result->Fetch();
                uint8 const slot = static_cast<uint8>(fields[0].Get<uint32>());
                uint32 const enchantId = fields[1].Get<uint32>();

                if (IsEnchantVisualSlot(slot) && IsRenderableEnchant(enchantId))
                    WardrobeVisuals::SetEnchant(owner, slot, enchantId);
            } while (result->NextRow());
        }));
    }

    void HandleApplyTransmogPreview(Player* player, DCAddon::ParsedMessage const& msg)
    {
        bool verbose = sConfigMgr->GetOption<bool>(TRANSMOG_DEBUG_APPLY_PREVIEW, false);
        if (verbose)
            LOG_INFO("module.dc", "[DCWardrobe] HandleApplyTransmogPreview CALLED for player={}", player ? player->GetName() : "NULL");
        else
            LOG_DEBUG("module.dc", "[DCWardrobe] HandleApplyTransmogPreview called for player={}", player ? player->GetName() : "NULL");

        if (!player || !player->GetSession()) return;
        if (!DCAddon::IsJsonMessage(msg)) return;

        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);

        // Debug logging: show appearance index status at each apply request.
        {
            auto const& idx = GetTransmogAppearanceIndexCached();
            auto const& keys = GetTransmogAppearanceVariantKeysCached();
            LOG_DEBUG("module.dc", "[DCWardrobe] HandleApplyTransmogPreview: player={} (GUID {}), indexSize={}, variantKeys={}",
                player->GetName(), player->GetGUID().GetCounter(), static_cast<uint32>(idx.size()), static_cast<uint32>(keys.size()));
        }

        // Batch apply mode (equipment-slot + displayId) to avoid per-slot message/DB spam.
        // Payload: { byEquipSlot: true, entries: [ { slot: 0..18, appearanceId: displayId, clear: bool }, ... ] }
        bool byEquipSlot = json.HasKey("byEquipSlot") ? json["byEquipSlot"].AsBool() : false;
        bool hasEntries = json.HasKey("entries") && json["entries"].IsArray();

        if (verbose)
            LOG_INFO("module.dc", "[DCWardrobe] HandleApplyTransmogPreview: player={}, byEquipSlot={}, hasEntries={}",
                player->GetName(), byEquipSlot, hasEntries);
        else
            LOG_DEBUG("module.dc", "[DCWardrobe] HandleApplyTransmogPreview: player={}, byEquipSlot={}, hasEntries={}",
                player->GetName(), byEquipSlot, hasEntries);

        if (byEquipSlot && hasEntries)
        {
            // The wardrobe sends at most one entry per equipment slot. A longer list is
            // crafted, and every planned entry becomes a statement in one transaction.
            if (json["entries"].AsArray().size() > static_cast<std::size_t>(EQUIPMENT_SLOT_END))
            {
                DCAddon::JsonMessage err(MODULE, DCAddon::Opcode::Collection::SMSG_ERROR);
                err.Set("error", "Transmog apply refused: too many entries. No changes were made.");
                err.Set("code", 1001);
                err.Send(player);

                SendTransmogState(player);
                return;
            }

            uint32 const accountId = GetAccountId(player);
            auto unlocked = GetAccountUnlockedTransmogAppearances(accountId);
            auto const& idx = GetTransmogAppearanceIndexCached();

            // Atomic mode. The wardrobe stages several slots and commits them in one
            // request, so a single unusable slot must not leave half the outfit on the
            // character: the client would then be showing a preview that no longer
            // matches the server. When set, the batch is validated in full before
            // anything is written and refused outright if any slot fails.
            //
            // The outfit loader deliberately does not set it: loading a saved outfit
            // onto a character that is missing a weapon should still dress every other
            // slot, which is the long-standing lenient behaviour.
            bool const atomic = json.HasKey("atomic") ? json["atomic"].AsBool() : false;

            if (verbose)
                LOG_INFO("module.dc", "[DCWardrobe] Batch apply: player={}, accountId={}, unlockedAppearances={}, indexSize={}, entriesCount={}, atomic={}, skipUnlockCheck={}",
                    player->GetName(), accountId,
                    unlocked ? static_cast<uint32>(unlocked->size()) : 0u,
                    static_cast<uint32>(idx.size()), static_cast<uint32>(json["entries"].AsArray().size()),
                    atomic, sConfigMgr->GetOption<bool>(TRANSMOG_SKIP_UNLOCK_CHECK, false));

            uint32 const guid = player->GetGUID().GetCounter();

            bool const skipUnlockCheck = sConfigMgr->GetOption<bool>(TRANSMOG_SKIP_UNLOCK_CHECK, false);
            bool const skipCompatCheck = sConfigMgr->GetOption<bool>(TRANSMOG_SKIP_COMPAT_CHECK, false);

            enum class PlannedAction : uint8
            {
                Clear,
                Hide,
                Set
            };

            struct PlannedSlot
            {
                uint8 equipmentSlot;
                PlannedAction action;
                uint32 fakeEntry;
                uint32 realEntry;
            };

            uint32 requested = 0;
            uint32 skippedNoItem = 0;
            uint32 skippedNotUnlocked = 0;
            uint32 skippedNoVariant = 0;
            uint32 skippedBadSlot = 0;

            // Per-slot diagnostic statuses for client-side debugging.
            // Keys are equipment slot numbers as strings.
            DCAddon::JsonValue perSlot;
            perSlot.SetObject();

            // ---------------------------------------------------------------
            // Phase 1 - resolve. Nothing is written to the database or to the
            // visual cache here, so an early failure leaves the character
            // exactly as it was.
            // ---------------------------------------------------------------
            std::vector<PlannedSlot> plan;
            plan.reserve(json["entries"].AsArray().size());

            for (auto const& entry : json["entries"].AsArray())
            {
                if (!entry.IsObject() || !entry.HasKey("slot"))
                    continue;

                // Checked before narrowing: slot 256 used to wrap round to the head.
                uint32 const rawSlot = entry["slot"].AsUInt32();
                if (rawSlot >= static_cast<uint32>(EQUIPMENT_SLOT_END))
                {
                    skippedBadSlot++;
                    perSlot.Set(std::to_string(rawSlot), DCAddon::JsonValue("invalid_slot"));
                    continue;
                }

                uint8 const equipmentSlot = static_cast<uint8>(rawSlot);

                requested++;

                // Before the item check: an empty slot can hold a saved look, and it must not refuse a "clear all".
                bool const clear = entry.HasKey("clear") ? entry["clear"].AsBool() : false;
                if (clear)
                {
                    plan.push_back({ equipmentSlot, PlannedAction::Clear, 0, 0 });
                    perSlot.Set(std::to_string(equipmentSlot), DCAddon::JsonValue("cleared"));
                    continue;
                }

                Item* equippedItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, equipmentSlot);
                if (!equippedItem)
                {
                    skippedNoItem++;
                    perSlot.Set(std::to_string(equipmentSlot), DCAddon::JsonValue("no_item_equipped"));
                    continue;
                }

                uint32 displayId = entry.HasKey("appearanceId") ? entry["appearanceId"].AsUInt32() : 0;

                // Hide slot (displayId = 0)
                if (displayId == 0)
                {
                    plan.push_back({ equipmentSlot, PlannedAction::Hide, 0, equippedItem->GetEntry() });
                    perSlot.Set(std::to_string(equipmentSlot), DCAddon::JsonValue("hidden"));
                    continue;
                }

                // Client may send either a transmog appearance displayId OR an item entry ID.
                // To avoid displayId/item-entry collisions, only attempt entry->displayId derivation
                // when the value is not unlocked as-is.
                if (!skipUnlockCheck && displayId && !HasTransmogAppearanceUnlocked(accountId, displayId))
                {
                    uint32 const originalValue = displayId;
                    if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(originalValue))
                    {
                        uint32 const derived = proto->DisplayInfoID;
                        if (derived)
                        {
                            displayId = derived;
                            LOG_DEBUG("module.dc", "[DCWardrobe] Slot {}: derived displayId {} from item entry {}",
                                static_cast<uint32>(equipmentSlot), displayId, originalValue);
                        }
                    }
                }

                // Check if the derived (or original) displayId is unlocked for this account.
                if (!skipUnlockCheck && !HasTransmogAppearanceUnlocked(accountId, displayId))
                {
                    skippedNotUnlocked++;
                    LOG_INFO("module.dc", "[DCWardrobe] Batch slot {}: displayId {} NOT_UNLOCKED for account {} (skipCheck={})",
                        static_cast<uint32>(equipmentSlot), displayId, accountId, skipUnlockCheck);
                    perSlot.Set(std::to_string(equipmentSlot), DCAddon::JsonValue("not_unlocked"));
                    continue;
                }

                ItemTemplate const* equippedProto = equippedItem->GetTemplate();
                TransmogAppearanceVariant const* appearance = skipCompatCheck
                    ? FindAnyVariantForSlot(displayId, equipmentSlot)
                    : FindBestVariantForSlot(displayId, equipmentSlot, equippedProto);
                if (!appearance)
                {
                    skippedNoVariant++;
                    LOG_INFO("module.dc", "[DCWardrobe] Batch slot {}: displayId {} NO_COMPATIBLE_VARIANT (indexHasKey={}, equippedClass={}, equippedSubClass={}, equippedInvType={}, skipCompat={})",
                        static_cast<uint32>(equipmentSlot), displayId, (idx.find(displayId) != idx.end()),
                        equippedProto ? equippedProto->Class : 0,
                        equippedProto ? equippedProto->SubClass : 0,
                        equippedProto ? equippedProto->InventoryType : 0,
                        skipCompatCheck);
                    perSlot.Set(std::to_string(equipmentSlot), DCAddon::JsonValue("no_compatible_variant"));
                    continue;
                }

                plan.push_back({ equipmentSlot, PlannedAction::Set, appearance->canonicalItemId, equippedItem->GetEntry() });
                perSlot.Set(std::to_string(equipmentSlot), DCAddon::JsonValue("applied"));
            }

            uint32 const refused = skippedNoItem + skippedNotUnlocked + skippedNoVariant + skippedBadSlot;

            // Atomic contract: all or nothing. Report why and change nothing.
            if (atomic && refused)
            {
                std::ostringstream oss;
                oss << "Transmog apply refused. ";
                if (skippedNoItem)      oss << "No item equipped: " << skippedNoItem << ". ";
                if (skippedNotUnlocked) oss << "Not unlocked: " << skippedNotUnlocked << ". ";
                if (skippedNoVariant)   oss << "Incompatible/unknown appearance: " << skippedNoVariant << ". ";
                if (skippedBadSlot)     oss << "Invalid slots: " << skippedBadSlot << ". ";
                oss << "No changes were made. (Requested " << requested << ")";

                LOG_INFO("module.dc", "[DCWardrobe] Batch apply REFUSED (atomic): player={}, {}",
                    player->GetName(), oss.str());

                DCAddon::JsonMessage err(MODULE, DCAddon::Opcode::Collection::SMSG_ERROR);
                err.Set("error", oss.str());
                err.Set("code", 1001);
                err.Set("atomic", true);
                err.Set("perSlot", perSlot);
                err.Send(player);

                SendTransmogState(player);
                return;
            }

            // ---------------------------------------------------------------
            // Phase 2 - commit. Every entry still in the plan has been resolved
            // against live inventory, ownership and slot compatibility.
            // ---------------------------------------------------------------
            uint32 applied = 0;

            if (!plan.empty())
            {
                auto trans = CharacterDatabase.BeginTransaction();
                for (auto const& planned : plan)
                {
                    switch (planned.action)
                    {
                        case PlannedAction::Clear:
                            trans->Append("DELETE FROM dc_character_transmog WHERE guid = {} AND slot = {}",
                                guid, static_cast<uint32>(planned.equipmentSlot));
                            break;
                        case PlannedAction::Hide:
                            trans->Append("REPLACE INTO dc_character_transmog (guid, slot, fake_entry, real_entry) VALUES ({}, {}, 0, {})",
                                guid, static_cast<uint32>(planned.equipmentSlot), planned.realEntry);
                            break;
                        case PlannedAction::Set:
                            trans->Append("REPLACE INTO dc_character_transmog (guid, slot, fake_entry, real_entry) VALUES ({}, {}, {}, {})",
                                guid, static_cast<uint32>(planned.equipmentSlot), planned.fakeEntry, planned.realEntry);
                            break;
                    }
                }
                // Sends the new state once the rows are written.
                SaveTransmog(player, trans);

                for (auto const& planned : plan)
                {
                    if (planned.action == PlannedAction::Clear)
                        WardrobeVisuals::ClearSlot(player, planned.equipmentSlot);
                    else
                        WardrobeVisuals::SetSlot(player, planned.equipmentSlot, planned.fakeEntry);

                    applied++;
                }

                bool const setAppearance = std::any_of(plan.begin(), plan.end(),
                    [](auto const& planned) { return planned.action == PlannedAction::Set; });
                if (setAppearance)
                    DarkChaos::CrossSystem::EventBus::instance()->PublishFeatureUsed(player,
                        DarkChaos::CrossSystem::FeatureKind::Transmog);
            }

            // ---------------------------------------------------------------
            // Phase 3 - verify. Read the visual cache back and confirm it holds
            // what the plan asked for. A mismatch means an observer would be
            // shown something the client does not think it applied, which is
            // worth an error line rather than silent drift.
            // ---------------------------------------------------------------
            uint32 mismatched = 0;
            for (auto const& planned : plan)
            {
                uint32 cached = 0;
                bool const present = WardrobeVisuals::Lookup(player->GetGUID(), planned.equipmentSlot, cached);
                bool const ok = planned.action == PlannedAction::Clear
                    ? !present
                    : (present && cached == planned.fakeEntry);

                if (!ok)
                {
                    mismatched++;
                    LOG_ERROR("module.dc", "[DCWardrobe] Batch apply VERIFY FAILED: player={}, slot={}, expected={}, cachePresent={}, cached={}",
                        player->GetName(), static_cast<uint32>(planned.equipmentSlot),
                        planned.action == PlannedAction::Clear ? "cleared" : std::to_string(planned.fakeEntry),
                        present, cached);
                }
            }

            // Provide actionable feedback when nothing (or not everything) applied.
            if (requested > 0 && applied == 0)
            {
                std::ostringstream oss;
                oss << "Transmog apply rejected. ";
                if (skippedNoItem)       oss << "No item equipped: " << skippedNoItem << ". ";
                if (skippedNotUnlocked)  oss << "Not unlocked: " << skippedNotUnlocked << ". ";
                if (skippedNoVariant)    oss << "Incompatible/unknown appearance: " << skippedNoVariant << ". ";
                if (skippedBadSlot)      oss << "Invalid slots: " << skippedBadSlot << ". ";
                oss << "(Requested " << requested << ")";

                LOG_INFO("module.dc", "[DCWardrobe] Batch apply REJECTED: player={}, {}", player->GetName(), oss.str());

                DCAddon::JsonMessage err(MODULE, DCAddon::Opcode::Collection::SMSG_ERROR);
                err.Set("error", oss.str());
                err.Set("code", 1001);
                err.Set("perSlot", perSlot);
                err.Send(player);
            }
            else if (requested > 0 && refused)
            {
                std::ostringstream oss;
                oss << "Transmog apply partial. Applied " << applied << "/" << requested << ". ";
                if (skippedNoItem)       oss << "No item equipped: " << skippedNoItem << ". ";
                if (skippedNotUnlocked)  oss << "Not unlocked: " << skippedNotUnlocked << ". ";
                if (skippedNoVariant)    oss << "Incompatible/unknown appearance: " << skippedNoVariant << ". ";
                if (skippedBadSlot)      oss << "Invalid slots: " << skippedBadSlot << ". ";

                LOG_INFO("module.dc", "[DCWardrobe] Batch apply PARTIAL: player={}, {}", player->GetName(), oss.str());

                DCAddon::JsonMessage err(MODULE, DCAddon::Opcode::Collection::SMSG_ERROR);
                err.Set("error", oss.str());
                err.Set("code", 1002);
                err.Set("perSlot", perSlot);
                err.Send(player);
            }
            else if (applied > 0)
            {
                LOG_INFO("module.dc", "[DCWardrobe] Batch apply SUCCESS: player={}, applied={}/{}, atomic={}, verifyMismatch={}",
                    player->GetName(), applied, requested, atomic, mismatched);
            }

            if (plan.empty())
                SendTransmogState(player);
            return;
        }

        // Backward/forward compatibility:
        // - Older server revisions used: { preview: { [visualSlot]: itemId, ... } }
        // - Current client sends: { entries: [ { slot: visualSlot, itemId: itemEntry }, ... ] }
        DCAddon::JsonValue preview;
        preview.SetObject();
        if (json.HasKey("preview"))
        {
            preview = json["preview"];
        }
        else if (json.HasKey("entries") && json["entries"].IsArray())
        {
            for (auto const& entry : json["entries"].AsArray())
            {
                if (!entry.IsObject() || !entry.HasKey("slot") || !entry.HasKey("itemId"))
                    continue;
                uint32 visualSlot = entry["slot"].AsUInt32();
                uint32 itemId = entry["itemId"].AsUInt32();
                preview.Set(std::to_string(visualSlot), itemId);
            }
        }
        else
        {
            return;
        }

        uint32 accountId = GetAccountId(player);
        uint32 guid = player->GetGUID().GetCounter();

        // Keys such as "1", "01" and "001" all name one slot; writing each equipment
        // slot once keeps the transaction to one statement per slot.
        std::vector<bool> handledSlots(EQUIPMENT_SLOT_END, false);

        auto trans = CharacterDatabase.BeginTransaction();
        for (auto const& kv : preview.AsObject())
        {
             Optional<uint32> const visualSlot = Acore::StringTo<uint32>(kv.first);
             if (!visualSlot) continue;
             uint8 equipmentSlot = VisualSlotToEquipmentSlot(*visualSlot);
             if (equipmentSlot >= EQUIPMENT_SLOT_END) continue;
             if (handledSlots[equipmentSlot]) continue;
             handledSlots[equipmentSlot] = true;

             Item* equippedItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, equipmentSlot);
             if (!equippedItem) continue;

             DCAddon::JsonValue const& slotValue = kv.second;
             if (slotValue.IsNull())
             {
                 trans->Append("DELETE FROM dc_character_transmog WHERE guid = {} AND slot = {}", guid, (uint32)equipmentSlot);
                 WardrobeVisuals::ClearSlot(player, equipmentSlot);
             }
             else if (slotValue.AsUInt32() == 0)
             {
                 trans->Append("REPLACE INTO dc_character_transmog (guid, slot, fake_entry, real_entry) VALUES ({}, {}, 0, {})", guid, (uint32)equipmentSlot, equippedItem->GetEntry());
                 WardrobeVisuals::SetSlot(player, equipmentSlot, 0);
             }
             else
             {
                 uint32 itemId = slotValue.AsUInt32();
                 ItemTemplate const* fakeProto = sObjectMgr->GetItemTemplate(itemId);
                 if (!fakeProto) continue;
                 uint32 displayId = fakeProto->DisplayInfoID;
                 bool skipUnlockCheck = sConfigMgr->GetOption<bool>(TRANSMOG_SKIP_UNLOCK_CHECK, false);
                 if (!skipUnlockCheck && !HasTransmogAppearanceUnlocked(accountId, displayId)) continue;
                 bool skipCompatCheck = sConfigMgr->GetOption<bool>(TRANSMOG_SKIP_COMPAT_CHECK, false);
                 if (!skipCompatCheck && !FindBestVariantForSlot(displayId, equipmentSlot, equippedItem->GetTemplate())) continue;

                 trans->Append("REPLACE INTO dc_character_transmog (guid, slot, fake_entry, real_entry) VALUES ({}, {}, {}, {})", guid, (uint32)equipmentSlot, itemId, equippedItem->GetEntry());
                 WardrobeVisuals::SetSlot(player, equipmentSlot, itemId);
             }
        }

        SaveTransmog(player, trans);
    }

    std::vector<uint32> GetCollectedAppearancesForSlot(Player* player, uint32 visualSlot, std::string const& searchFilter = "")
    {
        if (!player) return {};
        uint32 accountId = GetAccountId(player);
        std::vector<uint32> invTypes = GetInvTypesForVisualSlot(visualSlot);
        if (invTypes.empty()) return {};

        uint32 minQuality = sConfigMgr->GetOption<uint32>(TRANSMOG_MIN_QUALITY, 0);

        uint8 equipmentSlot = VisualSlotToEquipmentSlot(visualSlot);
        Item* equippedItem = (equipmentSlot < EQUIPMENT_SLOT_END) ? player->GetItemByPos(INVENTORY_SLOT_BAG_0, equipmentSlot) : nullptr;

        bool const skipCompatCheck = sConfigMgr->GetOption<bool>(TRANSMOG_SKIP_COMPAT_CHECK, false);
        bool hasSearch = !searchFilter.empty();
        bool searchIsDigitsOnly = hasSearch && IsDigitsOnly(searchFilter);
        uint32 searchNumeric = 0;
        if (searchIsDigitsOnly)
            searchNumeric = static_cast<uint32>(std::strtoul(searchFilter.c_str(), nullptr, 10));

        std::string searchLower;
        if (hasSearch && !searchIsDigitsOnly)
        {
            searchLower = searchFilter;
            std::transform(searchLower.begin(), searchLower.end(), searchLower.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        }

        auto const& appearances = GetTransmogAppearanceIndexCached();
        std::vector<uint32> matchingItemIds;
        matchingItemIds.reserve(128);

        // Critical optimization: iterate the player's unlocked displayIds instead of scanning the entire item_template-derived index.
        // Scanning the full index on each slot/search request can hitch the world thread even with few players.
        auto unlocked = GetAccountUnlockedTransmogAppearances(accountId);
        if (!unlocked)
            return matchingItemIds;

        for (uint32 displayId : *unlocked)
        {
            auto it = appearances.find(displayId);
            if (it == appearances.end())
                continue;

            for (auto const& def : it->second)
            {
                if (def.quality < minQuality)
                    continue;

                bool invTypeMatch = false;
                for (uint32 invType : invTypes)
                {
                    if (def.inventoryType == invType)
                    {
                        invTypeMatch = true;
                        break;
                    }
                }
                if (!invTypeMatch)
                    continue;

                if (!skipCompatCheck && equippedItem && !IsAppearanceCompatible(equipmentSlot, equippedItem->GetTemplate(), def))
                    continue;

                if (hasSearch)
                {
                    bool matchFound = false;

                    if (searchIsDigitsOnly)
                    {
                        // Numeric searches are common; avoid string allocations.
                        if (searchNumeric == displayId)
                            matchFound = true;
                        if (!matchFound)
                        {
                            for (uint32 itemId : def.itemIds)
                            {
                                if (itemId == searchNumeric)
                                {
                                    matchFound = true;
                                    break;
                                }
                            }
                        }
                    }
                    else
                    {
                        if (ContainsCaseInsensitive(def.name, searchLower))
                            matchFound = true;
                    }

                    if (!matchFound)
                        continue;
                }

                matchingItemIds.push_back(def.canonicalItemId);
            }
        }
        return matchingItemIds;
    }

    void SendTransmogSlotItemsResponse(Player* player, uint32 visualSlot, uint32 page, std::vector<uint32> const& matchingItemIds, std::string const& searchFilter)
    {
        uint32 pageSize = sConfigMgr->GetOption<uint32>(TRANSMOG_SLOT_ITEMS_PAGE_SIZE, 24);
        if (pageSize < 6) pageSize = 6;
        uint32 totalCount = static_cast<uint32>(matchingItemIds.size());
        uint32 startIdx = (page > 0) ? (page - 1) * pageSize : 0;
        bool hasMore = (startIdx + pageSize) < totalCount;

        DCAddon::JsonValue items;
        items.SetArray();
        for (uint32 i = startIdx; i < totalCount && i < startIdx + pageSize; ++i)
            items.Push(DCAddon::JsonValue(matchingItemIds[i]));

        DCAddon::JsonMessage response(MODULE, DCAddon::Opcode::Collection::SMSG_TRANSMOG_SLOT_ITEMS);
        response.Set("slot", visualSlot);
        response.Set("page", page);
        response.Set("hasMore", hasMore);

        response.Set("items", items);
        response.Set("total", totalCount);
        if (!searchFilter.empty()) response.Set("search", searchFilter);
        response.Send(player);
    }

    void HandleGetTransmogSlotItems(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player || !player->GetSession() || !DCAddon::IsJsonMessage(msg)) return;
        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        uint32 visualSlot = json["slot"].AsUInt32();
        uint32 page = json.HasKey("page") ? json["page"].AsUInt32() : 1;
        std::vector<uint32> matching = GetCollectedAppearancesForSlot(player, visualSlot, "");
        SendTransmogSlotItemsResponse(player, visualSlot, page, matching, "");
    }

    void HandleSearchTransmogItems(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player || !player->GetSession() || !DCAddon::IsJsonMessage(msg)) return;
        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        uint32 visualSlot = json["slot"].AsUInt32();
        std::string search = json.HasKey("search") ? json["search"].AsString() : "";
        uint32 page = json.HasKey("page") ? json["page"].AsUInt32() : 1;
        std::vector<uint32> matching = GetCollectedAppearancesForSlot(player, visualSlot, search);
        SendTransmogSlotItemsResponse(player, visualSlot, page, matching, search);
    }

    void HandleGetCollectedAppearances(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player) return;

        uint32 clientSyncVersion = 0;
        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        if (json.HasKey("syncVersion"))
            clientSyncVersion = json["syncVersion"].AsUInt32();

        uint32 accountId = GetAccountId(player);
        CachedCollectedAppearancesPayload payload =
            GetCollectedAppearancesPayload(accountId);

        if (clientSyncVersion == payload.syncVersion)
        {
            std::string upToDateJson;
            upToDateJson.reserve(64);
            upToDateJson += "{\"count\":";
            AppendUnsignedJsonNumber(upToDateJson, payload.count);
            upToDateJson += ",\"syncVersion\":";
            AppendUnsignedJsonNumber(upToDateJson, payload.syncVersion);
            upToDateJson += ",\"upToDate\":true}";

            DCAddon::JsonMessage upToDate(MODULE,
                DCAddon::Opcode::Collection::SMSG_COLLECTED_APPEARANCES);
            upToDate.SetPreEncodedJson(std::move(upToDateJson));
            upToDate.Send(player);
            return;
        }

        // NOTE: We intentionally do NOT include a secondary "items" array here.
        // Building canonical itemId lists forces loading the full transmog appearance index
        // (item_template scan), which can cause noticeable server hitching when the addon opens.
        DCAddon::JsonMessage response(MODULE, DCAddon::Opcode::Collection::SMSG_COLLECTED_APPEARANCES);
        response.SetPreEncodedJson(payload.payload
            ? *payload.payload
            : std::string("{\"count\":0,\"syncVersion\":0,\"appearances\":[]}"));
        response.Send(player);
    }

    // =======================================================================
    // Community Outfits Platform Handlers
    // =======================================================================

    namespace
    {
        std::string ExtractJsonPayload(DCAddon::JsonMessage const& message);
        void SendCommunityPayload(Player* player, uint8 logicalOpcode,
            std::string const& payload);
    }

    void HandleCommunityGetList(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player)
            return;

        uint32 offset = 0;
        uint32 limit = 50;
        std::string filter = "all";
        std::string sort = "popular";

        if (DCAddon::IsJsonMessage(msg))
        {
            DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
            if (json.HasKey("offset")) offset = json["offset"].AsUInt32();
            if (json.HasKey("limit")) limit = json["limit"].AsUInt32();
            if (json.HasKey("filter")) filter = json["filter"].AsString();
            if (json.HasKey("sort")) sort = json["sort"].AsString();
        }
        if (limit > 50) limit = 50;

        uint32 accountId = GetAccountId(player);
        LOG_INFO("module.dc", "[DCWardrobe] CMSG_COMMUNITY_GET_LIST from {} accountId={} offset={} limit={} filter={} sort={}",
            player->GetName(), accountId, offset, limit, filter, sort);

        // Table existence check removed (WorldTableExists checks World DB, but table is in Character DB)

        std::string orderBy = "o.upvotes DESC";
        if (sort == "trending") orderBy = "o.weekly_votes DESC";
        else if (sort == "most_viewed") orderBy = "o.views DESC";
        else if (sort == "newest") orderBy = "o.created_at DESC";
        else if (sort == "downloads") orderBy = "o.downloads DESC";

        // Tag filtering
        std::string tagFilterWrapper = "";
        std::string tagFilterCondition = "";

        // Basic tag filter: if filter starts with "tag:", extract tag.
        if (filter.find("tag:") == 0)
        {
            std::string tag = filter.substr(4);
            CharacterDatabase.EscapeString(tag);
            tagFilterCondition = " AND o.tags LIKE '%" + tag + "%' ";
            filter = "tag"; // Override filter mode to just use WHERE clause
        }

        std::string sql;
        if (filter == "favorites")
        {
            sql = Acore::StringFormat(
                "SELECT o.id, o.name, o.author_name, o.items_string, o.upvotes, o.downvotes, o.downloads, 1 as is_favorite, "
                "COALESCE(v.vote, 0) as my_vote, o.views, o.tags, o.author_account_id, o.author_guid, o.created_at "
                "FROM dc_collection_community_outfits o "
                "JOIN dc_collection_community_favorites f ON o.id = f.outfit_id "
                "LEFT JOIN dc_collection_community_votes v ON v.outfit_id = o.id AND v.account_id = {} "
                "WHERE f.account_id = {} {} "
                "ORDER BY {} LIMIT {}, {}",
                accountId, accountId, tagFilterCondition, orderBy, offset, limit);
        }
        else if (filter == "my_outfits")
        {
            sql = Acore::StringFormat(
                "SELECT o.id, o.name, o.author_name, o.items_string, o.upvotes, o.downvotes, o.downloads, "
                "CASE WHEN f.account_id IS NOT NULL THEN 1 ELSE 0 END as is_favorite, COALESCE(v.vote, 0) as my_vote, "
                "o.views, o.tags, o.author_account_id, o.author_guid, o.created_at "
                "FROM dc_collection_community_outfits o "
                "LEFT JOIN dc_collection_community_favorites f ON f.outfit_id = o.id AND f.account_id = {} "
                "LEFT JOIN dc_collection_community_votes v ON v.outfit_id = o.id AND v.account_id = {} "
                "WHERE o.author_account_id = {} {} "
                "ORDER BY o.created_at DESC LIMIT {}, {}",
                accountId, accountId, accountId, tagFilterCondition, offset, limit);
        }
        else
        {
            std::string whereClause = (filter == "tag" && !tagFilterCondition.empty()) ? "WHERE " + tagFilterCondition.substr(5) : "";
            sql = Acore::StringFormat(
                "SELECT o.id, o.name, o.author_name, o.items_string, o.upvotes, o.downvotes, o.downloads, "
                "CASE WHEN f.account_id IS NOT NULL THEN 1 ELSE 0 END as is_favorite, COALESCE(v.vote, 0) as my_vote, "
                "o.views, o.tags, o.author_account_id, o.author_guid, o.created_at "
                "FROM dc_collection_community_outfits o "
                "LEFT JOIN dc_collection_community_favorites f ON f.outfit_id = o.id AND f.account_id = {} "
                "LEFT JOIN dc_collection_community_votes v ON v.outfit_id = o.id AND v.account_id = {} "
                "{} "
                "ORDER BY {} LIMIT {}, {}",
                accountId, accountId, whereClause, orderBy, offset, limit);
        }

        // Async read: DCAddon::EnqueueQueryCallback's globally ticked
        // processor guarantees the callback runs, so no synchronous fallback
        // is needed to guarantee a response.
        ObjectGuid playerGuid = player->GetGUID();
        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql)
            .WithCallback([playerGuid, accountId, offset, limit](QueryResult result)
        {
            Player* player = ObjectAccessor::FindPlayer(playerGuid);
            if (!player || !player->GetSession())
                return;

            DCAddon::JsonValue outfits;
            outfits.SetArray();
            uint32 outfitCount = 0;
            if (result)
            {
                do
                {
                    Field* f = result->Fetch();
                    DCAddon::JsonValue obj;
                    obj.SetObject();
                    obj.Set("id", f[0].Get<uint32>());
                    // Rows published before name/tags were sanitized on receipt.
                    obj.Set("name", DCAddon::Utils::SanitizePlayerText(f[1].Get<std::string>()));
                    obj.Set("author", f[2].Get<std::string>());
                    // Rows published before the items were checked on receipt.
                    obj.Set("items", ParseOutfitItems(f[3].Get<std::string>(), false).value_or("{}"));
                    obj.Set("upvotes", f[4].Get<uint32>());
                    obj.Set("downvotes", f[5].Get<uint32>());
                    obj.Set("downloads", f[6].Get<uint32>());
                    obj.Set("is_favorite", f[7].Get<bool>());
                    obj.Set("my_vote", f[8].Get<int32>());
                    obj.Set("views", f[9].Get<uint32>());
                    obj.Set("tags", DCAddon::Utils::SanitizePlayerText(f[10].Get<std::string>()));
                    obj.Set("author_account_id", f[11].Get<uint32>());
                    obj.Set("author_guid", f[12].Get<uint32>());
                    obj.Set("created_at", f[13].Get<std::string>());
                    obj.Set("is_owner", f[11].Get<uint32>() == accountId);
                    outfits.Push(obj);
                    outfitCount++;
                } while (result->NextRow());
            }

            LOG_INFO("module.dc", "[DCWardrobe] Sending SMSG_COMMUNITY_LIST to {} (count={} offset={} limit={})",
                player->GetName(), outfitCount, offset, limit);

            DCAddon::JsonMessage response(MODULE, DCAddon::Opcode::Collection::SMSG_COMMUNITY_LIST);
            response.Set("outfits", outfits);
            SendCommunityPayload(player,
                DCAddon::Opcode::Collection::SMSG_COMMUNITY_LIST,
                ExtractJsonPayload(response));
        }));
    }

    void HandleCommunityPublish(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player || !player->GetSession())
            return;
        if (!DCAddon::IsJsonMessage(msg))
            return;

        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        // Name and tags are shown to every player browsing the community tab: no UI escape codes.
        std::string name = DCAddon::Utils::SanitizePlayerText(json["name"].AsString());
        std::string items = json["items"].IsString() ? json["items"].AsString() : json["items"].Encode();
        std::string tags = "";
        if (json.HasKey("tags")) tags = DCAddon::Utils::SanitizePlayerText(json["tags"].AsString());

        if (!FitsTextColumn(name, COMMUNITY_NAME_MAX_CHARS) || !FitsTextColumn(tags, COMMUNITY_TAGS_MAX_CHARS) ||
            items.size() > OUTFIT_ITEMS_MAX_BYTES)
        {
            DCAddon::JsonMessage res(MODULE, DCAddon::Opcode::Collection::SMSG_COMMUNITY_PUBLISH_RESULT);
            res.Set("success", false);
            res.Set("error", "Outfit name, tags or items are too long");
            SendCommunityPayload(player,
                DCAddon::Opcode::Collection::SMSG_COMMUNITY_PUBLISH_RESULT,
                ExtractJsonPayload(res));
            return;
        }

        std::optional<std::string> const parsedItems = ParseOutfitItems(items, false);
        if (!parsedItems)
        {
            DCAddon::JsonMessage res(MODULE, DCAddon::Opcode::Collection::SMSG_COMMUNITY_PUBLISH_RESULT);
            res.Set("success", false);
            res.Set("error", "Outfit items are not valid");
            SendCommunityPayload(player,
                DCAddon::Opcode::Collection::SMSG_COMMUNITY_PUBLISH_RESULT,
                ExtractJsonPayload(res));
            return;
        }

        items = *parsedItems;
        uint32 accountId = GetAccountId(player);

        CharacterDatabase.EscapeString(name);
        CharacterDatabase.EscapeString(items);
        CharacterDatabase.EscapeString(tags);

        std::string insertSql = Acore::StringFormat(
            "INSERT INTO dc_collection_community_outfits (name, author_name, author_account_id, author_guid, items_string, tags) "
            "VALUES ('{}', '{}', {}, {}, '{}', '{}')",
            name, player->GetName(), accountId, player->GetGUID().GetCounter(), items, tags);

        // Publish is an infrequent action. Use a synchronous execute to guarantee an immediate response,
        // even on cores where async callbacks may be delayed or dropped due to DB errors.
        CharacterDatabase.Execute(insertSql);

        DCAddon::JsonMessage res(MODULE, DCAddon::Opcode::Collection::SMSG_COMMUNITY_PUBLISH_RESULT);
        res.Set("success", true);
        SendCommunityPayload(player,
            DCAddon::Opcode::Collection::SMSG_COMMUNITY_PUBLISH_RESULT,
            ExtractJsonPayload(res));
    }

    void HandleCommunityRate(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player || !player->GetSession() || !DCAddon::IsJsonMessage(msg)) return;

        static std::unordered_map<uint32, uint32> s_rateLimitMap;
        static std::mutex s_rateLimitMutex;

        uint32 accountId = GetAccountId(player);
        uint32 now = getMSTime();

        {
            std::lock_guard<std::mutex> lock(s_rateLimitMutex);
            auto it = s_rateLimitMap.find(accountId);
            if (it != s_rateLimitMap.end())
            {
                // 1 second cooldown per account for rating to prevent spam
                if (now - it->second < 1000)
                    return;
                it->second = now;
            }
            else
            {
                s_rateLimitMap[accountId] = now;
            }
        }

        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        uint32 id = json["id"].AsUInt32();
        int32 value = 1;
        if (json.HasKey("value"))
            value = json["value"].AsInt32();
        value = (value >= 0) ? 1 : -1;

        // Allow only one vote per player/outfit to prevent vote spamming.

        std::string checkSql = Acore::StringFormat(
            "SELECT vote FROM dc_collection_community_votes WHERE account_id = {} AND outfit_id = {} LIMIT 1",
            accountId, id);

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(checkSql)
            .WithCallback([accountId, id, value](QueryResult existing)
        {
            // A vote already exists for this account/outfit: return silently.
            if (existing)
                return;

            CharacterDatabase.Execute(Acore::StringFormat(
                "INSERT INTO dc_collection_community_votes (account_id, outfit_id, vote) VALUES ({}, {}, {})",
                accountId, id, value));

            if (value > 0)
            {
                CharacterDatabase.Execute(Acore::StringFormat(
                    "UPDATE dc_collection_community_outfits "
                    "SET upvotes = upvotes + 1, weekly_votes = weekly_votes + 1 "
                    "WHERE id = {}",
                    id));
            }
            else
            {
                CharacterDatabase.Execute(Acore::StringFormat(
                    "UPDATE dc_collection_community_outfits "
                    "SET downvotes = downvotes + 1, "
                    "weekly_votes = CASE WHEN weekly_votes > 0 THEN weekly_votes - 1 ELSE 0 END "
                    "WHERE id = {}",
                    id));
            }
        }));
    }

    void HandleCommunityFavorite(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player || !player->GetSession() || !DCAddon::IsJsonMessage(msg)) return;
        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        uint32 id = json["id"].AsUInt32();
        bool add = json["add"].AsBool();
        uint32 accountId = GetAccountId(player);

        std::string sql;
        if (add)
            sql = Acore::StringFormat("INSERT IGNORE INTO dc_collection_community_favorites (account_id, outfit_id) VALUES ({}, {})", accountId, id);
        else
            sql = Acore::StringFormat("DELETE FROM dc_collection_community_favorites WHERE account_id = {} AND outfit_id = {}", accountId, id);

        ObjectGuid playerGuid = player->GetGUID();
        // Resolve by GUID: map 0 (Eastern Kingdoms) is a valid map, and the player may
        // have changed map before the query finished. Callbacks run on the world thread.
        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql).WithCallback([playerGuid, id, add](QueryResult)
        {
            if (Player* player = ObjectAccessor::FindPlayer(playerGuid))
            {
                DCAddon::JsonMessage res(MODULE, DCAddon::Opcode::Collection::SMSG_COMMUNITY_FAVORITE_RESULT);
                res.Set("id", id);
                res.Set("add", add);
                res.Set("is_favorite", add);
                SendCommunityPayload(player,
                    DCAddon::Opcode::Collection::SMSG_COMMUNITY_FAVORITE_RESULT,
                    ExtractJsonPayload(res));
            }
        }));
    }

    void HandleCommunityView(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player || !DCAddon::IsJsonMessage(msg)) return;
        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        uint32 id = json["id"].AsUInt32();

        // Count at most one view per account/outfit per minute so clients
        // cannot spam the counter.
        static std::unordered_map<uint64, uint32> s_viewThrottleMap;
        uint64 throttleKey = (static_cast<uint64>(GetAccountId(player)) << 32) | id;
        uint32 now = getMSTime();

        // Entries older than the throttle window are useless - sweep them
        // occasionally so the map stays bounded instead of holding one
        // permanent entry per (account, outfit) ever viewed.
        if (s_viewThrottleMap.size() > 512)
        {
            for (auto sweepIt = s_viewThrottleMap.begin(); sweepIt != s_viewThrottleMap.end();)
            {
                if (getMSTimeDiff(sweepIt->second, now) >= 60000)
                    sweepIt = s_viewThrottleMap.erase(sweepIt);
                else
                    ++sweepIt;
            }
        }

        auto [it, inserted] = s_viewThrottleMap.try_emplace(throttleKey, now);
        if (!inserted)
        {
            if (getMSTimeDiff(it->second, now) < 60000)
                return;
            it->second = now;
        }

        CharacterDatabase.Execute(Acore::StringFormat(
            "UPDATE dc_collection_community_outfits SET views = views + 1 WHERE id = {}",
            id));
    }

    void HandleCommunityUpdate(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player || !player->GetSession())
            return;
        if (!DCAddon::IsJsonMessage(msg))
            return;

        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        uint32 id = json["id"].AsUInt32();
        // Same rule as HandleCommunityPublish: name and tags reach every viewer.
        std::string name = DCAddon::Utils::SanitizePlayerText(json["name"].AsString());
        std::string items = json["items"].IsString() ? json["items"].AsString() : json["items"].Encode();
        std::string tags = "";
        if (json.HasKey("tags")) tags = DCAddon::Utils::SanitizePlayerText(json["tags"].AsString());

        if (!FitsTextColumn(name, COMMUNITY_NAME_MAX_CHARS) || !FitsTextColumn(tags, COMMUNITY_TAGS_MAX_CHARS) ||
            items.size() > OUTFIT_ITEMS_MAX_BYTES)
        {
            DCAddon::JsonMessage res(MODULE, DCAddon::Opcode::Collection::SMSG_COMMUNITY_UPDATE_RESULT);
            res.Set("success", false);
            res.Set("error", "Outfit name, tags or items are too long");
            SendCommunityPayload(player,
                DCAddon::Opcode::Collection::SMSG_COMMUNITY_UPDATE_RESULT,
                ExtractJsonPayload(res));
            return;
        }

        std::optional<std::string> const parsedItems = ParseOutfitItems(items, false);
        if (!parsedItems)
        {
            DCAddon::JsonMessage res(MODULE, DCAddon::Opcode::Collection::SMSG_COMMUNITY_UPDATE_RESULT);
            res.Set("success", false);
            res.Set("error", "Outfit items are not valid");
            SendCommunityPayload(player,
                DCAddon::Opcode::Collection::SMSG_COMMUNITY_UPDATE_RESULT,
                ExtractJsonPayload(res));
            return;
        }

        items = *parsedItems;
        uint32 playerGuidLow = player->GetGUID().GetCounter();
        uint32 accountId = GetAccountId(player);

        // Build the UPDATE up-front from the request payload so the async
        // callback only needs to capture value types.
        CharacterDatabase.EscapeString(name);
        CharacterDatabase.EscapeString(items);
        CharacterDatabase.EscapeString(tags);

        std::string updateSql = Acore::StringFormat(
            "UPDATE dc_collection_community_outfits SET name = '{}', items_string = '{}', tags = '{}' WHERE id = {}",
            name, items, tags, id);

        // Verify ownership before updating
        std::string checkSql = Acore::StringFormat(
            "SELECT author_account_id, author_guid FROM dc_collection_community_outfits WHERE id = {}",
            id);

        ObjectGuid playerGuid = player->GetGUID();
        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(checkSql)
            .WithCallback([playerGuid, playerGuidLow, accountId, id, updateSql](QueryResult checkResult)
        {
            Player* player = ObjectAccessor::FindPlayer(playerGuid);
            if (!player || !player->GetSession())
                return;

            DCAddon::JsonMessage res(MODULE, DCAddon::Opcode::Collection::SMSG_COMMUNITY_UPDATE_RESULT);

            if (!checkResult)
            {
                res.Set("success", false);
                res.Set("error", "Outfit not found");
                SendCommunityPayload(player,
                    DCAddon::Opcode::Collection::SMSG_COMMUNITY_UPDATE_RESULT,
                    ExtractJsonPayload(res));
                return;
            }

            Field* ownerFields = checkResult->Fetch();
            uint32 authorAccountId = ownerFields[0].Get<uint32>();
            uint32 authorGuid = ownerFields[1].Get<uint32>();
            bool isOwner = (authorAccountId != 0) ? (authorAccountId == accountId) : (authorGuid == playerGuidLow);
            if (!isOwner)
            {
                res.Set("success", false);
                res.Set("error", "You are not the owner of this outfit");
                SendCommunityPayload(player,
                    DCAddon::Opcode::Collection::SMSG_COMMUNITY_UPDATE_RESULT,
                    ExtractJsonPayload(res));
                return;
            }

            CharacterDatabase.Execute(updateSql);

            res.Set("success", true);
            res.Set("id", id);
            SendCommunityPayload(player,
                DCAddon::Opcode::Collection::SMSG_COMMUNITY_UPDATE_RESULT,
                ExtractJsonPayload(res));

            LOG_INFO("module.dc", "[DCWardrobe] Player {} updated community outfit id={}",
                player->GetName(), id);
        }));
    }

    void HandleCommunityDelete(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player || !player->GetSession())
            return;
        if (!DCAddon::IsJsonMessage(msg))
            return;

        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        uint32 id = json["id"].AsUInt32();

        uint32 playerGuidLow = player->GetGUID().GetCounter();
        uint32 accountId = GetAccountId(player);

        // Verify ownership before deleting
        std::string checkSql = Acore::StringFormat(
            "SELECT author_account_id, author_guid FROM dc_collection_community_outfits WHERE id = {}",
            id);

        ObjectGuid playerGuid = player->GetGUID();
        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(checkSql)
            .WithCallback([playerGuid, playerGuidLow, accountId, id](QueryResult checkResult)
        {
            Player* player = ObjectAccessor::FindPlayer(playerGuid);
            if (!player || !player->GetSession())
                return;

            DCAddon::JsonMessage res(MODULE, DCAddon::Opcode::Collection::SMSG_COMMUNITY_DELETE_RESULT);

            if (!checkResult)
            {
                res.Set("success", false);
                res.Set("error", "Outfit not found");
                SendCommunityPayload(player,
                    DCAddon::Opcode::Collection::SMSG_COMMUNITY_DELETE_RESULT,
                    ExtractJsonPayload(res));
                return;
            }

            Field* ownerFields = checkResult->Fetch();
            uint32 authorAccountId = ownerFields[0].Get<uint32>();
            uint32 authorGuid = ownerFields[1].Get<uint32>();
            bool isOwner = (authorAccountId != 0) ? (authorAccountId == accountId) : (authorGuid == playerGuidLow);
            if (!isOwner)
            {
                res.Set("success", false);
                res.Set("error", "You are not the owner of this outfit");
                SendCommunityPayload(player,
                    DCAddon::Opcode::Collection::SMSG_COMMUNITY_DELETE_RESULT,
                    ExtractJsonPayload(res));
                return;
            }

            // Delete the outfit
            std::string deleteSql = Acore::StringFormat(
                "DELETE FROM dc_collection_community_outfits WHERE id = {}",
                id);
            CharacterDatabase.Execute(deleteSql);

            // Also delete any favorites referencing this outfit
            std::string deleteFavsSql = Acore::StringFormat(
                "DELETE FROM dc_collection_community_favorites WHERE outfit_id = {}",
                id);
            CharacterDatabase.Execute(deleteFavsSql);

            res.Set("success", true);
            res.Set("id", id);
            SendCommunityPayload(player,
                DCAddon::Opcode::Collection::SMSG_COMMUNITY_DELETE_RESULT,
                ExtractJsonPayload(res));

            LOG_INFO("module.dc", "[DCWardrobe] Player {} deleted community outfit id={}",
                player->GetName(), id);
        }));
    }

    // Inspection Handler
    void HandleInspectTransmog(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player || !DCAddon::IsJsonMessage(msg)) return;
        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);

        if (!json.HasKey("target"))
            return;

        std::string targetStr = json["target"].IsString() ? json["target"].AsString() : std::to_string(static_cast<uint64>(json["target"].AsNumber()));

        // The addon sends UnitGUID(), a "0x" hex string; decimal is accepted too
        int base = 10;
        if (targetStr.size() > 2 && targetStr[0] == '0' && (targetStr[1] == 'x' || targetStr[1] == 'X'))
        {
            targetStr.erase(0, 2);
            base = 16;
        }
        bool const validDigits = !targetStr.empty() && targetStr.size() <= 16 &&
            std::all_of(targetStr.begin(), targetStr.end(), [base](unsigned char c)
            {
                return base == 16 ? std::isxdigit(c) != 0 : (c >= '0' && c <= '9');
            });
        if (!validDigits)
        {
            LOG_DEBUG("module.dc", "[DCWardrobe] InspectTransmog rejected invalid target format from player={}", player->GetName());
            return;
        }

        uint64 targetGuid = 0;
        try
        {
            targetGuid = std::stoull(targetStr, nullptr, base);
        }
        catch (...)
        {
            LOG_DEBUG("module.dc", "[DCWardrobe] InspectTransmog failed to parse target GUID from player={}", player->GetName());
            return;
        }

        // Only a character the core would let this player inspect
        // (WorldSession::HandleInspectOpcode): on the same map, visible to this
        // client, within inspect range and not attackable. Any GUID used to read
        // the transmog of any character, online or not, wherever they were.
        Player* target = ObjectAccessor::GetPlayer(*player, ObjectGuid(targetGuid));
        if (!target || !player->HaveAtClient(target) ||
            !player->IsWithinDistInMap(target, INSPECT_DISTANCE, false) || player->IsValidAttackTarget(target))
        {
            LOG_DEBUG("module.dc", "[DCWardrobe] InspectTransmog refused: target {} is not inspectable by player={}",
                targetGuid, player->GetName());
            return;
        }

        // Query DB for transmog entries (async, response is built in the callback)
        std::string sql = Acore::StringFormat(
            "SELECT slot, fake_entry FROM dc_character_transmog WHERE guid = {}",
            target->GetGUID().GetCounter());

        ObjectGuid playerGuid = player->GetGUID();
        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql)
            .WithCallback([playerGuid, targetGuid](QueryResult result)
        {
            Player* player = ObjectAccessor::FindPlayer(playerGuid);
            if (!player || !player->GetSession())
                return;

            DCAddon::JsonValue slots;
            slots.SetObject();

            Player* target = ObjectAccessor::FindPlayer(ObjectGuid(targetGuid));
            if (result && target)
            {
                do
                {
                    Field* f = result->Fetch();
                    // A look saved for a slot that is empty now is not on display.
                    if (!target->GetItemByPos(INVENTORY_SLOT_BAG_0, static_cast<uint8>(f[0].Get<uint32>())))
                        continue;

                    // Format: "slot": itemId
                    slots.Set(std::to_string(f[0].Get<uint32>()), f[1].Get<uint32>());
                } while (result->NextRow());
            }

            DCAddon::JsonMessage res(MODULE, DCAddon::Opcode::Collection::SMSG_INSPECT_TRANSMOG);
            res.Set("slots", slots);
            res.Set("target", std::to_string(targetGuid)); // Use string to preserve large GUID precision
            res.Send(player);
        }));
    }

     // Get correct Item IDs for Item Sets
    // This assumes ItemSet.dbc is loaded on server
    void SendItemSetsPage(Player* player, uint32 offset, uint32 limit,
        uint32 clientSyncVersion, bool wantPacked, bool useNativeResponse)
    {
        if (!player || !player->GetSession())
            return;

        // Clamp paging parameters.
        if (limit < 10)
            limit = 10;
        if (limit > 200)
            limit = 200;

        struct ItemSetPayload
        {
            std::vector<std::string> setJson;    // individual {"id":..,"name":..,"items":[..]} entries
            std::vector<std::string> setPacked;  // individual id;urlenc(name);csv(items)
            uint32 syncVersion = 0;
            uint32 transmogSyncVersion = 0;
            bool virtualSetsEnabled = true;
        };

        // Cache the set fragments by locale (names are locale-dependent).
        static std::map<uint8, ItemSetPayload> s_itemSetsByLocale;
        bool virtualSetsEnabled = sConfigMgr->GetOption<bool>(TRANSMOG_VIRTUAL_SETS_ENABLED, true);
        uint32 transmogSyncVersion = virtualSetsEnabled ? GetTransmogDefinitionsSyncVersionCached() : 0;

        uint8 locale = static_cast<uint8>(player->GetSession()->GetSessionDbcLocale());
        auto it = s_itemSetsByLocale.find(locale);
        if (it == s_itemSetsByLocale.end()
            || it->second.virtualSetsEnabled != virtualSetsEnabled
            || it->second.transmogSyncVersion != transmogSyncVersion)
        {
            ItemSetPayload payload;
            payload.setJson.reserve(600);
            payload.setPacked.reserve(600);
            payload.virtualSetsEnabled = virtualSetsEnabled;
            payload.transmogSyncVersion = transmogSyncVersion;

            // Packed-name escaping (percent-encoding for a few separators/controls).
            auto packEscape = [](std::string const& s)
            {
                std::string out;
                out.reserve(s.size());
                auto hex = [](uint8 v) -> char { return v < 10 ? char('0' + v) : char('A' + (v - 10)); };
                for (unsigned char uc : s)
                {
                    char c = static_cast<char>(uc);
                    bool need = (c == '%' || c == '\n' || c == '\r' || c == ';' || c == ',' || c == '|' || c == '"' || c == '\\');
                    if (!need)
                    {
                        out += c;
                        continue;
                    }
                    out += '%';
                    out += hex((uc >> 4) & 0xF);
                    out += hex(uc & 0xF);
                }
                return out;
            };

            Acore::Crypto::MD5 md5;

            uint32 const rows = sItemSetStore.GetNumRows();
            for (uint32 i = 0; i < rows; ++i)
            {
                ItemSetEntry const* set = sItemSetStore.LookupEntry(i);
                if (!set)
                    continue;

                std::string name = set->name[locale];
                if (name.empty())
                    name = set->name[0];

                // Minimal JSON escaping.
                std::string escaped;
                escaped.reserve(name.size());
                for (char c : name)
                {
                    if (c == '\\') escaped += "\\\\";
                    else if (c == '"') escaped += "\\\"";
                    else escaped += c;
                }

                std::ostringstream entry;
                entry << "{\"id\":" << i << ",\"name\":\"" << escaped << "\",\"items\":[";

                bool firstItem = true;
                std::ostringstream itemsCsv;
                for (uint8 j = 0; j < 10; ++j)
                {
                    if (set->itemId[j] > 0)
                    {
                        if (!firstItem)
                        {
                            entry << ',';
                            itemsCsv << ',';
                        }
                        entry << set->itemId[j];
                        itemsCsv << set->itemId[j];
                        firstItem = false;
                    }
                }
                entry << "]}";

                std::string s = entry.str();
                md5.UpdateData(s);
                md5.UpdateData("\n");
                payload.setJson.emplace_back(std::move(s));

                // Packed line: id;urlenc(name);csv(items)
                std::ostringstream packed;
                packed << i << ';' << packEscape(name) << ';' << itemsCsv.str();
                payload.setPacked.emplace_back(packed.str());
            }

            // Virtual Sets Generation
            // Group appearances by base name (removing the last word, e.g. "Netherwind Crown" -> "Netherwind")
            if (virtualSetsEnabled)
            {
                uint32 vSetId = sItemSetStore.GetNumRows() + 10000;
                auto const& idx = GetTransmogAppearanceIndexCached();
                std::map<std::string, std::set<uint32>> virtualSets;

                for (auto const& pair : idx)
                {
                    for (auto const& v : pair.second)
                    {
                        if (v.name.empty()) continue;

                        // Find last space
                        size_t lastSpace = v.name.find_last_of(' ');
                        if (lastSpace == std::string::npos) continue;

                        std::string baseName = v.name.substr(0, lastSpace);
                        if (baseName.empty() || baseName.length() < 4) continue;
                        if (baseName.find("Gladiator") != std::string::npos) continue; // Skip huge PvP buckets

                        virtualSets[baseName].insert(v.canonicalItemId);
                    }
                }

                for (auto const& pair : virtualSets)
                {
                    std::string const& vName = pair.first;
                    std::set<uint32> const& entries = pair.second;

                    // Only create a set if there are enough pieces (e.g. 5-15 items) to avoid junk sets
                    if (entries.size() >= 5 && entries.size() <= 20)
                    {
                        std::string finalName = vName + " (Virtual)";
                        std::string escaped;
                        escaped.reserve(finalName.size());
                        for (char c : finalName)
                        {
                            if (c == '\\') escaped += "\\\\";
                            else if (c == '"') escaped += "\\\"";
                            else escaped += c;
                        }

                        std::ostringstream entry;
                        entry << "{\"id\":" << vSetId << ",\"name\":\"" << escaped << "\",\"items\":[";
                        bool firstItem = true;
                        std::ostringstream itemsCsv;
                        for (uint32 e : entries)
                        {
                            if (!firstItem) { entry << ','; itemsCsv << ','; }
                            entry << e; itemsCsv << e;
                            firstItem = false;
                        }
                        entry << "]}";

                        std::string s = entry.str();
                        md5.UpdateData(s);
                        md5.UpdateData("\n");
                        payload.setJson.emplace_back(std::move(s));

                        std::ostringstream packed;
                        packed << vSetId << ';' << packEscape(finalName) << ';' << itemsCsv.str();
                        payload.setPacked.emplace_back(packed.str());

                        vSetId++;
                    }
                }
            }

            md5.Finalize();
            auto const& d = md5.GetDigest();
            payload.syncVersion = uint32(d[0]) | (uint32(d[1]) << 8) | (uint32(d[2]) << 16) | (uint32(d[3]) << 24);

            if (it == s_itemSetsByLocale.end())
                it = s_itemSetsByLocale.emplace(locale, std::move(payload)).first;
            else
                it->second = std::move(payload);
        }

        ItemSetPayload const& payload = it->second;
        uint32 total = static_cast<uint32>(payload.setJson.size());
        if (offset >= total)
            offset = total;

        // If the client already has this exact locale's item set payload, avoid re-sending.
        if (offset == 0 && clientSyncVersion != 0 && clientSyncVersion == payload.syncVersion)
        {
            std::ostringstream ss;
            if (wantPacked)
            {
                ss << "{\"packed\":1,\"data\":\"\",\"offset\":0,\"limit\":" << limit << ",\"total\":" << total
                   << ",\"hasMore\":0,\"upToDate\":1,\"syncVersion\":" << payload.syncVersion << "}";
            }
            else
            {
                ss << "{\"sets\":[],\"offset\":0,\"limit\":" << limit << ",\"total\":" << total
                   << ",\"hasMore\":0,\"upToDate\":1,\"syncVersion\":" << payload.syncVersion << "}";
            }

            SendItemSetsPayload(player, ss.str(), useNativeResponse);
            return;
        }

        uint32 end = std::min<uint32>(offset + limit, total);
        bool hasMore = end < total;

        std::ostringstream ss;
        if (wantPacked)
        {
            ss << "{\"packed\":1,\"data\":\"";
            // Join packed lines with '\n' (note: we never embed raw newlines; names are percent-encoded).
            for (uint32 i = offset; i < end; ++i)
            {
                if (i != offset)
                    ss << "\\n";
                ss << payload.setPacked[i];
            }
            ss << "\",\"offset\":" << offset << ",\"limit\":" << limit << ",\"total\":" << total
               << ",\"hasMore\":" << (hasMore ? 1 : 0) << ",\"syncVersion\":" << payload.syncVersion << "}";
        }
        else
        {
            ss << "{\"sets\":[";
            bool first = true;
            for (uint32 i = offset; i < end; ++i)
            {
                if (!first)
                    ss << ',';
                first = false;
                ss << payload.setJson[i];
            }
            ss << "],\"offset\":" << offset << ",\"limit\":" << limit << ",\"total\":" << total
               << ",\"hasMore\":" << (hasMore ? 1 : 0) << ",\"syncVersion\":" << payload.syncVersion << "}";
        }

        SendItemSetsPayload(player, ss.str(), useNativeResponse);
    }

    void HandleGetItemSets(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player || !player->GetSession())
            return;

        uint32 offset = 0;
        uint32 limit = 50;
        uint32 clientSyncVersion = 0;
        bool wantPacked = false;
        if (DCAddon::IsJsonMessage(msg))
        {
            DCAddon::JsonValue json = DCAddon::GetJsonData(msg);

            if (json.HasKey("offset") && json["offset"].IsNumber())
                offset = json["offset"].AsUInt32();
            if (json.HasKey("limit") && json["limit"].IsNumber())
                limit = json["limit"].AsUInt32();

            if (json.HasKey("syncVersion") && json["syncVersion"].IsNumber())
                clientSyncVersion = json["syncVersion"].AsUInt32();
            else if (json.HasKey("version") && json["version"].IsNumber())
                clientSyncVersion = json["version"].AsUInt32();

            if (json.HasKey("packed"))
            {
                if (json["packed"].IsBool())
                    wantPacked = json["packed"].AsBool();
                else if (json["packed"].IsNumber())
                    wantPacked = (json["packed"].AsUInt32() != 0);
                else if (json["packed"].IsString())
                    wantPacked = (json["packed"].AsString() == "1" ||
                        json["packed"].AsString() == "true");
            }
        }

        SendItemSetsPage(player, offset, limit, clientSyncVersion,
            wantPacked, false);
    }

    static void HandleNativeItemSetsRequest(Player* player, uint32 offset,
        uint32 limit, uint32 clientSyncVersion, bool wantPacked)
    {
        SendItemSetsPage(player, offset, limit, clientSyncVersion,
            wantPacked, true);
    }

    // =======================================================================
    // Outfit Saving Handlers
    // =======================================================================

    void HandleGetSavedOutfits(Player* player, DCAddon::ParsedMessage const& msg); // Forward declaration

    // outfit_id is a TINYINT, so the ids of deleted outfits are used again.
    struct OutfitIds
    {
        static constexpr uint32 MAX_ID = 255;

        uint32 count = 0;
        uint32 freeId = 1;
    };

    static std::string BuildOutfitIdsQuery(uint32 accountId)
    {
        return Acore::StringFormat(
            "SELECT outfit_id FROM dc_account_outfits WHERE account_id = {} ORDER BY outfit_id", accountId);
    }

    static OutfitIds ReadOutfitIds(QueryResult const& result)
    {
        OutfitIds ids;
        if (!result)
            return ids;

        do
        {
            ++ids.count;
            if (result->Fetch()[0].Get<uint32>() == ids.freeId)
                ++ids.freeId;
        } while (result->NextRow());

        return ids;
    }

    // Tells the player and returns true when the account cannot hold another outfit.
    static bool RefuseAtOutfitLimit(Player* player, OutfitIds const& ids)
    {
        uint32 const maxOutfits = std::min(
            sConfigMgr->GetOption<uint32>("DCCollection.Outfits.MaxPerAccount", 50), OutfitIds::MAX_ID);
        if (ids.count < maxOutfits && ids.freeId <= OutfitIds::MAX_ID)
            return false;

        DCAddon::JsonMessage res(DCAddon::Module::COLLECTION, DCAddon::Opcode::Collection::SMSG_ERROR);
        res.Set("error", "Outfit limit reached (" + std::to_string(maxOutfits) + ")");
        res.Send(player);
        return true;
    }

    void HandleSaveOutfit(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player || !DCAddon::IsJsonMessage(msg))
        {
            LOG_INFO("module.dc", "[DCWardrobe] HandleSaveOutfit: invalid player or non-JSON message");
            return;
        }

        // Check if outfits enabled
        if (!sConfigMgr->GetOption<bool>("DCCollection.Outfits.Enable", true))
        {
            LOG_INFO("module.dc", "[DCWardrobe] HandleSaveOutfit: outfits disabled by config");
            return;
        }

        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);

        uint32 clientId = json["id"].AsUInt32();
        std::string name = json["name"].AsString();
        std::string icon = json["icon"].AsString();
        std::string items = json["items"].IsString() ? json["items"].AsString() : json["items"].Encode();

        if (!FitsTextColumn(name, OUTFIT_NAME_MAX_CHARS) || !FitsTextColumn(icon, OUTFIT_ICON_MAX_CHARS) ||
            items.size() > OUTFIT_ITEMS_MAX_BYTES)
        {
            DCAddon::JsonMessage res(DCAddon::Module::COLLECTION, DCAddon::Opcode::Collection::SMSG_ERROR);
            res.Set("error", "Outfit name, icon or items are too long");
            res.Send(player);
            return;
        }

        std::optional<std::string> const parsedItems = ParseOutfitItems(items, true);
        if (!parsedItems)
        {
            DCAddon::JsonMessage res(DCAddon::Module::COLLECTION, DCAddon::Opcode::Collection::SMSG_ERROR);
            res.Set("error", "Outfit items are not valid");
            res.Send(player);
            return;
        }

        items = *parsedItems;
        uint32 accountId = player->GetSession()->GetAccountId();

        LOG_INFO("module.dc", "[DCWardrobe] HandleSaveOutfit: player={}, accountId={}, clientId={}, name='{}', itemsLen={}",
            player->GetName(), accountId, clientId, name, items.length());

        // Sanitize Icon Path
        std::replace(icon.begin(), icon.end(), '\\', '/');

        // Escape strings for SQL
        CharacterDatabase.EscapeString(name);
        CharacterDatabase.EscapeString(icon);
        CharacterDatabase.EscapeString(items);

        // If clientId is 0, generate new ID. Otherwise update existing.
        if (clientId == 0)
        {
            // One async round-trip fetches both the outfit count (limit check)
            // and the next free outfit id.
            ObjectGuid playerGuid = player->GetGUID();
            DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(BuildOutfitIdsQuery(accountId))
                .WithCallback([playerGuid, accountId, name, icon, items, msg](QueryResult idsResult)
            {
                Player* player = ObjectAccessor::FindPlayer(playerGuid);
                if (!player || !player->GetSession())
                    return;

                OutfitIds const ids = ReadOutfitIds(idsResult);
                if (RefuseAtOutfitLimit(player, ids))
                {
                    LOG_INFO("module.dc", "[DCWardrobe] SaveOutfit: limit reached for account {} ({} outfits)",
                        accountId, ids.count);
                    return;
                }

                uint32 const newId = ids.freeId;
                LOG_INFO("module.dc", "[DCWardrobe] SaveOutfit: inserting new outfit id={} for account {}", newId, accountId);

                std::string insertSql = "INSERT INTO dc_account_outfits (account_id, outfit_id, name, icon, items) VALUES (" +
                    std::to_string(accountId) + ", " + std::to_string(newId) + ", '" + name + "', '" + icon + "', '" + items + "')";

                WriteThenReply(player, insertSql, [msg](Player* target) { HandleGetSavedOutfits(target, msg); });
            }));
        }
        else
        {
            // Update existing outfit
            LOG_INFO("module.dc", "[DCWardrobe] SaveOutfit: updating outfit id={} for account {}", clientId, accountId);

            std::string updateSql = "UPDATE dc_account_outfits SET name='" + name + "', icon='" + icon + "', items='" + items +
                "' WHERE account_id=" + std::to_string(accountId) + " AND outfit_id=" + std::to_string(clientId);

            WriteThenReply(player, updateSql, [msg](Player* target) { HandleGetSavedOutfits(target, msg); });
        }
    }

    void HandleDeleteOutfit(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player || !DCAddon::IsJsonMessage(msg)) return;

        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        uint32 outfitId = json["id"].AsUInt32();
        uint32 accountId = player->GetSession()->GetAccountId();

        std::string sql = "DELETE FROM dc_account_outfits WHERE account_id = " + std::to_string(accountId) + " AND outfit_id = " + std::to_string(outfitId);
        // Resolve by GUID: map 0 (Eastern Kingdoms) is a valid map, and the player may
        // have changed map before the DELETE finished. The client re-pages from this reply.
        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql).WithCallback([playerGuid = player->GetGUID(), msg](QueryResult) {
            if (Player* p = ObjectAccessor::FindPlayer(playerGuid))
                HandleGetSavedOutfits(p, msg);
        }));
    }

    namespace
    {
        std::string ExtractJsonPayload(DCAddon::JsonMessage const& message)
        {
            std::string built = message.Build();
            std::string marker;
            marker.push_back(DCAddon::DELIMITER);
            marker += DCAddon::JSON_MARKER;
            marker.push_back(DCAddon::DELIMITER);

            std::size_t const markerPos = built.find(marker);
            if (markerPos == std::string::npos)
                return "{}";

            return built.substr(markerPos + marker.size());
        }

        void SendCollectionWave1Payload(Player* player, uint8 logicalOpcode,
            std::string const& payload)
        {
            if (!player || payload.empty())
                return;

            DCAddon::TransportPolicyRequest request;
            request.featureName = "collection-wave1";
            request.nativeCapability =
                DCAddon::ProtocolVersion::Capability::COLLECTION_WAVE1_NATIVE;

            if (DCAddon::ResolveTransportPolicy(player, request).UsesNative())
            {
                if (!player->GetSession())
                    return;

                WorldPacket data(::SMSG_COLLECTION_WAVE1,
                    sizeof(uint32) + payload.size() + 1);
                data << uint32(logicalOpcode);
                data << payload;
                player->GetSession()->SendPacket(&data);

                std::string preview = "logical="
                    + std::to_string(static_cast<uint32>(
                        logicalOpcode))
                    + "|bytes=" + std::to_string(payload.size());
                DCAddon::LogNativeS2CMessage(player, MODULE,
                    logicalOpcode,
                    ::SMSG_COLLECTION_WAVE1, data.size(), preview, true, 0);
                return;
            }

            DCAddon::JsonMessage res(DCAddon::Module::COLLECTION,
                logicalOpcode);
            res.SetPreEncodedJson(payload);
            res.Send(player);
        }

        void SendSavedOutfitsPayload(Player* player, std::string const& payload)
        {
            SendCollectionWave1Payload(player,
                DCAddon::Opcode::Collection::SMSG_SAVED_OUTFITS, payload);
        }

        void SendCommunityPayload(Player* player, uint8 logicalOpcode,
            std::string const& payload)
        {
            SendCollectionWave1Payload(player, logicalOpcode, payload);
        }
    }

    void HandleGetSavedOutfits(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player) return;

        uint32 accountId = player->GetSession()->GetAccountId();

        uint32 offset = 0;
        uint32 limit = 6;
        if (DCAddon::IsJsonMessage(msg))
        {
            DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
            if (json.HasKey("offset") && json["offset"].IsNumber())
                offset = json["offset"].AsUInt32();
            if (json.HasKey("limit") && json["limit"].IsNumber())
                limit = json["limit"].AsUInt32();
        }

        if (limit < 1)
            limit = 1;
        if (limit > 50)
            limit = 50;

        LOG_INFO("module.dc", "[DCWardrobe] CMSG_GET_SAVED_OUTFITS from {} accountId={} offset={} limit={}",
            player->GetName(), accountId, offset, limit);

        // Async fetch. This used to run two synchronous CharacterDatabase.Query()
        // calls on the world thread "to guarantee a response" - which froze the
        // whole world tick whenever the DB was slow (observed: an 18s
        // World.UpdateSessions stall pinned to exactly this handler). The
        // discarded-callback problem that motivated the sync workaround is solved
        // by DCAddon::EnqueueQueryCallback (globally ticked processor). The total
        // rides along as a subquery column so one round-trip serves the page.
        ObjectGuid playerGuid = player->GetGUID();
        std::string const pageSql =
            "SELECT outfit_id, name, icon, items, source_author, "
            "(SELECT COUNT(*) FROM dc_account_outfits WHERE account_id = " + std::to_string(accountId) + ") AS total "
            "FROM dc_account_outfits "
            "WHERE account_id = " + std::to_string(accountId) +
            " ORDER BY outfit_id LIMIT " + std::to_string(offset) + ", " + std::to_string(limit);

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(pageSql)
            .WithCallback([playerGuid, offset, limit](QueryResult result)
        {
            Player* player = ObjectAccessor::FindPlayer(playerGuid);
            if (!player || !player->GetSession())
                return;

            std::stringstream ss;
            ss << "{\"outfits\":[";

            uint32 total = 0;
            uint32 outfitCount = 0;
            if (result)
            {
                bool first = true;
                do
                {
                    Field* f = result->Fetch();
                    uint32 id = f[0].Get<uint32>();
                    std::string name = f[1].Get<std::string>();
                    std::string icon = f[2].Get<std::string>();
                    std::string items = f[3].Get<std::string>();
                    std::string sourceAuthor = f[4].IsNull() ? "" : f[4].Get<std::string>();
                    total = f[5].Get<uint32>();

                    // Simple JSON escape
                    auto escape = [](std::string s)
                    {
                        std::string res;
                        for (char c : s)
                        {
                            if (c == '"') res += "\\\"";
                            else if (c == '\\') res += "\\\\";
                            else res += c;
                        }
                        return res;
                    };

                    items = ParseOutfitItems(items, true).value_or("{}");

                    if (!first)
                        ss << ",";
                    first = false;

                    ss << "{\"id\":" << id
                       << ",\"name\":\"" << escape(name) << "\""
                       << ",\"icon\":\"" << escape(icon) << "\""
                       << ",\"items\":" << items;

                    if (!sourceAuthor.empty())
                        ss << ",\"author\":\"" << escape(sourceAuthor) << "\"";

                    ss << "}";
                    outfitCount++;

                } while (result->NextRow());
            }

            bool hasMore = (offset + outfitCount) < total;

            ss << "],\"offset\":" << offset
               << ",\"limit\":" << limit
               << ",\"total\":" << total
               << ",\"hasMore\":" << (hasMore ? 1 : 0)
               << "}";

            LOG_INFO("module.dc", "[DCWardrobe] Loaded {} saved outfits for account (Async) offset={} limit={} total={} payloadBytes={}",
                outfitCount, offset, limit, total, ss.str().size());

            SendSavedOutfitsPayload(player, ss.str());
        }));
    }
    void HandleCopyCommunityOutfit(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player || !DCAddon::IsJsonMessage(msg)) return;

        if (!sConfigMgr->GetOption<bool>("DCCollection.Outfits.AllowCommunityImport", true))
            return;

        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        uint32 communityId = json["id"].AsUInt32();
        uint32 accountId = player->GetSession()->GetAccountId();
        ObjectGuid playerGuid = player->GetGUID();
        // Each step resolves the player by GUID: map 0 (Eastern Kingdoms) is a valid map,
        // and the player may change map between steps. Callbacks run on the world thread.

        // 1. Check the limit and find a free id
        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(BuildOutfitIdsQuery(accountId))
            .WithCallback([playerGuid, accountId, communityId, msg](QueryResult idsResult) {
                Player* player = ObjectAccessor::FindPlayer(playerGuid);
                if (!player) return;

                OutfitIds const ids = ReadOutfitIds(idsResult);
                if (RefuseAtOutfitLimit(player, ids))
                    return;

                uint32 const newId = ids.freeId;

                // 2. Fetch community outfit
                std::string commQuery = "SELECT name, author_name, items_string FROM dc_collection_community_outfits WHERE id = " + std::to_string(communityId);

                DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(commQuery)
                    .WithCallback([playerGuid, accountId, communityId, newId, msg](QueryResult commResult) {
                        Player* player = ObjectAccessor::FindPlayer(playerGuid);
                        if (!player) return;

                        if (!commResult)
                        {
                            DCAddon::JsonMessage res(DCAddon::Module::COLLECTION, DCAddon::Opcode::Collection::SMSG_ERROR);
                            res.Set("error", "Community outfit not found");
                            res.Send(player);
                            return;
                        }

                        Field* f = commResult->Fetch();
                        std::string name = DCAddon::Utils::SanitizePlayerText(f[0].Get<std::string>());
                        // A community name may be twice as long as an own outfit's.
                        utf8truncate(name, OUTFIT_NAME_MAX_CHARS);
                        std::string author = f[1].Get<std::string>();
                        std::string items = ParseOutfitItems(f[2].Get<std::string>(), true).value_or("{}");

                        CharacterDatabase.EscapeString(name);
                        CharacterDatabase.EscapeString(author);
                        CharacterDatabase.EscapeString(items);

                        // 3. Insert
                        std::string insertSql = "INSERT INTO dc_account_outfits (account_id, outfit_id, name, icon, items, source_community_id, source_author) VALUES (" +
                            std::to_string(accountId) + ", " + std::to_string(newId) + ", '" + name + "', 'Interface/Icons/INV_Chest_Cloth_17', '" + items + "', " + std::to_string(communityId) + ", '" + author + "')";

                        WriteThenReply(player, insertSql, [communityId, msg](Player* target)
                        {
                            // 4. Update Downloads
                            CharacterDatabase.Execute("UPDATE dc_collection_community_outfits "
                                "SET downloads = downloads + 1 WHERE id = {}", communityId);

                            HandleGetSavedOutfits(target, msg);
                        });
                    }));
            }));
    }

    // =======================================================================
    // World/Player Scripts
    // =======================================================================

    class WardrobePlayerScript : public PlayerScript
    {
    public:
        WardrobePlayerScript() : PlayerScript("WardrobePlayerScript", { PLAYERHOOK_ON_DELETE, PLAYERHOOK_ON_LOGIN }) {}

        void OnPlayerLogin(Player* player) override
        {
            // Transmog rows are loaded by CollectionPlayerScript; enchant visuals are ours.
            LoadEnchantVisualsOnLogin(player);
        }

        void OnPlayerDelete(ObjectGuid guid, uint32 /*accountId*/) override
        {
            // The rows go with the character (CrossSystemScripts.cpp, DeletedCharacterRows).
            InvalidateCharacterTransmogCache(guid.GetCounter());
            WardrobeVisuals::Erase(guid);
        }
    };

    class WardrobeMiscScript : public WorldScript
    {
    public:
        WardrobeMiscScript() : WorldScript("WardrobeMiscScript") {}

        void OnAfterConfigLoad(bool reload) override
        {
            if (reload)
                return;

            // Ensure Community tables exist once at startup (avoid runtime DDL stalls).

            // Pre-warm heavy transmog caches at startup to avoid the first-player hitch.
            // (Doing the item_template scan lazily can freeze the world thread and make gossips/menus feel laggy.)
            // Note: If this fires before World DB is ready, the cache will remain uninitialized
            // and will retry on first player request.
            auto const& idx = GetTransmogAppearanceIndexCached();
            auto const& keys = GetTransmogAppearanceVariantKeysCached();
            uint32 ver = GetTransmogDefinitionsSyncVersionCached();

            if (idx.empty())
            {
                LOG_WARN("module.dc", "[DCWardrobe] Transmog index is EMPTY after pre-warm. "
                    "This can happen if OnAfterConfigLoad runs before World DB is ready. "
                    "The index will retry on first player request.");
            }
            else
            {
                LOG_INFO("module.dc", "[DCWardrobe] Transmog index loaded: {} displayIds, {} variant keys, syncVersion={}",
                    static_cast<uint32>(idx.size()), static_cast<uint32>(keys.size()), ver);
            }
        }

        void OnStartup() override
        {
            // Second chance to load the transmog index if pre-warm failed.
            auto const& idx = GetTransmogAppearanceIndexCached();
            if (idx.empty())
            {
                LOG_WARN("module.dc", "[DCWardrobe] OnStartup: Transmog index still empty. Will retry on first player request.");
            }
            else
            {
                auto const& keys = GetTransmogAppearanceVariantKeysCached();
                uint32 ver = GetTransmogDefinitionsSyncVersionCached();
                LOG_INFO("module.dc", "[DCWardrobe] OnStartup: Transmog index confirmed: {} displayIds, {} variant keys, syncVersion={}",
                    static_cast<uint32>(idx.size()), static_cast<uint32>(keys.size()), ver);
            }
        }
    };

} // namespace DCCollection

// The addon channel reaches these handlers through MessageRouter::Route, which
// refuses requests while the collection module is disabled, contains a handler
// exception and logs a slow handler. The native opcodes below call their handler
// directly, so they apply the same three checks here.
template <typename Handler>
static bool RunNativeCollectionRequest(Player* player, uint16 nativeOpcode, Handler&& handler)
{
    if (!DCAddon::MessageRouter::Instance().IsModuleEnabled(DCAddon::Module::COLLECTION))
    {
        DCAddon::SendError(player, DCAddon::Module::COLLECTION, "Module is disabled on server",
            DCAddon::ErrorCode::MODULE_DISABLED, DCAddon::Opcode::Core::SMSG_ERROR);
        return false;
    }

    try
    {
        auto const handlerStart = std::chrono::steady_clock::now();

        handler();

        auto const handlerMs = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - handlerStart).count();
        if (handlerMs >= DCAddon::MessageRouter::SLOW_HANDLER_WARN_MS)
            LOG_WARN("module.dc", "[DCWardrobe] SLOW native handler 0x{:04X} took {} ms (player={})",
                nativeOpcode, handlerMs, player->GetName());
    }
    catch (...)
    {
        LOG_ERROR("module.dc", "[DCWardrobe] Native handler exception: opcode=0x{:04X}, player={}",
            nativeOpcode, player->GetName());
        DCAddon::SendError(player, DCAddon::Module::COLLECTION, "Internal handler error",
            DCAddon::ErrorCode::UNKNOWN, DCAddon::Opcode::Core::SMSG_ERROR);
        return false;
    }

    return true;
}

class CollectionTransmogNativeServerScript : public ServerScript
{
public:
    CollectionTransmogNativeServerScript()
        : ServerScript("CollectionTransmogNativeServerScript",
            { SERVERHOOK_CAN_PACKET_RECEIVE })
    {
    }

private:
    bool CanPacketReceive(WorldSession* session,
        WorldPacket const& packet) override
    {
        if (packet.GetOpcode() !=
            DCCollection::BridgeOpcode::CMSG_REQUEST_TRANSMOG_STATE)
            return true;

        if (!session)
            return false;

        Player* player = session->GetPlayer();
        if (!player || !player->IsInWorld())
            return false;

        bool const handled = RunNativeCollectionRequest(player,
            DCCollection::BridgeOpcode::CMSG_REQUEST_TRANSMOG_STATE,
            [player]() { DCCollection::SendTransmogState(player); });
        DCAddon::AuditNativeC2SRequest(player,
            DCAddon::Module::COLLECTION,
            DCAddon::Opcode::Collection::CMSG_GET_TRANSMOG_STATE,
            DCCollection::BridgeOpcode::CMSG_REQUEST_TRANSMOG_STATE,
            packet.size(), "request", handled);
        return false;
    }
};

class CollectionItemSetsNativeServerScript : public ServerScript
{
public:
    CollectionItemSetsNativeServerScript()
        : ServerScript("CollectionItemSetsNativeServerScript",
            { SERVERHOOK_CAN_PACKET_RECEIVE })
    {
    }

private:
    bool CanPacketReceive(WorldSession* session,
        WorldPacket const& packet) override
    {
        if (packet.GetOpcode() !=
            DCCollection::BridgeOpcode::CMSG_REQUEST_ITEM_SETS)
            return true;

        if (!session)
            return false;

        Player* player = session->GetPlayer();
        if (!player || !player->IsInWorld())
            return false;

        uint32 offset = 0;
        uint32 limit = 50;
        uint32 clientSyncVersion = 0;
        uint32 packedFlag = 1;
        bool parseOk = true;

        if (packet.size() > 0)
        {
            WorldPacket nativePacket(packet);
            nativePacket.rpos(0);

            try
            {
                nativePacket >> offset;
                nativePacket >> limit;
                nativePacket >> clientSyncVersion;
                nativePacket >> packedFlag;
            }
            catch (ByteBufferException const&)
            {
                parseOk = false;
                offset = 0;
                limit = 50;
                clientSyncVersion = 0;
                packedFlag = 1;
            }
        }

        std::string preview = "offset=" + std::to_string(offset)
            + "|limit=" + std::to_string(limit)
            + "|sync=" + std::to_string(clientSyncVersion)
            + "|packed=" + std::to_string(packedFlag);
        bool const handled = RunNativeCollectionRequest(player,
            DCCollection::BridgeOpcode::CMSG_REQUEST_ITEM_SETS,
            [&]()
            {
                DCCollection::HandleNativeItemSetsRequest(player, offset, limit,
                    clientSyncVersion, packedFlag != 0);
            });
        DCAddon::AuditNativeC2SRequest(player,
            DCAddon::Module::COLLECTION,
            DCAddon::Opcode::Collection::CMSG_GET_ITEM_SETS,
            DCCollection::BridgeOpcode::CMSG_REQUEST_ITEM_SETS, packet.size(),
            preview, handled, "",
            parseOk ? "" : "native_bad_format",
            parseOk ? "" : "Malformed native collection item-sets request");
        return false;
    }
};

// Registration
void AddSC_dc_addon_wardrobe()
{
    new DCCollection::WardrobePlayerScript();
    new DCCollection::WardrobeMiscScript();
    DCCollection::WardrobeVisuals::Register();
    new CollectionTransmogNativeServerScript();
    new CollectionItemSetsNativeServerScript();

    using namespace DCAddon;
    using namespace DCCollection;

    LOG_INFO("module.dc", "[DCWardrobe] AddSC_dc_addon_wardrobe() - Registering wardrobe handlers...");

    // Register Transmog & Community Handlers
    // NOTE: Module 'COLL' is shared. We register specific opcodes here.

    // Transmog
    // CMSG_SET_TRANSMOG = 0x33
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_SET_TRANSMOG, &HandleSetTransmogMessage);
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_GET_TRANSMOG_SLOT_ITEMS, &HandleGetTransmogSlotItems);
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_SEARCH_TRANSMOG_ITEMS, &HandleSearchTransmogItems);
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_GET_COLLECTED_APPEARANCES, &HandleGetCollectedAppearances);
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_GET_TRANSMOG_STATE, &HandleGetTransmogState);
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_APPLY_TRANSMOG_PREVIEW, &HandleApplyTransmogPreview);

    // Weapon enchant visuals (cosmetic)
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_SET_ENCHANT_VISUAL, &HandleSetEnchantVisual);
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_GET_ENCHANT_VISUALS, &HandleGetEnchantVisuals);

    // Community
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_COMMUNITY_GET_LIST, &HandleCommunityGetList);
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_COMMUNITY_PUBLISH, &HandleCommunityPublish);
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_COMMUNITY_RATE, &HandleCommunityRate);
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_COMMUNITY_FAVORITE, &HandleCommunityFavorite);
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_COMMUNITY_VIEW, &HandleCommunityView);
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_COMMUNITY_UPDATE, &HandleCommunityUpdate);
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_COMMUNITY_DELETE, &HandleCommunityDelete);

    // Inspection
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_INSPECT_TRANSMOG, &HandleInspectTransmog);

    // Item Sets
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_GET_ITEM_SETS, &HandleGetItemSets);

    // Outfits
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_SAVE_OUTFIT, &HandleSaveOutfit);
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_DELETE_OUTFIT, &HandleDeleteOutfit);
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_GET_SAVED_OUTFITS, &HandleGetSavedOutfits);
    MessageRouter::Instance().RegisterHandler(Module::COLLECTION, Opcode::Collection::CMSG_COPY_COMMUNITY_OUTFIT, &HandleCopyCommunityOutfit);
}
