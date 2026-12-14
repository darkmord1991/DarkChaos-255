/*
 * Dark Chaos - Collection System Addon Handler
 * ==============================================
 *
 * Server-side handler for the DC-Collection addon.
 * Provides retail-like collection management for WoW 3.3.5a.
 *
 * Features:
 * - Mount collection with speed bonuses
 * - Companion pet collection
 * - Toy box functionality
 * - Heirloom tracking
 * - Title collection
 * - Transmog appearance catalog
 * - Collection shop with currencies
 * - Wishlist system
 * - Delta sync for performance
 *
 * Message Format:
 * - JSON format: COLL|OPCODE|J|{json}
 *
 * Copyright (C) 2025 Dark Chaos Development Team
 */

#include "../../ScriptPCH.h"
#include "dc_addon_namespace.h"
#include "dc_addon_utils.h"
#include "dc_addon_collection.h"
#include "dc_wardrobe_visuals.h"
#include "DC/CollectionSystem/CollectionGrant.h"
#include "DC/CrossSystem/CrossSystemUtilities.h"
#include "DC/CrossSystem/EventBus.h"

void AddSC_dc_addon_wardrobe(); // Forward declaration
#include "Config.h"
#include "World.h"
#include "SpellMgr.h"
#include "SpellAuras.h"
#include "Pet.h"
#include "Item.h"
#include "ItemTemplate.h"
#include "Bag.h"
#include "ScriptMgr.h"
#include "DBCStores.h"
#include "ObjectAccessor.h"
#include "DC/ItemUpgrades/ItemUpgradeManager.h"
#include "DC/CrossSystem/SeasonResolver.h"
#include "DC/Progression/Path/DCPath.h"
#include <string>
#include <charconv>
#include <sstream>
#include <iomanip>
#include <unordered_set>
#include <unordered_map>
#include <ctime>
#include <functional>
#include <algorithm>
#include <vector>
#include <chrono>
#include <mutex>
#include <cstdlib>
#include <array>
#include <memory>
#include <atomic>
#include <limits>
#include <optional>

namespace DCCollection
{
    uint32 FindCompanionSpellIdForItem(uint32 itemId);
    uint32 ResolveCompanionSummonSpellFromSpell(uint32 spellId);
    void HandleGetSavedOutfits(Player* player,
        DCAddon::ParsedMessage const& msg);
    void HandleCommunityGetList(Player* player,
        DCAddon::ParsedMessage const& msg);
    void HandleCommunityPublish(Player* player,
        DCAddon::ParsedMessage const& msg);
    void HandleCommunityRate(Player* player,
        DCAddon::ParsedMessage const& msg);
    void HandleCommunityFavorite(Player* player,
        DCAddon::ParsedMessage const& msg);
    void HandleCommunityView(Player* player,
        DCAddon::ParsedMessage const& msg);
    void HandleCommunityUpdate(Player* player,
        DCAddon::ParsedMessage const& msg);
    void HandleCommunityDelete(Player* player,
        DCAddon::ParsedMessage const& msg);
    void HandleCopyCommunityOutfit(Player* player,
        DCAddon::ParsedMessage const& msg);

    namespace BridgeOpcode
    {
        enum : uint16
        {
            CMSG_REQUEST_WAVE1 = ::CMSG_REQUEST_COLLECTION_WAVE1,
            SMSG_WAVE1 = ::SMSG_COLLECTION_WAVE1,
        };
    }

    namespace
    {
        constexpr std::size_t kCollectionTypeSlotCount =
            static_cast<std::size_t>(CollectionType::ITEM_SET) + 1;

        using CollectionBuckets =
            std::array<std::vector<uint32>, kCollectionTypeSlotCount>;
        using CollectionCounts =
            std::array<uint32, kCollectionTypeSlotCount>;

        constexpr std::array<CollectionType, 5> kOwnedCollectionTypes = {
            CollectionType::MOUNT,
            CollectionType::PET,
            CollectionType::HEIRLOOM,
            CollectionType::TITLE,
            CollectionType::TRANSMOG,
        };

        // Handshake / delta-sync hash only covers collection domains that are
        // authoritatively synchronized through the generic collection payloads.
        // Wardrobe appearances use their own owned-sync version and payload.
        constexpr std::array<CollectionType, 3> kHandshakeCollectionTypes = {
            CollectionType::MOUNT,
            CollectionType::PET,
            CollectionType::HEIRLOOM,
        };

        constexpr std::array<CollectionType, 5> kOwnedCollectionTypesByJsonKey = {
            CollectionType::HEIRLOOM,
            CollectionType::MOUNT,
            CollectionType::PET,
            CollectionType::TITLE,
            CollectionType::TRANSMOG,
        };

        constexpr std::array<char const*, kCollectionTypeSlotCount>
            kCollectionTypeNames = {
                "",
                "mounts",
                "pets",
                "toys",
                "heirlooms",
                "titles",
                "transmog",
                "itemSets",
            };

        constexpr std::size_t GetCollectionTypeSlot(CollectionType type)
        {
            return static_cast<std::size_t>(type);
        }

        inline uint32 MixCollectionHash(uint32 hash, uint32 item)
        {
            return DCAddon::Utils::MixCollectionHash(hash, item);
        }

        // JSON number/key emitters are centralized in DCAddon::Utils; these thin
        // forwarders keep this file's many internal call sites unchanged.
        inline void AppendUnsignedJsonNumber(std::string& out, uint32 value)
        {
            DCAddon::Utils::AppendUnsignedJsonNumber(out, value);
        }

        inline void AppendSignedJsonNumber(std::string& out, int32 value)
        {
            DCAddon::Utils::AppendSignedJsonNumber(out, value);
        }

        inline void AppendFloatingJsonNumber(std::string& out, double value)
        {
            DCAddon::Utils::AppendFloatingJsonNumber(out, value);
        }

        inline void AppendJsonKey(std::string& out, char const* key)
        {
            DCAddon::Utils::AppendJsonKey(out, key);
        }

        inline void AppendJsonUInt32Array(std::string& out,
            std::vector<uint32> const& items)
        {
            out.push_back('[');
            for (std::size_t index = 0; index < items.size(); ++index)
            {
                if (index > 0)
                    out.push_back(',');

                AppendUnsignedJsonNumber(out, items[index]);
            }
            out.push_back(']');
        }

        inline void AppendCollectionStatsJson(std::string& out, uint32 owned,
            uint32 total)
        {
            out += "{\"owned\":";
            AppendUnsignedJsonNumber(out, owned);
            out += ",\"percent\":";
            AppendFloatingJsonNumber(out,
                total > 0 ? static_cast<double>(owned * 100) / total : 0.0);
            out += ",\"total\":";
            AppendUnsignedJsonNumber(out, total);
            out.push_back('}');
        }

        inline uint32 MixLocalRevision(uint32 hash, int64 value)
        {
            int64 mixed =
                ((static_cast<int64>(hash) * 131) + value + 17) %
                2147483647LL;
            if (mixed <= 0)
                mixed += 2147483646LL;
            return static_cast<uint32>(mixed);
        }

        inline uint32 MixLocalRevisionString(uint32 hash,
            std::string const& value)
        {
            for (unsigned char ch : value)
                hash = MixLocalRevision(hash, ch);
            return hash;
        }

        struct StaticDataRevisionCache
        {
            uint32 revision = 0;
            uint32 builtAtMs = 0;
            std::mutex mutex;
        };

        static uint32 GetStaticDataRevisionCacheTtlMs()
        {
            uint32 seconds = sConfigMgr->GetOption<uint32>(
                "DCCollection.StaticDataRevision.CacheTtlSeconds", 600);
            if (seconds < 30)
                seconds = 30;
            if (seconds > 86400)
                seconds = 86400;
            return seconds * 1000u;
        }

        template <typename Builder>
        uint32 GetCachedStaticDataRevision(StaticDataRevisionCache& cache,
            Builder&& builder)
        {
            std::lock_guard<std::mutex> lock(cache.mutex);

            uint32 nowMs = getMSTime();
            uint32 ttlMs = GetStaticDataRevisionCacheTtlMs();
            if (cache.revision != 0 && (nowMs - cache.builtAtMs) < ttlMs)
                return cache.revision;

            cache.revision = builder();
            cache.builtAtMs = nowMs;
            return cache.revision;
        }

        static StaticDataRevisionCache& GetCategoriesRevisionCache()
        {
            static StaticDataRevisionCache cache;
            return cache;
        }

        static StaticDataRevisionCache& GetSourcesRevisionCache()
        {
            static StaticDataRevisionCache cache;
            return cache;
        }

        static StaticDataRevisionCache& GetShopRevisionCache()
        {
            static StaticDataRevisionCache cache;
            return cache;
        }

        static StaticDataRevisionCache& GetSetsRevisionCache()
        {
            static StaticDataRevisionCache cache;
            return cache;
        }

        static std::string ToLowerAscii(std::string value)
        {
            std::transform(value.begin(), value.end(), value.begin(),
                [](unsigned char ch)
                {
                    return static_cast<char>(std::tolower(ch));
                });
            return value;
        }

        static bool StartsWith(std::string const& text,
            char const* prefix)
        {
            std::size_t prefixLen = std::strlen(prefix);
            return text.size() >= prefixLen &&
                text.compare(0, prefixLen, prefix) == 0;
        }

        static bool IsDigitsOnly(std::string const& text)
        {
            if (text.empty())
                return false;

            for (unsigned char ch : text)
                if (ch < '0' || ch > '9')
                    return false;

            return true;
        }

        static std::string NormalizeIconPath(std::string value)
        {
            if (value.empty())
                return value;

            std::replace(value.begin(), value.end(), '/', '\\');
            if (value.find('\\') != std::string::npos ||
                IsDigitsOnly(value))
                return value;

            return std::string("Interface\\Icons\\") + value;
        }

        static std::string JoinWithDetails(std::string const& base,
            std::vector<std::string> const& details)
        {
            std::vector<std::string> filtered;
            filtered.reserve(details.size());

            for (std::string const& detail : details)
                if (!detail.empty())
                    filtered.push_back(detail);

            if (filtered.empty())
                return base;

            std::ostringstream stream;
            if (!base.empty())
                stream << base << " (";

            for (std::size_t index = 0; index < filtered.size(); ++index)
            {
                if (index > 0)
                    stream << ", ";
                stream << filtered[index];
            }

            if (!base.empty())
                stream << ')';

            return stream.str();
        }

        static std::string FirstJsonText(DCAddon::JsonValue const& json,
            std::initializer_list<char const*> keys)
        {
            for (char const* key : keys)
            {
                DCAddon::JsonValue const& value = json[key];
                if (value.IsString())
                    return value.AsString();
                if (value.IsNumber())
                    return std::to_string(value.AsUInt32());
            }

            return "";
        }

        static uint32 FirstJsonUInt(DCAddon::JsonValue const& json,
            std::initializer_list<char const*> keys)
        {
            for (char const* key : keys)
            {
                DCAddon::JsonValue const& value = json[key];
                if (value.IsNumber())
                    return value.AsUInt32();
                if (value.IsString())
                {
                    std::string const text = value.AsString();
                    if (!text.empty() && IsDigitsOnly(text))
                        return static_cast<uint32>(std::stoul(text));
                }
            }

            return 0;
        }

        struct RevisionSourceFields
        {
            std::string sourceType;
            std::string sourceName;
            std::string sourceText;
            uint32 itemId = 0;
            uint32 creatureId = 0;
        };

        static RevisionSourceFields ParseRevisionSourceFields(
            std::string const& rawSource)
        {
            RevisionSourceFields fields;
            if (rawSource.empty())
                return fields;

            if (rawSource.front() != '{')
            {
                fields.sourceText = rawSource;
                return fields;
            }

            DCAddon::JsonValue parsed = DCAddon::JsonParser::Parse(rawSource);
            if (!parsed.IsObject())
            {
                fields.sourceText = rawSource;
                return fields;
            }

            fields.itemId = FirstJsonUInt(parsed, { "itemId", "item_id" });
            fields.creatureId = FirstJsonUInt(parsed,
                { "creatureEntry", "creature_entry" });

            std::string sourceType = ToLowerAscii(
                FirstJsonText(parsed, { "type", "Type" }));

            if (sourceType == "vendor")
            {
                std::string base = FirstJsonText(parsed, { "npc", "vendor" });
                std::string cost = FirstJsonText(parsed, { "cost" });
                std::vector<std::string> details = {
                    FirstJsonText(parsed, { "zone" }),
                    FirstJsonText(parsed, { "rep" }),
                    FirstJsonText(parsed, { "repLevel", "level" }),
                    cost.empty() ? std::string() : std::string("Cost: ") + cost,
                };

                fields.sourceType = "vendor";
                fields.sourceName = JoinWithDetails(base, details);
                return fields;
            }

            if (sourceType == "drop")
            {
                std::string base = FirstJsonText(parsed,
                    { "boss", "mob", "source" });
                std::vector<std::string> details = {
                    FirstJsonText(parsed, { "instance" }),
                    FirstJsonText(parsed, { "zone" }),
                    FirstJsonText(parsed, { "mode" }),
                };

                fields.sourceType = "drop";
                fields.sourceName = JoinWithDetails(base, details);
                return fields;
            }

            if (sourceType == "achievement")
            {
                fields.sourceType = "achievement";
                fields.sourceName = FirstJsonText(parsed, { "achievement" });
                return fields;
            }

            if (sourceType == "profession")
            {
                std::string profession =
                    FirstJsonText(parsed, { "profession" });
                uint32 skill = FirstJsonUInt(parsed, { "skill" });

                fields.sourceType = "profession";
                fields.sourceName = JoinWithDetails(profession,
                    { skill > 0 ? std::to_string(skill) : std::string() });
                return fields;
            }

            if (sourceType == "reputation")
            {
                std::string faction =
                    FirstJsonText(parsed, { "faction", "rep" });
                fields.sourceType = "reputation";
                fields.sourceName = JoinWithDetails(faction,
                    { FirstJsonText(parsed, { "repLevel", "level" }) });
                return fields;
            }

            if (sourceType == "unknown")
            {
                fields.sourceType = "unknown";
                return fields;
            }

            if (sourceType == "quest")
            {
                fields.sourceType = "quest";
                fields.sourceName = FirstJsonText(parsed,
                    { "quest", "questline" });
                if (!fields.sourceName.empty())
                    return fields;
            }

            fields.sourceText = rawSource;
            return fields;
        }

        static std::array<uint32, 28> const& GetDisabledLocalPetEntryIds()
        {
            static constexpr std::array<uint32, 28> entries = {
                13342u, 13343u, 22200u, 28326u, 33817u, 34495u, 35227u,
                37460u, 38234u, 38299u, 38612u, 40355u, 44820u, 44823u,
                44824u, 44825u, 44826u, 44827u, 44828u, 44829u, 46890u,
                46891u, 46894u, 49659u, 49660u, 49664u, 49911u, 50151u,
            };
            return entries;
        }

        static std::unordered_map<uint32, std::array<uint32, 3>> const&
            GetCuratedPetPreviewOverrides()
        {
            static const std::unordered_map<uint32, std::array<uint32, 3>>
                overrides = {
                    { 4055u, { 61855u, 16189u, 32841u } },
                    { 7544u, { 15067u, 6294u, 9662u } },
                    { 10673u, { 15048u, 9656u, 8909u } },
                    { 15186u, { 26010u, 15671u, 15710u } },
                    { 18963u, { 23428u, 14661u, 14633u } },
                    { 18965u, { 23432u, 14660u, 14632u } },
                    { 18966u, { 23431u, 14658u, 14630u } },
                    { 18967u, { 23430u, 14659u, 14631u } },
                    { 19462u, { 23811u, 14938u, 14878u } },
                    { 33199u, { 43461u, 28397u, 32939u } },
                    { 34364u, { 44369u, 26452u, 29726u } },
                    { 34724u, { 71840u, 31073u, 38374u } },
                    { 36871u, { 61472u, 14273u, 32643u } },
                };
            return overrides;
        }

        static void ApplyCuratedPetPreviewOverride(uint32 key, uint32& spellId,
            uint32& displayId, uint32& creatureId)
        {
            auto const& overrides = GetCuratedPetPreviewOverrides();
            auto const it = overrides.find(key);
            if (it == overrides.end())
                return;

            if (spellId == 0)
                spellId = it->second[0];
            if (displayId == 0)
                displayId = it->second[1];
            if (creatureId == 0)
                creatureId = it->second[2];
        }

        static void MixSourceRevisionRow(uint32& hash, uint32 collectionType,
            uint32 entryId, uint32 rarity, uint32 itemId, uint32 spellId,
            uint32 displayId, uint32 creatureId, std::string const& name,
            std::string const& icon,
            RevisionSourceFields const& sourceFields)
        {
            hash = MixLocalRevision(hash, collectionType);
            hash = MixLocalRevision(hash, entryId);
            hash = MixLocalRevision(hash, rarity);
            hash = MixLocalRevision(hash, itemId);
            hash = MixLocalRevision(hash, spellId);
            hash = MixLocalRevision(hash, displayId);
            hash = MixLocalRevision(hash, creatureId);
            hash = MixLocalRevisionString(hash, name);
            hash = MixLocalRevisionString(hash, icon);
            hash = MixLocalRevisionString(hash, sourceFields.sourceType);
            hash = MixLocalRevisionString(hash, sourceFields.sourceName);
            hash = MixLocalRevisionString(hash, sourceFields.sourceText);
        }

        static uint32 BuildCollectionCategoriesRevision()
        {
            struct CategoryRow
            {
                int32 id;
                int32 collectionType;
                int32 parentId;
                int32 sortOrder;
                int32 flags;
                char const* key;
                char const* name;
                char const* icon;
            };

            static constexpr std::array<CategoryRow, 7> rows = {{
                { 1, 0, -1, 10, 0, "bonus", "Bonuses",
                    "Interface\\Icons\\INV_Misc_Coin_02" },
                { 2, 1, -1, 20, 0, "mount", "Mounts",
                    "Interface\\Icons\\Ability_Mount_RidingHorse" },
                { 3, 2, -1, 30, 0, "pet", "Pets",
                    "Interface\\Icons\\INV_Box_PetCarrier_01" },
                { 4, 4, -1, 40, 0, "heirloom", "Heirlooms",
                    "Interface\\Icons\\INV_Chest_Chain_17" },
                { 5, 5, -1, 50, 0, "title", "Titles",
                    "Interface\\Icons\\INV_Scroll_11" },
                { 6, 6, -1, 60, 0, "transmog", "Appearances",
                    "Interface\\Icons\\INV_Chest_Cloth_17" },
                { 7, 7, -1, 70, 0, "itemset", "Item Sets",
                    "Interface\\Icons\\INV_Chest_Chain_17" },
            }};

            uint32 hash = 5381;
            for (CategoryRow const& row : rows)
            {
                hash = MixLocalRevision(hash, row.id);
                hash = MixLocalRevision(hash, row.collectionType);
                hash = MixLocalRevision(hash, row.parentId);
                hash = MixLocalRevision(hash, row.sortOrder);
                hash = MixLocalRevision(hash, row.flags);
                hash = MixLocalRevisionString(hash, row.key);
                hash = MixLocalRevisionString(hash, row.name);
                hash = MixLocalRevisionString(hash, row.icon);
            }

            return hash;
        }

        static uint32 BuildCollectionSetsRevision()
        {
            uint32 hash = 5381;
            bool any = false;

            for (uint32 entryId = 0; entryId < sItemSetStore.GetNumRows(); ++entryId)
            {
                ItemSetEntry const* setEntry = sItemSetStore.LookupEntry(entryId);
                if (!setEntry)
                    continue;

                std::string name = setEntry->name[0] ? setEntry->name[0] : "";
                if (name.empty())
                    continue;

                bool hasItems = false;
                for (uint32 index = 0; index < MAX_ITEM_SET_ITEMS; ++index)
                {
                    uint32 itemId = setEntry->itemId[index];
                    if (!itemId)
                        continue;

                    if (!hasItems)
                    {
                        hash = MixLocalRevision(hash, entryId);
                        hasItems = true;
                    }

                    hash = MixLocalRevision(hash, itemId);
                }

                if (!hasItems)
                    continue;

                hash = MixLocalRevisionString(hash, name);
                hash = MixLocalRevisionString(hash, "");
                any = true;
            }

            return any ? hash : 0;
        }

        static uint32 BuildCollectionSourcesRevision()
        {
            uint32 hash = 5381;
            bool any = false;

            if (WorldTableExists("dc_mount_definitions"))
            {
                QueryResult result = WorldDatabase.Query(
                    "SELECT spell_id, name, icon, rarity, source, display_id "
                    "FROM dc_mount_definitions ORDER BY spell_id");
                if (result)
                {
                    do
                    {
                        Field* fields = result->Fetch();
                        uint32 entryId = fields[0].Get<uint32>();
                        std::string name = fields[1].Get<std::string>();
                        std::string icon = NormalizeIconPath(
                            fields[2].Get<std::string>());
                        uint32 rarity = fields[3].Get<uint32>();
                        RevisionSourceFields sourceFields =
                            ParseRevisionSourceFields(fields[4].Get<std::string>());
                        uint32 displayId = fields[5].Get<uint32>();

                        MixSourceRevisionRow(hash, 1, entryId, rarity,
                            sourceFields.itemId, entryId, displayId, 0, name,
                            icon, sourceFields);
                        any = true;
                    } while (result->NextRow());
                }
            }

            if (WorldTableExists("dc_pet_definitions"))
            {
                std::string entryCol =
                    WorldColumnExists("dc_pet_definitions", "pet_entry")
                        ? "pet_entry"
                        : "";
                if (entryCol.empty() &&
                    WorldColumnExists("dc_pet_definitions", "item_id"))
                    entryCol = "item_id";

                std::string spellCol;
                if (WorldColumnExists("dc_pet_definitions", "pet_spell_id"))
                    spellCol = "pet_spell_id";
                else if (WorldColumnExists("dc_pet_definitions", "spell_id"))
                    spellCol = "spell_id";
                else if (WorldColumnExists("dc_pet_definitions", "spellId"))
                    spellCol = "spellId";

                std::string displayCol;
                if (WorldColumnExists("dc_pet_definitions", "display_id"))
                    displayCol = "display_id";
                else if (WorldColumnExists("dc_pet_definitions", "displayId"))
                    displayCol = "displayId";

                if (entryCol.empty())
                {
                    if (!spellCol.empty())
                        entryCol = spellCol;
                    else
                        entryCol = "pet_entry";
                }

                bool entryIsItemId =
                    (entryCol == "pet_entry" || entryCol == "item_id");
                bool hasSpellCol = !spellCol.empty() && spellCol != entryCol;
                bool hasDisplayCol = !displayCol.empty();

                std::string query =
                    "SELECT " + entryCol + ", name, icon, rarity, source";
                if (hasSpellCol)
                    query += ", " + spellCol;
                if (hasDisplayCol)
                    query += ", " + displayCol;
                query += " FROM dc_pet_definitions ORDER BY " + entryCol;

                QueryResult result = WorldDatabase.Query(query);
                if (result)
                {
                    auto const& disabledEntries = GetDisabledLocalPetEntryIds();

                    do
                    {
                        Field* fields = result->Fetch();
                        uint32 rawEntry = fields[0].Get<uint32>();
                        std::string name = fields[1].Get<std::string>();
                        if (std::find(disabledEntries.begin(),
                                disabledEntries.end(), rawEntry) !=
                                disabledEntries.end() ||
                            StartsWith(name, "NPC Equip "))
                            continue;

                        std::string icon = NormalizeIconPath(
                            fields[2].Get<std::string>());
                        uint32 rarity = fields[3].Get<uint32>();
                        RevisionSourceFields sourceFields =
                            ParseRevisionSourceFields(fields[4].Get<std::string>());

                        uint32 spellId = 0;
                        uint32 displayId = 0;
                        std::size_t index = 5;
                        if (hasSpellCol)
                            spellId = fields[index++].Get<uint32>();
                        if (hasDisplayCol)
                            displayId = fields[index++].Get<uint32>();

                        uint32 itemId = 0;
                        if (entryIsItemId)
                            itemId = rawEntry;
                        else if (sObjectMgr->GetItemTemplate(rawEntry))
                            itemId = rawEntry;

                        if (sourceFields.itemId > 0)
                            itemId = sourceFields.itemId;

                        if (!spellId && itemId)
                            spellId = FindCompanionSpellIdForItem(itemId);
                        if (spellId)
                        {
                            if (uint32 resolved =
                                    ResolveCompanionSummonSpellFromSpell(spellId))
                                spellId = resolved;
                        }

                        uint32 creatureId = sourceFields.creatureId;
                        if (!creatureId && spellId)
                        {
                            if (SpellInfo const* spellInfo =
                                    sSpellMgr->GetSpellInfo(spellId))
                            {
                                for (uint8 effectIndex = 0;
                                     effectIndex < MAX_SPELL_EFFECTS;
                                     ++effectIndex)
                                {
                                    SpellEffectInfo const& effect =
                                        spellInfo->Effects[effectIndex];
                                    if (effect.Effect != SPELL_EFFECT_SUMMON &&
                                        effect.Effect != SPELL_EFFECT_SUMMON_PET)
                                        continue;

                                    creatureId =
                                        static_cast<uint32>(effect.MiscValue);
                                    SummonPropertiesEntry const* properties =
                                        sSummonPropertiesStore.LookupEntry(
                                            effect.MiscValueB);
                                    if (properties &&
                                        properties->Type ==
                                            SUMMON_TYPE_MINIPET)
                                        break;
                                }
                            }
                        }

                        if (!displayId && creatureId)
                        {
                            if (CreatureTemplate const* creature =
                                    sObjectMgr->GetCreatureTemplate(creatureId))
                            {
                                if (CreatureModel const* model =
                                        creature->GetFirstValidModel())
                                    displayId = model->CreatureDisplayID;
                            }
                        }

                        ApplyCuratedPetPreviewOverride(itemId ? itemId : rawEntry,
                            spellId, displayId, creatureId);
                        if (itemId && itemId != rawEntry)
                        {
                            ApplyCuratedPetPreviewOverride(rawEntry, spellId,
                                displayId, creatureId);
                        }

                        MixSourceRevisionRow(hash, 2, rawEntry, rarity, itemId,
                            spellId, displayId, creatureId, name, icon,
                            sourceFields);
                        any = true;
                    } while (result->NextRow());
                }
            }

            if (WorldTableExists("dc_heirloom_definitions"))
            {
                bool hasRarity =
                    WorldColumnExists("dc_heirloom_definitions", "rarity");
                bool hasSource =
                    WorldColumnExists("dc_heirloom_definitions", "source");

                std::string query =
                    "SELECT item_id, name, icon";
                if (hasRarity)
                    query += ", rarity";
                if (hasSource)
                    query += ", source";
                query +=
                    " FROM dc_heirloom_definitions ORDER BY item_id";

                QueryResult result = WorldDatabase.Query(query);
                if (result)
                {
                    do
                    {
                        Field* fields = result->Fetch();
                        uint32 itemId = fields[0].Get<uint32>();
                        std::string name = fields[1].Get<std::string>();
                        std::string icon = NormalizeIconPath(
                            fields[2].Get<std::string>());

                        std::size_t index = 3;
                        uint32 rarity = hasRarity
                            ? fields[index++].Get<uint32>() : 0;
                        RevisionSourceFields sourceFields = hasSource
                            ? ParseRevisionSourceFields(
                                fields[index++].Get<std::string>())
                            : RevisionSourceFields();

                        uint32 displayId = 0;
                        if (ItemTemplate const* proto =
                                sObjectMgr->GetItemTemplate(itemId))
                            displayId = proto->DisplayInfoID;

                        MixSourceRevisionRow(hash, 4, itemId, rarity, itemId,
                            0, displayId, 0, name, icon, sourceFields);
                        any = true;
                    } while (result->NextRow());
                }
            }

            std::unordered_map<uint32, std::pair<uint32, std::string>>
                titleMetadata;
            if (WorldTableExists("dc_title_definitions"))
            {
                std::string entryCol =
                    GetWorldEntryColumn("dc_title_definitions");
                bool hasRarity =
                    WorldColumnExists("dc_title_definitions", "rarity");
                bool hasSource =
                    WorldColumnExists("dc_title_definitions", "source");

                if (!entryCol.empty())
                {
                    std::string query = "SELECT " + entryCol;
                    if (hasRarity)
                        query += ", rarity";
                    if (hasSource)
                        query += ", source";
                    query +=
                        " FROM dc_title_definitions ORDER BY " + entryCol;

                    QueryResult result = WorldDatabase.Query(query);
                    if (result)
                    {
                        do
                        {
                            Field* fields = result->Fetch();
                            uint32 titleId = fields[0].Get<uint32>();
                            std::size_t index = 1;
                            uint32 rarity = hasRarity
                                ? fields[index++].Get<uint32>() : 1;
                            std::string source = hasSource
                                ? fields[index++].Get<std::string>()
                                : std::string();

                            titleMetadata[titleId] =
                                std::make_pair(rarity, source);
                        } while (result->NextRow());
                    }
                }
            }

            for (uint32 titleId = 1; titleId < sCharTitlesStore.GetNumRows(); ++titleId)
            {
                CharTitlesEntry const* titleEntry =
                    sCharTitlesStore.LookupEntry(titleId);
                if (!titleEntry)
                    continue;

                std::string name = titleEntry->nameMale[0]
                    ? titleEntry->nameMale[0]
                    : (titleEntry->nameFemale[0]
                        ? titleEntry->nameFemale[0] : "");
                if (name.empty())
                    continue;

                uint32 rarity = 1;
                RevisionSourceFields sourceFields;
                auto const metadataIt = titleMetadata.find(titleId);
                if (metadataIt != titleMetadata.end())
                {
                    rarity = metadataIt->second.first;
                    sourceFields = ParseRevisionSourceFields(
                        metadataIt->second.second);
                }

                MixSourceRevisionRow(hash, 5, titleId, rarity, 0, 0, 0, 0,
                    name, "Interface\\Icons\\INV_Scroll_11", sourceFields);
                any = true;
            }

            return any ? hash : 0;
        }

        static uint32 BuildCollectionShopRevision()
        {
            std::unordered_map<uint32, std::pair<std::string, std::string>>
                mountDefs;
            if (WorldTableExists("dc_mount_definitions"))
            {
                QueryResult result = WorldDatabase.Query(
                    "SELECT spell_id, name, icon FROM dc_mount_definitions");
                if (result)
                {
                    do
                    {
                        Field* fields = result->Fetch();
                        mountDefs.emplace(fields[0].Get<uint32>(),
                            std::make_pair(fields[1].Get<std::string>(),
                                NormalizeIconPath(
                                    fields[2].Get<std::string>())));
                    } while (result->NextRow());
                }
            }

            std::unordered_map<uint32, std::pair<std::string, std::string>>
                petDefs;
            if (WorldTableExists("dc_pet_definitions"))
            {
                std::string entryCol =
                    WorldColumnExists("dc_pet_definitions", "pet_entry")
                        ? "pet_entry"
                        : "";
                if (entryCol.empty() &&
                    WorldColumnExists("dc_pet_definitions", "item_id"))
                    entryCol = "item_id";
                if (entryCol.empty())
                    entryCol = "pet_entry";

                QueryResult result = WorldDatabase.Query(
                    "SELECT " + entryCol + ", name, icon "
                    "FROM dc_pet_definitions");
                if (result)
                {
                    auto const& disabledEntries = GetDisabledLocalPetEntryIds();
                    do
                    {
                        Field* fields = result->Fetch();
                        uint32 entryId = fields[0].Get<uint32>();
                        std::string name = fields[1].Get<std::string>();
                        if (std::find(disabledEntries.begin(),
                                disabledEntries.end(), entryId) !=
                                disabledEntries.end() ||
                            StartsWith(name, "NPC Equip "))
                            continue;

                        petDefs.emplace(entryId,
                            std::make_pair(name,
                                NormalizeIconPath(
                                    fields[2].Get<std::string>())));
                    } while (result->NextRow());
                }
            }

            std::unordered_map<uint32, std::pair<std::string, std::string>>
                heirloomDefs;
            if (WorldTableExists("dc_heirloom_definitions"))
            {
                QueryResult result = WorldDatabase.Query(
                    "SELECT item_id, name, icon FROM dc_heirloom_definitions");
                if (result)
                {
                    do
                    {
                        Field* fields = result->Fetch();
                        heirloomDefs.emplace(fields[0].Get<uint32>(),
                            std::make_pair(fields[1].Get<std::string>(),
                                NormalizeIconPath(
                                    fields[2].Get<std::string>())));
                    } while (result->NextRow());
                }
            }

            std::unordered_map<uint32, std::pair<std::string, std::string>>
                titleDefs;
            for (uint32 titleId = 1; titleId < sCharTitlesStore.GetNumRows(); ++titleId)
            {
                CharTitlesEntry const* titleEntry =
                    sCharTitlesStore.LookupEntry(titleId);
                if (!titleEntry)
                    continue;

                std::string name = titleEntry->nameMale[0]
                    ? titleEntry->nameMale[0]
                    : (titleEntry->nameFemale[0]
                        ? titleEntry->nameFemale[0] : "");
                if (name.empty())
                    continue;

                titleDefs.emplace(titleId,
                    std::make_pair(name,
                        std::string("Interface\\Icons\\INV_Scroll_11")));
            }

            bool useCharacterShop = CharacterTableExists("dc_collection_shop") &&
                CharacterColumnExists("dc_collection_shop", "id") &&
                CharacterColumnExists("dc_collection_shop", "collection_type") &&
                CharacterColumnExists("dc_collection_shop", "price_tokens") &&
                CharacterColumnExists("dc_collection_shop", "price_emblems") &&
                CharacterColumnExists("dc_collection_shop", "discount_percent") &&
                CharacterColumnExists("dc_collection_shop", "featured") &&
                CharacterColumnExists("dc_collection_shop", "enabled");

            std::string shopEntryCol;
            if (useCharacterShop)
            {
                if (CharacterColumnExists("dc_collection_shop", "entry_id"))
                    shopEntryCol = "entry_id";
                else if (CharacterColumnExists("dc_collection_shop", "entry"))
                    shopEntryCol = "entry";

                if (shopEntryCol.empty())
                    useCharacterShop = false;
            }

            if (!useCharacterShop)
                shopEntryCol = GetWorldEntryColumn("dc_collection_shop");
            if (shopEntryCol.empty())
                return 0;

            std::string query =
                "SELECT id, collection_type, " + shopEntryCol +
                ", price_tokens, price_emblems, discount_percent, featured "
                "FROM dc_collection_shop ORDER BY id";

            QueryResult result = useCharacterShop
                ? CharacterDatabase.Query(query)
                : WorldDatabase.Query(query);
            if (!result)
                return 0;

            uint32 hash = 5381;
            bool any = false;

            do
            {
                Field* fields = result->Fetch();
                uint32 shopId = fields[0].Get<uint32>();
                uint32 collectionType = fields[1].Get<uint32>();
                uint32 entryId = fields[2].Get<uint32>();
                uint32 priceTokens = fields[3].Get<uint32>();
                uint32 priceEmblems = fields[4].Get<uint32>();
                uint32 discount = fields[5].Get<uint32>();
                bool featured = fields[6].Get<bool>();

                std::string name;
                std::string icon;
                if (collectionType == 1)
                {
                    auto const it = mountDefs.find(entryId);
                    if (it != mountDefs.end())
                    {
                        name = it->second.first;
                        icon = it->second.second;
                    }
                }
                else if (collectionType == 2)
                {
                    auto const it = petDefs.find(entryId);
                    if (it != petDefs.end())
                    {
                        name = it->second.first;
                        icon = it->second.second;
                    }
                }
                else if (collectionType == 4)
                {
                    auto const it = heirloomDefs.find(entryId);
                    if (it != heirloomDefs.end())
                    {
                        name = it->second.first;
                        icon = it->second.second;
                    }
                }
                else if (collectionType == 5)
                {
                    auto const it = titleDefs.find(entryId);
                    if (it != titleDefs.end())
                    {
                        name = it->second.first;
                        icon = it->second.second;
                    }
                }

                hash = MixLocalRevision(hash, shopId);
                hash = MixLocalRevision(hash, collectionType);
                hash = MixLocalRevision(hash, entryId);
                hash = MixLocalRevision(hash, priceTokens);
                hash = MixLocalRevision(hash, priceEmblems);
                hash = MixLocalRevision(hash, discount);
                hash = MixLocalRevision(hash, featured ? 1 : 0);
                hash = MixLocalRevisionString(hash, name);
                hash = MixLocalRevisionString(hash, icon);
                any = true;
            } while (result->NextRow());

            return any ? hash : 0;
        }

        std::string BuildFullCollectionDataJson(CollectionBuckets const& loaded,
            CollectionBuckets const& favorites,
            CollectionCounts const& counts,
            std::map<CollectionType, uint32> const& totals,
            uint32 serverHash, uint32 timestamp, uint8 mountSpeedBonus,
            uint32 nextThreshold, int32 mountsToNext, uint32 totalOwnedItems,
            uint32 transmogOwnedSyncVersion)
        {
            std::string json;
            json.reserve(512 + (static_cast<std::size_t>(totalOwnedItems) * 8));

            json += "{\"bonuses\":{";
            json += "\"mountSpeedBonus\":";
            AppendUnsignedJsonNumber(json, mountSpeedBonus);
            json += ",\"mountsToNext\":";
            AppendSignedJsonNumber(json, mountsToNext);
            json += ",\"nextThreshold\":";
            AppendUnsignedJsonNumber(json, nextThreshold);
            json += "},\"collections\":{";

            bool firstField = true;
            for (CollectionType type : kOwnedCollectionTypesByJsonKey)
            {
                if (type == CollectionType::TRANSMOG)
                    continue;

                if (!firstField)
                    json.push_back(',');
                firstField = false;

                std::size_t const slot = GetCollectionTypeSlot(type);
                AppendJsonKey(json, kCollectionTypeNames[slot]);
                AppendJsonUInt32Array(json, loaded[slot]);
            }

            // Favorite ids per type, beside the owned arrays so those keep their shape.
            // Clients that predate favorites ignore the key. Appearances are listed
            // too (display ids) although their owned list arrives separately.
            json += "},\"favorites\":{";
            firstField = true;
            for (CollectionType type : kOwnedCollectionTypesByJsonKey)
            {
                if (!firstField)
                    json.push_back(',');
                firstField = false;

                std::size_t const slot = GetCollectionTypeSlot(type);
                AppendJsonKey(json, kCollectionTypeNames[slot]);
                AppendJsonUInt32Array(json, favorites[slot]);
            }

            json += "},\"hash\":";
            AppendUnsignedJsonNumber(json, serverHash);
            json += ",\"transmogDeferred\":true";
            json += ",\"ownedSyncVersions\":{\"transmog\":";
            AppendUnsignedJsonNumber(json, transmogOwnedSyncVersion);
            json += "}";
            json += ",\"stats\":{";

            firstField = true;
            for (CollectionType type : kOwnedCollectionTypesByJsonKey)
            {
                if (!firstField)
                    json.push_back(',');
                firstField = false;

                std::size_t const slot = GetCollectionTypeSlot(type);
                AppendJsonKey(json, kCollectionTypeNames[slot]);

                auto totalIt = totals.find(type);
                uint32 const total = totalIt != totals.end() ? totalIt->second : 0;
                AppendCollectionStatsJson(json, counts[slot], total);
            }

            json += "},\"timestamp\":";
            AppendUnsignedJsonNumber(json, timestamp);
            json.push_back('}');
            return json;
        }
    }

    // =======================================================================
    // Configuration
    // =======================================================================
    // Cached mirror of Config::ENABLED, refreshed in CollectionWorldScript::
    // OnAfterConfigLoad (startup and .reload config).
    //
    // Every script hook below gates on this flag, and OnPlayerUpdate fires for
    // every player on every world tick. sConfigMgr->GetOption is not a field
    // read: it does a map lookup, builds an "AC_"-prefixed env var name, and
    // calls getenv() - and negative env lookups are never cached, so that work
    // repeats on every single call. Reading a cached bool instead keeps the
    // per-tick path allocation-free.
    //
    // atomic because creature/map updates may run off the world thread when
    // MapUpdate.Threads > 1; the write happens once, during config load.
    inline std::atomic<bool>& ModuleEnabledFlag()
    {
        static std::atomic<bool> flag{ true };
        return flag;
    }

    inline bool IsModuleEnabled()
    {
        return ModuleEnabledFlag().load(std::memory_order_relaxed);
    }

    namespace Config
    {
        constexpr char const* ENABLED = "DCCollection.Enable";
        constexpr char const* MOUNT_BONUSES_ENABLED = "DCCollection.MountBonuses.Enable";
        constexpr char const* SHOP_ENABLED = "DCCollection.Shop.Enable";
        constexpr char const* WISHLIST_ENABLED = "DCCollection.Wishlist.Enable";
        constexpr char const* WISHLIST_MAX_ITEMS = "DCCollection.Wishlist.MaxItems";
        [[maybe_unused]] constexpr char const* SYNC_INTERVAL = "DCCollection.SyncInterval";

        // Transmog unlock rules
        constexpr char const* TRANSMOG_UNLOCK_ON_CREATE = "DCCollection.Transmog.UnlockOnCreate";
        constexpr char const* TRANSMOG_UNLOCK_ON_EQUIP = "DCCollection.Transmog.UnlockOnEquip";
        constexpr char const* TRANSMOG_UNLOCK_ON_SOULBIND = "DCCollection.Transmog.UnlockOnSoulbind";
        constexpr char const* TRANSMOG_UNLOCK_ON_LOOT = "DCCollection.Transmog.UnlockOnLoot";
        constexpr char const* TRANSMOG_UNLOCK_ON_QUEST_REWARD = "DCCollection.Transmog.UnlockOnQuestReward";
        constexpr char const* TRANSMOG_UNLOCK_ALL_QUEST_REWARDS = "DCCollection.Transmog.UnlockAllQuestRewards";

        // Login scanning (automatic unlock from inventory/bank on login)
        constexpr char const* TRANSMOG_LOGIN_SCAN_ENABLED = "DCCollection.Transmog.LoginScan.Enable";
        constexpr char const* TRANSMOG_LOGIN_SCAN_INCLUDE_BANK = "DCCollection.Transmog.LoginScan.IncludeBank";

        // Session notification deduplication (prevent spam from multiple events)
        [[maybe_unused]] constexpr char const* TRANSMOG_SESSION_NOTIFICATION_DEDUP = "DCCollection.Transmog.SessionNotificationDedup";

        // Quality filtering
        [[maybe_unused]] constexpr char const* TRANSMOG_MIN_QUALITY = "DCCollection.Transmog.MinQuality";

        // Paging: number of transmog items returned per slot page.
        // Higher values reduce message spam; keep reasonable to avoid overly large addon payloads.
        [[maybe_unused]] constexpr char const* TRANSMOG_SLOT_ITEMS_PAGE_SIZE = "DCCollection.Transmog.SlotItemsPageSize";

        // Legacy import (scan items owned by old characters)
        constexpr char const* TRANSMOG_LEGACY_IMPORT_ENABLED = "DCCollection.Transmog.LegacyImport.Enable";
        constexpr char const* TRANSMOG_LEGACY_IMPORT_INCLUDE_BANK = "DCCollection.Transmog.LegacyImport.IncludeBank";
        constexpr char const* TRANSMOG_LEGACY_IMPORT_REQUIRE_SOULBOUND = "DCCollection.Transmog.LegacyImport.RequireSoulbound";

        // When enabled, characters will be granted the account-wide collection entries
        // (so mounts/companions/titles are usable in the default Blizzard UI).
        constexpr char const* SYNC_TO_CHARACTER_ON_LOGIN = "DCCollection.Accountwide.SyncToCharacterOnLogin";

        // Performance: defer + batch the login sync to avoid long synchronous work during the login handshake.
        constexpr char const* SYNC_TO_CHARACTER_DELAY_MS = "DCCollection.Accountwide.SyncToCharacterOnLogin.DelayMs";
        constexpr char const* SYNC_TO_CHARACTER_BATCH_SIZE = "DCCollection.Accountwide.SyncToCharacterOnLogin.BatchSize";
        constexpr char const* SYNC_TO_CHARACTER_BATCH_DELAY_MS = "DCCollection.Accountwide.SyncToCharacterOnLogin.BatchDelayMs";

        // Performance: learning many mount/pet spells can update a large amount of achievement criteria.
        // By default these are saved on logout, which can cause a noticeable delay.
        // When enabled, we flush achievement progress once the accountwide sync completes.
        constexpr char const* SYNC_TO_CHARACTER_FLUSH_ACHIEVEMENTS_ON_COMPLETE = "DCCollection.Accountwide.SyncToCharacterOnLogin.FlushAchievementsOnComplete";

        // When enabled, a chat line is sent after the accountwide login sync taught
        // spells or applied titles. Off by default: the sync only changes anything on
        // the first login of a character, and the addon surfaces new items itself.
        constexpr char const* SYNC_TO_CHARACTER_ANNOUNCE = "DCCollection.Accountwide.SyncToCharacterOnLogin.Announce";

        // Optional maintenance: rebuild dc_pet_definitions from local data (item_template + Spell/SummonProperties DBC).
        // This avoids relying on external sources and fixes incorrect placeholder pet_spell_id values.
        constexpr char const* PET_DEFINITIONS_REBUILD_ON_STARTUP = "DCCollection.Pets.RebuildDefinitionsOnStartup";
        constexpr char const* PET_DEFINITIONS_REBUILD_TRUNCATE = "DCCollection.Pets.RebuildDefinitionsOnStartup.Truncate";

        // When rebuilding, prefer pulling the item list from the DB with a WHERE filter (fast) instead
        // of iterating the full in-memory item_template store (~270k rows).
        constexpr char const* PET_DEFINITIONS_REBUILD_USE_DB_ITEM_FILTER = "DCCollection.Pets.RebuildDefinitionsOnStartup.UseDbItemFilter";

        // Optional: also include spell-only minipet summon spells (pet_entry = spellId) if no teaching item exists.
        // Disabled by default; iterates Spell.dbc which can add startup time.
        constexpr char const* PET_DEFINITIONS_REBUILD_INCLUDE_SPELL_ONLY = "DCCollection.Pets.RebuildDefinitionsOnStartup.IncludeSpellOnly";

        // Non-destructive maintenance: fill any missing dc_pet_definitions.display_id (and pet_spell_id)
        // by resolving the companion summon spell -> creature -> CreatureDisplayInfo. Unlike the rebuild
        // above this never inserts/truncates/renames; it only persists model ids so not-yet-collected
        // pets still render in the client 3D preview (GetCompanionInfo only knows owned companions).
        // Idempotent: skips rows that already have a display id. Rows it cannot resolve are logged.
        constexpr char const* PET_DEFINITIONS_BACKFILL_DISPLAY_IDS_ON_STARTUP = "DCCollection.Pets.BackfillDisplayIdsOnStartup";

        // On a pet-definitions request, push SMSG_CREATURE_QUERY_RESPONSE for each
        // resolved pet creature (unsolicited) so the client caches entry->display
        // and Model:SetCreature() can render not-yet-collected pets TEXTURED -- the
        // 3.3.5a client only binds a creature's skin for a creature it has cached
        // (which is why owned companions and common mounts already look right).
        // Best-effort, off by default. If this does not texture them live, the
        // client does not cache unsolicited responses and the DLL native is needed
        // (see Custom/Documentation/Pet_Form_Preview_Texture_Native.md).
        constexpr char const* PET_PREWARM_CREATURE_CACHE = "DCCollection.Pets.PreWarmCreatureCacheOnDefinitions";
    }

    // Currency IDs
    // Reuse the existing ItemUpgrade currency implementation (used by CrossSystem/Seasons).
    // These values intentionally match DarkChaos::ItemUpgrade::CurrencyType.
    constexpr uint32 CURRENCY_TOKEN = 1;     // Upgrade Token
    constexpr uint32 CURRENCY_EMBLEM = 2;    // Artifact Essence

    // Mount speed bonus spell IDs (custom spells in Spell.csv)
    // Range: 300510-300513 (verified free in Spell.csv)
    constexpr uint32 SPELL_MOUNT_SPEED_TIER1 = 300510;  // +2% mount speed (25+ mounts)
    constexpr uint32 SPELL_MOUNT_SPEED_TIER2 = 300511;  // +3% mount speed (50+ mounts)
    constexpr uint32 SPELL_MOUNT_SPEED_TIER3 = 300512;  // +4% mount speed (100+ mounts)
    constexpr uint32 SPELL_MOUNT_SPEED_TIER4 = 300513;  // +5% mount speed (200+ mounts)

    // Mount count thresholds for speed bonuses
    constexpr uint32 MOUNT_THRESHOLD_TIER1 = 25;
    constexpr uint32 MOUNT_THRESHOLD_TIER2 = 50;
    // Mount count thresholds for speed bonuses
    constexpr uint32 MOUNT_THRESHOLD_TIER3 = 100;
    constexpr uint32 MOUNT_THRESHOLD_TIER4 = 200;

    // Forward declarations for helpers defined later in this file
    bool WorldTableExists(std::string const& tableName);
    bool WorldColumnExists(std::string const& tableName, std::string const& columnName);
    std::string const& GetWorldEntryColumn(std::string const& tableName);
    void HandleSummonMount(Player* player, uint32 entryId, bool random);
    void HandleSetTitle(Player* player, uint32 entryId);
    void HandleSummonHeirloom(Player* player, uint32 entryId);
    void HandleUseToy(Player* player, uint32 itemId);
    uint32 FindCompanionSpellIdForItem(uint32 itemId);
    uint32 ResolveCompanionSummonSpellFromSpell(uint32 spellId);
    CharTitlesEntry const* ResolveTitleEntryByAnyKey(uint32 titleKey);

    uint32 FindCompanionItemIdForSpell(uint32 spellId)
    {
        if (uint32 resolvedSpellId = ResolveCompanionSummonSpellFromSpell(spellId))
            spellId = resolvedSpellId;

        // Fully preloaded spellId -> teaching-item map. The old per-spell
        // "WHERE spellid_N = {}" lookup was an UNINDEXED FULL SCAN of
        // item_template (~150k rows on this server); the collection import
        // calls this once per known companion, so a character with a few
        // hundred pets stalled the world thread for ~18 seconds on the first
        // login of a session. One scan up front replaces all of them.
        static std::unordered_map<uint32, uint32> s_companionItemCache;
        static bool s_cacheLoaded = false;

        if (!s_cacheLoaded)
        {
            s_cacheLoaded = true;

            // Companion pets in 3.3.5a are taught by item_template rows with
            // class=15, subclass=2. Keep MIN(entry) semantics when several
            // items teach the same spell.
            if (QueryResult r = WorldDatabase.Query(
                "SELECT entry, spellid_1, spellid_2, spellid_3, spellid_4, spellid_5 "
                "FROM item_template WHERE class = 15 AND subclass = 2"))
            {
                do
                {
                    Field* f = r->Fetch();
                    uint32 entry = f[0].Get<uint32>();
                    for (uint8 i = 1; i <= 5; ++i)
                    {
                        uint32 taughtSpellId = f[i].Get<uint32>();
                        if (!taughtSpellId)
                            continue;

                        auto [it, inserted] = s_companionItemCache.try_emplace(taughtSpellId, entry);
                        if (!inserted && entry < it->second)
                            it->second = entry;
                    }
                } while (r->NextRow());
            }

            LOG_INFO("module.dc", "DC-Collection: companion teaching-item map preloaded ({} spells)",
                s_companionItemCache.size());
        }

        auto it = s_companionItemCache.find(spellId);
        return it != s_companionItemCache.end() ? it->second : 0;
    }

    // ------------------------------------------------------------------
    // Item -> source index (boss drop / vendor / quest / any drop).
    //
    // The old buildSourceForItem ran up to FOUR per-item WorldDatabase
    // queries; SendDefinitions calls it across every mount/pet with a blank
    // stored source, so one cold definitions request could fire thousands of
    // synchronous world queries in a single tick. This preloads the same
    // static world tables ONCE and answers every lookup from memory.
    // Editing those tables requires a worldserver restart to reflect here.
    // ------------------------------------------------------------------
    struct ItemSourceDropRow
    {
        std::string name;
        uint32 entry = 0;
        float chance = 0.0f;
    };
    struct ItemSourceVendorRow
    {
        std::string name;
        uint32 entry = 0;
    };
    struct ItemSourceIndex
    {
        std::unordered_map<uint32, ItemSourceDropRow> bossDrop;   // best boss/elite drop
        std::unordered_map<uint32, ItemSourceDropRow> anyDrop;    // best drop of any creature
        std::unordered_map<uint32, ItemSourceVendorRow> vendor;   // first vendor
        std::unordered_map<uint32, uint32> quest;                 // first quest reward
    };

    ItemSourceIndex const& GetItemSourceIndex()
    {
        static ItemSourceIndex s_index;
        static bool s_loaded = false;
        static std::mutex s_mutex;

        std::lock_guard<std::mutex> lock(s_mutex);
        if (s_loaded)
            return s_index;
        s_loaded = true;

        // Creature drops: one scan builds both the boss-only map (rank >= 3 OR
        // the 0x8000 unit_flag) and the any-creature map, keeping the
        // highest-Chance row per item -- matching the old
        // "ORDER BY clt.Chance DESC LIMIT 1" behaviour.
        if (QueryResult r = WorldDatabase.Query(
            "SELECT clt.Item, ct.name, ct.entry, clt.Chance, ct.rank, ct.unit_flags "
            "FROM creature_loot_template clt "
            "JOIN creature_template ct ON ct.lootid = clt.Entry"))
        {
            do
            {
                Field* f = r->Fetch();
                uint32 itemId = f[0].Get<uint32>();
                if (!itemId)
                    continue;

                ItemSourceDropRow row;
                row.name = f[1].Get<std::string>();
                row.entry = f[2].Get<uint32>();
                row.chance = f[3].Get<float>();
                uint32 rank = f[4].Get<uint8>();
                uint32 unitFlags = f[5].Get<uint32>();

                auto anyIt = s_index.anyDrop.find(itemId);
                if (anyIt == s_index.anyDrop.end() || row.chance > anyIt->second.chance)
                    s_index.anyDrop[itemId] = row;

                if (rank >= 3 || (unitFlags & 32768) > 0)
                {
                    auto bossIt = s_index.bossDrop.find(itemId);
                    if (bossIt == s_index.bossDrop.end() || row.chance > bossIt->second.chance)
                        s_index.bossDrop[itemId] = row;
                }
            } while (r->NextRow());
        }

        // Vendors: keep the first vendor seen per item (old query used LIMIT 1
        // with no ORDER BY, so which vendor won was already unspecified).
        if (QueryResult r = WorldDatabase.Query(
            "SELECT nv.item, ct.name, ct.entry "
            "FROM npc_vendor nv "
            "JOIN creature_template ct ON ct.entry = nv.entry"))
        {
            do
            {
                Field* f = r->Fetch();
                int32 signedItemId = f[0].Get<int32>();
                // Negative item id means this row is a reference to another vendor's list, not a real item.
                if (signedItemId <= 0)
                    continue;
                uint32 itemId = uint32(signedItemId);

                ItemSourceVendorRow row;
                row.name = f[1].Get<std::string>();
                row.entry = f[2].Get<uint32>();
                s_index.vendor.try_emplace(itemId, std::move(row));
            } while (r->NextRow());
        }

        // Quest rewards: first quest that grants the item (old query LIMIT 1).
        if (QueryResult r = WorldDatabase.Query(
            "SELECT ID, RewardItem1, RewardItem2, RewardItem3, RewardItem4, "
            "RewardChoiceItemID1, RewardChoiceItemID2, RewardChoiceItemID3, "
            "RewardChoiceItemID4, RewardChoiceItemID5, RewardChoiceItemID6 "
            "FROM quest_template"))
        {
            do
            {
                Field* f = r->Fetch();
                uint32 questId = f[0].Get<uint32>();
                for (uint8 i = 1; i <= 10; ++i)
                {
                    uint32 rewardItem = f[i].Get<uint32>();
                    if (rewardItem)
                        s_index.quest.try_emplace(rewardItem, questId);
                }
            } while (r->NextRow());
        }

        LOG_INFO("module.dc", "DC-Collection: item source index preloaded "
            "(boss={}, any={}, vendor={}, quest={})",
            s_index.bossDrop.size(), s_index.anyDrop.size(),
            s_index.vendor.size(), s_index.quest.size());

        return s_index;
    }

    uint32 FindMountItemIdForSpell(uint32 spellId)
    {
        // Fully preloaded spellId -> teaching-item map (same fix as
        // FindCompanionItemIdForSpell: the per-spell lookup was an unindexed
        // full scan of item_template per uncached spell).
        static std::unordered_map<uint32, uint32> s_mountItemCache;
        static bool s_cacheLoaded = false;

        if (!s_cacheLoaded)
        {
            s_cacheLoaded = true;

            // Mounts are taught by item_template rows with class=15, subclass=5.
            if (QueryResult r = WorldDatabase.Query(
                "SELECT entry, spellid_1, spellid_2, spellid_3, spellid_4, spellid_5 "
                "FROM item_template WHERE class = 15 AND subclass = 5"))
            {
                do
                {
                    Field* f = r->Fetch();
                    uint32 entry = f[0].Get<uint32>();
                    for (uint8 i = 1; i <= 5; ++i)
                    {
                        uint32 taughtSpellId = f[i].Get<uint32>();
                        if (!taughtSpellId)
                            continue;

                        auto [it, inserted] = s_mountItemCache.try_emplace(taughtSpellId, entry);
                        if (!inserted && entry < it->second)
                            it->second = entry;
                    }
                } while (r->NextRow());
            }

            LOG_INFO("module.dc", "DC-Collection: mount teaching-item map preloaded ({} spells)",
                s_mountItemCache.size());
        }

        auto it = s_mountItemCache.find(spellId);
        return it != s_mountItemCache.end() ? it->second : 0;
    }

    bool IsCompanionSpell(SpellInfo const* spellInfo)
    {
        if (!spellInfo)
            return false;

        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
        {
            // WotLK non-combat pets can be summoned via SPELL_EFFECT_SUMMON or SPELL_EFFECT_SUMMON_PET
            // with SummonProperties Type = MINIPET.
            if (spellInfo->Effects[i].Effect != SPELL_EFFECT_SUMMON &&
                spellInfo->Effects[i].Effect != SPELL_EFFECT_SUMMON_PET)
                continue;

            SummonPropertiesEntry const* properties = sSummonPropertiesStore.LookupEntry(spellInfo->Effects[i].MiscValueB);
            if (properties && properties->Type == SUMMON_TYPE_MINIPET)
                return true;
        }
        return false;
    }

    // Item-context-only tolerant companion resolver.
    //
    // IsCompanionSpell() (above) is intentionally STRICT (requires a resolvable
    // SummonProperties Type == MINIPET) because it is also used to disambiguate
    // mount-vs-pet over the player's RAW learned-spell stream (account import,
    // OnPlayerLearnSpell) and as a store-wide filter -- broadening it there would
    // misclassify guardians/totems/vehicles/water-elemental as companion pets.
    //
    // This helper is ONLY called from inside a proven companion-item context
    // (item_template Class == 15 && SubClass == 2), so the misclassification
    // surface is already bounded to the companion subclass. It accepts a
    // SPELL_EFFECT_SUMMON / SPELL_EFFECT_SUMMON_PET effect whose creature
    // MiscValue resolves to a real CreatureTemplate with a valid model, even when
    // the SummonProperties row is missing/zero/unresolvable -- which is exactly
    // how valid classic companions present on this level-255 custom DBC (the
    // strict MINIPET gate rejects all of them uniformly). A MINIPET property is
    // preferred and wins immediately; a clearly-non-companion property type
    // (PET/GUARDIAN/MINION/TOTEM/GUARDIAN2/VEHICLE*/LIGHTWELL/JEEVES) is still
    // rejected so a teaching item that happens to cast such a summon is not
    // misfiled. Returns true if any acceptable companion summon effect is found.
    bool ItemContextIsCompanionSummonSpell(SpellInfo const* spellInfo)
    {
        if (!spellInfo)
            return false;

        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
        {
            if (spellInfo->Effects[i].Effect != SPELL_EFFECT_SUMMON &&
                spellInfo->Effects[i].Effect != SPELL_EFFECT_SUMMON_PET)
                continue;

            uint32 const creatureId = static_cast<uint32>(spellInfo->Effects[i].MiscValue);
            if (!creatureId)
                continue;

            // Reject summon types that are never non-combat companions. A missing
            // (nullptr) or NONE/WILD property is ACCEPTED -- that is the relaxation
            // for the custom DBC where companion SummonProperties are unresolvable.
            SummonPropertiesEntry const* properties =
                sSummonPropertiesStore.LookupEntry(spellInfo->Effects[i].MiscValueB);
            if (properties &&
                properties->Type != SUMMON_TYPE_MINIPET &&
                properties->Type != SUMMON_TYPE_NONE &&
                properties->Type != SUMMON_TYPE_WILD2 &&
                properties->Type != SUMMON_TYPE_WILD3)
                continue;

            // Require the summoned creature to actually exist with a valid model;
            // this rejects DUMMY/SCRIPT teaching spells that carry no real summon.
            CreatureTemplate const* cInfo = sObjectMgr->GetCreatureTemplate(creatureId);
            if (cInfo && cInfo->GetFirstValidModel())
                return true;
        }
        return false;
    }

    uint32 ResolveCompanionSummonSpellFromSpell(uint32 spellId)
    {
        if (!spellId)
            return 0;

        std::vector<uint32> toVisit;
        toVisit.push_back(spellId);

        std::unordered_set<uint32> visited;
        visited.reserve(16);

        while (!toVisit.empty())
        {
            uint32 spellIdToCheck = toVisit.back();
            toVisit.pop_back();

            if (!spellIdToCheck || visited.find(spellIdToCheck) != visited.end())
                continue;

            visited.insert(spellIdToCheck);

            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellIdToCheck);
            if (!spellInfo)
                continue;

            if (IsCompanionSpell(spellInfo))
                return spellIdToCheck;

            for (uint8 eff = 0; eff < MAX_SPELL_EFFECTS; ++eff)
            {
                SpellEffectInfo const& effect = spellInfo->Effects[eff];
                if (effect.Effect != SPELL_EFFECT_LEARN_SPELL &&
                    effect.Effect != SPELL_EFFECT_LEARN_PET_SPELL &&
                    effect.Effect != SPELL_EFFECT_TRIGGER_SPELL)
                    continue;

                uint32 nextSpellId = effect.TriggerSpell;
                if (!nextSpellId && effect.MiscValue > 0)
                    nextSpellId = static_cast<uint32>(effect.MiscValue);

                if (nextSpellId && visited.find(nextSpellId) == visited.end())
                    toVisit.push_back(nextSpellId);
            }
        }

        return 0;
    }

    void RebuildPetDefinitionsFromLocalData()
    {
        if (!WorldTableExists("dc_pet_definitions"))
        {
            LOG_WARN("module.dc", "DC-Collection: dc_pet_definitions missing; skipping pet definition rebuild.");
            return;
        }

        bool truncate = sConfigMgr->GetOption<bool>(Config::PET_DEFINITIONS_REBUILD_TRUNCATE, false);
        if (truncate)
        {
            WorldDatabase.Execute("TRUNCATE TABLE dc_pet_definitions");
        }

        uint32 insertedOrUpdated = 0;
        uint32 skippedNoSpell = 0;
        uint32 spellOnlyInsertedOrUpdated = 0;

        auto rebuildFromItemId = [&](uint32 itemId)
        {
            if (!itemId)
                return;

            ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(itemId);
            if (!itemTemplate)
                return;

            if (itemTemplate->Class != 15 || itemTemplate->SubClass != 2)
                return;

            uint32 summonSpellId = FindCompanionSpellIdForItem(itemId);
            if (!summonSpellId)
            {
                ++skippedNoSpell;
                return;
            }

            uint32 creatureId = 0;
            uint32 displayId = 0;
            if (SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(summonSpellId))
            {
                for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
                {
                    if (spellInfo->Effects[i].Effect != SPELL_EFFECT_SUMMON &&
                        spellInfo->Effects[i].Effect != SPELL_EFFECT_SUMMON_PET)
                        continue;

                    // Item context (caller already enforced Class==15 && SubClass==2):
                    // capture the creature on any non-banned SUMMON; prefer MINIPET.
                    SummonPropertiesEntry const* properties = sSummonPropertiesStore.LookupEntry(spellInfo->Effects[i].MiscValueB);
                    bool const bannedType = properties &&
                        properties->Type != SUMMON_TYPE_MINIPET &&
                        properties->Type != SUMMON_TYPE_NONE &&
                        properties->Type != SUMMON_TYPE_WILD2 &&
                        properties->Type != SUMMON_TYPE_WILD3;
                    if (bannedType || !spellInfo->Effects[i].MiscValue)
                        continue;

                    creatureId = spellInfo->Effects[i].MiscValue;
                    if (properties && properties->Type == SUMMON_TYPE_MINIPET)
                        break;
                }
            }

            if (creatureId)
            {
                if (CreatureTemplate const* cInfo = sObjectMgr->GetCreatureTemplate(creatureId))
                {
                    if (CreatureModel const* m = cInfo->GetFirstValidModel())
                        displayId = m->CreatureDisplayID;
                }
            }

            std::string name = itemTemplate->Name1;
            WorldDatabase.EscapeString(name);

            uint32 rarity = std::min<uint32>(itemTemplate->Quality, 4u);

            WorldDatabase.Execute(
                "INSERT INTO dc_pet_definitions (pet_entry, name, pet_type, pet_spell_id, rarity, display_id) "
                "VALUES ({}, '{}', 'companion', {}, {}, {}) "
                "ON DUPLICATE KEY UPDATE name = VALUES(name), pet_type = VALUES(pet_type), pet_spell_id = VALUES(pet_spell_id), rarity = VALUES(rarity), display_id = VALUES(display_id)",
                itemId,
                name,
                summonSpellId,
                rarity,
                displayId);

            ++insertedOrUpdated;
        };

        bool useDbFilter = sConfigMgr->GetOption<bool>(Config::PET_DEFINITIONS_REBUILD_USE_DB_ITEM_FILTER, true);
        if (useDbFilter)
        {
            QueryResult r = WorldDatabase.Query(
                "SELECT entry FROM item_template WHERE class = 15 AND subclass = 2");

            if (r)
            {
                do
                {
                    uint32 itemId = r->Fetch()[0].Get<uint32>();
                    rebuildFromItemId(itemId);
                } while (r->NextRow());
            }
        }
        else
        {
            // Slowest mode (still disabled unless rebuild is enabled): iterate full item_template store.
            ItemTemplateContainer const* items = sObjectMgr->GetItemTemplateStore();
            if (items)
            {
                for (auto const& [entry, itemTemplate] : *items)
                {
                    (void)entry;
                    if (itemTemplate.Class != 15 || itemTemplate.SubClass != 2)
                        continue;
                    rebuildFromItemId(itemTemplate.ItemId);
                }
            }
        }

        // Optional: include spell-only minipets (pet_entry = summon spellId) if no teaching item exists.
        if (sConfigMgr->GetOption<bool>(Config::PET_DEFINITIONS_REBUILD_INCLUDE_SPELL_ONLY, false))
        {
            for (SpellEntry const* spellEntry : sSpellStore)
            {
                if (!spellEntry)
                    continue;

                uint32 spellId = spellEntry->Id;
                if (!spellId)
                    continue;

                SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
                if (!IsCompanionSpell(spellInfo))
                    continue;

                // Skip spells that already have a teaching item.
                if (FindCompanionItemIdForSpell(spellId))
                    continue;

                uint32 creatureId = 0;
                uint32 displayId = 0;
                for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
                {
                    if (spellInfo->Effects[i].Effect != SPELL_EFFECT_SUMMON &&
                        spellInfo->Effects[i].Effect != SPELL_EFFECT_SUMMON_PET)
                        continue;

                    SummonPropertiesEntry const* properties = sSummonPropertiesStore.LookupEntry(spellInfo->Effects[i].MiscValueB);
                    if (!properties || properties->Type != SUMMON_TYPE_MINIPET)
                        continue;

                    creatureId = spellInfo->Effects[i].MiscValue;
                    break;
                }

                if (creatureId)
                {
                    if (CreatureTemplate const* cInfo = sObjectMgr->GetCreatureTemplate(creatureId))
                    {
                        if (CreatureModel const* m = cInfo->GetFirstValidModel())
                            displayId = m->CreatureDisplayID;
                    }
                }

                std::string name;
                if (spellInfo && spellInfo->SpellName[0])
                    name = spellInfo->SpellName[0];
                WorldDatabase.EscapeString(name);

                WorldDatabase.Execute(
                    "INSERT INTO dc_pet_definitions (pet_entry, name, pet_type, pet_spell_id, rarity, display_id) "
                    "VALUES ({}, '{}', 'companion', {}, 0, {}) "
                    "ON DUPLICATE KEY UPDATE name = VALUES(name), pet_type = VALUES(pet_type), pet_spell_id = VALUES(pet_spell_id), display_id = VALUES(display_id)",
                    spellId,
                    name,
                    spellId,
                    displayId);

                ++spellOnlyInsertedOrUpdated;
            }
        }

        LOG_INFO(
            "module",
            "DC-Collection: Pet definition rebuild complete ({} item rows inserted/updated, {} companion items skipped: no summon spell, {} spell-only rows inserted/updated).",
            insertedOrUpdated,
            skippedNoSpell,
            spellOnlyInsertedOrUpdated);
    }

    uint32 FindCompanionSpellIdForItem(uint32 itemId)
    {
        if (!itemId)
            return 0;

        ItemTemplate const* proto = sObjectMgr->GetItemTemplate(itemId);
        if (!proto)
            return 0;

        // Prefer an item spell that is itself the summon spell.
        for (uint8 i = 0; i < MAX_ITEM_PROTO_SPELLS; ++i)
        {
            uint32 spellId = proto->Spells[i].SpellId;
            if (!spellId)
                continue;

            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
            // Item context (this is a teaching item): tolerate companions whose
            // SummonProperties are missing/unresolvable on the custom 255 DBC.
            if (ItemContextIsCompanionSummonSpell(spellInfo))
                return spellId;

            // Many companion "teaching" items cast a spell that teaches the real summon spell.
            // In that case, look for LEARN_* effects and return the taught spell if it's a companion summon.
            if (spellInfo)
            {
                for (uint8 eff = 0; eff < MAX_SPELL_EFFECTS; ++eff)
                {
                    if (spellInfo->Effects[eff].Effect != SPELL_EFFECT_LEARN_SPELL &&
                        spellInfo->Effects[eff].Effect != SPELL_EFFECT_LEARN_PET_SPELL)
                        continue;

                    uint32 taughtSpellId = spellInfo->Effects[eff].TriggerSpell;
                    if (!taughtSpellId)
                        continue;

                    if (SpellInfo const* taughtInfo = sSpellMgr->GetSpellInfo(taughtSpellId))
                    {
                        if (ItemContextIsCompanionSummonSpell(taughtInfo))
                            return taughtSpellId;
                    }
                }
            }
        }

        // Fallback: If this is explicitly a companion item (Class 15, Subclass 2),
        // only return a spell that actually resolves to a companion summon.
        // Important: many DBs store a generic placeholder (e.g. 55884 "Learning") in spellid_1,
        // so returning the first non-zero spell here can produce bogus/"unknown" companions.
        if (proto->Class == 15 && proto->SubClass == 2)
        {
            // Tolerant BFS over each item spell's LEARN/TRIGGER chain, accepting the
            // first spell that is an item-context companion summon (missing/zero
            // SummonProperties allowed). This intentionally does NOT return the
            // generic 55884 "Learning" placeholder, because that spell carries no
            // SUMMON-with-real-creature effect and so fails the predicate.
            for (uint8 i = 0; i < MAX_ITEM_PROTO_SPELLS; ++i)
            {
                uint32 const rootSpellId = proto->Spells[i].SpellId;
                if (!rootSpellId)
                    continue;

                std::vector<uint32> toVisit;
                toVisit.push_back(rootSpellId);
                std::unordered_set<uint32> visited;
                visited.reserve(16);

                while (!toVisit.empty())
                {
                    uint32 const spellIdToCheck = toVisit.back();
                    toVisit.pop_back();

                    if (!spellIdToCheck || visited.find(spellIdToCheck) != visited.end())
                        continue;
                    visited.insert(spellIdToCheck);

                    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellIdToCheck);
                    if (!spellInfo)
                        continue;

                    if (ItemContextIsCompanionSummonSpell(spellInfo))
                        return spellIdToCheck;

                    for (uint8 eff = 0; eff < MAX_SPELL_EFFECTS; ++eff)
                    {
                        SpellEffectInfo const& effect = spellInfo->Effects[eff];
                        if (effect.Effect != SPELL_EFFECT_LEARN_SPELL &&
                            effect.Effect != SPELL_EFFECT_LEARN_PET_SPELL &&
                            effect.Effect != SPELL_EFFECT_TRIGGER_SPELL)
                            continue;

                        uint32 nextSpellId = effect.TriggerSpell;
                        if (!nextSpellId && effect.MiscValue > 0)
                            nextSpellId = static_cast<uint32>(effect.MiscValue);

                        if (nextSpellId && visited.find(nextSpellId) == visited.end())
                            toVisit.push_back(nextSpellId);
                    }
                }
            }
        }

        return 0;
    }

    // Surgical, non-destructive maintenance: fill in dc_pet_definitions.display_id (and the
    // resolved pet_spell_id) for rows that are missing it, so the client's 3D preview has a
    // stable CreatureDisplayInfo id to render even for not-yet-collected pets (the client's
    // GetCompanionInfo only knows owned companions). Unlike RebuildPetDefinitionsFromLocalData
    // this never inserts rows, never truncates, and never overwrites curated name/source/rarity --
    // it only resolves and persists the model id. It reuses the exact runtime resolution chain
    // (teaching item -> companion summon spell -> SPELL_EFFECT_SUMMON creature -> first valid
    // creature model). Rows it cannot resolve are logged so the few genuinely-broken definitions
    // can be fixed by hand. Idempotent: only touches rows whose display id is still 0/NULL.
    void BackfillPetDisplayIds()
    {
        if (!WorldTableExists("dc_pet_definitions"))
        {
            LOG_WARN("module.dc", "DC-Collection: dc_pet_definitions missing; skipping pet display-id backfill.");
            return;
        }

        // Resolve the actual column names (schema varies across deployments).
        std::string entryCol = WorldColumnExists("dc_pet_definitions", "pet_entry") ? "pet_entry" : "";
        if (entryCol.empty() && WorldColumnExists("dc_pet_definitions", "item_id"))
            entryCol = "item_id";

        std::string displayCol;
        if (WorldColumnExists("dc_pet_definitions", "display_id"))
            displayCol = "display_id";
        else if (WorldColumnExists("dc_pet_definitions", "displayId"))
            displayCol = "displayId";

        if (entryCol.empty() || displayCol.empty())
        {
            LOG_WARN("module.dc",
                "DC-Collection: pet display-id backfill skipped (missing entry/display column; entry='{}', display='{}').",
                entryCol, displayCol);
            return;
        }

        std::string spellCol;
        if (WorldColumnExists("dc_pet_definitions", "pet_spell_id"))
            spellCol = "pet_spell_id";
        else if (WorldColumnExists("dc_pet_definitions", "spell_id"))
            spellCol = "spell_id";
        else if (WorldColumnExists("dc_pet_definitions", "spellId"))
            spellCol = "spellId";

        bool const entryIsItemId = (entryCol == "pet_entry" || entryCol == "item_id");

        // Prefer a curated/stored summon spell when present (authoritative).
        std::string const spellSel = spellCol.empty() ? std::string("0") : spellCol;

        // Only touch rows that still lack a display id.
        QueryResult r = WorldDatabase.Query(
            "SELECT {}, name, {} FROM dc_pet_definitions WHERE {} = 0 OR {} IS NULL",
            entryCol, spellSel, displayCol, displayCol);
        if (!r)
        {
            LOG_INFO("module.dc",
                "DC-Collection: pet display-id backfill: nothing to do (every row already has a display id).");
            return;
        }

        uint32 resolved = 0;
        uint32 unresolved = 0;
        std::string unresolvedList;

        do
        {
            Field* f = r->Fetch();
            uint32 const raw = f[0].Get<uint32>();
            std::string const name = f[1].Get<std::string>();
            uint32 const storedSpell = f[2].Get<uint32>();

            uint32 itemId = entryIsItemId ? raw : 0;
            uint32 spellId = entryIsItemId ? 0 : raw;

            // Prefer a curated/stored summon spell (authoritative); otherwise
            // resolve from the teaching item / legacy spell entry.
            if (storedSpell)
                spellId = storedSpell;
            else if (itemId)
                spellId = FindCompanionSpellIdForItem(itemId);
            else if (spellId)
                spellId = ResolveCompanionSummonSpellFromSpell(spellId);

            uint32 creatureId = 0;
            if (SpellInfo const* spellInfo = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr)
            {
                for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
                {
                    if (spellInfo->Effects[i].Effect != SPELL_EFFECT_SUMMON &&
                        spellInfo->Effects[i].Effect != SPELL_EFFECT_SUMMON_PET)
                        continue;

                    creatureId = spellInfo->Effects[i].MiscValue;

                    // Prefer (and stop on) a true minipet summon; otherwise keep the first summon found.
                    SummonPropertiesEntry const* properties =
                        sSummonPropertiesStore.LookupEntry(spellInfo->Effects[i].MiscValueB);
                    if (properties && properties->Type == SUMMON_TYPE_MINIPET)
                        break;
                }
            }

            uint32 displayId = 0;
            if (creatureId)
            {
                if (CreatureTemplate const* cInfo = sObjectMgr->GetCreatureTemplate(creatureId))
                {
                    if (CreatureModel const* m = cInfo->GetFirstValidModel())
                        displayId = m->CreatureDisplayID;
                }
            }

            if (!displayId)
            {
                ++unresolved;
                if (unresolvedList.size() < 4000)
                {
                    if (!unresolvedList.empty())
                        unresolvedList += ", ";
                    unresolvedList += std::to_string(raw) + " (" + name + ")";
                }
                continue;
            }

            // Persist the model id; also fill the resolved summon spell when that column is empty.
            WorldDatabase.Execute(
                "UPDATE dc_pet_definitions SET {} = {} WHERE {} = {}",
                displayCol, displayId, entryCol, raw);

            if (!spellCol.empty() && spellId)
            {
                WorldDatabase.Execute(
                    "UPDATE dc_pet_definitions SET {} = {} WHERE {} = {} AND ({} = 0 OR {} IS NULL)",
                    spellCol, spellId, entryCol, raw, spellCol, spellCol);
            }

            ++resolved;
        } while (r->NextRow());

        LOG_INFO("module.dc",
            "DC-Collection: pet display-id backfill complete: {} resolved & persisted, {} unresolved.",
            resolved, unresolved);

        if (unresolved)
        {
            LOG_WARN("module.dc",
                "DC-Collection: {} pet definition(s) have no resolvable model (3D preview will be blank for "
                "not-owned pets). Fix the teaching item/summon spell or set display_id manually -> {}",
                unresolved, unresolvedList);
        }
    }

    // Push a SMSG_CREATURE_QUERY_RESPONSE for one creature to a session, unsolicited,
    // to pre-populate the client's creature cache (entry -> name + display ids).
    // Field order mirrors WorldSession::HandleCreatureQueryOpcode so the client parses
    // it identically. This is what lets Model:SetCreature(entry) render TEXTURED for a
    // not-yet-collected pet (the client binds the skin only for a cached creature).
    void SendCreatureQueryResponseTo(WorldSession* session, uint32 entry, CreatureTemplate const* ci)
    {
        if (!session || !ci)
            return;

        std::string name = ci->Name;
        std::string title = ci->SubName;

        LocaleConstant loc_idx = session->GetSessionDbLocaleIndex();
        if (loc_idx >= 0)
        {
            if (CreatureLocale const* cl = sObjectMgr->GetCreatureLocale(entry))
            {
                ObjectMgr::GetLocaleString(cl->Name, loc_idx, name);
                ObjectMgr::GetLocaleString(cl->Title, loc_idx, title);
            }
        }

        WorldPacket data(SMSG_CREATURE_QUERY_RESPONSE, 100);
        data << uint32(entry);
        data << name;
        data << uint8(0) << uint8(0) << uint8(0);                    // name2/3/4 (unused)
        data << title;
        data << ci->IconName;
        data << uint32(ci->type_flags);
        data << uint32(ci->type);
        data << uint32(ci->family);
        data << uint32(ci->rank);
        data << uint32(ci->KillCredit[0]);
        data << uint32(ci->KillCredit[1]);
        for (uint8 i = 0; i < 4; ++i)
        {
            if (CreatureModel const* m = ci->GetModelByIdx(i))
                data << uint32(m->CreatureDisplayID);
            else
                data << uint32(0);
        }
        data << float(ci->ModHealth);
        data << float(ci->ModMana);
        data << uint8(ci->RacialLeader);

        CreatureQuestItemList const* items = sObjectMgr->GetCreatureQuestItemList(entry);
        for (std::size_t i = 0; i < MAX_CREATURE_QUEST_ITEMS; ++i)
            data << (items && i < items->size() ? uint32((*items)[i]) : uint32(0));

        data << uint32(ci->movementId);
        session->SendPacket(&data);
    }

    // Resolve every pet's summoned creature (same chain as BackfillPetDisplayIds) and
    // pre-warm the requesting client's creature cache so SetCreature() renders them
    // textured. Off unless DCCollection.Pets.PreWarmCreatureCacheOnDefinitions = 1.
    // Per-session throttle for the pet creature-cache pre-warm. The client
    // clears its creature cache on every relog, so the pre-warm must run once
    // per session -- but ONLY once. Without this, every pet-definitions request
    // (Pets tab open, login sync, manual refresh) would re-blast ~160
    // creature-query packets, which is both wasteful and a visible load hitch.
    // The entry is dropped on logout (OnPlayerLogout -> ClearPetPrewarmState).
    std::mutex& PetPrewarmMutex()
    {
        static std::mutex m;
        return m;
    }
    std::unordered_set<uint32>& PetPrewarmedGuids()
    {
        static std::unordered_set<uint32> s;
        return s;
    }
    void ClearPetPrewarmState(uint32 guidLow)
    {
        std::lock_guard<std::mutex> lock(PetPrewarmMutex());
        PetPrewarmedGuids().erase(guidLow);
    }

    // The creatures to pre-warm are a pure function of dc_pet_definitions and
    // the spell/creature stores, so resolve the list once. The old code re-ran
    // the full-table query plus the per-row spell resolution synchronously on
    // the world thread for every session (inside the COLL definitions/collection
    // handlers). Same rows, same order, same 400 cap as before.
    std::vector<uint32> const& GetPetPrewarmCreatureIds()
    {
        static std::vector<uint32> s_creatureIds;
        static bool s_loaded = false;

        if (s_loaded || !WorldTableExists("dc_pet_definitions"))
            return s_creatureIds;

        s_loaded = true;

        std::string entryCol = WorldColumnExists("dc_pet_definitions", "pet_entry") ? "pet_entry" : "";
        if (entryCol.empty() && WorldColumnExists("dc_pet_definitions", "item_id"))
            entryCol = "item_id";
        if (entryCol.empty())
            return s_creatureIds;

        std::string spellCol;
        if (WorldColumnExists("dc_pet_definitions", "pet_spell_id"))
            spellCol = "pet_spell_id";
        else if (WorldColumnExists("dc_pet_definitions", "spell_id"))
            spellCol = "spell_id";
        else if (WorldColumnExists("dc_pet_definitions", "spellId"))
            spellCol = "spellId";

        bool const entryIsItemId = (entryCol == "pet_entry" || entryCol == "item_id");

        // Prefer a curated/stored summon spell when present (authoritative).
        std::string const spellSel = spellCol.empty() ? std::string("0") : spellCol;
        QueryResult r = WorldDatabase.Query("SELECT {}, {} FROM dc_pet_definitions", entryCol, spellSel);
        if (!r)
            return s_creatureIds;

        std::unordered_set<uint32> sent;
        uint32 const maxSends = 400;

        do
        {
            Field* f = r->Fetch();
            uint32 const raw = f[0].Get<uint32>();
            uint32 const storedSpell = f[1].Get<uint32>();
            uint32 itemId = entryIsItemId ? raw : 0;
            uint32 spellId = entryIsItemId ? 0 : raw;

            if (storedSpell)
                spellId = storedSpell;
            else if (itemId)
                spellId = FindCompanionSpellIdForItem(itemId);
            else if (spellId)
                spellId = ResolveCompanionSummonSpellFromSpell(spellId);

            uint32 creatureId = 0;
            if (SpellInfo const* spellInfo = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr)
            {
                for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
                {
                    if (spellInfo->Effects[i].Effect != SPELL_EFFECT_SUMMON &&
                        spellInfo->Effects[i].Effect != SPELL_EFFECT_SUMMON_PET)
                        continue;

                    creatureId = spellInfo->Effects[i].MiscValue;

                    SummonPropertiesEntry const* properties =
                        sSummonPropertiesStore.LookupEntry(spellInfo->Effects[i].MiscValueB);
                    if (properties && properties->Type == SUMMON_TYPE_MINIPET)
                        break;
                }
            }

            if (!creatureId || sent.count(creatureId))
                continue;

            if (sObjectMgr->GetCreatureTemplate(creatureId))
            {
                s_creatureIds.push_back(creatureId);
                sent.insert(creatureId);
                if (sent.size() >= maxSends)
                    break;
            }
        } while (r->NextRow());

        return s_creatureIds;
    }

    void PreWarmPetCreatureCache(Player* player)
    {
        if (!player || !player->GetSession())
            return;
        if (!sConfigMgr->GetOption<bool>(Config::PET_PREWARM_CREATURE_CACHE, false))
            return;
        if (!WorldTableExists("dc_pet_definitions"))
            return;

        // Fire at most once per client session (see PetPrewarmedGuids above).
        uint32 const guidLow = player->GetGUID().GetCounter();
        {
            std::lock_guard<std::mutex> lock(PetPrewarmMutex());
            if (!PetPrewarmedGuids().insert(guidLow).second)
                return;
        }

        WorldSession* session = player->GetSession();
        uint32 sent = 0;
        for (uint32 creatureId : GetPetPrewarmCreatureIds())
        {
            if (CreatureTemplate const* ci = sObjectMgr->GetCreatureTemplate(creatureId))
            {
                SendCreatureQueryResponseTo(session, creatureId, ci);
                ++sent;
            }
        }

        LOG_DEBUG("module.dc",
            "DC-Collection: pre-warmed {} pet creature(s) into the client cache for {}.",
            sent, player->GetName());
    }

    // Forward declarations used by early migration helpers.
    uint32 GetItemDisplayId(ItemTemplate const* proto);
    bool IsItemEligibleForTransmogUnlock(ItemTemplate const* proto);
    bool CharacterTableExists(std::string const& tableName);
    // CharacterColumnExists is defined in CollectionCore.cpp and declared in dc_addon_collection.h

    bool CharacterColumnTypeContains(std::string const& tableName, std::string const& columnName, std::string_view needle)
    {
        if (!CharacterTableExists(tableName))
            return false;

        QueryResult result = CharacterDatabase.Query("SHOW COLUMNS FROM `{}` LIKE '{}'", tableName, columnName);
        if (!result)
            return false;

        Field* fields = result->Fetch();
        std::string type = fields[1].Get<std::string>();
        return type.find(needle) != std::string::npos;
    }

    bool WishlistCollectionTypeIsEnum()
    {
        static bool checked = false;
        static bool isEnum = false;
        if (!checked)
        {
            isEnum = CharacterColumnTypeContains("dc_collection_wishlist", "collection_type", "enum(");
            checked = true;
        }
        return isEnum;
    }

    bool ItemsCollectionTypeIsEnum()
    {
        static bool checked = false;
        static bool isEnum = false;
        if (!checked)
        {
            isEnum = CharacterColumnTypeContains(
                "dc_collection_items", "collection_type", "enum(");
            checked = true;
        }
        return isEnum;
    }

    std::string const& GetItemsCollectionTypeColumnSpec()
    {
        static std::string cached;
        static bool checked = false;
        if (checked)
            return cached;

        checked = true;
        if (!CharacterTableExists("dc_collection_items"))
            return cached;

        QueryResult result = CharacterDatabase.Query(
            "SHOW COLUMNS FROM `dc_collection_items` LIKE 'collection_type'");
        if (!result)
            return cached;

        Field* fields = result->Fetch();
        cached = fields[1].Get<std::string>();
        return cached;
    }

    bool ItemsEnumSpecContainsValue(
        std::string const& enumSpec,
        std::string const& value)
    {
        if (enumSpec.empty() || value.empty())
            return false;

        return enumSpec.find("'" + value + "'") != std::string::npos;
    }

    std::vector<std::string> GetItemsCollectionTypeAliases(CollectionType type)
    {
        switch (type)
        {
            case CollectionType::MOUNT:
                return { "mount", "mounts" };
            case CollectionType::PET:
                return { "pet", "pets", "companion", "companions" };
            case CollectionType::TOY:
                return { "toy", "toys" };
            case CollectionType::HEIRLOOM:
                return { "heirloom", "heirlooms" };
            case CollectionType::TITLE:
                return { "title", "titles" };
            case CollectionType::TRANSMOG:
                return { "transmog", "transmogs", "appearance", "appearances" };
            case CollectionType::ITEM_SET:
                return { "item_set", "itemset", "set", "sets" };
            default:
                return {};
        }
    }

    uint8 ItemsCollectionTypeFromString(std::string const& type)
    {
        if (type.empty())
            return 0;

        if (uint8 baseType = WishlistTypeFromString(type))
            return baseType;

        if (type == "mounts")
            return static_cast<uint8>(CollectionType::MOUNT);
        if (type == "pets" || type == "companion" || type == "companions")
            return static_cast<uint8>(CollectionType::PET);
        if (type == "toys")
            return static_cast<uint8>(CollectionType::TOY);
        if (type == "heirlooms")
            return static_cast<uint8>(CollectionType::HEIRLOOM);
        if (type == "titles")
            return static_cast<uint8>(CollectionType::TITLE);
        if (type == "transmogs" || type == "appearance" || type == "appearances")
            return static_cast<uint8>(CollectionType::TRANSMOG);
        if (type == "item_set" || type == "itemset" || type == "set" || type == "sets")
            return static_cast<uint8>(CollectionType::ITEM_SET);

        return 0;
    }

    bool TryParseOwnedCollectionType(
        Field* field,
        CollectionType& type)
    {
        if (!field)
            return false;

        uint8 typeId = 0;
        if (ItemsCollectionTypeIsEnum())
            typeId = ItemsCollectionTypeFromString(field->Get<std::string>());
        else
            typeId = field->Get<uint8>();

        switch (static_cast<CollectionType>(typeId))
        {
            case CollectionType::MOUNT:
            case CollectionType::PET:
            case CollectionType::HEIRLOOM:
            case CollectionType::TITLE:
            case CollectionType::TRANSMOG:
                type = static_cast<CollectionType>(typeId);
                return true;
            default:
                return false;
        }
    }

    std::string BuildItemsCollectionTypeWhereClause(
        std::string const& columnName,
        CollectionType type)
    {
        std::vector<std::string> aliases = GetItemsCollectionTypeAliases(type);
        std::string const& typeSpec = GetItemsCollectionTypeColumnSpec();
        std::string lowerTypeSpec = typeSpec;
        std::transform(lowerTypeSpec.begin(), lowerTypeSpec.end(), lowerTypeSpec.begin(), ::tolower);

        bool isEnumOrSet =
            lowerTypeSpec.find("enum(") != std::string::npos ||
            lowerTypeSpec.find("set(") != std::string::npos;
        bool isText =
            lowerTypeSpec.find("char") != std::string::npos ||
            lowerTypeSpec.find("text") != std::string::npos;
        bool isNumeric =
            lowerTypeSpec.find("int") != std::string::npos ||
            lowerTypeSpec.find("decimal") != std::string::npos ||
            lowerTypeSpec.find("float") != std::string::npos ||
            lowerTypeSpec.find("double") != std::string::npos ||
            lowerTypeSpec.find("real") != std::string::npos;

        // Numeric schemas must avoid string comparisons to prevent MySQL 1292 truncation warnings.
        if (isNumeric)
            return fmt::format("({} = {})", columnName, static_cast<uint8>(type));

        // ENUM/SET schemas should match only aliases that exist in the actual enum definition.
        if (isEnumOrSet)
        {
            std::vector<std::string> enumAliases;
            enumAliases.reserve(aliases.size());
            for (std::string const& alias : aliases)
                if (ItemsEnumSpecContainsValue(typeSpec, alias))
                    enumAliases.push_back(alias);

            if (!enumAliases.empty())
            {
                std::string clause;
                for (size_t i = 0; i < enumAliases.size(); ++i)
                {
                    if (i == 0)
                        clause = fmt::format("{} = '{}'", columnName, enumAliases[i]);
                    else
                        clause = fmt::format("{} OR {} = '{}'", clause, columnName, enumAliases[i]);
                }

                return fmt::format("({})", clause);
            }

            return fmt::format("({} = {})", columnName, static_cast<uint8>(type));
        }

        // Text schemas can match both numeric-string and alias forms.
        if (isText)
        {
            std::string clause = fmt::format("{} = '{}'", columnName, static_cast<uint8>(type));
            for (std::string const& alias : aliases)
                clause = fmt::format("{} OR {} = '{}'", clause, columnName, alias);
            return fmt::format("({})", clause);
        }

        // Unknown schema: normalize via CHAR cast to avoid truncation warnings on mixed data.
        std::string clause = fmt::format(
            "LOWER(CAST({} AS CHAR)) = '{}'",
            columnName,
            static_cast<uint8>(type));
        for (std::string const& alias : aliases)
            clause = fmt::format(
                "{} OR LOWER(CAST({} AS CHAR)) = '{}'",
                clause,
                columnName,
                alias);

        return fmt::format("({})", clause);
    }

    std::string GetItemsCollectionTypeValueExpr(CollectionType type)
    {
        if (!ItemsCollectionTypeIsEnum())
            return std::to_string(static_cast<uint8>(type));

        std::string const& enumSpec = GetItemsCollectionTypeColumnSpec();
        auto aliases = GetItemsCollectionTypeAliases(type);
        for (std::string const& alias : aliases)
            if (ItemsEnumSpecContainsValue(enumSpec, alias))
                return fmt::format("'{}'", alias);

        return std::to_string(static_cast<uint8>(type));
    }

    std::string const& GetLegacyTitleAccountColumn()
    {
        static std::string cached;
        static bool checked = false;
        if (checked)
            return cached;

        checked = true;
        if (!CharacterTableExists("dc_title_collection"))
            return cached;

        if (CharacterColumnExists("dc_title_collection", "account_id"))
            cached = "account_id";
        else if (CharacterColumnExists("dc_title_collection", "account"))
            cached = "account";

        return cached;
    }

    std::string const& GetLegacyTitleEntryColumn()
    {
        static std::string cached;
        static bool checked = false;
        if (checked)
            return cached;

        checked = true;
        if (!CharacterTableExists("dc_title_collection"))
            return cached;

        if (CharacterColumnExists("dc_title_collection", "title_id"))
            cached = "title_id";
        else if (CharacterColumnExists("dc_title_collection", "entry_id"))
            cached = "entry_id";
        else if (CharacterColumnExists("dc_title_collection", "entry"))
            cached = "entry";
        else if (CharacterColumnExists("dc_title_collection", "item_id"))
            cached = "item_id";
        else if (CharacterColumnExists("dc_title_collection", "id"))
            cached = "id";

        return cached;
    }

    std::string const& GetLegacyTitleGuidColumn()
    {
        static std::string cached;
        static bool checked = false;
        if (checked)
            return cached;

        checked = true;
        if (!CharacterTableExists("dc_title_collection"))
            return cached;

        if (CharacterColumnExists("dc_title_collection", "guid"))
            cached = "guid";
        else if (CharacterColumnExists("dc_title_collection", "player_guid"))
            cached = "player_guid";
        else if (CharacterColumnExists("dc_title_collection", "character_guid"))
            cached = "character_guid";
        else if (CharacterColumnExists("dc_title_collection", "char_guid"))
            cached = "char_guid";
        else if (CharacterColumnExists("dc_title_collection", "char_id"))
            cached = "char_id";
        else if (CharacterColumnExists("dc_title_collection", "character_id"))
            cached = "character_id";

        return cached;
    }

    std::string const& GetCharactersAccountColumn()
    {
        static std::string cached;
        static bool checked = false;
        if (checked)
            return cached;

        checked = true;
        if (!CharacterTableExists("characters"))
            return cached;

        if (CharacterColumnExists("characters", "account"))
            cached = "account";
        else if (CharacterColumnExists("characters", "account_id"))
            cached = "account_id";

        return cached;
    }

    // Builds the schema-variant-aware legacy-title SELECT. Returns an empty
    // string when the legacy table/columns are absent. Shared by the sync
    // LoadLegacyTitleCollection and the async login import chain (which must
    // not run the SELECT on the world thread).
    std::string BuildLegacyTitleCollectionQuery(uint32 accountId)
    {
        if (!CharacterTableExists("dc_title_collection"))
            return std::string();

        std::string const& accountCol = GetLegacyTitleAccountColumn();
        std::string const& entryCol = GetLegacyTitleEntryColumn();
        if (entryCol.empty())
            return std::string();

        if (!accountCol.empty())
        {
            std::string unlockedFilter;
            if (CharacterColumnExists("dc_title_collection", "unlocked"))
                unlockedFilter = " AND unlocked = 1";

            return Acore::StringFormat(
                "SELECT {} FROM dc_title_collection WHERE {} = {}{}",
                entryCol,
                accountCol,
                accountId,
                unlockedFilter);
        }

        std::string const& guidCol = GetLegacyTitleGuidColumn();
        std::string const& charsAccountCol = GetCharactersAccountColumn();
        if (guidCol.empty() || charsAccountCol.empty())
            return std::string();

        std::string unlockedFilter;
        if (CharacterColumnExists("dc_title_collection", "unlocked"))
            unlockedFilter = " AND t.unlocked = 1";

        return Acore::StringFormat(
            "SELECT t.{} FROM dc_title_collection t "
            "INNER JOIN characters c ON c.guid = t.{} "
            "WHERE c.{} = {}{}",
            entryCol,
            guidCol,
            charsAccountCol,
            accountId,
            unlockedFilter);
    }

    std::vector<uint32> LoadLegacyTitleCollection(uint32 accountId)
    {
        std::vector<uint32> items;

        std::string sql = BuildLegacyTitleCollectionQuery(accountId);
        if (sql.empty())
            return items;

        QueryResult result = CharacterDatabase.Query(sql);

        if (result)
        {
            do
            {
                uint32 entryId = result->Fetch()[0].Get<uint32>();
                if (!entryId)
                    continue;

                items.push_back(entryId);
            } while (result->NextRow());
        }

        return items;
    }

    std::string const& GetWishlistIdColumn()
    {
        static std::string cached;
        static bool checked = false;
        if (checked)
            return cached;

        checked = true;
        if (!CharacterTableExists("dc_collection_wishlist"))
            return cached;

        if (CharacterColumnExists("dc_collection_wishlist", "entry_id"))
            cached = "entry_id";
        else if (CharacterColumnExists("dc_collection_wishlist", "entry"))
            cached = "entry";
        else if (CharacterColumnExists("dc_collection_wishlist", "item_id"))
            cached = "item_id";

        if (cached.empty())
            LOG_ERROR("server.loading", "DC-Collection: Character DB table 'dc_collection_wishlist' missing 'entry_id'/'entry'/'item_id' column (schema mismatch).");

        return cached;
    }

    std::string const& GetShopPurchaseIdColumn()
    {
        static std::string cached;
        static bool checked = false;
        if (checked)
            return cached;

        checked = true;
        if (!CharacterTableExists("dc_collection_shop_purchases"))
            return cached;

        if (CharacterColumnExists("dc_collection_shop_purchases", "purchase_id"))
            cached = "purchase_id";
        else if (CharacterColumnExists("dc_collection_shop_purchases", "id"))
            cached = "id";

        return cached;
    }

    std::string const& GetShopPurchaseShopColumn()
    {
        static std::string cached;
        static bool checked = false;
        if (checked)
            return cached;

        checked = true;
        if (!CharacterTableExists("dc_collection_shop_purchases"))
            return cached;

        if (CharacterColumnExists("dc_collection_shop_purchases", "shop_id"))
            cached = "shop_id";
        else if (CharacterColumnExists("dc_collection_shop_purchases", "shop_item_id"))
            cached = "shop_item_id";

        return cached;
    }

    std::string const& GetShopPurchaseCharacterIdColumn()
    {
        static std::string cached;
        static bool checked = false;
        if (checked)
            return cached;

        checked = true;
        if (!CharacterTableExists("dc_collection_shop_purchases"))
            return cached;

        if (CharacterColumnExists("dc_collection_shop_purchases", "character_id"))
            cached = "character_id";
        else if (CharacterColumnExists("dc_collection_shop_purchases", "character_guid"))
            cached = "character_guid";

        return cached;
    }

    std::string const& GetShopPurchaseCharacterNameColumn()
    {
        static std::string cached;
        static bool checked = false;
        if (checked)
            return cached;

        checked = true;
        if (!CharacterTableExists("dc_collection_shop_purchases"))
            return cached;

        if (CharacterColumnExists("dc_collection_shop_purchases", "character_name"))
            cached = "character_name";

        return cached;
    }

    std::string const& GetShopPurchaseTokensColumn()
    {
        static std::string cached;
        static bool checked = false;
        if (checked)
            return cached;

        checked = true;
        if (!CharacterTableExists("dc_collection_shop_purchases"))
            return cached;

        if (CharacterColumnExists("dc_collection_shop_purchases", "cost_tokens"))
            cached = "cost_tokens";
        else if (CharacterColumnExists("dc_collection_shop_purchases", "price_tokens"))
            cached = "price_tokens";

        return cached;
    }

    std::string const& GetShopPurchaseEmblemsColumn()
    {
        static std::string cached;
        static bool checked = false;
        if (checked)
            return cached;

        checked = true;
        if (!CharacterTableExists("dc_collection_shop_purchases"))
            return cached;

        if (CharacterColumnExists("dc_collection_shop_purchases", "cost_emblems"))
            cached = "cost_emblems";
        else if (CharacterColumnExists("dc_collection_shop_purchases", "price_emblems"))
            cached = "price_emblems";

        return cached;
    }

    std::string const& GetShopPurchaseGoldColumn()
    {
        static std::string cached;
        static bool checked = false;
        if (checked)
            return cached;

        checked = true;
        if (!CharacterTableExists("dc_collection_shop_purchases"))
            return cached;

        if (CharacterColumnExists("dc_collection_shop_purchases", "cost_gold"))
            cached = "cost_gold";
        else if (CharacterColumnExists("dc_collection_shop_purchases", "price_gold"))
            cached = "price_gold";

        return cached;
    }

    // Session-static probe cache (caches the NEGATIVE result too, matching the
    // pre-async behaviour: a missing migrations table falls back to the
    // in-memory once-per-session set for the whole world session instead of
    // re-probing on every login).
    bool HasCollectionMigrationsTable()
    {
        static bool checkedTable = false;
        static bool hasMigrationsTable = false;
        if (!checkedTable)
        {
            hasMigrationsTable = CharacterTableExists("dc_collection_migrations");
            checkedTable = true;
        }
        return hasMigrationsTable;
    }

    // Fallback gate used when dc_collection_migrations is absent: run the
    // legacy transmog import once per server session per account.
    bool ShouldRunTransmogLegacyImportSessionFallback(uint32 accountId)
    {
        static std::unordered_set<uint32> importedThisSession;
        return importedThisSession.insert(accountId).second;
    }

    // =======================================================================
    // Login preload
    // =======================================================================

    // What a character's first login reads from the database, loaded on the database threads when the account
    // authenticates (CollectionAccountScript), i.e. while the player is still at the character list. The login
    // finds it here; whatever has not arrived yet is read on the spot, as it always was. World thread only.
    struct AccountLoginPreload
    {
        std::optional<std::vector<uint32>> petEntries;  // dc_collection_items pet rows, as stored
        bool legacyImportNotDone = false;               // no legacy_transmog_import_v1 row when it was read
    };

    std::unordered_map<uint32, AccountLoginPreload> s_AccountLoginPreloads;

    // Accounts whose legacy pet rows were migrated, and accounts whose legacy transmog import is recorded as
    // done. Neither comes undone while the server runs, so neither is read again for the account.
    std::unordered_set<uint32> s_PetRowsMigratedAccounts;
    std::unordered_set<uint32> s_LegacyImportDoneAccounts;

    std::string BuildPetRowsQuery(uint32 accountId)
    {
        std::string const itemsEntryCol = GetCharEntryColumn("dc_collection_items");
        if (itemsEntryCol.empty())
            return std::string();

        return Acore::StringFormat(
            "SELECT {} FROM dc_collection_items "
            "WHERE account_id = {} AND {} AND unlocked = 1",
            itemsEntryCol, accountId, BuildItemsCollectionTypeWhereClause("collection_type", CollectionType::PET));
    }

    std::vector<uint32> ReadPetRows(QueryResult const& result)
    {
        std::vector<uint32> entries;
        if (result)
        {
            do
            {
                entries.push_back(result->Fetch()[0].Get<uint32>());
            } while (result->NextRow());
        }

        return entries;
    }

    // The account's pet rows for the legacy-row migration: the preloaded ones if they arrived, read now if not
    std::vector<uint32> TakePetRows(uint32 accountId)
    {
        auto const it = s_AccountLoginPreloads.find(accountId);
        if (it != s_AccountLoginPreloads.end() && it->second.petEntries)
        {
            std::vector<uint32> entries = std::move(*it->second.petEntries);
            it->second.petEntries.reset();
            return entries;
        }

        std::string const sql = BuildPetRowsQuery(accountId);
        if (sql.empty())
            return {};

        return ReadPetRows(CharacterDatabase.Query(sql));
    }

    std::string BuildLegacyImportDoneQuery(uint32 accountId)
    {
        return Acore::StringFormat(
            "SELECT 1 FROM dc_collection_migrations "
            "WHERE account_id = {} AND migration_key = 'legacy_transmog_import_v1' LIMIT 1",
            accountId);
    }

    void PreloadAccountImportData(uint32 accountId)
    {
        if (!s_PetRowsMigratedAccounts.count(accountId))
        {
            std::string const sql = BuildPetRowsQuery(accountId);
            if (!sql.empty())
            {
                DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql)
                    .WithCallback([accountId](QueryResult result)
                {
                    // A login that got here first has read the rows itself
                    if (!s_PetRowsMigratedAccounts.count(accountId))
                        s_AccountLoginPreloads[accountId].petEntries = ReadPetRows(result);
                }));
            }
        }

        if (sConfigMgr->GetOption<bool>(Config::TRANSMOG_LEGACY_IMPORT_ENABLED, true) &&
            HasCollectionMigrationsTable() && !s_LegacyImportDoneAccounts.count(accountId))
        {
            DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(BuildLegacyImportDoneQuery(accountId))
                .WithCallback([accountId](QueryResult result)
            {
                if (result)
                    s_LegacyImportDoneAccounts.insert(accountId);
                else if (!s_LegacyImportDoneAccounts.count(accountId))
                    s_AccountLoginPreloads[accountId].legacyImportNotDone = true;
            }));
        }
    }

    // One-time gate of the legacy transmog import: the persistent migration flag where the table exists,
    // otherwise the once-per-session set. The flag is preloaded when the account authenticates; a login that
    // finds no answer yet reads it on the spot.
    bool ShouldRunTransmogLegacyImport(uint32 accountId)
    {
        if (!sConfigMgr->GetOption<bool>(Config::TRANSMOG_LEGACY_IMPORT_ENABLED, true))
            return false;

        if (!HasCollectionMigrationsTable())
            return ShouldRunTransmogLegacyImportSessionFallback(accountId);

        if (s_LegacyImportDoneAccounts.count(accountId))
            return false;

        // Read as not done when the account authenticated; the import that follows records it
        auto const it = s_AccountLoginPreloads.find(accountId);
        if (it != s_AccountLoginPreloads.end() && it->second.legacyImportNotDone)
        {
            it->second.legacyImportNotDone = false;
            return true;
        }

        if (!CharacterDatabase.Query(BuildLegacyImportDoneQuery(accountId)))
            return true;

        s_LegacyImportDoneAccounts.insert(accountId);
        return false;
    }

    void MarkTransmogLegacyImportDone(uint32 accountId)
    {
        if (!HasCollectionMigrationsTable())
            return;

        s_LegacyImportDoneAccounts.insert(accountId);

        CharacterDatabase.Execute(
            "INSERT IGNORE INTO dc_collection_migrations (account_id, migration_key, done, done_at) "
            "VALUES ({}, 'legacy_transmog_import_v1', 1, NOW())",
            accountId);
    }

    // Forward declarations: ensure functions are visible at call sites
    uint32 GetAccountId(Player* player);
    // Note: WorldTableExists is already forward-declared at line 146

    void ImportExistingCollections(Player* player)
    {
        if (!player || !player->GetSession())
            return;

        uint32 accountId = GetAccountId(player);
        if (!accountId)
            return;

        std::string itemsEntryCol = GetCharEntryColumn("dc_collection_items");
        if (itemsEntryCol.empty())
            return;

        std::string const typeMountValue =
            GetItemsCollectionTypeValueExpr(CollectionType::MOUNT);
        std::string const typePetValue =
            GetItemsCollectionTypeValueExpr(CollectionType::PET);
        std::string const typeHeirloomValue =
            GetItemsCollectionTypeValueExpr(CollectionType::HEIRLOOM);
        std::string const typeTitleValue =
            GetItemsCollectionTypeValueExpr(CollectionType::TITLE);

        std::string const petTypeFilter =
            BuildItemsCollectionTypeWhereClause("collection_type", CollectionType::PET);

        // Historical state (already-known spells, owned items, legacy tables)
        // cannot change while a character is offline, and everything gained
        // while online is captured live (OnPlayerLearnSpell, unlock/purchase
        // handlers). The blocking-query scans therefore only need to run once
        // per character per world session; on plain relogs only the in-memory
        // title scan below runs, so switching characters no longer stalls the
        // world thread on MySQL round-trips.
        static std::unordered_set<ObjectGuid::LowType> fullImportDoneThisSession;
        static std::mutex fullImportDoneThisSessionLock;
        bool fullImport = false;
        {
            std::lock_guard<std::mutex> lock(fullImportDoneThisSessionLock);
            fullImport = fullImportDoneThisSession.insert(player->GetGUID().GetCounter()).second;
        }

        auto trans = CharacterDatabase.BeginTransaction();

        // Migrate older PET collection rows that used learned spellIds instead of companion itemIds.
        // If entry_id is not a valid item_template entry, attempt to map it to the teaching item.
        // The rows belong to the account and nothing writes new ones in the old form (pets are stored by
        // item id everywhere), so one pass per account per world session covers every character of it.
        if (fullImport && s_PetRowsMigratedAccounts.insert(accountId).second)
        {
            for (uint32 entryId : TakePetRows(accountId))
            {
                if (sObjectMgr->GetItemTemplate(entryId))
                    continue;

                uint32 mappedItemId = FindCompanionItemIdForSpell(entryId);
                if (!mappedItemId)
                    continue;

                trans->Append(
                    "INSERT IGNORE INTO dc_collection_items "
                    "(account_id, collection_type, {}, source_type, unlocked, acquired_date) "
                    "VALUES ({}, {}, {}, 'IMPORT', 1, NOW())",
                    itemsEntryCol, accountId, typePetValue, mappedItemId);

                trans->Append(
                    "DELETE FROM dc_collection_items WHERE account_id = {} AND {} AND {} = {}",
                    accountId, petTypeFilter, itemsEntryCol, entryId);
            }
        }

        // Import learned mount + companion pet spells into account-wide collections.
        if (fullImport)
        {
            PlayerSpellMap const& spells = player->GetSpellMap();
            for (auto const& spell : spells)
            {
                if (!spell.second || spell.second->State == PLAYERSPELL_REMOVED)
                    continue;

                uint32 spellId = spell.first;
                SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
                if (!spellInfo)
                    continue;

                bool isMount = false;
                uint32 companionSummonSpellId = 0;

                for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
                {
                    if (spellInfo->Effects[i].Effect == SPELL_EFFECT_APPLY_AURA &&
                        (spellInfo->Effects[i].ApplyAuraName == SPELL_AURA_MOUNTED ||
                         spellInfo->Effects[i].ApplyAuraName == SPELL_AURA_MOD_INCREASE_MOUNTED_FLIGHT_SPEED))
                    {
                        isMount = true;
                        break;
                    }
                }

                // Companion pets (non-combat minipets) are reliably detected via SummonProperties (MINIPET)
                // and/or via teaching spells that LEARN the summon spell.
                companionSummonSpellId = ResolveCompanionSummonSpellFromSpell(spellId);

                if (isMount)
                {
                    trans->Append(
                        "INSERT IGNORE INTO dc_collection_items "
                        "(account_id, collection_type, {}, source_type, unlocked, acquired_date) "
                        "VALUES ({}, {}, {}, 'IMPORT', 1, NOW())",
                        itemsEntryCol, accountId, typeMountValue, spellId);
                }
                else if (companionSummonSpellId)
                {
                    uint32 itemId = FindCompanionItemIdForSpell(companionSummonSpellId);
                    if (!itemId)
                        continue;

                    trans->Append(
                        "INSERT IGNORE INTO dc_collection_items "
                        "(account_id, collection_type, {}, source_type, unlocked, acquired_date) "
                        "VALUES ({}, {}, {}, 'IMPORT', 1, NOW())",
                        itemsEntryCol, accountId, typePetValue, itemId);
                }
            }
        }

        // Import heirlooms already owned by the character into account-wide collections.
        // This relies on the custom world table dc_heirloom_definitions (item_id list).
        if (fullImport && WorldTableExists("dc_heirloom_definitions"))
        {
            // World data is static at runtime, so the definition list is loaded
            // once per world session instead of once per login. Built by a function-local static initialiser
            // (thread-safe) and read-only afterwards.
            static std::unordered_set<uint32> const heirloomDefs = []()
            {
                std::unordered_set<uint32> defs;
                if (QueryResult defRes = WorldDatabase.Query("SELECT item_id FROM dc_heirloom_definitions"))
                {
                    do
                    {
                        defs.insert(defRes->Fetch()[0].Get<uint32>());
                    } while (defRes->NextRow());
                }

                return defs;
            }();

            if (!heirloomDefs.empty())
            {
                std::unordered_set<uint32> foundHeirlooms;

                auto considerHeirloomItem = [&](Item* item)
                {
                    if (!item)
                        return;

                    uint32 itemId = item->GetEntry();
                    if (!itemId)
                        return;

                    if (heirloomDefs.find(itemId) == heirloomDefs.end())
                        return;

                    foundHeirlooms.insert(itemId);
                };

                // Equipped slots.
                for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
                    considerHeirloomItem(player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot));

                // Backpack.
                for (uint8 slot = INVENTORY_SLOT_ITEM_START; slot < INVENTORY_SLOT_ITEM_END; ++slot)
                    considerHeirloomItem(player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot));

                // Bags.
                for (uint8 bagSlot = INVENTORY_SLOT_BAG_START; bagSlot < INVENTORY_SLOT_BAG_END; ++bagSlot)
                {
                    if (Bag* bag = player->GetBagByPos(bagSlot))
                        for (uint32 i = 0; i < bag->GetBagSize(); ++i)
                            considerHeirloomItem(bag->GetItemByPos(static_cast<uint8>(i)));
                }

                // Bank slots.
                for (uint8 slot = BANK_SLOT_ITEM_START; slot < BANK_SLOT_ITEM_END; ++slot)
                    considerHeirloomItem(player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot));

                // Bank bags.
                for (uint8 bagSlot = BANK_SLOT_BAG_START; bagSlot < BANK_SLOT_BAG_END; ++bagSlot)
                {
                    if (Bag* bag = player->GetBagByPos(bagSlot))
                        for (uint32 i = 0; i < bag->GetBagSize(); ++i)
                            considerHeirloomItem(bag->GetItemByPos(static_cast<uint8>(i)));
                }

                for (uint32 itemId : foundHeirlooms)
                {
                    trans->Append(
                        "INSERT IGNORE INTO dc_collection_items "
                        "(account_id, collection_type, {}, source_type, unlocked, acquired_date) "
                        "VALUES ({}, {}, {}, 'IMPORT_ITEMSCAN', 1, NOW())",
                        itemsEntryCol, accountId, typeHeirloomValue, itemId);
                }
            }
        }

        // Import earned titles into account-wide collections.
        for (uint32 i = 1; i < sCharTitlesStore.GetNumRows(); ++i)
        {
            CharTitlesEntry const* titleEntry = sCharTitlesStore.LookupEntry(i);
            if (!titleEntry)
                continue;

            if (!player->HasTitle(titleEntry))
                continue;

            trans->Append(
                "INSERT IGNORE INTO dc_collection_items "
                "(account_id, collection_type, {}, source_type, unlocked, acquired_date) "
                "VALUES ({}, {}, {}, 'IMPORT', 1, NOW())",
                itemsEntryCol, accountId, typeTitleValue, titleEntry->ID);
        }

        // PLAYER_CHOSEN_TITLE holds a bit_index, never an ID. Resolving it ID-first
        // imported whichever title happens to have that number as its ID.
        if (uint32 const chosenBitIndex = player->GetUInt32Value(PLAYER_CHOSEN_TITLE))
        {
            for (uint32 i = 1; i < sCharTitlesStore.GetNumRows(); ++i)
            {
                CharTitlesEntry const* chosenTitle = sCharTitlesStore.LookupEntry(i);
                if (!chosenTitle || chosenTitle->bit_index != chosenBitIndex || !player->HasTitle(chosenTitle))
                    continue;

                trans->Append(
                    "INSERT IGNORE INTO dc_collection_items "
                    "(account_id, collection_type, {}, source_type, unlocked, acquired_date) "
                    "VALUES ({}, {}, {}, 'IMPORT_CHOSEN_TITLE', 1, NOW())",
                    itemsEntryCol, accountId, typeTitleValue, chosenTitle->ID);
                break;
            }
        }

        if (fullImport)
        {
            auto legacyTitles = LoadLegacyTitleCollection(accountId);
            for (uint32 legacyTitleKey : legacyTitles)
            {
                CharTitlesEntry const* titleEntry = ResolveTitleEntryByAnyKey(legacyTitleKey);
                if (!titleEntry)
                    continue;

                trans->Append(
                    "INSERT IGNORE INTO dc_collection_items "
                    "(account_id, collection_type, {}, source_type, unlocked, acquired_date) "
                    "VALUES ({}, {}, {}, 'IMPORT_LEGACY_TITLE', 1, NOW())",
                    itemsEntryCol, accountId, typeTitleValue, titleEntry->ID);
            }
        }

        // Import legacy transmog appearances for old characters by scanning owned items.
        // This is intentionally a one-time import per account.
        if (fullImport && ShouldRunTransmogLegacyImport(accountId))
        {
            bool includeBank = sConfigMgr->GetOption<bool>(Config::TRANSMOG_LEGACY_IMPORT_INCLUDE_BANK, true);
            bool requireSoulbound = sConfigMgr->GetOption<bool>(Config::TRANSMOG_LEGACY_IMPORT_REQUIRE_SOULBOUND, false);

            std::vector<AppearanceUnlock> unlocks;

            auto considerItem = [&](Item* item)
            {
                if (!item)
                    return;

                if (requireSoulbound && !item->IsSoulBound())
                    return;

                ItemTemplate const* proto = item->GetTemplate();
                if (!IsItemEligibleForTransmogUnlock(proto))
                    return;

                uint32 displayId = GetItemDisplayId(proto);
                if (!displayId)
                    return;

                unlocks.push_back({ displayId, proto->ItemId, player->GetGUID().GetCounter() });
            };

            // Equipped slots.
            for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
                considerItem(player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot));

            // Backpack.
            for (uint8 slot = INVENTORY_SLOT_ITEM_START; slot < INVENTORY_SLOT_ITEM_END; ++slot)
                considerItem(player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot));

            // Bags.
            for (uint8 bagSlot = INVENTORY_SLOT_BAG_START; bagSlot < INVENTORY_SLOT_BAG_END; ++bagSlot)
            {
                if (Bag* bag = player->GetBagByPos(bagSlot))
                    for (uint32 i = 0; i < bag->GetBagSize(); ++i)
                        considerItem(bag->GetItemByPos(static_cast<uint8>(i)));
            }

            if (includeBank)
            {
                // Bank slots.
                for (uint8 slot = BANK_SLOT_ITEM_START; slot < BANK_SLOT_ITEM_END; ++slot)
                    considerItem(player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot));

                // Bank bags.
                for (uint8 bagSlot = BANK_SLOT_BAG_START; bagSlot < BANK_SLOT_BAG_END; ++bagSlot)
                {
                    if (Bag* bag = player->GetBagByPos(bagSlot))
                        for (uint32 i = 0; i < bag->GetBagSize(); ++i)
                            considerItem(bag->GetItemByPos(static_cast<uint8>(i)));
                }
            }

            // Straight into the wardrobe: dc_collection_items rows never reached it.
            RecordTransmogAppearances(accountId, unlocks, "IMPORT_ITEMSCAN", trans);

            // Mark migration as done even if nothing was found.
            MarkTransmogLegacyImportDone(accountId);
        }

        CharacterDatabase.CommitTransaction(trans);
    }

    // State for the batch-teach tick below. Owned by a single shared_ptr; the tick
    // reschedules itself by capturing that shared_ptr into the *next* event's lambda,
    // but the state itself never stores a std::function (or anything else) that holds
    // a shared_ptr back to itself, so there is no reference cycle for KillAllEvents to
    // fail to break on logout.
    struct TeachBatchState
    {
        Player* player;
        std::vector<uint32> spellsToTeach;
        size_t index;
        uint32 taughtTotal;
        uint32 titlesApplied;
        uint32 batchSize;
        uint32 batchDelayMs;
    };

    void TeachCollectedSpellsBatchTick(std::shared_ptr<TeachBatchState> const& state)
    {
        Player* player = state->player;
        if (!player || !player->GetSession())
            return;

        size_t idx = state->index;
        size_t const total = state->spellsToTeach.size();
        uint32 taughtThisTick = 0;
        std::vector<uint32> taughtSpellIds;
        taughtSpellIds.reserve(state->batchSize);

        while (idx < total && taughtThisTick < state->batchSize)
        {
            uint32 spellId = state->spellsToTeach[idx++];
            if (!spellId)
                continue;

            if (player->HasSpell(spellId))
                continue;

            if (!player->IsSpellFitByClassAndRace(spellId))
                continue;

            // Add silently (no "You have learned..." spam).
            player->addSpell(spellId, SPEC_MASK_ALL, true, false, false);
            ++taughtThisTick;

            // A spell addSpell refused would otherwise count as taught, and
            // trigger a client refresh, on every login.
            if (!player->HasSpell(spellId))
                continue;

            ++state->taughtTotal;
            taughtSpellIds.push_back(spellId);
        }

        // Persist taught spells now, so logout doesn't need to flush a huge spell delta.
        // Also mark them as UNCHANGED to avoid SaveToDB doing redundant INSERTs.
        if (!taughtSpellIds.empty())
        {
            auto trans = CharacterDatabase.BeginTransaction();

            std::ostringstream sql;
            sql << "INSERT INTO character_spell (guid, spell, specMask) VALUES ";

            ObjectGuid::LowType const guidLow = player->GetGUID().GetCounter();
            bool first = true;
            for (uint32 taughtSpellId : taughtSpellIds)
            {
                if (!taughtSpellId)
                    continue;

                // Ensure it actually got added.
                if (!player->HasSpell(taughtSpellId))
                    continue;

                if (!first)
                    sql << ",";
                first = false;
                sql << "(" << guidLow << "," << taughtSpellId << "," << uint32(SPEC_MASK_ALL) << ")";

                // Mark as unchanged to prevent redundant saving later.
                PlayerSpellMap& spellMap = const_cast<PlayerSpellMap&>(player->GetSpellMap());
                auto it = spellMap.find(taughtSpellId);
                if (it != spellMap.end() && it->second && (it->second->State == PLAYERSPELL_NEW || it->second->State == PLAYERSPELL_CHANGED))
                    it->second->State = PLAYERSPELL_UNCHANGED;
            }

            // Ensure specMask is updated if the row already exists.
            sql << " ON DUPLICATE KEY UPDATE specMask = VALUES(specMask)";

            if (!first)
                trans->Append(sql.str());

            CharacterDatabase.CommitTransaction(trans);
        }

        state->index = idx;

        if (idx < total)
        {
            player->m_Events.AddEventAtOffset([state]() { TeachCollectedSpellsBatchTick(state); },
                std::chrono::milliseconds(state->batchDelayMs));
        }
        else
        {
            // If we taught many spells at once, AchievementMgr may have accumulated a lot of changed criteria.
            // Flushing those changes here can significantly reduce the time spent during logout SaveToDB.
            if (state->taughtTotal > 0 && sConfigMgr->GetOption<bool>(Config::SYNC_TO_CHARACTER_FLUSH_ACHIEVEMENTS_ON_COMPLETE, true))
            {
                if (AchievementMgr* achievementMgr = player->GetAchievementMgr())
                {
                    auto const t0 = std::chrono::steady_clock::now();

                    auto trans = CharacterDatabase.BeginTransaction();
                    achievementMgr->SaveToDB(trans);
                    CharacterDatabase.CommitTransaction(trans);

                    auto const dtMs = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count();
                    if (dtMs >= 250)
                        LOG_INFO("module.dc", "DC-Collection: Flushed achievement progress after accountwide sync in {} ms.", dtMs);
                }
            }

            // The silent addSpell left the client with the spell list it got at
            // login, so the default UI's Mounts/Companions tabs only listed the
            // account collection after the next relog. One resend for the run.
            if (state->taughtTotal > 0)
                RefreshClientSpellList(player);

            // One push at the end of the whole batch run, not one per item:
            // the client refreshes its collection view once and drops the
            // "please relog" advice.
            if (state->taughtTotal > 0 || state->titlesApplied > 0)
                SendCollectionSyncComplete(player, state->taughtTotal, state->titlesApplied);

            if (state->taughtTotal > 0 &&
                sConfigMgr->GetOption<bool>(Config::SYNC_TO_CHARACTER_ANNOUNCE, false))
            {
                if (WorldSession* session = player->GetSession())
                {
                    ChatHandler handler(session);
                    handler.PSendSysMessage(
                        "DC-Collection: Accountwide sync complete ({} spells taught, {} titles applied).",
                        state->taughtTotal,
                        state->titlesApplied);
                }
            }
        }
    }

    // Teach the given spells in timed batches on the player's event queue.
    // Runs on the world thread; ticks re-arm via player->m_Events, so they stop
    // automatically when the player leaves the world.
    void TeachCollectedSpellsInBatches(Player* player, std::vector<uint32> spellsToTeach,
        uint32 titlesApplied, uint32 batchSize, uint32 batchDelayMs)
    {
        // Dedupe (mount + pet spell collisions can happen in custom content)
        std::sort(spellsToTeach.begin(), spellsToTeach.end());
        spellsToTeach.erase(std::unique(spellsToTeach.begin(), spellsToTeach.end()), spellsToTeach.end());

        auto state = std::make_shared<TeachBatchState>();
        state->player = player;
        state->spellsToTeach = std::move(spellsToTeach);
        state->index = 0;
        state->taughtTotal = 0;
        state->titlesApplied = titlesApplied;
        state->batchSize = std::max<uint32>(1u, batchSize);
        state->batchDelayMs = std::max<uint32>(1u, batchDelayMs);

        // Kick off immediately (still outside the login handler).
        TeachCollectedSpellsBatchTick(state);
    }

    namespace
    {
        enum class MountGate : uint8
        {
            Passed,
            SpellClassRace,     // IsSpellFitByClassAndRace
            HordeOnly,
            AllianceOnly,
            ItemClass,
            ItemRace,
            RidingSkill,        // the teaching item's RequiredSkill / RequiredSkillRank
            Level               // the teaching item's RequiredLevel
        };

        // proto is set to the mount's teaching item when the gate got that far
        MountGate CheckMountGate(Player* player, uint32 spellId, ItemTemplate const*& proto)
        {
            proto = nullptr;
            if (!player->IsSpellFitByClassAndRace(spellId))
                return MountGate::SpellClassRace;

            uint32 const teachingItemId = FindMountItemIdForSpell(spellId);
            proto = teachingItemId ? sObjectMgr->GetItemTemplate(teachingItemId) : nullptr;
            if (!proto)
                return MountGate::Passed;

            if (proto->HasFlag2(ITEM_FLAG2_FACTION_HORDE) && player->GetTeamId(true) != TEAM_HORDE)
                return MountGate::HordeOnly;

            if (proto->HasFlag2(ITEM_FLAG2_FACTION_ALLIANCE) && player->GetTeamId(true) != TEAM_ALLIANCE)
                return MountGate::AllianceOnly;

            if ((proto->AllowableClass & player->getClassMask()) == 0)
                return MountGate::ItemClass;

            if ((proto->AllowableRace & player->getRaceMask()) == 0)
                return MountGate::ItemRace;

            if (proto->RequiredSkill != 0)
            {
                uint32 const skillValue = player->GetSkillValue(proto->RequiredSkill);
                if (skillValue == 0 || skillValue < proto->RequiredSkillRank)
                    return MountGate::RidingSkill;
            }

            if (player->GetLevel() < proto->RequiredLevel)
                return MountGate::Level;

            return MountGate::Passed;
        }
    }

    // The collection is account-wide, so a summon and every teach re-apply the
    // gates a character meets to learn the mount itself: the class/race rules
    // (IsSpellFitByClassAndRace) and the teaching item's faction, class, race,
    // riding-skill and level requirements, as Player::CanUseItem checks them.
    // Without them any alt rode every mount on the account.
    std::string GetMountRefusal(Player* player, uint32 spellId)
    {
        ItemTemplate const* proto = nullptr;
        switch (CheckMountGate(player, spellId, proto))
        {
            case MountGate::SpellClassRace:
                return "Your race or class cannot use that mount";
            case MountGate::HordeOnly:
                return "That mount is for the Horde only";
            case MountGate::AllianceOnly:
                return "That mount is for the Alliance only";
            case MountGate::ItemClass:
                return "Your class cannot use that mount";
            case MountGate::ItemRace:
                return "Your race cannot use that mount";
            case MountGate::RidingSkill:
            {
                SkillLineEntry const* skill = sSkillLineStore.LookupEntry(proto->RequiredSkill);
                bool const named = skill && skill->name[0] && *skill->name[0];
                return Acore::StringFormat("That mount requires {} {}", named ? skill->name[0] : "skill",
                    proto->RequiredSkillRank);
            }
            case MountGate::Level:
                return Acore::StringFormat("That mount requires level {}", proto->RequiredLevel);
            default:
                return {};
        }
    }

    // Below this level (and without riding) the sync teaches no mounts. Crossing
    // it in-session re-runs the sync from OnPlayerLevelChanged.
    constexpr uint8 MOUNT_SYNC_MIN_LEVEL = 10;

    // Per character. pending: a sync is scheduled and its result not applied yet, so a burst of level-ups (one
    // GiveXP can raise many levels) runs one sync. waitingForProgress: the account owns a mount the character was
    // not taught for want of level or riding skill, so the next level-up or riding rank runs the sync again.
    struct MountSyncState : public DataMap::Base
    {
        uint32 scheduledAtMs = 0;
        bool pending = false;
        bool waitingForProgress = false;
    };

    constexpr char const* MOUNT_SYNC_STATE_KEY = "DCCollectionMountSync";
    // A pending sync older than this was lost with the player's event queue; the next request schedules a new one
    constexpr uint32 MOUNT_SYNC_PENDING_STALE_MS = 60 * IN_MILLISECONDS;

    // A mount grant could not teach the character (CollectionGrant.cpp): the next level-up or riding rank re-checks
    void MarkMountSyncWaiting(Player* player)
    {
        player->CustomData.GetDefault<MountSyncState>(MOUNT_SYNC_STATE_KEY)->waitingForProgress = true;
    }

    bool IsMountSyncWaiting(Player* player)
    {
        MountSyncState const* state = player->CustomData.Get<MountSyncState>(MOUNT_SYNC_STATE_KEY);
        return state && state->waitingForProgress;
    }

    bool TeachesRidingSkill(SpellInfo const* spellInfo)
    {
        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
        {
            SpellEffectInfo const& effect = spellInfo->Effects[i];
            if ((effect.Effect == SPELL_EFFECT_SKILL || effect.Effect == SPELL_EFFECT_SKILL_STEP) &&
                effect.MiscValue == SKILL_RIDING)
                return true;
        }

        return false;
    }

    void SyncAccountWideCollectionsToCharacter(Player* player)
    {
        if (!player || !player->GetSession())
            return;

        if (!sConfigMgr->GetOption<bool>(Config::SYNC_TO_CHARACTER_ON_LOGIN, true))
            return;

        MountSyncState* syncState = player->CustomData.GetDefault<MountSyncState>(MOUNT_SYNC_STATE_KEY);
        uint32 const nowMs = getMSTime();
        if (syncState->pending && getMSTimeDiff(syncState->scheduledAtMs, nowMs) < MOUNT_SYNC_PENDING_STALE_MS)
            return;

        // NOTE: This sync can be large for accounts with many mounts/pets.
        // The account collection is loaded asynchronously (the world thread only
        // runs the continuation, ticked by the DC addon world script), then
        // spells are taught in batches. A relog therefore never blocks the world
        // thread on MySQL round-trips.

        auto const delayMs = sConfigMgr->GetOption<uint32>(Config::SYNC_TO_CHARACTER_DELAY_MS, 1000);
        auto const batchSize = sConfigMgr->GetOption<uint32>(Config::SYNC_TO_CHARACTER_BATCH_SIZE, 200);
        auto const batchDelayMs = sConfigMgr->GetOption<uint32>(Config::SYNC_TO_CHARACTER_BATCH_DELAY_MS, 250);

        uint32 accountId = GetAccountId(player);
        if (!accountId)
            return;

        std::string itemsEntryCol = GetCharEntryColumn("dc_collection_items");
        if (itemsEntryCol.empty())
            return;

        ObjectGuid const playerGuid = player->GetGUID();
        syncState->pending = true;
        syncState->scheduledAtMs = nowMs;

        player->m_Events.AddEventAtOffset([playerGuid, accountId, itemsEntryCol, batchSize, batchDelayMs]()
        {
            std::string sql = Acore::StringFormat(
                "SELECT collection_type, {} FROM dc_collection_items "
                "WHERE account_id = {} AND unlocked = 1",
                itemsEntryCol, accountId);

            DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql)
                .WithCallback([playerGuid, batchSize, batchDelayMs](QueryResult result)
            {
                Player* player = ObjectAccessor::FindPlayer(playerGuid);
                if (!player || !player->GetSession())
                    return;

                // Level and riding skill are read below, so a level-up from here on needs a sync of its own
                MountSyncState* mountSync = player->CustomData.GetDefault<MountSyncState>(MOUNT_SYNC_STATE_KEY);
                mountSync->pending = false;

                std::vector<uint32> mounts;
                std::vector<uint32> pets;
                std::vector<uint32> titles;

                if (result)
                {
                    do
                    {
                        Field* fields = result->Fetch();
                        CollectionType type;
                        if (!TryParseOwnedCollectionType(&fields[0], type))
                            continue;

                        uint32 entryId = fields[1].Get<uint32>();
                        if (!entryId)
                            continue;

                        switch (type)
                        {
                            case CollectionType::MOUNT:
                                mounts.push_back(entryId);
                                break;
                            case CollectionType::PET:
                                pets.push_back(entryId);
                                break;
                            case CollectionType::TITLE:
                                titles.push_back(entryId);
                                break;
                            default:
                                break;
                        }
                    } while (result->NextRow());
                }

                std::vector<uint32> spellsToTeach;
                spellsToTeach.reserve(256);

                // Titles are cheap to apply and don't need batching.
                uint32 titlesApplied = 0;

                bool canSyncMounts = player->GetLevel() >= MOUNT_SYNC_MIN_LEVEL ||
                    player->GetSkillValue(SKILL_RIDING) > 0;

                auto considerSpell = [&](uint32 spellId)
                {
                    if (!spellId)
                        return;
                    if (player->HasSpell(spellId))
                        return;
                    if (!player->IsSpellFitByClassAndRace(spellId))
                        return;
                    spellsToTeach.push_back(spellId);
                };

                // Mounts. One the character may not ride (GetMountRefusal) stays owned by the account and is not
                // taught here; when level or riding skill is what is missing, the next level-up or riding rank
                // runs this sync again (below MOUNT_SYNC_MIN_LEVEL, crossing it does).
                bool waitingForProgress = false;
                if (canSyncMounts)
                {
                    for (uint32 spellId : mounts)
                    {
                        if (!spellId || player->HasSpell(spellId))
                            continue;

                        ItemTemplate const* proto = nullptr;
                        MountGate const gate = CheckMountGate(player, spellId, proto);
                        if (gate == MountGate::Passed)
                            considerSpell(spellId);
                        else if (gate == MountGate::RidingSkill || gate == MountGate::Level)
                            waitingForProgress = true;
                    }
                }

                mountSync->waitingForProgress = waitingForProgress;

                // Pets
                for (uint32 entryId : pets)
                {
                    // Stored as teaching itemId (preferred) or a spellId (legacy).
                    uint32 spellId = 0;
                    if (sObjectMgr->GetItemTemplate(entryId))
                        spellId = FindCompanionSpellIdForItem(entryId);
                    else
                        spellId = ResolveCompanionSummonSpellFromSpell(entryId);

                    considerSpell(spellId);
                }

                // Titles. Legacy dc_title_collection rows are merged into
                // dc_collection_items by ImportExistingCollections, so no
                // extra legacy-table query is needed here.
                for (uint32 entryId : titles)
                {
                    CharTitlesEntry const* titleEntry =
                        ResolveTitleEntryByAnyKey(entryId);
                    if (!titleEntry)
                        continue;

                    if (player->HasTitle(titleEntry))
                        continue;

                    player->SetTitle(titleEntry, false);
                    ++titlesApplied;
                }

                if (spellsToTeach.empty())
                {
                    // No spells to teach; still report titles applied if any
                    if (titlesApplied > 0)
                    {
                        SendCollectionSyncComplete(player, 0, titlesApplied);

                        if (sConfigMgr->GetOption<bool>(Config::SYNC_TO_CHARACTER_ANNOUNCE, false))
                        {
                            if (WorldSession* session = player->GetSession())
                            {
                                ChatHandler handler(session);
                                handler.PSendSysMessage(
                                    "DC-Collection: Accountwide sync complete ({} titles applied).",
                                    titlesApplied);
                            }
                        }
                    }
                    return;
                }

                TeachCollectedSpellsInBatches(player, std::move(spellsToTeach),
                    titlesApplied, batchSize, batchDelayMs);
            }));
        }, std::chrono::milliseconds(delayMs));
    }

    // Generate simple hash for delta sync comparison
    inline uint32 GenerateCollectionHash(std::vector<uint32> const& items)
    {
        if (items.empty())
            return 0;

        // Keep hash deterministic regardless of SQL row ordering.
        std::vector<uint32> normalized(items.begin(), items.end());
        std::sort(normalized.begin(), normalized.end());

        uint32 hash = 0;
        for (uint32 item : normalized)
            hash = MixCollectionHash(hash, item);

        return hash;
    }

    inline uint32 GenerateCollectionHashFromSortedBuckets(
        CollectionBuckets const& buckets)
    {
        std::array<std::size_t, kCollectionTypeSlotCount> positions = {};
        uint32 hash = 0;
        bool hasAnyItems = false;

        for (;;)
        {
            uint32 nextItem = std::numeric_limits<uint32>::max();
            std::size_t nextSlot = 0;
            bool found = false;

            for (CollectionType type : kHandshakeCollectionTypes)
            {
                std::size_t const slot = GetCollectionTypeSlot(type);
                auto const& items = buckets[slot];
                std::size_t const index = positions[slot];
                if (index >= items.size())
                    continue;

                uint32 const candidate = items[index];
                if (!found || candidate < nextItem)
                {
                    nextItem = candidate;
                    nextSlot = slot;
                    found = true;
                }
            }

            if (!found)
                return hasAnyItems ? hash : 0;

            hash = MixCollectionHash(hash, nextItem);
            ++positions[nextSlot];
            hasAnyItems = true;
        }

        return hash;
    }

    // Get player's account ID for account-wide collections
    uint32 GetAccountId(Player* player)
    {
        if (!player || !player->GetSession())
            return 0;
        return player->GetSession()->GetAccountId();
    }

    // Resolve a title from either canonical DBC ID or bit_index style keys.
    // Some legacy collection rows stored title bit_index instead of title ID.
    CharTitlesEntry const* ResolveTitleEntryByAnyKey(uint32 titleKey)
    {
        if (!titleKey)
            return nullptr;

        if (CharTitlesEntry const* byId = sCharTitlesStore.LookupEntry(titleKey))
            return byId;

        static std::unordered_map<uint32, uint32> titleIdByBitIndex;
        static bool titleBitIndexMapBuilt = false;

        if (!titleBitIndexMapBuilt)
        {
            titleBitIndexMapBuilt = true;
            for (uint32 i = 1; i < sCharTitlesStore.GetNumRows(); ++i)
            {
                CharTitlesEntry const* titleEntry = sCharTitlesStore.LookupEntry(i);
                if (!titleEntry || !titleEntry->ID)
                    continue;

                if (!titleIdByBitIndex.count(titleEntry->bit_index))
                    titleIdByBitIndex[titleEntry->bit_index] = titleEntry->ID;
            }
        }

        auto it = titleIdByBitIndex.find(titleKey);
        if (it == titleIdByBitIndex.end())
            return nullptr;

        return sCharTitlesStore.LookupEntry(it->second);
    }

    // =======================================================================
    // Database Queries
    // =======================================================================

    // Owned entries of one type for an account (dc_collection_items). Empty when
    // the table has no entry column. Split out so async callers can run it.
    std::string BuildPlayerCollectionQuery(uint32 accountId, CollectionType type)
    {
        std::string itemsEntryCol = GetCharEntryColumn("dc_collection_items");
        if (itemsEntryCol.empty())
            return std::string();

        std::string const typeFilter =
            BuildItemsCollectionTypeWhereClause("collection_type", type);

        return Acore::StringFormat(
            "SELECT {} FROM dc_collection_items "
            "WHERE account_id = {} AND {} AND unlocked = 1 "
            "ORDER BY {} ASC",
            itemsEntryCol, accountId, typeFilter, itemsEntryCol);
    }

    void AppendPlayerCollectionRows(QueryResult const& result, CollectionType type, std::vector<uint32>& items)
    {
        if (!result)
            return;

        do
        {
            Field* fields = result->Fetch();
            uint32 entryId = fields[0].Get<uint32>();
            if (!entryId)
                continue;

            if (type == CollectionType::TITLE)
            {
                if (CharTitlesEntry const* titleEntry = ResolveTitleEntryByAnyKey(entryId))
                    entryId = titleEntry->ID;
            }

            items.push_back(entryId);
        } while (result->NextRow());
    }

    void SortUniqueCollectionItems(std::vector<uint32>& items)
    {
        if (items.empty())
            return;

        std::sort(items.begin(), items.end());
        items.erase(std::unique(items.begin(), items.end()), items.end());
    }

    // Load player's collection for a specific type
    std::vector<uint32> LoadPlayerCollection(uint32 accountId, CollectionType type)
    {
        if (type == CollectionType::TRANSMOG)
            return GetCollectedAppearances(accountId);

        std::vector<uint32> items;

        std::string const sql = BuildPlayerCollectionQuery(accountId, type);
        if (sql.empty())
            return items;

        AppendPlayerCollectionRows(CharacterDatabase.Query(sql), type, items);

        if (type == CollectionType::TITLE)
        {
            auto legacyTitles = LoadLegacyTitleCollection(accountId);
            for (uint32 entryId : legacyTitles)
            {
                if (CharTitlesEntry const* titleEntry =
                    ResolveTitleEntryByAnyKey(entryId))
                {
                    items.push_back(titleEntry->ID);
                }
            }

        }

        SortUniqueCollectionItems(items);
        return items;
    }

    // Appearance favorites live in their own table, keyed like dc_transmog_collection
    // (account, display id), so the 1.4M-row wardrobe table needs no extra column.
    constexpr char const* kAppearanceFavoritesTable = "dc_transmog_favorites";

    // =======================================================================
    // Asynchronous collection reads
    // =======================================================================

    // The collection read requests (handshake, full collection, sync, stats, one collection type, shop, bonuses,
    // wishlist, shop history) used to run their queries on the world thread: 1 to 7 per request, about 30 per
    // login. Each now hands its statements to the database worker threads, and its reply is built on the world
    // thread once all of them have returned (DCAddon::EnqueueQueryCallback, drained every tick).

    struct CollectionRead
    {
        bool world = false;  // WorldDatabase instead of CharacterDatabase
        std::string sql;     // empty: not run, its result stays null
    };

    using CollectionReadResults = std::vector<QueryResult>;
    using CollectionReadBuild = std::function<void(Player*, CollectionReadResults const&)>;

    // Defined with the read throttle (ThrottleCollectionRead)
    void SetCollectionReadInFlight(Player* player, uint16 throttleKey, bool inFlight);

    namespace
    {
        struct CollectionReadBatch
        {
            ObjectGuid playerGuid;
            uint16 throttleKey = 0;
            std::string requestId;
            CollectionReadResults results;
            std::size_t pending = 0;
            CollectionReadBuild build;
        };

        // As the router does around a handler: the reply carries the id of the request that started the read,
        // and an exception is logged instead of leaving the world update
        void BuildCollectionReadReply(Player* player, std::string const& requestId, CollectionReadBuild const& build,
            CollectionReadResults const& results)
        {
            std::string const outerRequestId = DCAddon::GetCurrentRequestId();
            DCAddon::SetCurrentRequestContext(requestId);
            try
            {
                build(player, results);
            }
            catch (...)
            {
                LOG_ERROR("module.dc", "DC-Collection: building a read reply for {} threw", player->GetName());
            }
            DCAddon::SetCurrentRequestContext(outerRequestId);
        }

        void CompleteCollectionReads(CollectionReadBatch const& batch)
        {
            // Connected rather than in world: a player in the middle of a teleport still gets the reply
            Player* player = ObjectAccessor::FindConnectedPlayer(batch.playerGuid);
            if (!player)
                return;

            if (batch.throttleKey)
                SetCollectionReadInFlight(player, batch.throttleKey, false);

            if (player->GetSession())
                BuildCollectionReadReply(player, batch.requestId, batch.build, batch.results);
        }
    }

    // Runs `reads` on the database worker threads and `build` on the world thread once every one has returned,
    // with the results in the order given. A throttled read (throttleKey != 0) stays in flight until then, so
    // the throttle holds a repeat instead of queueing a second set of statements behind the first.
    void RunCollectionReads(Player* player, uint16 throttleKey, std::vector<CollectionRead> const& reads,
        CollectionReadBuild build, std::source_location site = std::source_location::current())
    {
        auto batch = std::make_shared<CollectionReadBatch>();
        batch->playerGuid = player->GetGUID();
        batch->throttleKey = throttleKey;
        batch->requestId = DCAddon::GetCurrentRequestId();
        batch->results.resize(reads.size());
        batch->build = std::move(build);

        for (CollectionRead const& read : reads)
        {
            if (!read.sql.empty())
                ++batch->pending;
        }

        if (!batch->pending)
        {
            BuildCollectionReadReply(player, batch->requestId, batch->build, batch->results);
            return;
        }

        if (throttleKey)
            SetCollectionReadInFlight(player, throttleKey, true);

        for (std::size_t i = 0; i < reads.size(); ++i)
        {
            if (reads[i].sql.empty())
                continue;

            QueryCallback query = reads[i].world ? WorldDatabase.AsyncQuery(reads[i].sql) :
                CharacterDatabase.AsyncQuery(reads[i].sql);

            // Continuations run one at a time on the world thread, so the counter needs no lock
            DCAddon::EnqueueQueryCallback(query.WithCallback([batch, i](QueryResult result)
            {
                batch->results[i] = std::move(result);
                if (--batch->pending == 0)
                    CompleteCollectionReads(*batch);
            }), site);
        }
    }

    // One account's dc_collection_items rows (unlocked only) with what every collection reply needs from them:
    // the type as stored, the entry, the favorite flag and when it was acquired. This one statement replaces the
    // separate owned, favorite, count and recent-additions reads (up to seven per request).
    struct OwnedItemRow
    {
        uint8 typeId = 0;
        uint32 entryId = 0;
        bool favorite = false;
        uint32 acquiredAt = 0;
    };

    struct OwnedCollectionSnapshot
    {
        bool itemsTable = false;                  // false: dc_collection_items has no entry column
        std::vector<OwnedItemRow> items;
        std::vector<uint32> legacyTitles;         // dc_title_collection, as stored
        std::vector<uint32> appearanceFavorites;  // favorited display ids the account still owns, sorted
    };

    enum OwnedSnapshotRead : std::size_t
    {
        OWNED_READ_ITEMS,
        OWNED_READ_LEGACY_TITLES,
        OWNED_READ_APPEARANCE_FAVORITES,
        OWNED_READ_APPEARANCES,
        OWNED_SNAPSHOT_READS
    };

    // The statements behind one snapshot: OWNED_SNAPSHOT_READS entries of a CollectionRead list from `first`
    struct OwnedSnapshotPlan
    {
        uint32 accountId = 0;
        std::size_t first = 0;
        bool itemsTable = false;
        bool appearancesQueued = false;
        uint64 appearanceGeneration = 0;
    };

    std::string BuildOwnedRowsQuery(uint32 accountId, std::optional<CollectionType> type)
    {
        std::string const itemsEntryCol = GetCharEntryColumn("dc_collection_items");
        if (itemsEntryCol.empty())
            return std::string();

        // Columns the separate reads selected; a database without one of them still gets the rest
        std::string const favoriteExpr = CharacterColumnExists("dc_collection_items", "is_favorite") ?
            "is_favorite" : "0";
        std::string const acquiredExpr = CharacterColumnExists("dc_collection_items", "acquired_date") ?
            "IFNULL(UNIX_TIMESTAMP(acquired_date), 0)" : "0";
        std::string const typeFilter = type ?
            " AND " + BuildItemsCollectionTypeWhereClause("collection_type", *type) : std::string();

        return Acore::StringFormat(
            "SELECT collection_type, {}, {}, {} FROM dc_collection_items "
            "WHERE account_id = {} AND unlocked = 1{} "
            "ORDER BY collection_type ASC, {} ASC",
            itemsEntryCol, favoriteExpr, acquiredExpr, accountId, typeFilter, itemsEntryCol);
    }

    // Adds the statements of one account's snapshot to `reads`. `type` limits the rows to one collection type;
    // `appearanceFavorites` also reads the favorited appearances. The account's appearance list comes with them
    // when the wardrobe cache does not have it yet, so building the reply never has to read it on the spot.
    OwnedSnapshotPlan AddOwnedSnapshotReads(std::vector<CollectionRead>& reads, uint32 accountId,
        std::optional<CollectionType> type, bool appearanceFavorites)
    {
        OwnedSnapshotPlan plan;
        plan.accountId = accountId;
        plan.first = reads.size();
        reads.resize(reads.size() + OWNED_SNAPSHOT_READS);

        if (!type || *type != CollectionType::TRANSMOG)
        {
            reads[plan.first + OWNED_READ_ITEMS].sql = BuildOwnedRowsQuery(accountId, type);
            plan.itemsTable = !reads[plan.first + OWNED_READ_ITEMS].sql.empty();
        }

        if (plan.itemsTable && (!type || *type == CollectionType::TITLE))
            reads[plan.first + OWNED_READ_LEGACY_TITLES].sql = BuildLegacyTitleCollectionQuery(accountId);

        if (appearanceFavorites && accountId && CharacterTableExists(kAppearanceFavoritesTable))
            reads[plan.first + OWNED_READ_APPEARANCE_FAVORITES].sql = Acore::StringFormat(
                "SELECT display_id FROM dc_transmog_favorites WHERE account_id = {}", accountId);

        bool const needsAppearances = !type || *type == CollectionType::TRANSMOG || appearanceFavorites;
        if (needsAppearances && accountId && !IsAccountAppearanceCacheLoaded(accountId))
        {
            plan.appearancesQueued = true;
            plan.appearanceGeneration = GetAppearanceCacheGeneration(accountId);
            reads[plan.first + OWNED_READ_APPEARANCES].sql = BuildAccountAppearancesQuery(accountId);
        }

        return plan;
    }

    void ReadOwnedRows(QueryResult const& result, std::vector<OwnedItemRow>& rows)
    {
        if (!result)
            return;

        bool const typeIsEnum = ItemsCollectionTypeIsEnum();
        rows.reserve(result->GetRowCount());
        do
        {
            Field* fields = result->Fetch();

            OwnedItemRow row;
            row.typeId = typeIsEnum ? ItemsCollectionTypeFromString(fields[0].Get<std::string>()) :
                fields[0].Get<uint8>();
            row.entryId = fields[1].Get<uint32>();
            row.favorite = fields[2].Get<uint8>() == 1;
            row.acquiredAt = fields[3].Get<uint32>();
            rows.push_back(row);
        } while (result->NextRow());
    }

    // World thread: seeds the wardrobe cache when its statement ran, then reads the snapshot
    OwnedCollectionSnapshot ReadOwnedSnapshot(OwnedSnapshotPlan const& plan, CollectionReadResults const& results)
    {
        if (plan.appearancesQueued)
        {
            SeedAccountAppearanceCache(plan.accountId, results[plan.first + OWNED_READ_APPEARANCES],
                plan.appearanceGeneration);
        }

        OwnedCollectionSnapshot snapshot;
        snapshot.itemsTable = plan.itemsTable;
        ReadOwnedRows(results[plan.first + OWNED_READ_ITEMS], snapshot.items);

        if (QueryResult const& legacy = results[plan.first + OWNED_READ_LEGACY_TITLES])
        {
            do
            {
                uint32 const entryId = legacy->Fetch()[0].Get<uint32>();
                if (entryId)
                    snapshot.legacyTitles.push_back(entryId);
            } while (legacy->NextRow());
        }

        // A favorite row can outlive its appearance (a revoke does not touch it); it is only
        // sent while the appearance is in the wardrobe again.
        if (QueryResult const& favorites = results[plan.first + OWNED_READ_APPEARANCE_FAVORITES])
        {
            do
            {
                uint32 const displayId = favorites->Fetch()[0].Get<uint32>();
                if (HasTransmogAppearanceUnlocked(plan.accountId, displayId))
                    snapshot.appearanceFavorites.push_back(displayId);
            } while (favorites->NextRow());

            SortUniqueCollectionItems(snapshot.appearanceFavorites);
        }

        return snapshot;
    }

    // Owned entries of one type, sorted: titles as their CharTitles ID plus the legacy title rows, appearances
    // from the wardrobe cache. What LoadPlayerCollection returns, from a snapshot.
    std::vector<uint32> GetOwnedEntries(OwnedCollectionSnapshot const& snapshot, uint32 accountId,
        CollectionType type)
    {
        if (type == CollectionType::TRANSMOG)
            return GetCollectedAppearances(accountId);

        std::vector<uint32> items;
        if (!snapshot.itemsTable)
            return items;

        for (OwnedItemRow const& row : snapshot.items)
        {
            if (row.typeId != static_cast<uint8>(type) || !row.entryId)
                continue;

            uint32 entryId = row.entryId;
            if (type == CollectionType::TITLE)
            {
                if (CharTitlesEntry const* titleEntry = ResolveTitleEntryByAnyKey(entryId))
                    entryId = titleEntry->ID;
            }

            items.push_back(entryId);
        }

        if (type == CollectionType::TITLE)
        {
            for (uint32 legacyId : snapshot.legacyTitles)
            {
                if (CharTitlesEntry const* titleEntry = ResolveTitleEntryByAnyKey(legacyId))
                    items.push_back(titleEntry->ID);
            }
        }

        SortUniqueCollectionItems(items);
        return items;
    }

    // Favorited entries of one type, sorted, in the ids the owned payloads use (titles
    // resolve to their CharTitles ID, appearances are display ids).
    std::vector<uint32> GetFavoriteEntries(OwnedCollectionSnapshot const& snapshot, CollectionType type)
    {
        if (type == CollectionType::TRANSMOG)
            return snapshot.appearanceFavorites;

        std::vector<uint32> items;
        for (OwnedItemRow const& row : snapshot.items)
        {
            if (row.typeId != static_cast<uint8>(type) || !row.favorite || !row.entryId)
                continue;

            uint32 entryId = row.entryId;
            if (type == CollectionType::TITLE)
            {
                if (CharTitlesEntry const* titleEntry = ResolveTitleEntryByAnyKey(entryId))
                    entryId = titleEntry->ID;
            }

            items.push_back(entryId);
        }

        SortUniqueCollectionItems(items);
        return items;
    }

    // The owned buckets the hash and the full collection are built from. Only the count of the
    // appearance bucket is ever used (the hash and the owned payload skip appearances), so callers
    // that want neither count skip it.
    CollectionBuckets BuildOwnedBuckets(OwnedCollectionSnapshot const& snapshot, uint32 accountId,
        CollectionCounts* counts = nullptr, uint32* totalOwnedItems = nullptr)
    {
        CollectionBuckets buckets;

        if (counts)
            counts->fill(0);
        if (totalOwnedItems)
            *totalOwnedItems = 0;

        if (!snapshot.itemsTable)
            return buckets;

        for (CollectionType type : kOwnedCollectionTypes)
        {
            if (type == CollectionType::TRANSMOG && !counts && !totalOwnedItems)
                continue;

            std::size_t const slot = GetCollectionTypeSlot(type);
            buckets[slot] = GetOwnedEntries(snapshot, accountId, type);

            uint32 const ownedCount = static_cast<uint32>(buckets[slot].size());
            if (counts)
                (*counts)[slot] = ownedCount;
            if (totalOwnedItems)
                *totalOwnedItems += ownedCount;
        }

        return buckets;
    }

    // { mounts = [...], pets = [...], heirlooms, titles, transmog }: every favorite list,
    // for the replies that tell a client its cached collection is current. Favorites are
    // not in the collection hash, so without this a favorite set on another machine
    // would never reach a client whose owned ids already match.
    DCAddon::JsonValue BuildFavoriteListsJson(OwnedCollectionSnapshot const& snapshot)
    {
        DCAddon::JsonValue lists;
        lists.SetObject();
        for (CollectionType type : kOwnedCollectionTypesByJsonKey)
        {
            std::vector<uint32> const ids = GetFavoriteEntries(snapshot, type);
            DCAddon::JsonValue arr;
            arr.SetArray(ids.size());
            for (uint32 id : ids)
                arr.Push(DCAddon::JsonValue(id));
            lists.Set(kCollectionTypeNames[GetCollectionTypeSlot(type)], std::move(arr));
        }
        return lists;
    }

    // Owned count per type for the stats reply: distinct stored entries for mounts, pets, toys and
    // heirlooms, the owned title and appearance lists for the other two.
    std::map<CollectionType, uint32> BuildCollectionCounts(OwnedCollectionSnapshot const& snapshot,
        uint32 accountId)
    {
        std::map<CollectionType, uint32> counts;

        for (int t = 1; t <= 6; ++t)
            counts[static_cast<CollectionType>(t)] = 0;

        if (!snapshot.itemsTable)
            return counts;

        std::map<CollectionType, std::unordered_set<uint32>> distinctEntries;
        for (OwnedItemRow const& row : snapshot.items)
        {
            CollectionType const type = static_cast<CollectionType>(row.typeId);
            if (type == CollectionType::MOUNT || type == CollectionType::PET || type == CollectionType::TOY ||
                type == CollectionType::HEIRLOOM)
                distinctEntries[type].insert(row.entryId);
        }

        for (auto const& [type, entries] : distinctEntries)
            counts[type] = static_cast<uint32>(entries.size());

        counts[CollectionType::TITLE] = static_cast<uint32>(
            GetOwnedEntries(snapshot, accountId, CollectionType::TITLE).size());
        counts[CollectionType::TRANSMOG] = static_cast<uint32>(GetCollectedAppearances(accountId).size());

        return counts;
    }

    struct RecentAddition
    {
        uint8 typeId = 0;
        uint32 entryId = 0;
        uint32 timestamp = 0;
    };

    // The newest `limit` rows of any type, newest first; equal times keep the statement's type, entry order
    std::vector<RecentAddition> GetRecentAdditions(OwnedCollectionSnapshot const& snapshot, uint32 limit)
    {
        std::vector<OwnedItemRow const*> newest;
        newest.reserve(snapshot.items.size());
        for (OwnedItemRow const& row : snapshot.items)
            newest.push_back(&row);

        std::stable_sort(newest.begin(), newest.end(), [](OwnedItemRow const* a, OwnedItemRow const* b)
        {
            return a->acquiredAt > b->acquiredAt;
        });

        std::vector<RecentAddition> recent;
        for (std::size_t i = 0; i < newest.size() && recent.size() < limit; ++i)
            recent.push_back({ newest[i]->typeId, newest[i]->entryId, newest[i]->acquiredAt });

        return recent;
    }

    // Check whether an account owns a given collection item (unlocked)
    bool HasCollectionItem(uint32 accountId, CollectionType type, uint32 entryId)
    {
        if (type == CollectionType::TRANSMOG)
            return HasTransmogAppearanceUnlocked(accountId, entryId);

        std::string itemsEntryCol = GetCharEntryColumn("dc_collection_items");
        if (itemsEntryCol.empty())
            return false;

        std::string const typeFilter =
            BuildItemsCollectionTypeWhereClause("collection_type", type);

        auto hasExactEntry = [&](uint32 rawEntryId) -> bool
        {
            QueryResult result = CharacterDatabase.Query(
                "SELECT 1 FROM dc_collection_items WHERE account_id = {} AND {} AND {} = {} AND unlocked = 1 LIMIT 1",
                accountId, typeFilter, itemsEntryCol, rawEntryId);
            return result != nullptr;
        };

        if (hasExactEntry(entryId))
            return true;

        if (type != CollectionType::TITLE)
            return false;

        // Ownership is decided on canonical CharTitles IDs only. A bit_index is not
        // an ID: dozens of titles have a bit_index equal to another title's ID (Hand
        // of A'dal, ID 64, is Grand Master Alchemist's bit_index), so accepting a row
        // that held the bit_index let owning one title unlock another, which the
        // login import then stored as owned. A legacy row that stored a bit_index
        // still counts when that number cannot be read as an ID.
        CharTitlesEntry const* titleEntry = ResolveTitleEntryByAnyKey(entryId);
        if (!titleEntry)
            return false;

        if (titleEntry->ID != entryId && hasExactEntry(titleEntry->ID))
            return true;

        uint32 const legacyBitIndex = titleEntry->bit_index;
        if (legacyBitIndex && legacyBitIndex != entryId && !sCharTitlesStore.LookupEntry(legacyBitIndex) &&
            hasExactEntry(legacyBitIndex))
            return true;

        for (uint32 legacyId : LoadLegacyTitleCollection(accountId))
        {
            CharTitlesEntry const* legacyEntry = ResolveTitleEntryByAnyKey(legacyId);
            if (legacyEntry && legacyEntry->ID == titleEntry->ID)
                return true;
        }

        return false;
    }

    std::vector<std::string> const& GetTransmogAppearanceVariantKeysCached();

    // Total counts for definitions (for % calculations). The definition tables are static world data: the counts
    // are loaded at startup, and once they are 5 minutes old the next caller starts a refresh on the database
    // threads and still gets the previous numbers. Nothing here blocks a request after startup.
    namespace
    {
        struct TotalDefinitionsCache
        {
            std::mutex lock;
            std::map<CollectionType, uint32> totals;
            bool loaded = false;
            bool refreshing = false;
            uint32 loadedAtMs = 0;
        };

        TotalDefinitionsCache& GetTotalDefinitionsCache()
        {
            static TotalDefinitionsCache cache;
            return cache;
        }

        constexpr uint32 TOTAL_DEFINITIONS_TTL_MS = 5 * MINUTE * IN_MILLISECONDS;

        // Every count in one statement. Rows are (source, collection type, count): source 0 is the generic
        // dc_collection_definitions table, source 1 the curated per-type tables.
        std::string BuildTotalDefinitionsQuery()
        {
            std::string sql;
            auto add = [&sql](std::string const& select)
            {
                if (!sql.empty())
                    sql += " UNION ALL ";
                sql += "(" + select + ")";
            };

            if (WorldTableExists("dc_collection_definitions"))
                add("SELECT 0, collection_type, COUNT(*) FROM dc_collection_definitions "
                    "WHERE enabled = 1 GROUP BY collection_type");
            if (WorldTableExists("dc_mount_definitions"))
                add("SELECT 1, 1, COUNT(*) FROM dc_mount_definitions");
            if (WorldTableExists("dc_pet_definitions"))
                add("SELECT 1, 2, COUNT(*) FROM dc_pet_definitions");
            if (WorldTableExists("dc_toy_definitions"))
                add("SELECT 1, 3, COUNT(*) FROM dc_toy_definitions");
            if (WorldTableExists("dc_heirloom_definitions"))
                add("SELECT 1, 4, COUNT(*) FROM dc_heirloom_definitions");

            return sql;
        }

        std::map<CollectionType, uint32> ReadTotalDefinitions(QueryResult const& result)
        {
            std::map<CollectionType, uint32> totals;
            std::map<CollectionType, uint32> curated;

            if (result)
            {
                do
                {
                    Field* fields = result->Fetch();
                    CollectionType const type = static_cast<CollectionType>(fields[1].Get<uint32>());
                    (fields[0].Get<uint32>() == 0 ? totals : curated)[type] = fields[2].Get<uint32>();
                } while (result->NextRow());
            }

            // Fallbacks when the generic definitions table is missing or unpopulated.
            auto ensureTotal = [&](CollectionType type, uint32 value)
            {
                if (totals.find(type) == totals.end())
                    totals[type] = value;
            };

            // Titles can always be enumerated from DBC.
            ensureTotal(CollectionType::TITLE,
                static_cast<uint32>(sCharTitlesStore.GetNumRows() > 0 ? (sCharTitlesStore.GetNumRows() - 1) : 0));

            // Transmog definitions are built in-memory from item_template.
            ensureTotal(CollectionType::TRANSMOG, static_cast<uint32>(GetTransmogAppearanceVariantKeysCached().size()));

            // Prefer curated per-type tables if they exist.
            for (auto const& [type, count] : curated)
                ensureTotal(type, count);

            return totals;
        }

        void StoreTotalDefinitions(std::map<CollectionType, uint32> const& totals)
        {
            TotalDefinitionsCache& cache = GetTotalDefinitionsCache();
            std::lock_guard<std::mutex> guard(cache.lock);
            cache.totals = totals;
            cache.loaded = true;
            cache.refreshing = false;
            cache.loadedAtMs = getMSTime();
        }
    }

    std::map<CollectionType, uint32> LoadTotalDefinitions()
    {
        TotalDefinitionsCache& cache = GetTotalDefinitionsCache();

        std::map<CollectionType, uint32> current;
        bool loaded = false;
        bool refresh = false;
        {
            std::lock_guard<std::mutex> guard(cache.lock);
            loaded = cache.loaded;
            if (loaded)
            {
                current = cache.totals;
                if (!cache.refreshing && getMSTimeDiff(cache.loadedAtMs, getMSTime()) >= TOTAL_DEFINITIONS_TTL_MS)
                {
                    cache.refreshing = true;
                    refresh = true;
                }
            }
        }

        if (loaded && !refresh)
            return current;

        std::string const sql = BuildTotalDefinitionsQuery();

        if (refresh && !sql.empty())
        {
            DCAddon::EnqueueQueryCallback(WorldDatabase.AsyncQuery(sql).WithCallback([](QueryResult result)
            {
                StoreTotalDefinitions(ReadTotalDefinitions(result));
            }));
            return current;
        }

        // First load (CollectionWorldScript::OnStartup), or no definition table to count
        std::map<CollectionType, uint32> totals =
            ReadTotalDefinitions(sql.empty() ? QueryResult(nullptr) : WorldDatabase.Query(sql));
        StoreTotalDefinitions(totals);
        return totals;
    }

    // Load player currencies (shared currency backing from the ItemUpgrade system)
    std::map<uint32, uint32> LoadCurrencies(Player* player)
    {
        std::map<uint32, uint32> currencies;

        if (!player)
            return currencies;

        DarkChaos::ItemUpgrade::UpgradeManager* mgr = DarkChaos::ItemUpgrade::GetUpgradeManager();
        if (!mgr)
            return currencies;

        uint32 playerGuid = player->GetGUID().GetCounter();
        uint32 season = DarkChaos::ItemUpgrade::GetCurrentSeasonId();

        currencies[CURRENCY_TOKEN] = mgr->GetCurrency(playerGuid, DarkChaos::ItemUpgrade::CURRENCY_UPGRADE_TOKEN, season);
        currencies[CURRENCY_EMBLEM] = mgr->GetCurrency(playerGuid, DarkChaos::ItemUpgrade::CURRENCY_ARTIFACT_ESSENCE, season);

        return currencies;
    }

    // =======================================================================
    // Transmog Helpers
    // =======================================================================

    // TransmogAppearanceVariant struct moved to header

    // Transmog Cache Implementations moved to dc_addon_wardrobe.cpp

    // Transmog Helpers moved to dc_addon_wardrobe.cpp

    // Transmog Helpers Part 2 moved to dc_addon_wardrobe.cpp

    // Load wishlist
    std::string BuildWishlistQuery(uint32 accountId)
    {
        std::string const& wishIdCol = GetWishlistIdColumn();
        if (wishIdCol.empty())
            return std::string();

        return Acore::StringFormat(
            "SELECT collection_type, {} FROM dc_collection_wishlist "
            "WHERE account_id = {} ORDER BY added_date DESC",
            wishIdCol, accountId);
    }

    std::vector<std::pair<uint8, uint32>> ReadWishlistRows(QueryResult const& result)
    {
        std::vector<std::pair<uint8, uint32>> wishlist;

        if (result)
        {
            do
            {
                Field* fields = result->Fetch();

                uint8 type = 0;
                if (WishlistCollectionTypeIsEnum())
                {
                    std::string t = fields[0].Get<std::string>();
                    type = WishlistTypeFromString(t);
                }
                else
                {
                    type = fields[0].Get<uint8>();
                }

                if (type)
                    wishlist.emplace_back(type, fields[1].Get<uint32>());
            } while (result->NextRow());
        }

        return wishlist;
    }

    std::vector<std::pair<uint8, uint32>> LoadWishlist(uint32 accountId)
    {
        std::string const sql = BuildWishlistQuery(accountId);
        if (sql.empty())
            return {};

        return ReadWishlistRows(CharacterDatabase.Query(sql));
    }

    // Check if item is on wishlist
    bool IsOnWishlist(uint32 accountId, CollectionType type, uint32 entryId)
    {
        std::string const& wishIdCol = GetWishlistIdColumn();
        if (wishIdCol.empty())
            return false;

        QueryResult result;
        if (WishlistCollectionTypeIsEnum())
        {
            std::string typeStr = WishlistTypeToString(static_cast<uint8>(type));
            if (typeStr.empty())
                return false;
            result = CharacterDatabase.Query(  // sql-ok: typeStr comes from WishlistTypeToString(), a fixed enum->literal map, and empty is rejected above
                "SELECT 1 FROM dc_collection_wishlist "
                "WHERE account_id = {} AND collection_type = '{}' AND {} = {}",
                accountId, typeStr, wishIdCol, entryId);
        }
        else
        {
            result = CharacterDatabase.Query(
                "SELECT 1 FROM dc_collection_wishlist "
                "WHERE account_id = {} AND collection_type = {} AND {} = {}",
                accountId, static_cast<uint8>(type), wishIdCol, entryId);
        }

        return result != nullptr;
    }

    // =======================================================================
    // Mount Speed Bonus Management
    // =======================================================================

    namespace
    {
        // Mounted state per character (low guid). HasMountedStateChanged runs for every player on every update, on
        // all map threads, so the state is spread over shards with a lock each instead of one lock all threads queue
        // on. A character always maps to the same shard: its state, and so every result, is the same as with one map.
        struct alignas(64) MountedStateShard
        {
            std::mutex lock;
            std::unordered_map<uint32, bool> state;
        };
        constexpr uint32 MOUNTED_STATE_SHARDS = 64;
        std::array<MountedStateShard, MOUNTED_STATE_SHARDS> sCollectionMountedState;

        MountedStateShard& MountedStateShardFor(uint32 guid)
        {
            return sCollectionMountedState[guid % MOUNTED_STATE_SHARDS];
        }

        // Per-account mount-count cache. UpdateMountSpeedBonus fires on every
        // mount/dismount from OnPlayerUpdate (a map-worker thread); the old
        // implementation ran LoadCollectionCounts there - a blocking
        // COUNT(DISTINCT) over dc_collection_items plus a title load, per
        // toggle. The count only changes when a mount is collected, so cache
        // it and refresh asynchronously (TTL as a safety net, explicit
        // invalidation on mount grants).
        struct MountCountCacheEntry
        {
            uint32 count = 0;
            time_t fetchedAt = 0;
        };
        std::unordered_map<uint32, MountCountCacheEntry> sMountCountCache;
        std::unordered_set<uint32> sMountCountWarmInFlight;
        std::mutex sMountCountMutex;
        constexpr time_t MOUNT_COUNT_CACHE_TTL_SECONDS = 300;
    }

    void CacheMountedState(Player* player)
    {
        if (!player)
            return;

        uint32 const guid = player->GetGUID().GetCounter();
        MountedStateShard& shard = MountedStateShardFor(guid);
        std::lock_guard<std::mutex> lock(shard.lock);
        shard.state[guid] = player->IsMounted();
    }

    bool HasMountedStateChanged(Player* player)
    {
        if (!player)
            return false;

        uint32 const guid = player->GetGUID().GetCounter();
        bool const mountedNow = player->IsMounted();

        MountedStateShard& shard = MountedStateShardFor(guid);
        std::lock_guard<std::mutex> lock(shard.lock);
        auto it = shard.state.find(guid);
        if (it == shard.state.end())
        {
            shard.state[guid] = mountedNow;
            return false;
        }

        if (it->second == mountedNow)
            return false;

        it->second = mountedNow;
        return true;
    }

    void ClearMountedStateCache(Player* player)
    {
        if (!player)
            return;

        uint32 const guid = player->GetGUID().GetCounter();
        MountedStateShard& shard = MountedStateShardFor(guid);
        std::lock_guard<std::mutex> lock(shard.lock);
        shard.state.erase(guid);
    }

    void InvalidateMountCountCache(uint32 accountId)
    {
        std::lock_guard<std::mutex> lock(sMountCountMutex);
        sMountCountCache.erase(accountId);
    }

    static void ApplyMountSpeedTier(Player* player, uint32 mountCount)
    {
        // Apply appropriate tier (only highest)
        if (mountCount >= MOUNT_THRESHOLD_TIER4)
            player->CastSpell(player, SPELL_MOUNT_SPEED_TIER4, true);
        else if (mountCount >= MOUNT_THRESHOLD_TIER3)
            player->CastSpell(player, SPELL_MOUNT_SPEED_TIER3, true);
        else if (mountCount >= MOUNT_THRESHOLD_TIER2)
            player->CastSpell(player, SPELL_MOUNT_SPEED_TIER2, true);
        else if (mountCount >= MOUNT_THRESHOLD_TIER1)
            player->CastSpell(player, SPELL_MOUNT_SPEED_TIER1, true);
    }

    // Async count refresh; the continuation runs on the world thread (which
    // never overlaps map updates) and re-applies the tier if the player is
    // still mounted by then.
    static void WarmMountCountAsync(uint32 accountId, ObjectGuid playerGuid)
    {
        std::string itemsEntryCol = GetCharEntryColumn("dc_collection_items");
        if (itemsEntryCol.empty())
        {
            std::lock_guard<std::mutex> lock(sMountCountMutex);
            sMountCountWarmInFlight.erase(accountId);
            return;
        }

        std::string sql = Acore::StringFormat(
            "SELECT COUNT(DISTINCT {}) FROM dc_collection_items "
            "WHERE account_id = {} AND unlocked = 1 AND {}",
            itemsEntryCol, accountId,
            BuildItemsCollectionTypeWhereClause("collection_type", CollectionType::MOUNT));

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql)
            .WithCallback([accountId, playerGuid](QueryResult result)
        {
            uint32 mountCount = 0;
            if (result)
                mountCount = result->Fetch()[0].Get<uint32>();

            {
                std::lock_guard<std::mutex> lock(sMountCountMutex);
                auto& entry = sMountCountCache[accountId];
                entry.count = mountCount;
                entry.fetchedAt = std::time(nullptr);
                sMountCountWarmInFlight.erase(accountId);
            }

            Player* player = ObjectAccessor::FindPlayer(playerGuid);
            if (player && player->IsInWorld() && player->IsMounted())
                ApplyMountSpeedTier(player, mountCount);
        }));
    }

    void UpdateMountSpeedBonus(Player* player)
    {
        if (!player)
            return;

        // Always remove tier auras first so bonus is never kept while unmounted.
        player->RemoveAurasDueToSpell(SPELL_MOUNT_SPEED_TIER1);
        player->RemoveAurasDueToSpell(SPELL_MOUNT_SPEED_TIER2);
        player->RemoveAurasDueToSpell(SPELL_MOUNT_SPEED_TIER3);
        player->RemoveAurasDueToSpell(SPELL_MOUNT_SPEED_TIER4);

        if (!sConfigMgr->GetOption<bool>(Config::MOUNT_BONUSES_ENABLED, true))
            return;

        if (!player->IsMounted())
            return;

        uint32 accountId = GetAccountId(player);
        if (!accountId)
            return;

        // Cache-first: this runs per mount/dismount on a map-worker thread,
        // where a blocking SELECT is forbidden. A cold cache applies the tier
        // from the async continuation instead (one toggle of latency, once
        // per session/TTL).
        uint32 mountCount = 0;
        bool haveCount = false;
        bool needWarm = false;
        {
            std::lock_guard<std::mutex> lock(sMountCountMutex);
            time_t const now = std::time(nullptr);
            auto it = sMountCountCache.find(accountId);
            if (it != sMountCountCache.end())
            {
                mountCount = it->second.count;
                haveCount = true;
                needWarm = (now - it->second.fetchedAt) >= MOUNT_COUNT_CACHE_TTL_SECONDS;
            }
            else
                needWarm = true;

            if (needWarm && !sMountCountWarmInFlight.insert(accountId).second)
                needWarm = false; // a warm is already in flight
        }

        if (haveCount)
            ApplyMountSpeedTier(player, mountCount);

        if (needWarm)
            WarmMountCountAsync(accountId, player->GetGUID());
    }

    // Get current mount speed bonus percentage
    uint8 GetMountSpeedBonusPercent(uint32 mountCount)
    {
        if (mountCount >= MOUNT_THRESHOLD_TIER4)
            return 5;
        else if (mountCount >= MOUNT_THRESHOLD_TIER3)
            return 4;
        else if (mountCount >= MOUNT_THRESHOLD_TIER2)
            return 3;
        else if (mountCount >= MOUNT_THRESHOLD_TIER1)
            return 2;
        return 0;
    }

    // Get next mount speed tier threshold
    uint32 GetNextMountThreshold(uint32 mountCount)
    {
        if (mountCount < MOUNT_THRESHOLD_TIER1)
            return MOUNT_THRESHOLD_TIER1;
        else if (mountCount < MOUNT_THRESHOLD_TIER2)
            return MOUNT_THRESHOLD_TIER2;
        else if (mountCount < MOUNT_THRESHOLD_TIER3)
            return MOUNT_THRESHOLD_TIER3;
        else if (mountCount < MOUNT_THRESHOLD_TIER4)
            return MOUNT_THRESHOLD_TIER4;
        return 0;  // Max reached
    }

    // =======================================================================
    // Curated (non-transmog) Definitions Cache
    //
    // Mount/Pet/Heirloom/Title definitions are server-global and do not
    // depend on per-player state. Rebuilding them on every request is
    // expensive (large SQL queries + spell chain scans + correlated
    // subqueries). Cache an immutable snapshot of the built JsonValue, its
    // encoded form and a content-hash syncVersion, so clients can
    // short-circuit when they already have the same catalogue -- including
    // across TTL rebuilds and server restarts.
    //
    // TTL-based refresh; manual invalidation is exposed so other subsystems
    // can force a rebuild when underlying DBC/world data changes.
    // =======================================================================
    struct CuratedDefinitionsSnapshot
    {
        DCAddon::JsonValue defs;          // object of id -> def (curated only; owned-fallback is per-player)
        std::string encodedDefs;          // defs.Encode(), reused by every full reply
        std::unordered_set<uint32> ids;   // numeric keys of defs, for the owned-fallback dedup
        uint32 syncVersion = 0;           // hash of encodedDefs, never 0
    };

    struct CuratedDefinitionsCache
    {
        // Shared so an async reply keeps the snapshot it started with alive
        // across a TTL rebuild. nullptr == never built / invalidated.
        std::shared_ptr<CuratedDefinitionsSnapshot const> snapshot;
        uint32 builtAtMs = 0;
        std::mutex mutex;
    };

    static std::array<CuratedDefinitionsCache, 8>& GetCuratedDefinitionsCacheArray()
    {
        // Indexed by CollectionType (MOUNT=1..ITEM_SET=7). TRANSMOG has its own cache.
        static std::array<CuratedDefinitionsCache, 8> cache;
        return cache;
    }

    static uint32 GetCuratedDefinitionsCacheTtlMs()
    {
        uint32 s = sConfigMgr->GetOption<uint32>("DCCollection.Definitions.CacheTtlSeconds", 600);
        // Clamp to reasonable bounds.
        if (s < 30) s = 30;
        if (s > 86400) s = 86400;
        return s * 1000u;
    }

    // Returns current cached syncVersion (0 if never built or invalidated).
    uint32 GetCuratedDefinitionsSyncVersion(CollectionType ct)
    {
        uint8 idx = static_cast<uint8>(ct);
        if (idx == 0 || idx >= GetCuratedDefinitionsCacheArray().size())
            return 0;
        auto& entry = GetCuratedDefinitionsCacheArray()[idx];
        std::lock_guard<std::mutex> lk(entry.mutex);
        return entry.snapshot ? entry.snapshot->syncVersion : 0;
    }

    // Invalidate cache for a specific type (or all types when ct == 0).
    void InvalidateCuratedDefinitionsCache(CollectionType ct)
    {
        auto& arr = GetCuratedDefinitionsCacheArray();
        if (static_cast<uint8>(ct) == 0)
        {
            for (auto& entry : arr)
            {
                std::lock_guard<std::mutex> lk(entry.mutex);
                entry.snapshot.reset();
                entry.builtAtMs = 0;
            }
            return;
        }
        uint8 idx = static_cast<uint8>(ct);
        if (idx >= arr.size())
            return;
        auto& entry = arr[idx];
        std::lock_guard<std::mutex> lk(entry.mutex);
        entry.snapshot.reset();
        entry.builtAtMs = 0;
    }

    // Client data revisions can be stamped into the world DB by the CDBC
    // generator (tools/generate_dc_collection_cdbc.py writes
    // dc_client_data_revisions alongside the CDBC/manifest outputs). When a
    // stamp exists it is authoritative: the client addon reports the same
    // generator-embedded value from its manifest, so the handshake revision
    // check passes exactly when the deployed client CDBC build matches the
    // build the DB says is current. Without a stamp we fall back to the
    // runtime content hash (which a client can never match — the DLL only
    // reports a load counter — so the native-DBC path stays disabled).
    static uint32 ReadStampedClientDataRevision(char const* feature)
    {
        if (!WorldTableExists("dc_client_data_revisions"))
            return 0;

        QueryResult result = WorldDatabase.Query(
            "SELECT revision FROM dc_client_data_revisions WHERE feature = '{}'",
            feature);
        if (!result)
            return 0;

        return (*result)[0].Get<uint32>();
    }

    uint32 GetCollectionCategoriesRevisionCached()
    {
        return GetCachedStaticDataRevision(GetCategoriesRevisionCache(),
            []() -> uint32
            {
                if (uint32 stamped = ReadStampedClientDataRevision("collectionCategories"))
                    return stamped;
                return BuildCollectionCategoriesRevision();
            });
    }

    uint32 GetCollectionSourcesRevisionCached()
    {
        return GetCachedStaticDataRevision(GetSourcesRevisionCache(),
            []() -> uint32
            {
                if (uint32 stamped = ReadStampedClientDataRevision("collectionSources"))
                    return stamped;
                return BuildCollectionSourcesRevision();
            });
    }

    uint32 GetCollectionShopRevisionCached()
    {
        return GetCachedStaticDataRevision(GetShopRevisionCache(),
            []() -> uint32
            {
                if (uint32 stamped = ReadStampedClientDataRevision("collectionShop"))
                    return stamped;
                return BuildCollectionShopRevision();
            });
    }

    uint32 GetCollectionSetsRevisionCached()
    {
        return GetCachedStaticDataRevision(GetSetsRevisionCache(),
            []() -> uint32
            {
                if (uint32 stamped = ReadStampedClientDataRevision("collectionSets"))
                    return stamped;
                return BuildCollectionSetsRevision();
            });
    }

    // =======================================================================
    // Handler Functions - Send Data
    // =======================================================================

    namespace
    {
        DCAddon::TransportPolicyDecision ResolveCollectionWave1Transport(
            Player* player)
        {
            DCAddon::TransportPolicyRequest request;
            request.featureName = "collection-wave1";
            request.nativeCapability =
                DCAddon::ProtocolVersion::Capability::
                    COLLECTION_WAVE1_NATIVE;
            return DCAddon::ResolveTransportPolicy(player, request);
        }

        void SendNativeCollectionWave1Payload(Player* player,
            uint8 logicalOpcode, std::string const& payload)
        {
            if (!player || !player->GetSession() || payload.empty())
                return;

            WorldPacket data(BridgeOpcode::SMSG_WAVE1,
                sizeof(uint32) + payload.size() + 1);
            data << uint32(logicalOpcode);
            data << payload;
            player->GetSession()->SendPacket(&data);

            std::string preview = "logical="
                + std::to_string(static_cast<uint32>(logicalOpcode))
                + "|bytes=" + std::to_string(payload.size());
            DCAddon::LogNativeS2CMessage(player, MODULE, logicalOpcode,
                BridgeOpcode::SMSG_WAVE1, data.size(), preview, true, 0);
        }

        void SendAddonCollectionWave1Payload(Player* player,
            uint8 logicalOpcode, std::string const& payload)
        {
            if (!player)
                return;

            DCAddon::JsonMessage msg(MODULE, logicalOpcode);
            msg.SetPreEncodedJson(payload.empty() ? "{}" : payload);
            msg.Send(player);
        }

        // The client DLL reads native wave1 payloads into a fixed 64 KB buffer
        // (kCollectionWave1PayloadMaxLength = 65535 in WotLKExtensions
        // CNetClient.cpp); anything larger arrives truncated and fails JSON
        // parsing. Keep headroom below that cap and route oversized payloads
        // through the chunked addon-message transport instead.
        constexpr size_t NATIVE_WAVE1_MAX_PAYLOAD_BYTES = 60000;

        void SendCollectionWave1Payload(Player* player,
            uint8 logicalOpcode, std::string const& payload)
        {
            if (payload.size() <= NATIVE_WAVE1_MAX_PAYLOAD_BYTES &&
                ResolveCollectionWave1Transport(player).UsesNative())
            {
                SendNativeCollectionWave1Payload(player, logicalOpcode,
                    payload);
                return;
            }

            SendAddonCollectionWave1Payload(player, logicalOpcode, payload);
        }

        void SendCollectionJsonPayload(Player* player,
            uint8 logicalOpcode, DCAddon::JsonValue& payload)
        {
            SendCollectionWave1Payload(player, logicalOpcode,
                payload.Encode());
        }

        void SendPurchaseResultPayload(Player* player, bool success,
            std::string const& error = "", uint8 type = 0,
            uint32 entryId = 0, uint32 tokens = 0, uint32 emblems = 0,
            bool includeItem = false, bool includeBalances = false)
        {
            if (!player)
                return;

            DCAddon::JsonValue payload;
            payload.SetObject();
            payload.Set("success", success);

            if (!error.empty())
                payload.Set("error", error);

            if (includeItem)
            {
                payload.Set("type", type);
                payload.Set("entryId", entryId);
            }

            if (includeBalances)
            {
                payload.Set("tokens", tokens);
                payload.Set("emblems", emblems);
                payload.Set("points", sPathMgr->GetPoints(GetAccountId(player)));
            }

            SendCollectionJsonPayload(player,
                DCAddon::Opcode::Collection::SMSG_PURCHASE_RESULT, payload);
        }

        void SendWishlistUpdatedPayload(Player* player, bool success,
            std::string const& action = "", uint8 type = 0,
            uint32 entryId = 0, std::string const& error = "")
        {
            if (!player)
                return;

            DCAddon::JsonValue payload;
            payload.SetObject();
            payload.Set("success", success);

            if (!action.empty())
                payload.Set("action", action);

            if (type > 0)
                payload.Set("type", type);

            if (entryId > 0)
                payload.Set("entryId", entryId);

            if (!error.empty())
                payload.Set("error", error);

            SendCollectionJsonPayload(player,
                DCAddon::Opcode::Collection::SMSG_WISHLIST_UPDATED, payload);
        }

        void SendWishlistAvailablePayload(Player* player, uint8 type,
            uint32 entryId, std::string const& message)
        {
            if (!player)
                return;

            DCAddon::JsonValue payload;
            payload.SetObject();
            payload.Set("type", type);
            payload.Set("entryId", entryId);
            payload.Set("message", message);

            SendCollectionJsonPayload(player,
                DCAddon::Opcode::Collection::SMSG_WISHLIST_AVAILABLE,
                payload);
        }

        void SendSyncCollectionUpToDateAck(Player* player,
            uint32 serverHash, DCAddon::JsonValue favorites)
        {
            DCAddon::JsonValue emptyCollections;
            emptyCollections.SetObject();

            DCAddon::JsonValue payload;
            payload.SetObject();
            payload.Set("collections", emptyCollections);
            payload.Set("hash", serverHash);
            payload.Set("upToDate", true);
            payload.Set("timestamp", static_cast<uint32>(std::time(nullptr)));
            // The owned ids match, but favorites are outside the hash: send them.
            payload.Set("favorites", std::move(favorites));

            SendCollectionWave1Payload(player,
                DCAddon::Opcode::Collection::SMSG_FULL_COLLECTION,
                payload.Encode());
        }
    }

    void SendHandshakeAckReply(Player* player, OwnedCollectionSnapshot const& snapshot, uint32 accountId,
        uint32 clientHash)
    {
        uint32 totalOwnedItems = 0;
        CollectionBuckets buckets = BuildOwnedBuckets(snapshot, accountId, nullptr, &totalOwnedItems);
        uint32 serverHash = GenerateCollectionHashFromSortedBuckets(buckets);
        bool needsSync = (serverHash != clientHash);

        DCAddon::JsonValue payload;
        payload.SetObject();
        payload.Set("serverHash", serverHash);
        payload.Set("needsSync", needsSync);
        payload.Set("totalItems", totalOwnedItems);

        // A client in sync asks for no full collection, the only other carrier of
        // favorites; a mismatched one gets them with that full collection.
        if (!needsSync)
            payload.Set("favorites", BuildFavoriteListsJson(snapshot));

        // Publish per-type curated definitions syncVersions so the client can
        // skip CMSG_GET_DEFINITIONS entirely for types where its cached copy
        // already matches the server. Transmog uses its own dedicated cache.
        DCAddon::JsonValue syncVersions;
        syncVersions.SetObject();
        syncVersions.Set("transmog", GetTransmogDefinitionsSyncVersionCached());
        syncVersions.Set("mounts", GetCuratedDefinitionsSyncVersion(CollectionType::MOUNT));
        syncVersions.Set("pets", GetCuratedDefinitionsSyncVersion(CollectionType::PET));
        syncVersions.Set("heirlooms", GetCuratedDefinitionsSyncVersion(CollectionType::HEIRLOOM));
        syncVersions.Set("titles", GetCuratedDefinitionsSyncVersion(CollectionType::TITLE));
        payload.Set("syncVersions", syncVersions);

        DCAddon::JsonValue ownedSyncVersions;
        ownedSyncVersions.SetObject();
        ownedSyncVersions.Set("transmog", GetCollectedAppearancesSyncVersion(accountId));
        payload.Set("ownedSyncVersions", ownedSyncVersions);

        SendCollectionWave1Payload(player,
            DCAddon::Opcode::Collection::SMSG_HANDSHAKE_ACK,
            payload.Encode());
    }

    void SendHandshakeAck(Player* player, uint32 clientHash, uint16 throttleKey)
    {
        if (!player || !player->GetSession())
            return;

        std::vector<CollectionRead> reads;
        OwnedSnapshotPlan const plan = AddOwnedSnapshotReads(reads, GetAccountId(player), std::nullopt, true);
        RunCollectionReads(player, throttleKey, reads,
            [plan, clientHash](Player* target, CollectionReadResults const& results)
        {
            SendHandshakeAckReply(target, ReadOwnedSnapshot(plan, results), plan.accountId, clientHash);
        });
    }

    // The SMSG_FULL_COLLECTION payload of a snapshot
    std::string BuildFullCollectionPayload(OwnedCollectionSnapshot const& snapshot, uint32 accountId)
    {
        CollectionCounts counts = {};
        uint32 totalOwnedItems = 0;

        CollectionBuckets loaded = BuildOwnedBuckets(snapshot, accountId, &counts, &totalOwnedItems);

        // Load totals for percentages.
        auto totals = LoadTotalDefinitions();

        // Mount speed bonus
        uint32 mountCount = counts[GetCollectionTypeSlot(CollectionType::MOUNT)];
        uint32 nextThreshold = GetNextMountThreshold(mountCount);
        uint8 mountSpeedBonus = GetMountSpeedBonusPercent(mountCount);
        int32 mountsToNext = nextThreshold > 0
            ? static_cast<int32>(nextThreshold - mountCount) : 0;

        uint32 serverHash = GenerateCollectionHashFromSortedBuckets(loaded);
        uint32 timestamp = static_cast<uint32>(std::time(nullptr));
        uint32 transmogOwnedSyncVersion = GetCollectedAppearancesSyncVersion(accountId);

        // Favorites are not part of the hash: older clients compute the same hash
        // locally from the owned ids, and a different value would resync them forever.
        CollectionBuckets favorites;
        for (CollectionType type : kOwnedCollectionTypesByJsonKey)
            favorites[GetCollectionTypeSlot(type)] = GetFavoriteEntries(snapshot, type);

        return BuildFullCollectionDataJson(loaded, favorites, counts, totals,
            serverHash, timestamp, mountSpeedBonus, nextThreshold,
            mountsToNext, totalOwnedItems, transmogOwnedSyncVersion);
    }

    void SendFullCollection(Player* player, uint16 throttleKey)
    {
        if (!player || !player->GetSession())
            return;

        std::vector<CollectionRead> reads;
        OwnedSnapshotPlan const plan = AddOwnedSnapshotReads(reads, GetAccountId(player), std::nullopt, true);
        RunCollectionReads(player, throttleKey, reads, [plan](Player* target, CollectionReadResults const& results)
        {
            SendCollectionWave1Payload(target, DCAddon::Opcode::Collection::SMSG_FULL_COLLECTION,
                BuildFullCollectionPayload(ReadOwnedSnapshot(plan, results), plan.accountId));
        });
    }

    // The client sends a hash of its locally cached collection. If it matches the server hash the
    // full payload is skipped: the reply is an empty SMSG_FULL_COLLECTION carrying the hash.
    void SendSyncCollection(Player* player, uint32 clientHash, uint16 throttleKey)
    {
        if (!player || !player->GetSession())
            return;

        std::vector<CollectionRead> reads;
        OwnedSnapshotPlan const plan = AddOwnedSnapshotReads(reads, GetAccountId(player), std::nullopt, true);
        RunCollectionReads(player, throttleKey, reads,
            [plan, clientHash](Player* target, CollectionReadResults const& results)
        {
            OwnedCollectionSnapshot const snapshot = ReadOwnedSnapshot(plan, results);
            if (clientHash != 0)
            {
                uint32 const serverHash =
                    GenerateCollectionHashFromSortedBuckets(BuildOwnedBuckets(snapshot, plan.accountId));
                if (serverHash == clientHash)
                {
                    // Up to date -- avoid the (expensive) full payload rebuild.
                    SendSyncCollectionUpToDateAck(target, serverHash, BuildFavoriteListsJson(snapshot));
                    return;
                }
            }

            // Hash mismatch (or not provided): fall back to full payload.
            SendCollectionWave1Payload(target, DCAddon::Opcode::Collection::SMSG_FULL_COLLECTION,
                BuildFullCollectionPayload(snapshot, plan.accountId));
        });
    }

    void SendStatsReply(Player* player, OwnedCollectionSnapshot const& snapshot, uint32 accountId,
        bool includeRecent)
    {
        auto counts = BuildCollectionCounts(snapshot, accountId);
        auto totals = LoadTotalDefinitions();

        char const* typeNames[] = { "", "mounts", "pets", "toys", "heirlooms", "titles", "transmog" };

        DCAddon::JsonValue stats;
        stats.SetObject();

        uint32 totalOwned = 0;
        uint32 totalAvailable = 0;

        for (int t = 1; t <= 6; ++t)
        {
            CollectionType type = static_cast<CollectionType>(t);
            uint32 owned = counts[type];
            uint32 total = totals[type];
            totalOwned += owned;
            totalAvailable += total;

            DCAddon::JsonValue typeStat;
            typeStat.SetObject();
            typeStat.Set("owned", owned);
            typeStat.Set("total", total);
            typeStat.Set("percent", total > 0 ? static_cast<double>(owned * 100) / total : 0.0);
            stats.Set(typeNames[t], typeStat);
        }

        stats.Set("totalOwned", totalOwned);
        stats.Set("totalAvailable", totalAvailable);
        stats.Set("totalPercent", totalAvailable > 0 ?
            static_cast<double>(totalOwned * 100) / totalAvailable : 0.0);

        DCAddon::JsonValue payload;
        payload.SetObject();
        payload.Set("stats", stats);

        // Staff flag for client-side affordances that are useless to a player:
        // the collection chat-link tooltip prints the entry id and a ready-made
        // ".collection grant" line only when this is set. Gated at the rank
        // ".collection check" needs; granting itself is SEC_ADMINISTRATOR and
        // is still enforced by the command, not by this hint.
        if (player->GetSession()->GetSecurity() >= SEC_GAMEMASTER)
            payload.Set("gm", true);

        if (includeRecent)
        {
            constexpr uint32 RECENT_MAX_ITEMS = 12;
            auto recentRows = GetRecentAdditions(snapshot, RECENT_MAX_ITEMS);

            DCAddon::JsonValue recent;
            recent.SetArray();

            for (RecentAddition const& r : recentRows)
            {
                if (r.typeId > 6)
                    continue;

                std::string typeKey = typeNames[r.typeId];
                if (typeKey.empty())
                    continue;

                DCAddon::JsonValue entry;
                entry.SetObject();
                entry.Set("type", typeKey);
                entry.Set("id", r.entryId);
                entry.Set("timestamp", r.timestamp);

                // Help the client resolve icons/tooltips without requiring definitions.
                if (r.typeId == static_cast<uint8>(CollectionType::MOUNT))
                {
                    entry.Set("spellId", r.entryId);
                    if (SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(r.entryId))
                    {
                        if (spellInfo->SpellName[0])
                            entry.Set("name", std::string(spellInfo->SpellName[0]));
                    }

                    // Prefer rarity from the teaching item when available.
                    if (uint32 itemId = FindMountItemIdForSpell(r.entryId))
                    {
                        entry.Set("itemId", itemId);
                        if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(itemId))
                            entry.Set("rarity", static_cast<uint32>(proto->Quality));
                    }
                }
                else if (r.typeId == static_cast<uint8>(CollectionType::PET) || r.typeId == static_cast<uint8>(CollectionType::HEIRLOOM))
                {
                    entry.Set("itemId", r.entryId);
                    if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(r.entryId))
                    {
                        entry.Set("name", std::string(proto->Name1));
                        entry.Set("rarity", static_cast<uint32>(proto->Quality));
                    }
                }
                else if (r.typeId == static_cast<uint8>(CollectionType::TITLE))
                {
                    if (CharTitlesEntry const* titleEntry = ResolveTitleEntryByAnyKey(r.entryId))
                    {
                        std::string name;
                        if (titleEntry->nameMale[0])
                            name = titleEntry->nameMale[0];
                        else if (titleEntry->nameFemale[0])
                            name = titleEntry->nameFemale[0];

                        if (!name.empty())
                            entry.Set("name", name);
                    }
                }
                else if (r.typeId == static_cast<uint8>(CollectionType::TRANSMOG))
                {
                    // Provide a representative item so the client can resolve name/icon via GetItemInfo.
                    auto const& idx = GetTransmogAppearanceIndexCached();
                    auto it = idx.find(r.entryId);
                    if (it != idx.end() && !it->second.empty())
                    {
                        TransmogAppearanceVariant const* best = &it->second[0];
                        for (TransmogAppearanceVariant const& v : it->second)
                        {
                            bool vNonCustom = v.canonicalItemId < TRANSMOG_CANONICAL_ITEMID_THRESHOLD;
                            bool bNonCustom = best->canonicalItemId < TRANSMOG_CANONICAL_ITEMID_THRESHOLD;
                            if (IsBetterTransmogRepresentative(v.canonicalItemId, vNonCustom, v.quality, v.itemLevel,
                                best->canonicalItemId, bNonCustom, best->quality, best->itemLevel))
                            {
                                best = &v;
                            }
                        }

                        if (best->canonicalItemId)
                            entry.Set("itemId", best->canonicalItemId);

                        if (!best->name.empty())
                            entry.Set("name", best->name);

                        entry.Set("rarity", best->quality);
                    }
                }

                recent.Push(entry);
            }

            payload.Set("recent", recent);
        }

        SendCollectionWave1Payload(player,
            DCAddon::Opcode::Collection::SMSG_STATS,
            payload.Encode());
    }

    void SendStats(Player* player, bool includeRecent, uint16 throttleKey)
    {
        if (!player || !player->GetSession())
            return;

        std::vector<CollectionRead> reads;
        OwnedSnapshotPlan const plan = AddOwnedSnapshotReads(reads, GetAccountId(player), std::nullopt, false);
        RunCollectionReads(player, throttleKey, reads,
            [plan, includeRecent](Player* target, CollectionReadResults const& results)
        {
            SendStatsReply(target, ReadOwnedSnapshot(plan, results), plan.accountId, includeRecent);
        });
    }

    void SendBonusesReply(Player* player, uint32 mountCount)
    {
        DCAddon::JsonValue payload;
        payload.SetObject();
        payload.Set("mountSpeedBonus", GetMountSpeedBonusPercent(mountCount));
        payload.Set("mountCount", mountCount);
        payload.Set("nextThreshold", GetNextMountThreshold(mountCount));
        payload.Set("mountsToNext", GetNextMountThreshold(mountCount) > 0 ?
            static_cast<int32>(GetNextMountThreshold(mountCount) - mountCount) : 0);

        // Future bonuses can be added here
        payload.Set("petBonusActive", false);  // Placeholder for pet battle bonus
        payload.Set("toyBonusActive", false);  // Placeholder for toy cooldown reduction

        SendCollectionWave1Payload(player,
            DCAddon::Opcode::Collection::SMSG_BONUSES,
            payload.Encode());
    }

    // Only the mount count is used: one COUNT instead of every type's count plus the title and appearance lists
    void SendBonuses(Player* player, uint16 throttleKey)
    {
        if (!player || !player->GetSession())
            return;

        std::string const itemsEntryCol = GetCharEntryColumn("dc_collection_items");
        std::string const sql = itemsEntryCol.empty() ? std::string() : Acore::StringFormat(
            "SELECT COUNT(DISTINCT {}) FROM dc_collection_items "
            "WHERE account_id = {} AND unlocked = 1 AND {}",
            itemsEntryCol, GetAccountId(player),
            BuildItemsCollectionTypeWhereClause("collection_type", CollectionType::MOUNT));

        RunCollectionReads(player, throttleKey, { { false, sql } },
            [](Player* target, CollectionReadResults const& results)
        {
            SendBonusesReply(target, results[0] ? results[0]->Fetch()[0].Get<uint32>() : 0);
        });
    }

    void SendCurrencies(Player* player)
    {
        if (!player || !player->GetSession())
            return;

        auto currencies = LoadCurrencies(player);

        DCAddon::JsonValue payload;
        payload.SetObject();
        payload.Set("tokens", currencies[CURRENCY_TOKEN]);
        payload.Set("emblems", currencies[CURRENCY_EMBLEM]);
        payload.Set("points", sPathMgr->GetPoints(GetAccountId(player)));

        SendCollectionJsonPayload(player,
            DCAddon::Opcode::Collection::SMSG_CURRENCIES, payload);
    }

    // Shop Points came after the shop did, and only the characters-database table carries
    // the column. Selecting 0 in its place keeps every other row buyable until it arrives.
    static std::string GetShopPointsPriceExpr(bool useCharacterShop)
    {
        return useCharacterShop && CharacterColumnExists("dc_collection_shop", "price_points")
            ? "price_points" : "0";
    }

    void SendShopDataReply(Player* player, QueryResult const& result, OwnedCollectionSnapshot const& snapshot,
        std::string const& category, bool omitStatic);

    void SendShopData(Player* player, std::string const& category, bool omitStatic, uint16 throttleKey)
    {
        if (!player || !player->GetSession())
            return;

        if (!sConfigMgr->GetOption<bool>(Config::SHOP_ENABLED, true))
        {
            DCAddon::SendError(player, MODULE, "Shop is currently disabled",
                DCAddon::ErrorCode::MODULE_DISABLED, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        uint32 accountId = GetAccountId(player);

        bool useCharacterShop = CharacterTableExists("dc_collection_shop") &&
            CharacterColumnExists("dc_collection_shop", "id") &&
            CharacterColumnExists("dc_collection_shop", "collection_type") &&
            CharacterColumnExists("dc_collection_shop", "price_tokens") &&
            CharacterColumnExists("dc_collection_shop", "price_emblems") &&
            CharacterColumnExists("dc_collection_shop", "discount_percent") &&
            CharacterColumnExists("dc_collection_shop", "available_from") &&
            CharacterColumnExists("dc_collection_shop", "available_until") &&
            CharacterColumnExists("dc_collection_shop", "stock_remaining") &&
            CharacterColumnExists("dc_collection_shop", "featured") &&
            CharacterColumnExists("dc_collection_shop", "enabled");

        std::string shopEntryCol;
        if (useCharacterShop)
        {
            if (CharacterColumnExists("dc_collection_shop", "entry_id"))
                shopEntryCol = "entry_id";
            else if (CharacterColumnExists("dc_collection_shop", "entry"))
                shopEntryCol = "entry";

            if (shopEntryCol.empty())
                useCharacterShop = false;
        }

        if (!useCharacterShop)
            shopEntryCol = GetWorldEntryColumn("dc_collection_shop");

        if (shopEntryCol.empty())
        {
            DCAddon::SendError(player, MODULE, "Shop table schema mismatch",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        // Query shop items based on category
        std::string query =
            "SELECT id, collection_type, " + shopEntryCol + ", price_tokens, price_emblems, "
            "       discount_percent, available_until, stock_remaining, featured, " +
            GetShopPointsPriceExpr(useCharacterShop) + " "
            "FROM dc_collection_shop "
            "WHERE enabled = 1 AND (available_from IS NULL OR available_from <= NOW()) "
            "  AND (available_until IS NULL OR available_until >= NOW()) "
            "  AND collection_type != 3";

        if (!category.empty() && category != "all")
        {
            uint8 typeId = 0;
            if (category == "mounts") typeId = 1;
            else if (category == "pets") typeId = 2;
            else if (category == "heirlooms") typeId = 4;
            else if (category == "titles") typeId = 5;
            else if (category == "transmog") typeId = 6;

            if (typeId > 0)
                query += " AND collection_type = " + std::to_string(typeId);
        }

        query += " ORDER BY featured DESC, id ASC LIMIT 100";

        // The shop rows, and the account's owned rows for the "owned" marks
        std::vector<CollectionRead> reads = { { !useCharacterShop, query } };
        OwnedSnapshotPlan const plan = AddOwnedSnapshotReads(reads, accountId, std::nullopt, false);
        RunCollectionReads(player, throttleKey, reads,
            [plan, category, omitStatic](Player* target, CollectionReadResults const& results)
        {
            SendShopDataReply(target, results[0], ReadOwnedSnapshot(plan, results), category, omitStatic);
        });
    }

    void SendShopDataReply(Player* player, QueryResult const& result, OwnedCollectionSnapshot const& snapshot,
        std::string const& category, bool omitStatic)
    {
        uint32 const accountId = GetAccountId(player);

        DCAddon::JsonValue items;
        items.SetArray();

        if (result)
        {
            // Get player's owned items to mark as owned
            std::unordered_set<std::string> ownedItems;
            for (int t = 1; t <= 6; ++t)
            {
                auto owned = GetOwnedEntries(snapshot, accountId, static_cast<CollectionType>(t));
                for (uint32 id : owned)
                {
                    ownedItems.insert(std::to_string(t) + "_" + std::to_string(id));
                }
            }

            do
            {
                Field* fields = result->Fetch();

                uint32 shopId = fields[0].Get<uint32>();
                uint8 collType = fields[1].Get<uint8>();
                uint32 entryId = fields[2].Get<uint32>();
                uint32 priceTokens = fields[3].Get<uint32>();
                uint32 priceEmblems = fields[4].Get<uint32>();
                uint8 discount = fields[5].Get<uint8>();
                // fields[6] = available_until (can be null)
                int32 stock = fields[7].IsNull() ? -1 : fields[7].Get<int32>();
                bool featured = fields[8].Get<bool>();
                uint32 pricePoints = fields[9].Get<uint32>();

                uint32 ownedEntryId = entryId;
                uint32 appearanceId = 0;
                uint32 itemId = 0;
                if (collType == static_cast<uint8>(CollectionType::TRANSMOG))
                {
                    // Try entryId as itemId. item_template is fully resident in
                    // sObjectMgr, so resolve it in memory -- this runs once per
                    // shop row (up to 100) on the world thread.
                    if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(entryId))
                    {
                        appearanceId = proto->DisplayInfoID;
                        itemId = entryId;
                    }
                    else
                    {
                        // Treat entryId as displayId
                        appearanceId = entryId;
                        if (TransmogAppearanceVariant const* v = FindAnyVariant(appearanceId))
                            itemId = v->canonicalItemId;
                    }

                    ownedEntryId = appearanceId;
                }

                std::string key = std::to_string(collType) + "_" + std::to_string(ownedEntryId);
                bool owned = ownedItems.count(key) > 0;
                bool sendStatic = !omitStatic ||
                    collType == static_cast<uint8>(CollectionType::TRANSMOG);

                // Resolve name and icon for the shop item
                std::string itemName;
                std::string itemIcon;
                uint32 itemRarity = 0;

                if (sendStatic)
                {
                    switch (static_cast<CollectionType>(collType))
                    {
                        case CollectionType::MOUNT:
                        {
                            // Mounts use spell data
                            if (SpellInfo const* spell = sSpellMgr->GetSpellInfo(entryId))
                            {
                                itemName = spell->SpellName[0]; // English locale
                                // Spell icons are stored as client texture IDs; client can use GetSpellTexture
                                itemIcon = std::to_string(spell->SpellIconID);
                            }
                            break;
                        }
                        case CollectionType::PET:
                        {
                            // Pets are usually items that teach a pet spell
                            if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(entryId))
                            {
                                itemName = proto->Name1;
                                itemIcon = std::to_string(proto->DisplayInfoID);
                                itemRarity = proto->Quality;
                            }
                            break;
                        }
                        case CollectionType::HEIRLOOM:
                        {
                            if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(entryId))
                            {
                                itemName = proto->Name1;
                                itemIcon = std::to_string(proto->DisplayInfoID);
                                itemRarity = proto->Quality;
                            }
                            break;
                        }
                        case CollectionType::TITLE:
                        {
                            if (CharTitlesEntry const* title = ResolveTitleEntryByAnyKey(entryId))
                                itemName = title->nameMale[0]; // English locale
                            itemIcon = ""; // Titles don't have icons; client uses static icon
                            break;
                        }
                        case CollectionType::TRANSMOG:
                        {
                            uint32 lookupItemId = itemId ? itemId : entryId;
                            if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(lookupItemId))
                            {
                                itemName = proto->Name1;
                                itemIcon = std::to_string(proto->DisplayInfoID);
                                itemRarity = proto->Quality;
                            }
                            break;
                        }
                        default:
                            break;
                    }
                }

                DCAddon::JsonValue item;
                item.SetObject();
                item.Set("shopId", shopId);
                item.Set("type", collType);
                item.Set("entryId", entryId);
                if (!itemName.empty())
                    item.Set("name", itemName);
                if (!itemIcon.empty())
                    item.Set("icon", itemIcon);
                if (itemRarity > 0)
                    item.Set("rarity", itemRarity);
                if (collType == static_cast<uint8>(CollectionType::TRANSMOG))
                {
                    item.Set("appearanceId", appearanceId);
                    item.Set("itemId", itemId);
                }
                item.Set("priceTokens", priceTokens);
                item.Set("priceEmblems", priceEmblems);
                item.Set("pricePoints", pricePoints);
                item.Set("discount", discount);
                item.Set("stock", stock);
                item.Set("featured", featured);
                item.Set("owned", owned);

                items.Push(item);
            } while (result->NextRow());
        }

        // Get player currencies for display
        auto currencies = LoadCurrencies(player);

        DCAddon::JsonValue payload;
        payload.SetObject();
        payload.Set("items", items);
        payload.Set("category", category);
        payload.Set("tokens", currencies[CURRENCY_TOKEN]);
        payload.Set("emblems", currencies[CURRENCY_EMBLEM]);
        payload.Set("points", sPathMgr->GetPoints(accountId));

        SendCollectionJsonPayload(player,
            DCAddon::Opcode::Collection::SMSG_SHOP_DATA, payload);
    }

    // One purchase of the history page. Buffered before the shop metadata is resolved: when the
    // shop table lives in the world DB the LEFT JOIN is unavailable, and resolving per row cost one
    // query each (up to `limit`, default 50).
    struct ShopHistoryRow
    {
        uint32 purchaseId = 0;
        uint32 shopId = 0;
        uint32 costTokens = 0;
        uint32 costEmblems = 0;
        uint32 characterId = 0;
        std::string characterName;
        uint32 costGold = 0;
        uint32 purchaseDate = 0;
        uint32 costPoints = 0;
        uint8 collType = 0;
        uint32 entryId = 0;
    };

    std::vector<ShopHistoryRow> ReadShopHistoryRows(QueryResult const& result, bool joinedCharacterShop)
    {
        std::vector<ShopHistoryRow> rows;
        if (result)
        {
            do
            {
                Field* fields = result->Fetch();

                ShopHistoryRow row;
                row.purchaseId = fields[0].Get<uint32>();
                row.shopId = fields[1].Get<uint32>();
                row.costTokens = fields[2].Get<uint32>();
                row.costEmblems = fields[3].Get<uint32>();
                row.characterId = fields[4].Get<uint32>();
                row.characterName = fields[5].Get<std::string>();
                row.costGold = fields[6].Get<uint32>();
                row.purchaseDate = fields[7].Get<uint32>();
                row.costPoints = fields[8].Get<uint32>();

                if (joinedCharacterShop)
                {
                    row.collType = fields[9].Get<uint8>();
                    row.entryId = fields[10].Get<uint32>();
                }

                rows.push_back(std::move(row));
            } while (result->NextRow());
        }

        return rows;
    }

    // The world-DB shop entries of the page, in one statement
    std::string BuildShopHistoryMetadataQuery(std::vector<ShopHistoryRow> const& rows,
        std::string const& worldShopEntryCol)
    {
        std::string shopIdList;
        for (auto const& row : rows)
        {
            if (!shopIdList.empty())
                shopIdList += ",";
            shopIdList += std::to_string(row.shopId);
        }

        return "SELECT id, collection_type, " + worldShopEntryCol +
            " FROM dc_collection_shop WHERE id IN (" + shopIdList + ")";
    }

    void ApplyShopHistoryMetadata(std::vector<ShopHistoryRow>& rows, QueryResult const& shopResult)
    {
        std::unordered_map<uint32, std::pair<uint8, uint32>> shopMeta;
        if (shopResult)
        {
            do
            {
                Field* shopFields = shopResult->Fetch();
                shopMeta[shopFields[0].Get<uint32>()] = {
                    shopFields[1].Get<uint8>(), shopFields[2].Get<uint32>() };
            } while (shopResult->NextRow());
        }

        for (auto& row : rows)
        {
            auto it = shopMeta.find(row.shopId);
            if (it != shopMeta.end())
            {
                row.collType = it->second.first;
                row.entryId = it->second.second;
            }
        }
    }

    void SendShopHistoryReply(Player* player, std::vector<ShopHistoryRow> const& rows, uint32 total,
        uint32 limit, uint32 offset)
    {
        DCAddon::JsonValue items;
        items.SetArray();
        uint32 count = 0;

        if (!rows.empty())
        {
            for (auto const& row : rows)
            {
                uint32 purchaseId = row.purchaseId;
                uint32 shopId = row.shopId;
                uint32 costTokens = row.costTokens;
                uint32 costEmblems = row.costEmblems;
                uint32 characterId = row.characterId;
                std::string const& characterName = row.characterName;
                uint32 costGold = row.costGold;
                uint32 purchaseDate = row.purchaseDate;
                uint8 collType = row.collType;
                uint32 entryId = row.entryId;

                std::string itemName;
                std::string itemIcon;
                uint32 itemRarity = 2;
                uint32 itemId = 0;
                uint32 spellId = 0;

                switch (static_cast<CollectionType>(collType))
                {
                    case CollectionType::MOUNT:
                    {
                        spellId = entryId;
                        if (SpellInfo const* spell = sSpellMgr->GetSpellInfo(entryId))
                        {
                            itemName = spell->SpellName[0];
                            itemIcon = std::to_string(spell->SpellIconID);
                        }
                        break;
                    }
                    case CollectionType::PET:
                    {
                        itemId = entryId;
                        if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(entryId))
                        {
                            itemName = proto->Name1;
                            itemIcon = std::to_string(proto->DisplayInfoID);
                            itemRarity = proto->Quality;
                        }
                        break;
                    }
                    case CollectionType::HEIRLOOM:
                    {
                        itemId = entryId;
                        if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(entryId))
                        {
                            itemName = proto->Name1;
                            itemIcon = std::to_string(proto->DisplayInfoID);
                            itemRarity = proto->Quality;
                        }
                        break;
                    }
                    case CollectionType::TITLE:
                    {
                        if (CharTitlesEntry const* title = ResolveTitleEntryByAnyKey(entryId))
                            itemName = title->nameMale[0];
                        break;
                    }
                    case CollectionType::TRANSMOG:
                    {
                        uint32 lookupItemId = entryId;
                        if (!sObjectMgr->GetItemTemplate(lookupItemId))
                        {
                            if (TransmogAppearanceVariant const* v = FindAnyVariant(entryId))
                                lookupItemId = v->canonicalItemId;
                        }

                        itemId = lookupItemId;
                        if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(lookupItemId))
                        {
                            itemName = proto->Name1;
                            itemIcon = std::to_string(proto->DisplayInfoID);
                            itemRarity = proto->Quality;
                        }
                        break;
                    }
                    default:
                        break;
                }

                if (itemName.empty())
                    itemName = "Shop Item #" + std::to_string(shopId);

                DCAddon::JsonValue item;
                item.SetObject();
                item.Set("purchaseId", purchaseId);
                item.Set("shopId", shopId);
                item.Set("type", collType);
                item.Set("entryId", entryId);
                item.Set("name", itemName);
                item.Set("icon", itemIcon);
                item.Set("rarity", itemRarity);
                item.Set("costTokens", costTokens);
                item.Set("costEmblems", costEmblems);
                item.Set("costPoints", row.costPoints);
                item.Set("costGold", costGold);
                item.Set("characterId", characterId);
                item.Set("characterName", characterName);
                item.Set("purchaseDate", purchaseDate);

                if (itemId)
                    item.Set("itemId", itemId);
                if (spellId)
                    item.Set("spellId", spellId);

                items.Push(item);
                ++count;
            }
        }

        DCAddon::JsonValue payload;
        payload.SetObject();
        payload.Set("items", items);
        payload.Set("count", count);
        payload.Set("total", total);
        payload.Set("limit", limit);
        payload.Set("offset", offset);
        SendCollectionJsonPayload(player,
            DCAddon::Opcode::Collection::SMSG_SHOP_HISTORY, payload);
    }

    void SendShopHistory(Player* player, uint32 limit, uint32 offset, uint16 throttleKey)
    {
        if (!player || !player->GetSession())
            return;

        if (!CharacterTableExists("dc_collection_shop_purchases"))
        {
            SendShopHistoryReply(player, {}, 0, 0, 0);
            return;
        }

        std::string const& purchaseIdCol = GetShopPurchaseIdColumn();
        std::string const& purchaseShopCol = GetShopPurchaseShopColumn();
        std::string const& purchaseTokensCol = GetShopPurchaseTokensColumn();
        std::string const& purchaseEmblemsCol = GetShopPurchaseEmblemsColumn();

        if (purchaseIdCol.empty() || purchaseShopCol.empty() ||
            purchaseTokensCol.empty() || purchaseEmblemsCol.empty())
        {
            DCAddon::SendError(player, MODULE, "Shop history table schema mismatch",
                DCAddon::ErrorCode::BAD_FORMAT,
                DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        if (limit == 0)
            limit = 50;
        if (limit > 200)
            limit = 200;

        uint32 accountId = GetAccountId(player);

        std::string const& characterIdCol = GetShopPurchaseCharacterIdColumn();
        std::string const& characterNameCol = GetShopPurchaseCharacterNameColumn();
        std::string const& purchaseGoldCol = GetShopPurchaseGoldColumn();

        bool canJoinCharacterShop = CharacterTableExists("dc_collection_shop") &&
            CharacterColumnExists("dc_collection_shop", "id") &&
            CharacterColumnExists("dc_collection_shop", "collection_type");

        std::string characterShopEntryCol;
        if (canJoinCharacterShop)
        {
            if (CharacterColumnExists("dc_collection_shop", "entry_id"))
                characterShopEntryCol = "entry_id";
            else if (CharacterColumnExists("dc_collection_shop", "entry"))
                characterShopEntryCol = "entry";

            if (characterShopEntryCol.empty())
                canJoinCharacterShop = false;
        }

        bool canResolveWorldShopMetadata = false;
        std::string worldShopEntryCol;
        if (!canJoinCharacterShop && WorldTableExists("dc_collection_shop"))
        {
            worldShopEntryCol = GetWorldEntryColumn("dc_collection_shop");
            canResolveWorldShopMetadata = !worldShopEntryCol.empty();
        }

        std::string characterIdExpr = characterIdCol.empty() ?
            "0" : ("p." + characterIdCol);
        std::string characterNameExpr = characterNameCol.empty() ?
            "''" : ("COALESCE(p." + characterNameCol + ", '')");
        std::string goldExpr = purchaseGoldCol.empty() ?
            "0" : ("p." + purchaseGoldCol);
        std::string pointsExpr = CharacterColumnExists("dc_collection_shop_purchases", "cost_points") ?
            "p.cost_points" : "0";

        std::string const totalQuery = Acore::StringFormat(
            "SELECT COUNT(*) FROM dc_collection_shop_purchases WHERE account_id = {}",
            accountId);

        std::string query =
            "SELECT p." + purchaseIdCol + ", p." + purchaseShopCol +
            ", p." + purchaseTokensCol + ", p." + purchaseEmblemsCol +
            ", " + characterIdExpr + ", " + characterNameExpr +
            ", " + goldExpr + ", UNIX_TIMESTAMP(p.purchase_date), " + pointsExpr;

        if (canJoinCharacterShop)
            query += ", COALESCE(s.collection_type, 0), COALESCE(s." +
                characterShopEntryCol + ", 0)";

        query += " FROM dc_collection_shop_purchases p ";

        if (canJoinCharacterShop)
            query += "LEFT JOIN dc_collection_shop s ON s.id = p." +
                purchaseShopCol + " ";

        query += "WHERE p.account_id = " + std::to_string(accountId) + " ";
        query += "ORDER BY p.purchase_date DESC, p." + purchaseIdCol + " DESC ";
        query += "LIMIT " + std::to_string(limit) + " OFFSET " +
            std::to_string(offset);

        RunCollectionReads(player, throttleKey, { { false, totalQuery }, { false, query } },
            [canJoinCharacterShop, canResolveWorldShopMetadata, worldShopEntryCol, limit, offset, throttleKey](
                Player* target, CollectionReadResults const& results)
        {
            uint32 const total = results[0] ? results[0]->Fetch()[0].Get<uint32>() : 0;
            std::vector<ShopHistoryRow> const rows = ReadShopHistoryRows(results[1], canJoinCharacterShop);
            if (!canResolveWorldShopMetadata || rows.empty())
            {
                SendShopHistoryReply(target, rows, total, limit, offset);
                return;
            }

            // The shop table lives in the world DB: the page's shop entries take a second read
            std::string const metadataQuery = BuildShopHistoryMetadataQuery(rows, worldShopEntryCol);
            RunCollectionReads(target, throttleKey, { { true, metadataQuery } },
                [rows, total, limit, offset](Player* recipient, CollectionReadResults const& metadata)
            {
                std::vector<ShopHistoryRow> resolved = rows;
                ApplyShopHistoryMetadata(resolved, metadata[0]);
                SendShopHistoryReply(recipient, resolved, total, limit, offset);
            });
        });
    }

    void SendWishlistReply(Player* player, std::vector<std::pair<uint8, uint32>> const& wishlist)
    {
        DCAddon::JsonValue items;
        items.SetArray();

        for (auto const& [type, entryId] : wishlist)
        {
            DCAddon::JsonValue item;
            item.SetObject();
            item.Set("type", type);
            item.Set("entryId", entryId);
            items.Push(item);
        }

        uint32 maxItems = sConfigMgr->GetOption<uint32>(Config::WISHLIST_MAX_ITEMS, 25);

        DCAddon::JsonValue payload;
        payload.SetObject();
        payload.Set("items", items);
        payload.Set("count", static_cast<uint32>(wishlist.size()));
        payload.Set("maxItems", maxItems);

        SendCollectionJsonPayload(player,
            DCAddon::Opcode::Collection::SMSG_WISHLIST_DATA, payload);
    }

    void SendWishlistData(Player* player, uint16 throttleKey)
    {
        if (!player || !player->GetSession())
            return;

        if (!sConfigMgr->GetOption<bool>(Config::WISHLIST_ENABLED, true))
        {
            DCAddon::SendError(player, MODULE, "Wishlist is currently disabled",
                DCAddon::ErrorCode::MODULE_DISABLED, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        RunCollectionReads(player, throttleKey, { { false, BuildWishlistQuery(GetAccountId(player)) } },
            [](Player* target, CollectionReadResults const& results)
        {
            SendWishlistReply(target, ReadWishlistRows(results[0]));
        });
    }

    void SendItemLearned(Player* player, CollectionType type, uint32 entryId)
    {
        if (!player || !player->GetSession())
            return;

        DCAddon::JsonMessage msg(MODULE, DCAddon::Opcode::Collection::SMSG_ITEM_LEARNED);
        msg.Set("type", static_cast<uint8>(type));
        msg.Set("entryId", entryId);

        msg.Send(player);

        // Check wishlist notification
        uint32 accountId = GetAccountId(player);
        if (IsOnWishlist(accountId, type, entryId))
        {
            SendWishlistAvailablePayload(player,
                static_cast<uint8>(type), entryId,
                "A wishlist item is now in your collection!");

            // Remove from wishlist
            std::string const& wishIdCol = GetWishlistIdColumn();
            if (wishIdCol.empty())
                return;

            if (WishlistCollectionTypeIsEnum())
            {
                std::string typeStr = WishlistTypeToString(static_cast<uint8>(type));
                if (typeStr.empty())
                    return;
                CharacterDatabase.Execute(  // sql-ok: typeStr comes from WishlistTypeToString(), a fixed enum->literal map, and empty is rejected above
                    "DELETE FROM dc_collection_wishlist WHERE account_id = {} AND collection_type = '{}' AND {} = {}",
                    accountId, typeStr, wishIdCol, entryId);
            }
            else
            {
                CharacterDatabase.Execute(
                    "DELETE FROM dc_collection_wishlist WHERE account_id = {} AND collection_type = {} AND {} = {}",
                    accountId, static_cast<uint8>(type), wishIdCol, entryId);
            }
        }
    }

    // =======================================================================
    // Grant notifications (SMSG_COLLECTIBLE_GRANTED)
    //
    // Successor to SendItemLearned: carries where the collectible came from and
    // can batch a burst into one push. SendItemLearned is still emitted
    // alongside it so addon builds predating 0x6B keep working; a client that
    // understands both suppresses the duplicate.
    // =======================================================================

    void SendCollectiblesGranted(Player* player, std::vector<GrantedCollectible> const& items,
        std::string const& sourceType, std::string const& sourceText)
    {
        if (!player || !player->GetSession() || items.empty())
            return;

        DCAddon::JsonValue entries;
        entries.SetArray(items.size());

        for (GrantedCollectible const& granted : items)
        {
            if (!granted.entryId)
                continue;

            DCAddon::JsonValue entry;
            entry.SetObject();
            entry.Set("type", static_cast<uint32>(static_cast<uint8>(granted.type)));
            entry.Set("entryId", granted.entryId);
            entries.Push(std::move(entry));
        }

        if (entries.Size() == 0)
            return;

        DCAddon::JsonValue payload;
        payload.SetObject();
        payload.Set("count", static_cast<uint32>(entries.Size()));
        payload.Set("items", std::move(entries));

        if (!sourceType.empty())
            payload.Set("sourceType", sourceType);

        if (!sourceText.empty())
            payload.Set("source", sourceText);

        SendCollectionJsonPayload(player,
            DCAddon::Opcode::Collection::SMSG_COLLECTIBLE_GRANTED, payload);

        // Legacy push + wishlist bookkeeping, which is per item.
        for (GrantedCollectible const& granted : items)
        {
            if (granted.entryId)
                SendItemLearned(player, granted.type, granted.entryId);
        }
    }

    void SendCollectibleGranted(Player* player, CollectionType type, uint32 entryId,
        std::string const& sourceType, std::string const& sourceText)
    {
        std::vector<GrantedCollectible> const items{ GrantedCollectible{ type, entryId } };
        SendCollectiblesGranted(player, items, sourceType, sourceText);
    }

    void SendCollectionSyncComplete(Player* player, uint32 spellsTaught, uint32 titlesApplied)
    {
        if (!player || !player->GetSession())
            return;

        // Same opcode, no items: "the account-wide collection finished applying
        // to this character - refresh, no relog needed".
        DCAddon::JsonValue payload;
        payload.SetObject();
        payload.Set("syncComplete", true);
        payload.Set("spellsTaught", spellsTaught);
        payload.Set("titlesApplied", titlesApplied);

        SendCollectionJsonPayload(player,
            DCAddon::Opcode::Collection::SMSG_COLLECTIBLE_GRANTED, payload);
    }

    // =======================================================================
    // Handler Functions - Process Requests
    // =======================================================================

    namespace
    {
        // Purchases whose dc_collection_items row may still be queued. The grant
        // writes it asynchronously while the ownership check reads synchronously, so
        // a second BUY arriving before that write (a double-click) found the item not
        // owned and was charged again. Keyed by account and collection type (packed)
        // and the entry as the grant stores it.
        using ShopPurchaseKey = std::pair<uint64, uint32>;

        constexpr uint32 RECENT_SHOP_PURCHASE_MS = 5u * 60u * 1000u;

        std::mutex s_RecentShopPurchasesMutex;
        std::map<ShopPurchaseKey, uint32> s_RecentShopPurchases; // key -> getMSTime() of the purchase

        ShopPurchaseKey MakeShopPurchaseKey(uint32 accountId, uint8 type, uint32 entryId)
        {
            return { (uint64(accountId) << 8) | type, entryId };
        }

        bool IsRecentShopPurchase(ShopPurchaseKey const& key)
        {
            std::lock_guard<std::mutex> lock(s_RecentShopPurchasesMutex);
            uint32 const now = getMSTime();
            for (auto it = s_RecentShopPurchases.begin(); it != s_RecentShopPurchases.end();)
            {
                if (getMSTimeDiff(it->second, now) >= RECENT_SHOP_PURCHASE_MS)
                    it = s_RecentShopPurchases.erase(it);
                else
                    ++it;
            }

            return s_RecentShopPurchases.count(key) > 0;
        }

        void RecordRecentShopPurchase(ShopPurchaseKey const& key)
        {
            std::lock_guard<std::mutex> lock(s_RecentShopPurchasesMutex);
            s_RecentShopPurchases[key] = getMSTime();
        }

        // Serialises the read and the decrement of a limited row's stock.
        std::mutex s_ShopStockMutex;
    }

    void HandleBuyItem(Player* player, uint32 shopId, bool payWithPoints)
    {
        if (!player || !player->GetSession())
            return;

        if (!sConfigMgr->GetOption<bool>(Config::SHOP_ENABLED, true))
        {
            DCAddon::SendError(player, MODULE, "Shop is currently disabled",
                DCAddon::ErrorCode::MODULE_DISABLED, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        // The grant refuses everything while the collection is disabled; refuse the
        // purchase before the currency is taken, not after.
        if (!IsModuleEnabled())
        {
            DCAddon::SendError(player, MODULE, "Collection is currently disabled",
                DCAddon::ErrorCode::MODULE_DISABLED, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        uint32 accountId = GetAccountId(player);

        std::string itemsEntryCol = GetCharEntryColumn("dc_collection_items");
        if (itemsEntryCol.empty())
        {
            SendPurchaseResultPayload(player, false,
                "Collection table schema mismatch");
            return;
        }

        // The same table choice as SendShopData, so a purchase reads the row the
        // player was shown.
        bool useCharacterShop = CharacterTableExists("dc_collection_shop") &&
            CharacterColumnExists("dc_collection_shop", "id") &&
            CharacterColumnExists("dc_collection_shop", "collection_type") &&
            CharacterColumnExists("dc_collection_shop", "price_tokens") &&
            CharacterColumnExists("dc_collection_shop", "price_emblems") &&
            CharacterColumnExists("dc_collection_shop", "discount_percent") &&
            CharacterColumnExists("dc_collection_shop", "available_from") &&
            CharacterColumnExists("dc_collection_shop", "available_until") &&
            CharacterColumnExists("dc_collection_shop", "stock_remaining") &&
            CharacterColumnExists("dc_collection_shop", "featured") &&
            CharacterColumnExists("dc_collection_shop", "enabled");

        std::string shopEntryCol;
        if (useCharacterShop)
        {
            if (CharacterColumnExists("dc_collection_shop", "entry_id"))
                shopEntryCol = "entry_id";
            else if (CharacterColumnExists("dc_collection_shop", "entry"))
                shopEntryCol = "entry";

            if (shopEntryCol.empty())
                useCharacterShop = false;
        }

        if (!useCharacterShop)
            shopEntryCol = GetWorldEntryColumn("dc_collection_shop");

        if (shopEntryCol.empty())
        {
            SendPurchaseResultPayload(player, false,
                "Shop table schema mismatch");
            return;
        }

        auto queryShop = [useCharacterShop](std::string const& sql) -> QueryResult
        {
            return useCharacterShop ? CharacterDatabase.Query(sql) : WorldDatabase.Query(sql);
        };

        auto executeShopNow = [useCharacterShop](std::string const& sql)
        {
            if (useCharacterShop)
                CharacterDatabase.DirectExecute(sql);
            else
                WorldDatabase.DirectExecute(sql);
        };

        // Get shop item details. The availability rules are the browse query's
        // (SendShopData): a row outside its window, or a toy, was still for sale to
        // anyone who sent its id.
        QueryResult result = queryShop(Acore::StringFormat(
            "SELECT collection_type, {}, price_tokens, price_emblems, stock_remaining, discount_percent, {} "
            "FROM dc_collection_shop WHERE id = {} AND enabled = 1 "
            "AND (available_from IS NULL OR available_from <= NOW()) "
            "AND (available_until IS NULL OR available_until >= NOW()) "
            "AND collection_type != 3",
            shopEntryCol, GetShopPointsPriceExpr(useCharacterShop), shopId));

        if (!result)
        {
            SendPurchaseResultPayload(player, false,
                "Item not found or unavailable");
            return;
        }

        Field* fields = result->Fetch();
        uint8 collType = fields[0].Get<uint8>();
        uint32 entryId = fields[1].Get<uint32>();
        uint32 priceTokens = fields[2].Get<uint32>();
        uint32 priceEmblems = fields[3].Get<uint32>();
        bool const limitedStock = !fields[4].IsNull();
        int32 const stock = limitedStock ? fields[4].Get<int32>() : 0;

        // The sale the browse window advertises (discount_percent) is what is charged.
        uint32 const discount = std::min<uint32>(fields[5].Get<uint8>(), 100u);
        priceTokens = static_cast<uint32>(uint64(priceTokens) * (100u - discount) / 100u);
        priceEmblems = static_cast<uint32>(uint64(priceEmblems) * (100u - discount) / 100u);
        uint32 pricePoints = static_cast<uint32>(uint64(fields[6].Get<uint32>()) * (100u - discount) / 100u);

        // Shop Points replace the tokens and essence rather than adding to them. A row priced
        // only in points is paid that way whatever the request says: it would otherwise cost
        // nothing to a client that asked for the default.
        bool const pointsOnly = pricePoints > 0 && !priceTokens && !priceEmblems;
        if (payWithPoints && !pricePoints)
        {
            SendPurchaseResultPayload(player, false,
                "This item cannot be bought with Shop Points");
            return;
        }

        bool const usePoints = payWithPoints || pointsOnly;
        if (usePoints)
            priceTokens = priceEmblems = 0;
        else
            pricePoints = 0;

        uint32 purchasedEntryId = entryId;
        if (collType == static_cast<uint8>(CollectionType::TRANSMOG))
        {
            // Shop can be configured with itemId or appearanceId; always unlock by appearanceId.
            // Resolved from the resident item_template store rather than the DB.
            if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(entryId))
            {
                purchasedEntryId = proto->DisplayInfoID;
            }
            else
            {
                purchasedEntryId = entryId;
                if (!FindAnyVariant(purchasedEntryId))
                {
                    SendPurchaseResultPayload(player, false,
                        "Invalid transmog appearance");
                    return;
                }
            }
        }

        // Check stock. A count below zero is an old over-sold row, not unlimited stock.
        if (limitedStock && stock <= 0)
        {
            SendPurchaseResultPayload(player, false,
                "Item is out of stock");
            return;
        }

        CollectionType const purchasedType =
            static_cast<CollectionType>(collType);

        // Validate before charging: a misconfigured shop row must not take the
        // player's currency and hand back a collection entry that resolves to
        // nothing. Checked in the form the grant stores (a mount sold by its
        // teaching item is owned as its spell), so ownership below is tested
        // against the same row the grant would find.
        uint32 const ownedEntryId = NormalizeCollectibleEntry(purchasedType, purchasedEntryId);
        if (!ownedEntryId || !ValidateCollectibleEntry(purchasedType, ownedEntryId))
        {
            LOG_ERROR("module.dc", "DC-Collection: shop row {} offers {} {} which does not resolve to a usable collectible.",
                shopId, CollectionTypeToName(purchasedType), purchasedEntryId);

            SendPurchaseResultPayload(player, false,
                "This item is misconfigured - please report it");
            return;
        }

        // Check if already owned, including a purchase whose row is still queued.
        // HasCollectionItem is one indexed LIMIT 1 lookup; the old
        // LoadPlayerCollection call pulled the account's entire list of that type
        // just to search it.
        ShopPurchaseKey const purchaseKey = MakeShopPurchaseKey(accountId, collType, ownedEntryId);
        if (IsRecentShopPurchase(purchaseKey) || HasCollectionItem(accountId, purchasedType, ownedEntryId))
        {
            SendPurchaseResultPayload(player, false,
                "You already own this item");
            return;
        }

        // Check currencies. This count includes a stack sitting in an open trade
        // window; RemoveCurrency below checks what it can actually take
        // (GetSpendableItemCount) and the purchase fails cleanly if that falls short.
        auto currencies = LoadCurrencies(player);
        if (currencies[CURRENCY_TOKEN] < priceTokens || currencies[CURRENCY_EMBLEM] < priceEmblems
            || sPathMgr->GetPoints(accountId) < pricePoints)
        {
            SendPurchaseResultPayload(player, false,
                "Insufficient currency");
            return;
        }

        // Deduct currencies using the shared ItemUpgrade currency implementation.
        DarkChaos::ItemUpgrade::UpgradeManager* mgr = DarkChaos::ItemUpgrade::GetUpgradeManager();
        if (!mgr)
        {
            SendPurchaseResultPayload(player, false,
                "Currency system unavailable");
            return;
        }

        // Limited stock is taken before the player pays, synchronously and under a
        // lock, so the next buyer's read already sees it. The old decrement was
        // queued after the sale: two buyers could both read the last unit, and the
        // second decrement drove the count below zero, which read as unlimited.
        bool reservedStock = false;
        if (limitedStock)
        {
            std::lock_guard<std::mutex> lock(s_ShopStockMutex);
            QueryResult stockResult = queryShop(Acore::StringFormat(
                "SELECT stock_remaining FROM dc_collection_shop WHERE id = {}", shopId));
            Field* stockField = stockResult ? stockResult->Fetch() : nullptr;
            if (!stockField || (!stockField[0].IsNull() && stockField[0].Get<int32>() <= 0))
            {
                SendPurchaseResultPayload(player, false,
                    "Item is out of stock");
                return;
            }

            if (!stockField[0].IsNull())
            {
                executeShopNow(Acore::StringFormat(
                    "UPDATE dc_collection_shop SET stock_remaining = stock_remaining - 1 "
                    "WHERE id = {} AND stock_remaining > 0", shopId));
                reservedStock = true;
            }
        }

        auto releaseStock = [&]()
        {
            if (!reservedStock)
                return;

            std::lock_guard<std::mutex> lock(s_ShopStockMutex);
            executeShopNow(Acore::StringFormat(
                "UPDATE dc_collection_shop SET stock_remaining = stock_remaining + 1 "
                "WHERE id = {} AND stock_remaining IS NOT NULL", shopId));
        };

        uint32 playerGuid = player->GetGUID().GetCounter();
        uint32 season = DarkChaos::ItemUpgrade::GetCurrentSeasonId();

        if (pricePoints > 0 && !sPathMgr->TrySpendPoints(player, pricePoints))
        {
            releaseStock();
            SendPurchaseResultPayload(player, false,
                "Insufficient currency");
            return;
        }

        if (priceTokens > 0 && !mgr->RemoveCurrency(playerGuid, DarkChaos::ItemUpgrade::CURRENCY_UPGRADE_TOKEN, priceTokens, season))
        {
            releaseStock();
            SendPurchaseResultPayload(player, false,
                "Insufficient currency");
            return;
        }

        if (priceEmblems > 0 && !mgr->RemoveCurrency(playerGuid, DarkChaos::ItemUpgrade::CURRENCY_ARTIFACT_ESSENCE, priceEmblems, season))
        {
            if (priceTokens > 0)
            mgr->AddCurrency(playerGuid, DarkChaos::ItemUpgrade::CURRENCY_UPGRADE_TOKEN, priceTokens, season);

            releaseStock();
            SendPurchaseResultPayload(player, false,
                "Insufficient currency");
            return;
        }

        // Sync inventory ONCE after all currency operations (using centralized utility)
        DarkChaos::CrossSystem::CurrencyUtils::SyncInventoryToDB(
            playerGuid, season, player, DarkChaos::ItemUpgrade::CURRENCY_UPGRADE_TOKEN, 0, true);

        // Unlock through the grant API so the purchase is immediately usable:
        // the row alone left the mount/pet spell untaught until the next login
        // sync, which is why bought mounts appeared in the UI but not in the
        // spellbook.
        GrantOptions grantOptions;
        grantOptions.sourceType = "SHOP";
        grantOptions.sourceId = shopId;
        grantOptions.sourceText = "Collection Shop";
        grantOptions.skipValidation = true;  // validated above, before charging
        grantOptions.notify = false;         // SMSG_PURCHASE_RESULT covers it

        GrantResult const grant = GrantCollectible(player, purchasedType, purchasedEntryId, grantOptions);

        // Paid for nothing: the grant was refused, or the item turned out to be owned
        // already. Hand the currency back.
        if (!WasNewlyGranted(grant))
        {
            bool refunded = true;
            if (priceTokens > 0)
                refunded = mgr->AddCurrency(playerGuid, DarkChaos::ItemUpgrade::CURRENCY_UPGRADE_TOKEN, priceTokens, season) && refunded;
            if (priceEmblems > 0)
                refunded = mgr->AddCurrency(playerGuid, DarkChaos::ItemUpgrade::CURRENCY_ARTIFACT_ESSENCE, priceEmblems, season) && refunded;

            sPathMgr->RefundPoints(player, pricePoints);

            releaseStock();

            LOG_ERROR("module.dc", "DC-Collection: shop row {} for account {} not granted ({}); refund of {} tokens / {} emblems / {} points {}.",
                shopId, accountId, GrantResultToString(grant), priceTokens, priceEmblems, pricePoints,
                refunded ? "made" : "FAILED");

            SendPurchaseResultPayload(player, false,
                refunded ? "Purchase failed - your currency was refunded"
                         : "Purchase failed - please report it, the refund did not go through");
            return;
        }

        RecordRecentShopPurchase(purchaseKey);

        // Process purchase - use transaction for recording
        auto trans = CharacterDatabase.BeginTransaction();

        // Record purchase
        bool const hasPointsCost = CharacterColumnExists("dc_collection_shop_purchases", "cost_points");
        trans->Append(
            "INSERT INTO dc_collection_shop_purchases (account_id, shop_id, character_id, character_name, purchase_date, cost_tokens, cost_emblems, cost_gold{}) "
            "VALUES ({}, {}, {}, '{}', NOW(), {}, {}, 0{})",
            hasPointsCost ? ", cost_points" : "",
            accountId, shopId, player->GetGUID().GetCounter(), std::string(player->GetName()), priceTokens, priceEmblems,
            hasPointsCost ? Acore::StringFormat(", {}", pricePoints) : "");

        CharacterDatabase.CommitTransaction(trans);

        // Send success response
        auto newCurrencies = LoadCurrencies(player);

        SendPurchaseResultPayload(player, true, "", collType,
            purchasedEntryId, newCurrencies[CURRENCY_TOKEN],
            newCurrencies[CURRENCY_EMBLEM], true, true);

        // Grant push (mount speed bonus and spell teaching already happened in
        // GrantCollectible above; this only adds the item to the client's
        // collection view and clears any wishlist entry).
        SendCollectibleGranted(player, purchasedType, purchasedEntryId, "SHOP", "Collection Shop");

        DarkChaos::CrossSystem::EventBus::instance()->PublishFeatureUsed(player,
            DarkChaos::CrossSystem::FeatureKind::ShopPurchase, shopId);
    }

    void HandleAddWishlist(Player* player, uint8 type, uint32 entryId)
    {
        if (!player || !player->GetSession())
            return;

        if (!sConfigMgr->GetOption<bool>(Config::WISHLIST_ENABLED, true))
        {
            DCAddon::SendError(player, MODULE, "Wishlist is currently disabled",
                DCAddon::ErrorCode::MODULE_DISABLED, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        uint32 accountId = GetAccountId(player);
        uint32 maxItems = sConfigMgr->GetOption<uint32>(Config::WISHLIST_MAX_ITEMS, 25);

        std::string const& wishIdCol = GetWishlistIdColumn();
        if (wishIdCol.empty())
        {
            SendWishlistUpdatedPayload(player, false, "", 0, 0,
                "Wishlist table schema mismatch");
            return;
        }

        // Check current count
        auto wishlist = LoadWishlist(accountId);
        if (wishlist.size() >= maxItems)
        {
            SendWishlistUpdatedPayload(player, false, "", 0, 0,
                "Wishlist is full (max " + std::to_string(maxItems)
                    + " items)");
            return;
        }

        // Check if already on wishlist
        if (IsOnWishlist(accountId, static_cast<CollectionType>(type), entryId))
        {
            SendWishlistUpdatedPayload(player, false, "", 0, 0,
                "Item is already on your wishlist");
            return;
        }

        // Add to wishlist
        if (WishlistCollectionTypeIsEnum())
        {
            std::string typeStr = WishlistTypeToString(type);
            if (typeStr.empty())
            {
                SendWishlistUpdatedPayload(player, false, "", 0, 0,
                    "Unsupported wishlist type");
                return;
            }

            CharacterDatabase.Execute(  // sql-ok: typeStr comes from WishlistTypeToString(), a fixed enum->literal map, and empty is rejected above
                "INSERT INTO dc_collection_wishlist (account_id, collection_type, {}, added_date) "
                "VALUES ({}, '{}', {}, NOW())",
                wishIdCol, accountId, typeStr, entryId);
        }
        else
        {
            CharacterDatabase.Execute(
                "INSERT INTO dc_collection_wishlist (account_id, collection_type, {}, added_date) "
                "VALUES ({}, {}, {}, NOW())",
                wishIdCol, accountId, type, entryId);
        }

        SendWishlistUpdatedPayload(player, true, "added", type, entryId);
    }

    void HandleRemoveWishlist(Player* player, uint8 type, uint32 entryId)
    {
        if (!player || !player->GetSession())
            return;

        uint32 accountId = GetAccountId(player);

        std::string const& wishIdCol = GetWishlistIdColumn();
        if (wishIdCol.empty())
        {
            SendWishlistUpdatedPayload(player, false, "", 0, 0,
                "Wishlist table schema mismatch");
            return;
        }

        if (WishlistCollectionTypeIsEnum())
        {
            std::string typeStr = WishlistTypeToString(type);
            if (typeStr.empty())
                return;

            CharacterDatabase.Execute(  // sql-ok: typeStr comes from WishlistTypeToString(), a fixed enum->literal map, and empty is rejected above
                "DELETE FROM dc_collection_wishlist WHERE account_id = {} AND collection_type = '{}' AND {} = {}",
                accountId, typeStr, wishIdCol, entryId);
        }
        else
        {
            CharacterDatabase.Execute(
                "DELETE FROM dc_collection_wishlist WHERE account_id = {} AND collection_type = {} AND {} = {}",
                accountId, type, wishIdCol, entryId);
        }

        SendWishlistUpdatedPayload(player, true, "removed", type, entryId);
    }

    namespace
    {
        // Confirms one favorite change. It rides on SMSG_DELTA_SYNC, which every client
        // routes to HandleDeltaSync; clients that predate favorites only read
        // added/removed/hash there and ignore these keys. The client keys its
        // collections by the id it sent, so the reply echoes that id.
        void SendFavoriteUpdatePayload(Player* player, CollectionType type,
            uint32 entryId, bool favorite, std::string const& error = "")
        {
            if (!player || !player->GetSession())
                return;

            std::size_t const slot = GetCollectionTypeSlot(type);
            if (slot >= kCollectionTypeNames.size())
                return;

            DCAddon::JsonValue state;
            state.SetObject();
            state.Set(std::to_string(entryId), favorite);

            DCAddon::JsonValue favorites;
            favorites.SetObject();
            favorites.Set(kCollectionTypeNames[slot], state);

            DCAddon::JsonValue payload;
            payload.SetObject();
            payload.Set("favorites", favorites);
            if (!error.empty())
                payload.Set("favoriteError", error);

            SendCollectionJsonPayload(player,
                DCAddon::Opcode::Collection::SMSG_DELTA_SYNC, payload);
        }

        // Appearance favorites go to dc_transmog_favorites, never to the legacy type-6
        // rows of dc_collection_items. Ownership is the wardrobe's in-memory set, the
        // same check every transmog apply uses, so no query waits on the 1.4M-row table.
        void HandleSetAppearanceFavorite(Player* player, uint32 displayId, bool favorite)
        {
            uint32 const accountId = GetAccountId(player);
            if (!accountId)
                return;

            if (!CharacterTableExists(kAppearanceFavoritesTable))
            {
                SendFavoriteUpdatePayload(player, CollectionType::TRANSMOG, displayId, false,
                    "Appearance favorites are not available yet.");
                return;
            }

            if (!HasTransmogAppearanceUnlocked(accountId, displayId))
            {
                SendFavoriteUpdatePayload(player, CollectionType::TRANSMOG, displayId, false,
                    "Only collected entries can be marked as favorites.");
                return;
            }

            if (favorite)
                CharacterDatabase.Execute(
                    "INSERT IGNORE INTO dc_transmog_favorites (account_id, display_id) VALUES ({}, {})",
                    accountId, displayId);
            else
                CharacterDatabase.Execute(
                    "DELETE FROM dc_transmog_favorites WHERE account_id = {} AND display_id = {}",
                    accountId, displayId);

            SendFavoriteUpdatePayload(player, CollectionType::TRANSMOG, displayId, favorite);
        }
    }

    void HandleSetFavorite(Player* player, uint8 type, uint32 entryId, bool favorite)
    {
        if (!player || !player->GetSession() || !entryId)
            return;

        CollectionType const ct = static_cast<CollectionType>(type);
        switch (ct)
        {
            case CollectionType::MOUNT:
            case CollectionType::PET:
            case CollectionType::TOY:
            case CollectionType::HEIRLOOM:
            case CollectionType::TITLE:
                break;
            case CollectionType::TRANSMOG:
                // The client sends the appearance's display id, the key of
                // dc_transmog_collection and of the owned-appearances payload.
                HandleSetAppearanceFavorite(player, entryId, favorite);
                return;
            default:
                return;
        }

        uint32 const accountId = GetAccountId(player);
        std::string const itemsEntryCol = GetCharEntryColumn("dc_collection_items");
        if (!accountId || itemsEntryCol.empty())
            return;

        // Stored keys that stand for the requested entry. A title row can still hold a
        // legacy bit_index (the same rule as HasCollectionItem).
        std::string keyList = std::to_string(entryId);
        if (ct == CollectionType::TITLE)
        {
            if (CharTitlesEntry const* titleEntry = ResolveTitleEntryByAnyKey(entryId))
            {
                if (titleEntry->ID != entryId)
                    keyList += "," + std::to_string(titleEntry->ID);

                uint32 const legacyBitIndex = titleEntry->bit_index;
                if (legacyBitIndex && legacyBitIndex != entryId && !sCharTitlesStore.LookupEntry(legacyBitIndex))
                    keyList += "," + std::to_string(legacyBitIndex);
            }
        }

        std::string const typeFilter = BuildItemsCollectionTypeWhereClause("collection_type", ct);
        std::string const ownedSql = Acore::StringFormat(
            "SELECT {} FROM dc_collection_items "
            "WHERE account_id = {} AND {} AND {} IN ({}) AND unlocked = 1 LIMIT 1",
            itemsEntryCol, accountId, typeFilter, itemsEntryCol, keyList);

        // Only an owned row can carry the flag. Check first, then write and confirm, so
        // the client's optimistic state is corrected when nothing was stored.
        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(ownedSql)
            .WithCallback([playerGuid = player->GetGUID(), accountId, ct, entryId, favorite,
                itemsEntryCol, typeFilter](QueryResult result)
        {
            Player* owner = ObjectAccessor::FindPlayer(playerGuid);
            if (!result)
            {
                SendFavoriteUpdatePayload(owner, ct, entryId, false,
                    "Only collected entries can be marked as favorites.");
                return;
            }

            uint32 const storedKey = result->Fetch()[0].Get<uint32>();
            CharacterDatabase.Execute(
                "UPDATE dc_collection_items SET is_favorite = {} "
                "WHERE account_id = {} AND {} AND {} = {}",
                favorite ? 1 : 0, accountId, typeFilter, itemsEntryCol, storedKey);

            SendFavoriteUpdatePayload(owner, ct, entryId, favorite);
        }));
    }

    // =======================================================================
    // Use Item Handlers (Summon Mount, Set Title, Summon Heirloom)
    // =======================================================================

    void HandleUseItemMessage(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player || !player->GetSession())
            return;

        if (!DCAddon::IsJsonMessage(msg))
        {
            DCAddon::SendError(player, MODULE, "Invalid request format",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);

        std::string typeStr = json.HasKey("type") ? json["type"].AsString() : "";
        uint32 entryId = 0;
        if (json.HasKey("entryId"))
        {
            if (json["entryId"].IsNumber())
            {
                entryId = json["entryId"].AsUInt32();
            }
            else if (json["entryId"].IsString())
            {
                std::string entryIdStr = json["entryId"].AsString();
                if (!entryIdStr.empty())
                    entryId = static_cast<uint32>(std::strtoul(entryIdStr.c_str(), nullptr, 10));
            }
        }
        bool random = json.HasKey("random") && json["random"].AsBool();

        std::string rawEntryIdStr;
        if (json.HasKey("entryId"))
        {
            if (json["entryId"].IsString())
                rawEntryIdStr = json["entryId"].AsString();
            else if (json["entryId"].IsNumber())
                rawEntryIdStr = std::to_string(json["entryId"].AsUInt32());
        }

        uint8 typeId = 0;
        if (typeStr == "mount" || typeStr == "mounts") typeId = static_cast<uint8>(CollectionType::MOUNT);
        else if (typeStr == "title" || typeStr == "titles") typeId = static_cast<uint8>(CollectionType::TITLE);
        else if (typeStr == "heirloom" || typeStr == "heirlooms") typeId = static_cast<uint8>(CollectionType::HEIRLOOM);
        else if (typeStr == "toy" || typeStr == "toys") typeId = static_cast<uint8>(CollectionType::TOY);
        else if (json.HasKey("type") && json["type"].IsNumber())
            typeId = static_cast<uint8>(json["type"].AsUInt32());

        bool titleDebugEnabled = sConfigMgr->GetOption<bool>("DCCollection.TitleDebug.Enable", false, false);
        if (typeId == static_cast<uint8>(CollectionType::TITLE) && titleDebugEnabled)
        {
            LOG_INFO("module.dc",
                "DC-Collection[TitleDebug] UseItem account={} guid={} type='{}' typeId={} entryId={} rawEntry='{}' isNum={} isStr={}",
                GetAccountId(player),
                player->GetGUID().GetCounter(),
                typeStr,
                typeId,
                entryId,
                rawEntryIdStr,
                (json.HasKey("entryId") && json["entryId"].IsNumber()) ? 1 : 0,
                (json.HasKey("entryId") && json["entryId"].IsString()) ? 1 : 0);
        }

        switch (static_cast<CollectionType>(typeId))
        {
            case CollectionType::MOUNT:
                HandleSummonMount(player, entryId, random);
                break;
            case CollectionType::TITLE:
                HandleSetTitle(player, entryId);
                break;
            case CollectionType::HEIRLOOM:
                HandleSummonHeirloom(player, entryId);
                break;
            case CollectionType::TOY:
                HandleUseToy(player, entryId);
                break;
            default:
                DCAddon::SendError(player, MODULE, "Unsupported collection type for use",
                    DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
                break;
        }
    }

    static bool CanCharacterRideMount(Player* player, uint32 spellId)
    {
        return GetMountRefusal(player, spellId).empty();
    }

    void HandleSummonMount(Player* player, uint32 spellId, bool random)
    {
        if (!player || !player->GetSession())
            return;

        uint32 accountId = GetAccountId(player);

        if (random)
        {
            // Get all collected mounts for this account
            std::vector<uint32> mounts = LoadPlayerCollection(accountId, CollectionType::MOUNT);

            if (mounts.empty())
            {
                DCAddon::SendError(player, MODULE, "No mounts in collection",
                    DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
                return;
            }

            std::erase_if(mounts, [player](uint32 mountSpellId) { return !CanCharacterRideMount(player, mountSpellId); });
            if (mounts.empty())
            {
                DCAddon::SendError(player, MODULE, "None of your mounts can be used by this character",
                    DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
                return;
            }

            // Check config for favorites-only random
            bool favoritesOnly = sConfigMgr->GetOption<bool>("DCCollection.Mounts.RandomFavoritesOnly", false);
            if (favoritesOnly)
            {
                std::vector<uint32> favorites;

                std::string itemsEntryCol = GetCharEntryColumn("dc_collection_items");
                if (itemsEntryCol.empty())
                    return;

                std::string const mountTypeFilter =
                    BuildItemsCollectionTypeWhereClause(
                        "collection_type", CollectionType::MOUNT);

                QueryResult result = CharacterDatabase.Query(
                    "SELECT {} FROM dc_collection_items "
                    "WHERE account_id = {} AND {} AND is_favorite = 1",
                    itemsEntryCol, accountId, mountTypeFilter);
                if (result)
                {
                    do
                    {
                        uint32 const favoriteSpellId = result->Fetch()[0].Get<uint32>();
                        if (CanCharacterRideMount(player, favoriteSpellId))
                            favorites.push_back(favoriteSpellId);
                    } while (result->NextRow());
                }

                if (!favorites.empty())
                    mounts = favorites;
            }

            // Smart mount: prefer ground/flying mounts based on zone flyability
            bool smartMount = sConfigMgr->GetOption<bool>("DCCollection.Mounts.SmartMount", true);
            if (smartMount)
            {
                // Check if player can fly in current zone
                // Determine whether the player is allowed to fly in their current location
                bool canFly = player->canFlyInZone(player->GetMapId(), player->GetZoneId(), nullptr);

                // Mount types: 0=ground, 1=flying, 2=aquatic, 3=all
                // Filter mounts by type based on whether player can fly
                std::vector<uint32> filteredMounts;

                // Query mount types from definitions table
                std::string mountListStr;
                for (size_t i = 0; i < mounts.size(); ++i)
                {
                    if (i > 0)
                        mountListStr += ",";
                    mountListStr += std::to_string(mounts[i]);
                }

                if (!mountListStr.empty())
                {
                    QueryResult defResult = WorldDatabase.Query(
                        "SELECT spell_id, mount_type FROM dc_mount_definitions WHERE spell_id IN ({})",
                        mountListStr);

                    std::unordered_map<uint32, uint8> mountTypes;
                    if (defResult)
                    {
                        do
                        {
                            Field* fields = defResult->Fetch();
                            uint32 mountSpellId = fields[0].Get<uint32>();
                            uint8 mountType = fields[1].Get<uint8>();
                            mountTypes[mountSpellId] = mountType;
                        } while (defResult->NextRow());
                    }

                    for (uint32 mountId : mounts)
                    {
                        auto it = mountTypes.find(mountId);
                        uint8 type = (it != mountTypes.end()) ? it->second : 3; // Default to "all" if not found

                        if (canFly)
                        {
                            // Prefer flying mounts (1) or all-terrain (3)
                            if (type == 1 || type == 3)
                                filteredMounts.push_back(mountId);
                        }
                        else
                        {
                            // Prefer ground mounts (0) or all-terrain (3)
                            if (type == 0 || type == 3)
                                filteredMounts.push_back(mountId);
                        }
                    }

                    // Fallback to all mounts if filtering resulted in empty list
                    if (!filteredMounts.empty())
                        mounts = filteredMounts;
                }
            }

            // Pick random mount
            spellId = mounts[urand(0, mounts.size() - 1)];
        }

        // Verify player owns this mount
        if (!HasCollectionItem(accountId, CollectionType::MOUNT, spellId))
        {
            DCAddon::SendError(player, MODULE, "Mount not in collection",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        std::string const refusal = GetMountRefusal(player, spellId);
        if (!refusal.empty())
        {
            DCAddon::SendError(player, MODULE, refusal,
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        // Check if player can cast (combat, moving, casting, arena, battleground start, etc.)
        if (player->IsInCombat())
        {
            DCAddon::SendError(player, MODULE, "Cannot summon mount in combat",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        if (player->HasUnitState(UNIT_STATE_CASTING))
        {
            DCAddon::SendError(player, MODULE, "Cannot summon mount while casting",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        if (player->IsMounted())
        {
            // Dismount first
            player->RemoveAurasByType(SPELL_AURA_MOUNTED);
        }

        // Prevent mounting while inside arena matches
        if (player->InArena())
        {
            DCAddon::SendError(player, MODULE, "Cannot summon mount in arena",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        // Check if player is in a battleground that hasn't started
        if (Battleground* bg = player->GetBattleground())
        {
            if (bg->GetStatus() != STATUS_IN_PROGRESS)
            {
                DCAddon::SendError(player, MODULE, "Cannot summon mount yet",
                    DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
                return;
            }
        }

        // Check if indoors (non-flyable)
        if (!player->IsOutdoors())
        {
            // Check if mount is ground-capable
            QueryResult typeRes = WorldDatabase.Query(
                "SELECT mount_type FROM dc_mount_definitions WHERE spell_id = {}",
                spellId);
            if (typeRes)
            {
                uint8 mountType = typeRes->Fetch()[0].Get<uint8>();
                // type 1 = flying only
                if (mountType == 1)
                {
                    DCAddon::SendError(player, MODULE, "Cannot use flying mount indoors",
                        DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
                    return;
                }
            }
        }

        // Cast the mount spell with triggered=false for normal cast time and interrupt checks
        player->CastSpell(player, spellId, false);

        // Update usage counter
        std::string itemsEntryCol = GetCharEntryColumn("dc_collection_items");
        if (itemsEntryCol.empty())
            return;

        CharacterDatabase.Execute(
            "UPDATE dc_collection_items SET times_used = times_used + 1 "
            "WHERE account_id = {} AND {} AND {} = {}",
            accountId,
            BuildItemsCollectionTypeWhereClause(
                "collection_type", CollectionType::MOUNT),
            itemsEntryCol,
            spellId);
    }

    void HandleSetTitle(Player* player, uint32 titleId)
    {
        if (!player || !player->GetSession())
            return;

        uint32 accountId = GetAccountId(player);
        uint32 guid = player->GetGUID().GetCounter();
        bool titleDebugEnabled = sConfigMgr->GetOption<bool>("DCCollection.TitleDebug.Enable", false, false);

        if (titleDebugEnabled)
            LOG_INFO("module.dc",
                "DC-Collection[TitleDebug] HandleSetTitle begin account={} guid={} titleKey={}",
                accountId,
                guid,
                titleId);

        // titleId = 0 means clear title
        if (titleId == 0)
        {
            player->SetCurrentTitle(nullptr, true);
            if (titleDebugEnabled)
                LOG_INFO("module.dc",
                    "DC-Collection[TitleDebug] HandleSetTitle clear account={} guid={}",
                    accountId,
                    guid);
            return;
        }

        // Resolve incoming title from either DBC ID or bit_index style keys.
        CharTitlesEntry const* titleEntry = ResolveTitleEntryByAnyKey(titleId);
        if (!titleEntry)
        {
            if (titleDebugEnabled)
                LOG_WARN("module.dc",
                    "DC-Collection[TitleDebug] HandleSetTitle resolve failed account={} guid={} titleKey={}",
                    accountId,
                    guid,
                    titleId);
            DCAddon::SendError(player, MODULE, "Invalid title ID",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        uint32 canonicalTitleId = titleEntry->ID;
        bool hadTitleBefore = player->HasTitle(titleEntry);

        std::string titleName;
        if (titleEntry->nameMale[0])
            titleName = titleEntry->nameMale[0];
        else if (titleEntry->nameFemale[0])
            titleName = titleEntry->nameFemale[0];

        bool hasCollection = HasCollectionItem(accountId, CollectionType::TITLE, canonicalTitleId);

        if (!hasCollection && hadTitleBefore)
        {
            std::string itemsEntryCol = GetCharEntryColumn("dc_collection_items");
            if (!itemsEntryCol.empty())
            {
                std::string const typeTitleValue =
                    GetItemsCollectionTypeValueExpr(CollectionType::TITLE);

                CharacterDatabase.Execute(
                    "INSERT IGNORE INTO dc_collection_items "
                    "(account_id, collection_type, {}, source_type, unlocked, acquired_date) "
                    "VALUES ({}, {}, {}, 'AUTO_IMPORT_TITLE', 1, NOW())",
                    itemsEntryCol, accountId, typeTitleValue, canonicalTitleId);

                hasCollection = HasCollectionItem(accountId, CollectionType::TITLE, canonicalTitleId);

                if (titleDebugEnabled)
                    LOG_INFO("module.dc",
                        "DC-Collection[TitleDebug] HandleSetTitle auto-import account={} guid={} id={} nowHasCollection={}",
                        accountId,
                        guid,
                        canonicalTitleId,
                        hasCollection ? 1 : 0);
            }
        }

        if (titleDebugEnabled)
            LOG_INFO("module.dc",
                "DC-Collection[TitleDebug] HandleSetTitle resolved account={} guid={} key={} id={} bit={} name='{}' hasCollection={} hadTitleBefore={} chosenBefore={}",
                accountId,
                guid,
                titleId,
                canonicalTitleId,
                titleEntry->bit_index,
                titleName,
                hasCollection ? 1 : 0,
                hadTitleBefore ? 1 : 0,
                player->GetUInt32Value(PLAYER_CHOSEN_TITLE));

        // Verify player owns this title
        if (!hasCollection)
        {
            if (titleDebugEnabled)
                LOG_WARN("module.dc",
                    "DC-Collection[TitleDebug] HandleSetTitle ownership failed account={} guid={} id={} bit={}",
                    accountId,
                    guid,
                    canonicalTitleId,
                    titleEntry->bit_index);
            DCAddon::SendError(player, MODULE, "Title not in collection",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        // Make sure player has the title bit set
        if (!player->HasTitle(titleEntry))
        {
            player->SetTitle(titleEntry, false);  // Grant the title
            if (titleDebugEnabled)
                LOG_INFO("module.dc",
                    "DC-Collection[TitleDebug] HandleSetTitle granted missing title account={} guid={} id={}",
                    accountId,
                    guid,
                    canonicalTitleId);
        }

        // Set as active title (chosenTitle is the bit index)
        player->SetUInt32Value(PLAYER_CHOSEN_TITLE, titleEntry->bit_index);

        if (titleDebugEnabled)
            LOG_INFO("module.dc",
                "DC-Collection[TitleDebug] HandleSetTitle applied account={} guid={} id={} bit={} nowHasTitle={} chosenAfter={}",
                accountId,
                guid,
                canonicalTitleId,
                titleEntry->bit_index,
                player->HasTitle(titleEntry) ? 1 : 0,
                player->GetUInt32Value(PLAYER_CHOSEN_TITLE));
    }

    void HandleSummonHeirloom(Player* player, uint32 itemId)
    {
        if (!player || !player->GetSession())
            return;

        uint32 accountId = GetAccountId(player);

        // Verify player owns this heirloom
        if (!HasCollectionItem(accountId, CollectionType::HEIRLOOM, itemId))
        {
            DCAddon::SendError(player, MODULE, "Heirloom not in collection",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        // The summon is free and unlimited, so only gear nobody can sell: the definitions also list
        // Arcanums and Inscriptions that vendors buy for 25-37 gold each, and a summon-and-sell loop
        // printed gold.
        ItemTemplate const* proto = sObjectMgr->GetItemTemplate(itemId);
        if (!proto || proto->InventoryType == INVTYPE_NON_EQUIP || proto->SellPrice > 0)
        {
            DCAddon::SendError(player, MODULE, "This item cannot be summoned",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        // One copy at a time, the bank included; two of a one-hander, for dual wielding.
        uint32 const allowed = proto->InventoryType == INVTYPE_WEAPON ? 2 : 1;
        if (player->GetItemCount(itemId, true) >= allowed)
        {
            DCAddon::SendError(player, MODULE, "You already have this heirloom",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        // Check if player has bag space
        ItemPosCountVec dest;
        InventoryResult msg = player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, itemId, 1);
        if (msg != EQUIP_ERR_OK)
        {
            DCAddon::SendError(player, MODULE, "No bag space available",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        // Create and add the item
        if (Item* item = player->StoreNewItem(dest, itemId, true))
        {
            player->SendNewItem(item, 1, true, false);
        }
    }

    // Wearable cosmetics (Ascension's wings, backpacks, quivers, ...) are toys whose spell puts a visual aura on
    // the player. They were ported into one spell id band, so the band is what marks them: the toy, the spell
    // it casts and any aura spell it triggers all live in it.
    constexpr uint32 COSMETIC_SPELL_MIN = 380000;
    constexpr uint32 COSMETIC_SPELL_MAX = 381999;
    constexpr uint32 MAX_ACTIVE_COSMETICS = 3;

    bool IsCosmeticSpell(uint32 spellId)
    {
        return spellId >= COSMETIC_SPELL_MIN && spellId <= COSMETIC_SPELL_MAX;
    }

    // Takes a worn cosmetic off - the spell's own aura and the aura spells it triggers. False when it was not worn.
    bool RemoveWornCosmetic(Player* player, SpellInfo const* spellInfo)
    {
        bool worn = false;
        auto takeOff = [player, &worn](uint32 spellId)
        {
            if (player->HasAura(spellId))
            {
                player->RemoveAurasDueToSpell(spellId);
                worn = true;
            }
        };

        takeOff(spellInfo->Id);
        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            if (IsCosmeticSpell(spellInfo->Effects[i].TriggerSpell))
                takeOff(spellInfo->Effects[i].TriggerSpell);

        return worn;
    }

    uint32 CountWornCosmetics(Player* player)
    {
        uint32 worn = 0;
        Unit::AuraApplicationMap const& auras = player->GetAppliedAuras();
        for (auto itr = auras.begin(); itr != auras.end(); itr = auras.upper_bound(itr->first))
            if (IsCosmeticSpell(itr->first))
                ++worn;

        return worn;
    }

    // The on-use spell of a toy item, nullptr when it has none
    _Spell const* GetToyUseSpell(ItemTemplate const* proto)
    {
        for (_Spell const& spell : proto->Spells)
            if (spell.SpellId > 0 && spell.SpellTrigger == ITEM_SPELLTRIGGER_ON_USE)
                return &spell;

        return nullptr;
    }

    // A toy from the Toy Box: owned account-wide, the item itself was consumed when it was learned. Cast its
    // on-use spell the way the item would - profession requirement and the item's own cooldown included - with
    // no item in the bags.
    void HandleUseToy(Player* player, uint32 itemId)
    {
        if (!player || !player->GetSession())
            return;

        auto refuse = [player](char const* text)
        {
            DCAddon::SendError(player, MODULE, text,
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
        };

        if (!HasCollectionItem(GetAccountId(player), CollectionType::TOY, itemId))
        {
            refuse("Toy not in collection");
            return;
        }

        ItemTemplate const* proto = sObjectMgr->GetItemTemplate(itemId);
        _Spell const* use = proto ? GetToyUseSpell(proto) : nullptr;
        SpellInfo const* spellInfo = use ? sSpellMgr->GetSpellInfo(uint32(use->SpellId)) : nullptr;
        if (!spellInfo)
        {
            refuse("This toy cannot be used");
            return;
        }

        // The gates the item in the bags passes before its spell (WorldSession::HandleUseItemOpcode): its level, class,
        // race, faction, skill, required spell and holiday (Player::CanUseItem), its arena restrictions, and its map or
        // zone limit (Item::IsLimitedToAnotherMapOrZone). The spell's own cast check covers death and combat. Without
        // them the Toy Box cast e.g. a level-gated teleporter for any character, anywhere.
        switch (player->CanUseItem(proto))
        {
            case EQUIP_ERR_OK:
                break;
            case EQUIP_ERR_CANT_EQUIP_LEVEL_I:
                refuse(Acore::StringFormat("You must be level {} to use this toy", proto->RequiredLevel).c_str());
                return;
            case EQUIP_ERR_NO_REQUIRED_PROFICIENCY:
            case EQUIP_ERR_CANT_EQUIP_SKILL:
                refuse("You lack the profession skill to use this toy");
                return;
            default:
                refuse("You can't use this toy");
                return;
        }

        if (player->InArena() && ((proto->Class == ITEM_CLASS_CONSUMABLE
            && !proto->HasFlag(ITEM_FLAG_IGNORE_DEFAULT_ARENA_RESTRICTIONS)) || proto->HasFlag(ITEM_FLAG_NOT_USEABLE_IN_ARENA)))
        {
            refuse("This toy can't be used in an arena match");
            return;
        }

        if ((proto->Map && proto->Map != player->GetMapId()) || (proto->Area && proto->Area != player->GetZoneId()))
        {
            refuse("This toy can't be used here");
            return;
        }

        // A cosmetic toggles: a second use takes it off. At most MAX_ACTIVE_COSMETICS are worn at once.
        if (IsCosmeticSpell(spellInfo->Id))
        {
            if (RemoveWornCosmetic(player, spellInfo))
                return;

            if (CountWornCosmetics(player) >= MAX_ACTIVE_COSMETICS)
            {
                refuse("You can wear at most 3 cosmetics; take one off first");
                return;
            }
        }

        if (player->HasSpellCooldown(spellInfo->Id))
        {
            refuse("This toy is on cooldown");
            return;
        }

        if (player->CastSpell(player, spellInfo, TRIGGERED_NONE) != SPELL_CAST_OK)
            return;  // the client already shows the cast error

        uint32 const cooldownMs = uint32(std::max({ use->SpellCooldown, use->SpellCategoryCooldown, 0 }));
        if (cooldownMs)
            player->AddSpellCooldown(spellInfo->Id, itemId, cooldownMs);
    }

    // Using a toy item from the bags adds the toy to the Toy Box and consumes the item, whatever the item's source
    // (vendor, drop, quest, mail). A toy already in the Toy Box is not used up a second time.
    class dc_toy_item : public ItemScript
    {
    public:
        dc_toy_item() : ItemScript("dc_toy_item") { }

        bool OnUse(Player* player, Item* item, SpellCastTargets const& /*targets*/) override
        {
            if (!player || !item || !IsModuleEnabled())
                return false;

            uint32 const itemId = item->GetEntry();
            if (HasCollectionItem(GetAccountId(player), CollectionType::TOY, itemId))
            {
                ChatHandler(player->GetSession()).PSendSysMessage("You already have this toy in your Toy Box.");
                return true;
            }

            GrantOptions options;
            options.sourceType = "TOY_ITEM";
            options.sourceId = itemId;
            options.sourceText = "Added to your Toy Box";
            options.announce = true;
            if (!OwnsAfterGrant(GrantCollectible(player, CollectionType::TOY, itemId, options)))
                return false;

            // item is gone after this call
            player->DestroyItemCount(itemId, 1, true);
            return true;
        }
    };

    // =======================================================================
    // Read Request Floor
    // =======================================================================

    // HANDSHAKE, GET_FULL_COLLECTION, SYNC_COLLECTION, GET_STATS, GET_BONUSES, GET_COLLECTION, GET_SHOP,
    // GET_SHOP_HISTORY and GET_WISHLIST each read the character database, with nothing bounding them per session:
    // about 70 a second per account over the addon channel plus the native bridge, which reaches the same handlers
    // through the router. Each request kind (GET_COLLECTION per collection type) now runs at most once per window,
    // and never while its previous read is still with the database. A repeat is held, a newer one replacing it,
    // and runs with its own request id once both have passed, so the client still gets its answer, built from
    // current data. Dropping it would strand the client: DC-Collection clears its in-flight flag for a request
    // kind only when the reply arrives.
    using CollectionReadRun = void (*)(Player*, DCAddon::ParsedMessage const&, uint16 throttleKey);

    struct CollectionReadThrottle : public DataMap::Base
    {
        struct Slot
        {
            uint32 lastRunMs = 0;
            bool ran = false;
            bool inFlight = false;  // its statements are still with the database (RunCollectionReads)
            uint32 inFlightSinceMs = 0;
            std::optional<DCAddon::ParsedMessage> held;
            CollectionReadRun heldRun = nullptr;
        };

        std::unordered_map<uint16, Slot> slots;  // keyed by CollectionReadKey
    };

    // Held requests run from CollectionWorldScript::OnUpdate, i.e. on the world thread like the handlers that
    // queue them. A player event would run them on that player's map thread, next to other map threads using
    // the module's shared caches. One entry per (player, key) at most: a slot is queued only when it was empty.
    std::vector<std::pair<ObjectGuid, uint16>> s_HeldCollectionReads;

    constexpr uint32 COLLECTION_READ_WINDOW_MS = 2 * IN_MILLISECONDS;
    // A read whose reply has not been built after this long stops holding the next one, so a stalled database
    // cannot block a request kind for the rest of the session
    constexpr uint32 COLLECTION_READ_IN_FLIGHT_MAX_MS = 15 * IN_MILLISECONDS;
    // A held request stays in memory until its window ends; real read requests are a few dozen bytes
    constexpr std::size_t COLLECTION_READ_HELD_MAX_BYTES = 512;

    constexpr uint16 CollectionReadKey(uint8 opcode, uint8 subKey = 0)
    {
        return static_cast<uint16>((uint32(opcode) << 8) | subKey);
    }

    CollectionReadThrottle::Slot& GetCollectionReadSlot(Player* player, uint16 key)
    {
        return player->CustomData.GetDefault<CollectionReadThrottle>("DCCollectionReadThrottle")->slots[key];
    }

    void SetCollectionReadInFlight(Player* player, uint16 throttleKey, bool inFlight)
    {
        CollectionReadThrottle::Slot& slot = GetCollectionReadSlot(player, throttleKey);
        slot.inFlight = inFlight;
        if (inFlight)
            slot.inFlightSinceMs = getMSTime();
    }

    bool IsCollectionReadInFlight(CollectionReadThrottle::Slot const& slot, uint32 now)
    {
        return slot.inFlight && getMSTimeDiff(slot.inFlightSinceMs, now) < COLLECTION_READ_IN_FLIGHT_MAX_MS;
    }

    void RunHeldCollectionRead(Player* player, CollectionReadThrottle::Slot& slot, uint16 key)
    {
        if (!slot.held || !slot.heldRun)
            return;

        DCAddon::ParsedMessage const msg = std::move(*slot.held);
        CollectionReadRun const run = slot.heldRun;
        slot.held.reset();
        slot.heldRun = nullptr;
        slot.lastRunMs = getMSTime();
        slot.ran = true;

        // The router checked the module when the request arrived; a config reload may have disabled it since
        if (!DCAddon::MessageRouter::Instance().IsModuleEnabled(MODULE))
            return;

        // As the router does around a handler: the reply carries the request id, and no exception leaves the event
        DCAddon::SetCurrentRequestContext(msg.GetRequestId());
        try
        {
            run(player, msg, key);
        }
        catch (...)
        {
            LOG_ERROR("module.dc", "DC-Collection: held read request 0x{:02X} from {} threw",
                msg.GetOpcode(), player->GetName());
        }
        DCAddon::ClearCurrentRequestContext();
    }

    // Runs the request now, or holds it until the window of the last run of the same kind has ended and that
    // run's read has come back
    void ThrottleCollectionRead(Player* player, DCAddon::ParsedMessage const& msg, uint16 key, CollectionReadRun run)
    {
        CollectionReadThrottle::Slot& slot = GetCollectionReadSlot(player, key);
        uint32 const now = getMSTime();
        uint32 const elapsed = slot.ran ? getMSTimeDiff(slot.lastRunMs, now) : COLLECTION_READ_WINDOW_MS;

        // Should a queued held run ever be lost, later requests must not queue behind it
        bool const heldStale = slot.held && elapsed >= 2 * COLLECTION_READ_WINDOW_MS;
        if ((!slot.held || heldStale) && elapsed >= COLLECTION_READ_WINDOW_MS && !IsCollectionReadInFlight(slot, now))
        {
            slot.held.reset();
            slot.lastRunMs = now;
            slot.ran = true;
            run(player, msg, key);
            return;
        }

        if (msg.GetDataBytes() > COLLECTION_READ_HELD_MAX_BYTES)
        {
            LOG_DEBUG("module.dc", "DC-Collection: dropped oversized repeated read request 0x{:02X} from {}",
                msg.GetOpcode(), player->GetName());
            return;
        }

        // A request already held is replaced, and its queued run takes the newer one
        bool const schedule = !slot.held;
        slot.held.emplace(msg);
        slot.heldRun = run;
        if (schedule)
            s_HeldCollectionReads.emplace_back(player->GetGUID(), key);
    }

    // World thread (CollectionWorldScript::OnUpdate): runs every held read whose window has ended and whose
    // previous read has come back
    void ProcessHeldCollectionReads()
    {
        if (s_HeldCollectionReads.empty())
            return;

        uint32 const now = getMSTime();
        std::vector<std::pair<ObjectGuid, uint16>> pending;
        pending.swap(s_HeldCollectionReads);

        for (auto const& [playerGuid, key] : pending)
        {
            Player* player = ObjectAccessor::FindConnectedPlayer(playerGuid);
            if (!player)
                continue;

            CollectionReadThrottle::Slot& slot = GetCollectionReadSlot(player, key);
            if (!slot.held)
                continue;

            // A player between maps keeps the request until arriving
            bool const windowOpen = slot.ran && getMSTimeDiff(slot.lastRunMs, now) < COLLECTION_READ_WINDOW_MS;
            if (!player->IsInWorld() || windowOpen || IsCollectionReadInFlight(slot, now))
            {
                s_HeldCollectionReads.emplace_back(playerGuid, key);
                continue;
            }

            RunHeldCollectionRead(player, slot, key);
        }
    }

    // =======================================================================
    // Message Handlers
    // =======================================================================

    void RunHandshake(Player* player, DCAddon::ParsedMessage const& msg, uint16 throttleKey)
    {
        if (!DCAddon::IsJsonMessage(msg))
        {
            SendHandshakeAck(player, 0, throttleKey);
            return;
        }

        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        uint32 clientHash = json["hash"].AsUInt32();

        SendHandshakeAck(player, clientHash, throttleKey);
    }

    void HandleHandshake(Player* player, DCAddon::ParsedMessage const& msg)
    {
        ThrottleCollectionRead(player, msg, CollectionReadKey(DCAddon::Opcode::Collection::CMSG_HANDSHAKE),
            RunHandshake);
    }

    void RunGetFullCollection(Player* player, DCAddon::ParsedMessage const& /*msg*/, uint16 throttleKey)
    {
        SendFullCollection(player, throttleKey);
    }

    void HandleGetFullCollection(Player* player, DCAddon::ParsedMessage const& msg)
    {
        ThrottleCollectionRead(player, msg, CollectionReadKey(DCAddon::Opcode::Collection::CMSG_GET_FULL_COLLECTION),
            RunGetFullCollection);
    }

    void RunSyncCollection(Player* player, DCAddon::ParsedMessage const& msg, uint16 throttleKey)
    {
        uint32 clientHash = 0;
        if (DCAddon::IsJsonMessage(msg))
        {
            DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
            if (json.HasKey("hash"))
                clientHash = json["hash"].AsUInt32();
        }

        SendSyncCollection(player, clientHash, throttleKey);
    }

    void HandleSyncCollection(Player* player, DCAddon::ParsedMessage const& msg)
    {
        ThrottleCollectionRead(player, msg, CollectionReadKey(DCAddon::Opcode::Collection::CMSG_SYNC_COLLECTION),
            RunSyncCollection);
    }

    void RunGetStats(Player* player, DCAddon::ParsedMessage const& msg, uint16 throttleKey)
    {
        // Include recent by default to keep the UI consistent across client versions
        // (older clients may send an empty/non-JSON stats request).
        bool includeRecent = true;
        if (DCAddon::IsJsonMessage(msg))
        {
            DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
            if (json.HasKey("includeRecent"))
                includeRecent = json["includeRecent"].AsBool();
        }

        SendStats(player, includeRecent, throttleKey);
    }

    void HandleGetStats(Player* player, DCAddon::ParsedMessage const& msg)
    {
        ThrottleCollectionRead(player, msg, CollectionReadKey(DCAddon::Opcode::Collection::CMSG_GET_STATS),
            RunGetStats);
    }

    void RunGetBonuses(Player* player, DCAddon::ParsedMessage const& /*msg*/, uint16 throttleKey)
    {
        SendBonuses(player, throttleKey);
    }

    void HandleGetBonuses(Player* player, DCAddon::ParsedMessage const& msg)
    {
        ThrottleCollectionRead(player, msg, CollectionReadKey(DCAddon::Opcode::Collection::CMSG_GET_BONUSES),
            RunGetBonuses);
    }

    void RunGetShop(Player* player, DCAddon::ParsedMessage const& msg, uint16 throttleKey)
    {
        std::string category = "all";
        bool omitStatic = false;

        if (DCAddon::IsJsonMessage(msg))
        {
            DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
            if (json.HasKey("category"))
                category = json["category"].AsString();

            if (json.HasKey("omitStatic"))
            {
                if (json["omitStatic"].IsBool())
                    omitStatic = json["omitStatic"].AsBool();
                else if (json["omitStatic"].IsNumber())
                    omitStatic = json["omitStatic"].AsUInt32() != 0;
            }
        }

        SendShopData(player, category, omitStatic, throttleKey);
    }

    // One key for every category: the category is a client string, and a key per value would undo the floor
    void HandleGetShop(Player* player, DCAddon::ParsedMessage const& msg)
    {
        ThrottleCollectionRead(player, msg, CollectionReadKey(DCAddon::Opcode::Collection::CMSG_GET_SHOP),
            RunGetShop);
    }

    void HandleBuyItemMessage(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!DCAddon::IsJsonMessage(msg))
        {
            DCAddon::SendError(player, MODULE, "Invalid request format",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        uint32 shopId = json["shopId"].AsUInt32();

        HandleBuyItem(player, shopId, json["pay"].AsString() == "points");
    }

    void HandleGetCurrencies(Player* player, DCAddon::ParsedMessage const& /*msg*/)
    {
        SendCurrencies(player);
    }

    void RunGetShopHistory(Player* player, DCAddon::ParsedMessage const& msg, uint16 throttleKey)
    {
        uint32 limit = 50;
        uint32 offset = 0;

        if (DCAddon::IsJsonMessage(msg))
        {
            DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
            if (json.HasKey("limit"))
                limit = json["limit"].AsUInt32();
            if (json.HasKey("offset"))
                offset = json["offset"].AsUInt32();
        }

        SendShopHistory(player, limit, offset, throttleKey);
    }

    // One key for every page: a repeat is held and the newest page wins
    void HandleGetShopHistory(Player* player, DCAddon::ParsedMessage const& msg)
    {
        ThrottleCollectionRead(player, msg, CollectionReadKey(DCAddon::Opcode::Collection::CMSG_GET_SHOP_HISTORY),
            RunGetShopHistory);
    }

    void RunGetWishlist(Player* player, DCAddon::ParsedMessage const& /*msg*/, uint16 throttleKey)
    {
        SendWishlistData(player, throttleKey);
    }

    void HandleGetWishlist(Player* player, DCAddon::ParsedMessage const& msg)
    {
        ThrottleCollectionRead(player, msg, CollectionReadKey(DCAddon::Opcode::Collection::CMSG_GET_WISHLIST),
            RunGetWishlist);
    }

    // =======================================================================
    // Transmog Slot-Based UI Handlers (Transmogrification addon style)
    // =======================================================================

    // Map visual slot IDs (from Transmogrification addon) to equipment slot
    // Implementations for VisualSlotToEquipmentSlot and GetInvTypesForVisualSlot
    // were moved to dc_addon_wardrobe.cpp. They are declared in dc_addon_collection.h.

    // Helper: Get collected appearances for a slot, optionally filtered by search

    // =======================================================================
    // Definitions / Per-Type Sync
    // =======================================================================

    // Source-attribution helpers for collection definitions.
    //
    // These were five [&]-capturing lambdas rebuilt on every SendDefinitions
    // call. They capture nothing from that function - only each other and the
    // file-scope GetItemSourceIndex() - so they lift out unchanged, and the
    // caller loses ~100 lines of setup before its first real statement.
    //
    // buildSourceForItemCached keeps its function-local static cache. That is
    // safe because SendDefinitions is only reached from addon opcode handlers,
    // which run on the world thread, never on a map-update thread.

    static bool looksLikeJson(std::string const& s)
    {
        size_t i = s.find_first_not_of(" \t\r\n");
        if (i == std::string::npos)
            return false;
        return s[i] == '{' || s[i] == '[';
    }

    static DCAddon::JsonValue parseSourceValue(std::string const& sourceStr)
    {
        if (!looksLikeJson(sourceStr))
            return DCAddon::JsonValue(sourceStr);

        DCAddon::JsonValue parsed = DCAddon::JsonParser::Parse(sourceStr);
        if (parsed.IsObject() || parsed.IsArray())
            return parsed;

        return DCAddon::JsonValue(sourceStr);
    }

    static bool isUnknownSource(DCAddon::JsonValue const& v)
    {
        if (!v.IsObject())
            return false;
        if (!v.HasKey("type"))
            return false;

        DCAddon::JsonValue const& t = v["type"];
        return t.IsString() && (t.AsString() == "unknown" || t.AsString() == "");
    }

    static DCAddon::JsonValue buildSourceForItem(uint32 itemId)
    {
        DCAddon::JsonValue src;
        src.SetObject();
        src.Set("type", DCAddon::JsonValue("unknown"));
        if (itemId)
            src.Set("itemId", DCAddon::JsonValue(itemId));

        if (!itemId)
            return src;

        // Preloaded in-memory index (replaces the old 4-query-per-item N+1);
        // same priority order: boss drop -> vendor -> quest -> any drop.
        ItemSourceIndex const& index = GetItemSourceIndex();

        // Prefer boss drops.
        if (auto it = index.bossDrop.find(itemId); it != index.bossDrop.end())
        {
            src.Set("type", DCAddon::JsonValue("drop"));
            src.Set("boss", DCAddon::JsonValue(it->second.name));
            src.Set("creatureEntry", DCAddon::JsonValue(it->second.entry));
            src.Set("dropRate", DCAddon::JsonValue(it->second.chance));
            return src;
        }

        // Vendors.
        if (auto it = index.vendor.find(itemId); it != index.vendor.end())
        {
            src.Set("type", DCAddon::JsonValue("vendor"));
            src.Set("npc", DCAddon::JsonValue(it->second.name));
            src.Set("npcEntry", DCAddon::JsonValue(it->second.entry));
            return src;
        }

        // Quest rewards.
        if (auto it = index.quest.find(itemId); it != index.quest.end())
        {
            src.Set("type", DCAddon::JsonValue("quest"));
            src.Set("questId", DCAddon::JsonValue(it->second));
            return src;
        }

        // Any creature drop.
        if (auto it = index.anyDrop.find(itemId); it != index.anyDrop.end())
        {
            src.Set("type", DCAddon::JsonValue("drop"));
            src.Set("boss", DCAddon::JsonValue(it->second.name));
            src.Set("creatureEntry", DCAddon::JsonValue(it->second.entry));
            src.Set("dropRate", DCAddon::JsonValue(it->second.chance));
            return src;
        }

        return src;
    }

    // Cache expensive worlddb lookups by itemId across requests.
    static DCAddon::JsonValue buildSourceForItemCached(uint32 itemId)
    {
        if (!itemId)
            return buildSourceForItem(itemId);

        static std::unordered_map<uint32, DCAddon::JsonValue> cache;
        auto it = cache.find(itemId);
        if (it != cache.end())
            return it->second;

        DCAddon::JsonValue v = buildSourceForItem(itemId);
        cache.emplace(itemId, v);
        return v;
    }

    // Transmog definitions are paged and shaped differently from the
    // curated collection types: keys are displayId:invType:class:subclass
    // variants rather than spell ids, and the page is clamped hard because
    // the full set is very large. It was an early-return branch at the top
    // of SendDefinitions with no interaction with anything below it.
    static void SendTransmogDefinitions(Player* player, uint32 offset, uint32 limit,
        std::string const& typeName)
    {
        // Was shared with the caller's non-transmog path; each now owns its own.
        DCAddon::JsonValue defs;
        defs.SetObject();

        auto const& appearanceIndex = GetTransmogAppearanceIndexCached();
        auto const& keys = GetTransmogAppearanceVariantKeysCached();

        // IMPORTANT: Keep these pages small. Transmog definitions can be extremely large,
        // and (depending on configuration) can trigger expensive metadata work.
        // Large pages are a common cause of world-thread hitching.
        if (limit == 0)
            limit = 250;

        // Hard clamp to keep worst-case per-request time bounded.
        if (limit > 500)
            limit = 500;

        // Optional: include per-item "source" info.
        // This can be expensive (World DB lookups) and is not required for core wardrobe UX.
        bool includeSources = sConfigMgr->GetOption<bool>("DCCollection.Transmog.Definitions.IncludeSources", false);

        uint32 total = static_cast<uint32>(keys.size());
        if (offset > total)
            offset = total;

        uint32 end = std::min<uint32>(total, offset + limit);
        for (uint32 i = offset; i < end; ++i)
        {
            std::string const& k = keys[i];

            // Parse: displayId:invType:class:subclass
            size_t p1 = k.find(':');
            size_t p2 = (p1 == std::string::npos) ? std::string::npos : k.find(':', p1 + 1);
            size_t p3 = (p2 == std::string::npos) ? std::string::npos : k.find(':', p2 + 1);
            if (p1 == std::string::npos || p2 == std::string::npos || p3 == std::string::npos)
                continue;

            uint32 displayId = static_cast<uint32>(std::stoul(k.substr(0, p1)));
            uint32 invType = static_cast<uint32>(std::stoul(k.substr(p1 + 1, p2 - (p1 + 1))));
            uint32 itemClass = static_cast<uint32>(std::stoul(k.substr(p2 + 1, p3 - (p2 + 1))));
            uint32 itemSubClass = static_cast<uint32>(std::stoul(k.substr(p3 + 1)));

            auto it = appearanceIndex.find(displayId);
            if (it == appearanceIndex.end())
                continue;

            TransmogAppearanceVariant const* def = nullptr;
            for (auto const& v : it->second)
            {
                if (v.inventoryType == invType && v.itemClass == itemClass && v.itemSubClass == itemSubClass)
                {
                    def = &v;
                    break;
                }
            }
            if (!def)
                continue;

            DCAddon::JsonValue d;
            d.SetObject();
            d.Set("itemId", def->canonicalItemId);
            d.Set("name", def->name);
            d.Set("rarity", def->quality);
            d.Set("inventoryType", def->inventoryType);
            d.Set("weaponType", def->itemClass == ITEM_CLASS_WEAPON ? def->itemSubClass : 0);
            d.Set("armorType", def->itemClass == ITEM_CLASS_ARMOR ? def->itemSubClass : 0);
            d.Set("displayId", def->displayId);
            d.Set("key", k);

            DCAddon::JsonValue itemsArr;
            itemsArr.SetArray();
            uint32 pushed = 0;
            for (uint32 itemId : def->itemIds)
            {
                if (pushed >= 25)
                    break;
                itemsArr.Push(DCAddon::JsonValue(itemId));
                ++pushed;
            }
            d.Set("itemIds", itemsArr);
            d.Set("itemIdsTotal", static_cast<uint32>(def->itemIds.size()));

            if (includeSources)
                d.Set("source", buildSourceForItemCached(def->canonicalItemId));
            defs.Set(k, d);
        }

        DCAddon::JsonMessage msg(MODULE, DCAddon::Opcode::Collection::SMSG_DEFINITIONS);
        msg.Set("type", typeName);
        msg.Set("definitions", defs);
        msg.Set("syncVersion", GetTransmogDefinitionsSyncVersionCached());
        msg.Set("offset", offset);
        msg.Set("limit", limit);
        msg.Set("total", total);
        msg.Set("more", end < total);
        msg.Send(player);
    }

    // -----------------------------------------------------------------------
    // Curated (non-transmog) definitions: build once, cache, send.
    //
    // CMSG_GET_DEFINITIONS used to do all of this inline on the world thread
    // for every request: rebuild (or deep-copy) the curated JsonValue tree,
    // run a synchronous owned-collection query, copy the tree again into the
    // message and re-encode 350-580 KB of JSON for mounts/pets. One login
    // logged "SLOW handler COLL|0x06 took 212/629/336 ms" in a single tick,
    // and because syncVersion was a per-process counter every restart or TTL
    // rebuild made every client re-download the full catalogue.
    //
    // Now the curated set is built at startup (then at most once per
    // DCCollection.Definitions.CacheTtlSeconds window), encoded once, and
    // versioned by a hash of that encoding, so an unchanged catalogue keeps
    // its syncVersion across rebuilds and restarts and clients that hold it
    // get the upToDate ACK. The per-player owned-fallback read is async and
    // the full reply is spliced from the cached JSON; it is only re-encoded
    // when the owned fallback actually adds rows. The payload is unchanged.
    // -----------------------------------------------------------------------

    struct MountedModelInfo
    {
        uint32 displayId = 0;
        uint32 creatureId = 0;
    };

    // Walks the learn/trigger chain from a mount spell to its SPELL_AURA_MOUNTED
    // effect (was the resolveMountedModelInfo lambda inside SendDefinitions).
    static MountedModelInfo ResolveMountedModelInfo(uint32 rootSpellId)
    {
        MountedModelInfo info;

        if (!rootSpellId)
            return info;

        std::vector<uint32> toVisit;
        toVisit.push_back(rootSpellId);

        std::unordered_set<uint32> visited;
        visited.reserve(16);

        while (!toVisit.empty())
        {
            uint32 spellIdToCheck = toVisit.back();
            toVisit.pop_back();

            if (!spellIdToCheck || visited.find(spellIdToCheck) != visited.end())
                continue;

            visited.insert(spellIdToCheck);

            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellIdToCheck);
            if (!spellInfo)
                continue;

            for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            {
                SpellEffectInfo const& effect = spellInfo->Effects[i];

                if (effect.ApplyAuraName == SPELL_AURA_MOUNTED && effect.MiscValue > 0)
                {
                    uint32 value = static_cast<uint32>(effect.MiscValue);

                    // Keep raw mounted value as creature fallback for the addon.
                    // In custom content this is often a creature entry ID.
                    info.creatureId = value;

                    // If this maps to a server creature template, derive its display ID.
                    if (CreatureTemplate const* cInfo = sObjectMgr->GetCreatureTemplate(value))
                    {
                        if (CreatureModel const* model = cInfo->GetFirstValidModel())
                            info.displayId = model->CreatureDisplayID;
                    }

                    // If it wasn't a creature entry, it may already be a display ID.
                    if (!info.displayId && sCreatureDisplayInfoStore.LookupEntry(value))
                        info.displayId = value;

                    return info;
                }

                if (effect.Effect == SPELL_EFFECT_LEARN_SPELL || effect.Effect == SPELL_EFFECT_TRIGGER_SPELL)
                {
                    uint32 chainedSpellId = effect.TriggerSpell;
                    if (!chainedSpellId && effect.MiscValue > 0)
                        chainedSpellId = static_cast<uint32>(effect.MiscValue);

                    if (chainedSpellId && visited.find(chainedSpellId) == visited.end())
                        toVisit.push_back(chainedSpellId);
                }
            }
        }

        return info;
    }

    // Mount speed metadata for client tooltips (DC-QOS TT.AddMountInfo
    // reads definitions.mounts[sid].groundSpeed/flySpeed/speed): best
    // mounted-speed aura values from the mount spell. Curated rows may
    // reference teaching/trigger spells, so walk the learn/trigger chain
    // (mirrors ResolveMountedModelInfo) to reach the actual mount aura.
    static void AppendMountSpeeds(CollectionType ct, DCAddon::JsonValue& d, uint32 rootSpellId)
    {
        if (ct != CollectionType::MOUNT || !rootSpellId)
            return;

        int32 bestGround = 0;
        int32 bestFlying = 0;

        std::vector<uint32> toVisit;
        toVisit.push_back(rootSpellId);
        std::unordered_set<uint32> visited;
        visited.reserve(8);

        while (!toVisit.empty())
        {
            uint32 spellId = toVisit.back();
            toVisit.pop_back();
            if (!spellId || !visited.insert(spellId).second)
                continue;

            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
            if (!spellInfo)
                continue;

            for (SpellEffectInfo const& effect : spellInfo->Effects)
            {
                if (effect.Effect == SPELL_EFFECT_LEARN_SPELL
                    || effect.Effect == SPELL_EFFECT_TRIGGER_SPELL)
                {
                    uint32 chained = effect.TriggerSpell;
                    if (!chained && effect.MiscValue > 0)
                        chained = static_cast<uint32>(effect.MiscValue);
                    if (chained)
                        toVisit.push_back(chained);
                    continue;
                }

                if (!effect.IsEffect() || !effect.IsAura())
                    continue;

                int32 value = effect.CalcValue();
                if (value < 0)
                    value = -value;

                switch (effect.ApplyAuraName)
                {
                    case SPELL_AURA_MOD_INCREASE_MOUNTED_SPEED:
                    case SPELL_AURA_MOD_MOUNTED_SPEED_ALWAYS:
                    case SPELL_AURA_MOD_MOUNTED_SPEED_NOT_STACK:
                        bestGround = std::max(bestGround, value);
                        break;
                    case SPELL_AURA_MOD_INCREASE_MOUNTED_FLIGHT_SPEED:
                    case SPELL_AURA_MOD_MOUNTED_FLIGHT_SPEED_ALWAYS:
                        bestFlying = std::max(bestFlying, value);
                        break;
                    default:
                        break;
                }
            }
        }

        if (bestGround > 0)
            d.Set("groundSpeed", static_cast<uint32>(bestGround));
        if (bestFlying > 0)
            d.Set("flySpeed", static_cast<uint32>(bestFlying));

        // Single-mode display value (the client shows "X% speed" for
        // ground-only or flying-only mounts).
        int32 single = (bestGround > 0) ? bestGround : bestFlying;
        if (single > 0)
            d.Set("speed", static_cast<uint32>(single));
    }

    // Mount preview diagnostics gathered while definitions are assembled.
    struct MountDisplayStats
    {
        uint32 resolvedViaSpellScan = 0;
        uint32 missing = 0;
        uint32 missingCurated = 0;
        uint32 missingGeneric = 0;
        uint32 missingOwned = 0;
        std::vector<uint32> missingSamples;

        void Track(CollectionType ct, uint32 spellId, uint8 sourceBucket, bool viaSpellScan,
            uint32 finalDisplayId)
        {
            if (ct != CollectionType::MOUNT)
                return;

            if (viaSpellScan)
                ++resolvedViaSpellScan;

            if (finalDisplayId)
                return;

            ++missing;
            if (sourceBucket == 1)
                ++missingCurated;
            else if (sourceBucket == 2)
                ++missingGeneric;
            else if (sourceBucket == 3)
                ++missingOwned;

            if (spellId && missingSamples.size() < 8)
                missingSamples.push_back(spellId);
        }
    };

    // One definition row (was the addDef lambda). Shared by the curated build
    // and the per-player owned fallback.
    static void AddDefinition(CollectionType ct, DCAddon::JsonValue& defs, std::unordered_set<uint32>& sentIds,
        uint32 id, std::string const& name, std::string const& icon, uint32 rarity, std::string const& source,
        int32 extraType, uint32 itemIdForSource, uint32 displayId, uint32 creatureId)
    {
        DCAddon::JsonValue d;
        d.SetObject();
        if (!name.empty())
            d.Set("name", name);
        if (!icon.empty())
            d.Set("icon", icon);
        if (rarity)
            d.Set("rarity", rarity);
        if (displayId > 0)
            d.Set("displayId", displayId);
        if (creatureId > 0)
            d.Set("creatureId", creatureId);

        if (!source.empty())
        {
            DCAddon::JsonValue srcVal = parseSourceValue(source);
            if (isUnknownSource(srcVal) && itemIdForSource)
                srcVal = buildSourceForItemCached(itemIdForSource);
            d.Set("source", srcVal);
        }
        else if (itemIdForSource)
        {
            d.Set("source", buildSourceForItemCached(itemIdForSource));
        }

        // Some client modules sort on mountType.
        if (ct == CollectionType::MOUNT && extraType >= 0)
            d.Set("mountType", static_cast<uint32>(extraType));

        AppendMountSpeeds(ct, d, id);

        defs.Set(std::to_string(id), d);
        sentIds.insert(id);
    }

    // FNV-1a over the encoded curated JSON. 0 means "never built" and 1 is
    // the version an uncached reply has always carried, so both are avoided.
    static uint32 HashCuratedDefinitionsJson(std::string const& json)
    {
        uint32 hash = 2166136261u;
        for (unsigned char c : json)
        {
            hash ^= c;
            hash *= 16777619u;
        }

        return hash > 1 ? hash : hash + 2;
    }

    // Builds one type's curated definitions. Returns nullptr when the generic
    // dc_collection_definitions table has no entry column (the request then
    // gets no reply, as before). loadedAny reports whether any row was found.
    static std::shared_ptr<CuratedDefinitionsSnapshot> BuildCuratedDefinitionsSnapshot(CollectionType ct,
        MountDisplayStats& mountStats, bool& loadedAny)
    {
        auto snapshot = std::make_shared<CuratedDefinitionsSnapshot>();
        DCAddon::JsonValue& defs = snapshot->defs;
        defs.SetObject();
        std::unordered_set<uint32>& sentIds = snapshot->ids;
        loadedAny = false;

        // Thin adapters so the build below reads as it did inside SendDefinitions.
        auto addDef = [&](uint32 id, std::string const& name, std::string const& icon, uint32 rarity,
            std::string const& source, int32 extraType, uint32 itemIdForSource = 0, uint32 displayId = 0,
            uint32 creatureId = 0)
        {
            AddDefinition(ct, defs, sentIds, id, name, icon, rarity, source, extraType, itemIdForSource,
                displayId, creatureId);
        };
        auto trackMountDisplay = [&](uint32 spellId, uint8 sourceBucket, bool resolvedViaSpellScan,
            uint32 finalDisplayId)
        {
            mountStats.Track(ct, spellId, sourceBucket, resolvedViaSpellScan, finalDisplayId);
        };
        auto appendMountSpeeds = [ct](DCAddon::JsonValue& d, uint32 rootSpellId)
        {
            AppendMountSpeeds(ct, d, rootSpellId);
        };

        if (ct == CollectionType::MOUNT && WorldTableExists("dc_mount_definitions"))
        {
            // NOTE: the teaching item id is resolved via the preloaded
            // in-memory map (FindMountItemIdForSpell), NOT in SQL. The old
            // correlated subquery ("SELECT MIN(i.entry) FROM item_template
            // WHERE ... spellid_N = md.spell_id") ran an unindexed 150k-row
            // item_template scan once PER MOUNT ROW inside MySQL - ~15s for
            // ~600 mounts, stalling the world thread whenever the curated
            // cache was cold.
            QueryResult r = WorldDatabase.Query(
                "SELECT spell_id, name, icon, rarity, mount_type, source, display_id "
                "FROM dc_mount_definitions");
            if (r)
            {
                do
                {
                    Field* f = r->Fetch();

                    uint32 spellId = f[0].Get<uint32>();
                    std::string name = f[1].Get<std::string>();
                    std::string icon = f[2].Get<std::string>();
                    uint32 rarity = f[3].Get<uint32>();
                    int32 mountType = f[4].Get<int32>();
                    std::string source = f[5].Get<std::string>();
                    uint32 displayId = f[6].Get<uint32>();
                    uint32 itemId = FindMountItemIdForSpell(spellId);
                    uint32 creatureId = 0;
                    bool resolvedViaSpellScan = false;

                    MountedModelInfo mountedModel = ResolveMountedModelInfo(spellId);
                    creatureId = mountedModel.creatureId;

                    // A stored display_id that isn't a real CreatureDisplayInfo
                    // is worse than none: the client can't render it and shows a
                    // blank preview (this happened to ~87 pre-WotLK mounts whose
                    // display_id held orphaned import values like 59494). The
                    // server's DBC set mirrors the deployed client patch, so
                    // "not in sCreatureDisplayInfoStore" == "client can't render
                    // it". Drop such values and fall back to the authoritative
                    // spell -> creature -> model resolution.
                    if (displayId && !sCreatureDisplayInfoStore.LookupEntry(displayId))
                        displayId = 0;

                    // Fallback for rows where display_id was unset or just
                    // dropped above. Some definitions reference teaching/trigger
                    // spells, so resolve through spell chains until we find the
                    // mounted-aura display. Only accept a resolved id the client
                    // can actually render, so we never re-send another orphan.
                    if (!displayId && mountedModel.displayId &&
                        sCreatureDisplayInfoStore.LookupEntry(mountedModel.displayId))
                    {
                        displayId = mountedModel.displayId;
                        resolvedViaSpellScan = true;
                    }

                    trackMountDisplay(spellId, 1, resolvedViaSpellScan, displayId);

                    DCAddon::JsonValue d;
                    d.SetObject();
                    if (!name.empty())
                        d.Set("name", name);
                    if (!icon.empty())
                        d.Set("icon", icon);
                    if (rarity)
                        d.Set("rarity", rarity);
                    if (displayId > 0)
                        d.Set("displayId", displayId);
                    if (creatureId > 0)
                        d.Set("creatureId", creatureId);
                    {
                        if (!source.empty())
                        {
                            DCAddon::JsonValue srcVal = parseSourceValue(source);
                            if (isUnknownSource(srcVal) && itemId)
                                srcVal = buildSourceForItemCached(itemId);
                            d.Set("source", srcVal);
                        }
                        else if (itemId)
                        {
                            d.Set("source", buildSourceForItemCached(itemId));
                        }
                    }
                    if (mountType >= 0)
                        d.Set("mountType", static_cast<uint32>(mountType));
                    if (itemId)
                        d.Set("itemId", itemId);

                    appendMountSpeeds(d, spellId);

                    defs.Set(std::to_string(spellId), d);
                    sentIds.insert(spellId);
                    loadedAny = true;
                } while (r->NextRow());
            }
        }
        else if (ct == CollectionType::PET && WorldTableExists("dc_pet_definitions"))
        {
            // Pets are stored account-wide by the companion teaching itemId (class=15, subclass=2).
            // Send definitions keyed by that itemId, and include spellId/creatureId/displayId for the client.
            std::string entryCol = WorldColumnExists("dc_pet_definitions", "pet_entry") ? "pet_entry" : "";
            if (entryCol.empty() && WorldColumnExists("dc_pet_definitions", "item_id"))
                entryCol = "item_id";

            std::string spellCol;
            if (WorldColumnExists("dc_pet_definitions", "pet_spell_id"))
                spellCol = "pet_spell_id";
            else if (WorldColumnExists("dc_pet_definitions", "spell_id"))
                spellCol = "spell_id";
            else if (WorldColumnExists("dc_pet_definitions", "spellId"))
                spellCol = "spellId";

            std::string displayCol;
            if (WorldColumnExists("dc_pet_definitions", "display_id"))
                displayCol = "display_id";
            else if (WorldColumnExists("dc_pet_definitions", "displayId"))
                displayCol = "displayId";

            // Legacy schemas may not have pet_entry; fall back to selecting a spell id / pet_entry-like column.
            if (entryCol.empty())
            {
                if (!spellCol.empty())
                    entryCol = spellCol;
                else
                    entryCol = "pet_entry";
            }

            bool entryIsItemId = (entryCol == "pet_entry" || entryCol == "item_id");
            bool hasSpellCol = !spellCol.empty() && spellCol != entryCol;
            bool hasDisplayCol = !displayCol.empty();

            std::string query = "SELECT " + entryCol + ", name, icon, rarity, source";
            if (hasSpellCol)
                query += ", " + spellCol;
            if (hasDisplayCol)
                query += ", " + displayCol;
            query += " FROM dc_pet_definitions";

            QueryResult r = WorldDatabase.Query(query);
            if (r)
            {
                do
                {
                    Field* f = r->Fetch();
                    uint32 raw = f[0].Get<uint32>();
                    uint32 itemId = 0;
                    uint32 spellId = 0;
                    uint32 creatureId = 0;
                    uint32 displayId = 0;
                    uint32 displayIdFromTable = 0;

                    uint32 idx = 5;
                    if (hasSpellCol)
                        spellId = f[idx++].Get<uint32>();
                    if (hasDisplayCol)
                        displayIdFromTable = f[idx++].Get<uint32>();

                    if (entryIsItemId)
                        itemId = raw;
                    else
                        spellId = spellId ? spellId : raw;

                    // Validate Item ID: If it's not a companion item, check if it's actually a spell ID.
                    if (itemId)
                    {
                        ItemTemplate const* proto = sObjectMgr->GetItemTemplate(itemId);
                        if (!proto || (proto->Class != 15 || proto->SubClass != 2))
                        {
                            // Not a standard companion item.
                            // If we don't have a spellId yet, maybe this "itemId" is actually a spellId?
                            if (!spellId)
                            {
                                if (sSpellMgr->GetSpellInfo(itemId))
                                {
                                    spellId = itemId;
                                    itemId = 0; // Reset invalid item ID
                                }
                            }
                        }
                    }

                    if (spellId)
                    {
                        if (uint32 resolvedSpellId = ResolveCompanionSummonSpellFromSpell(spellId))
                            spellId = resolvedSpellId;
                    }

                    if (spellId && !itemId)
                        itemId = FindCompanionItemIdForSpell(spellId);

                    // Always resolve the actual companion summon spell from the teaching itemId.
                    // This avoids relying on dc_pet_definitions.pet_spell_id, which can be placeholder/wrong (e.g. the same value for many rows).
                    if (itemId)
                    {
                        if (uint32 resolved = FindCompanionSpellIdForItem(itemId))
                            spellId = resolved;
                    }

                    if (SpellInfo const* spellInfo = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr)
                    {
                        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
                        {
                            if (spellInfo->Effects[i].Effect == SPELL_EFFECT_SUMMON ||
                                spellInfo->Effects[i].Effect == SPELL_EFFECT_SUMMON_PET)
                            {
                                creatureId = spellInfo->Effects[i].MiscValue;
                                // If we find a MINIPET type, prefer it and stop.
                                // Otherwise keep the first summon we found (or overwrite if we find a better one).
                                SummonPropertiesEntry const* properties = sSummonPropertiesStore.LookupEntry(spellInfo->Effects[i].MiscValueB);
                                if (properties && properties->Type == SUMMON_TYPE_MINIPET)
                                    break;
                            }
                        }
                    }

                    std::string name = f[1].Get<std::string>();
                    std::string icon = f[2].Get<std::string>();
                    uint32 rarity = f[3].Get<uint32>();

                    auto isUnknownName = [](std::string const& n) -> bool
                    {
                        if (n.empty())
                            return true;
                        std::string lower = n;
                        std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
                        return lower == "unknown" || n == "???" || n == "?";
                    };

                    if (creatureId)
                    {
                        if (CreatureTemplate const* cInfo = sObjectMgr->GetCreatureTemplate(creatureId))
                        {
                            if (CreatureModel const* m = cInfo->GetFirstValidModel())
                                displayId = m->CreatureDisplayID;

                            // Fallback name from creature if still missing
                            if (isUnknownName(name))
                                name = cInfo->Name;
                        }
                    }
                    if (!displayId && displayIdFromTable)
                        displayId = displayIdFromTable;

                    if (!itemId && !spellId)
                        continue;

                    if (itemId)
                    {
                        if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(itemId))
                        {
                            if (isUnknownName(name))
                                name = proto->Name1;
                            if (rarity == 0)
                                rarity = std::min<uint32>(proto->Quality, 4u);
                        }
                    }
                    else if (spellId)
                    {
                        // Fallback: If we still don't have a valid Item ID, but we have a Spell ID, use the spell name.
                        // This handles cases where the DB has spell IDs in the item column and we couldn't map them to items.
                        if (SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId))
                        {
                            if (isUnknownName(name))
                                name = spellInfo->SpellName[0];
                        }
                    }

                    DCAddon::JsonValue d;
                    d.SetObject();
                    d.Set("name", name);
                    d.Set("icon", icon);
                    d.Set("rarity", rarity);
                    if (itemId)
                        d.Set("itemId", itemId);
                    if (spellId)
                        d.Set("spellId", spellId);
                    if (creatureId)
                    {
                        d.Set("creatureId", creatureId);
                        d.Set("previewCreatureId", creatureId);
                    }
                    if (displayId)
                    {
                        d.Set("displayId", displayId);
                        d.Set("previewDisplayId", displayId);
                        d.Set("creatureDisplayId", displayId);
                    }

                    std::string source = f[4].Get<std::string>();
                    if (!source.empty())
                    {
                        DCAddon::JsonValue srcVal = parseSourceValue(source);
                        if (isUnknownSource(srcVal) && itemId)
                            srcVal = buildSourceForItemCached(itemId);
                        d.Set("source", srcVal);
                    }
                    else
                    {
                        d.Set("source", buildSourceForItemCached(itemId));
                    }

                    defs.Set(std::to_string(itemId ? itemId : spellId), d);
                    sentIds.insert(itemId ? itemId : spellId);
                    loadedAny = true;
                } while (r->NextRow());
            }
        }
        else if (ct == CollectionType::TOY && WorldTableExists("dc_toy_definitions"))
        {
            QueryResult r = WorldDatabase.Query(
                "SELECT item_id, name, icon, rarity, source FROM dc_toy_definitions");
            if (r)
            {
                do
                {
                    Field* f = r->Fetch();
                    uint32 itemId = f[0].Get<uint32>();

                    uint32 displayId = 0;
                    if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(itemId))
                        displayId = proto->DisplayInfoID;

                    addDef(
                        itemId,
                        f[1].Get<std::string>(),
                        f[2].Get<std::string>(),
                        f[3].Get<uint32>(),
                        f[4].Get<std::string>(),
                        -1,
                        itemId,
                        displayId);
                    loadedAny = true;
                } while (r->NextRow());
            }
        }
        else if (ct == CollectionType::HEIRLOOM && WorldTableExists("dc_heirloom_definitions"))
        {
            QueryResult r = WorldDatabase.Query(
                "SELECT item_id, name, icon FROM dc_heirloom_definitions");
            if (r)
            {
                do
                {
                    Field* f = r->Fetch();
                    uint32 itemId = f[0].Get<uint32>();

                    uint32 displayId = 0;
                    if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(itemId))
                        displayId = proto->DisplayInfoID;

                    addDef(
                        itemId,
                        f[1].Get<std::string>(),
                        f[2].Get<std::string>(),
                        0,
                        std::string(),
                        -1,
                        itemId,
                        displayId);
                    loadedAny = true;
                } while (r->NextRow());
            }
        }
        else if (ct == CollectionType::TITLE)
        {
            // Titles are available from DBC; send them all (lightweight).
            for (uint32 i = 1; i < sCharTitlesStore.GetNumRows(); ++i)
            {
                CharTitlesEntry const* titleEntry = sCharTitlesStore.LookupEntry(i);
                if (!titleEntry)
                    continue;

                std::string name;
                if (titleEntry->nameMale[0])
                    name = titleEntry->nameMale[0];
                else if (titleEntry->nameFemale[0])
                    name = titleEntry->nameFemale[0];

                addDef(titleEntry->ID, name, std::string(), 0, std::string(), -1, 0);
                loadedAny = true;
            }
        }

        if ((ct == CollectionType::MOUNT || !loadedAny) &&
            WorldTableExists("dc_collection_definitions"))
        {
            std::string defEntryCol = GetWorldEntryColumn("dc_collection_definitions");
            if (defEntryCol.empty())
                return nullptr;

            std::string defTypeWhere = fmt::format(
                "LOWER(CAST(collection_type AS CHAR)) = '{}'",
                static_cast<uint8>(ct));
            for (std::string const& alias : GetItemsCollectionTypeAliases(ct))
            {
                defTypeWhere = fmt::format(
                    "{} OR LOWER(CAST(collection_type AS CHAR)) = '{}'",
                    defTypeWhere,
                    alias);
            }
            defTypeWhere = fmt::format("({})", defTypeWhere);

            QueryResult r = WorldDatabase.Query(
                "SELECT {} FROM dc_collection_definitions WHERE {} AND enabled = 1",
                defEntryCol, defTypeWhere);

            if (r)
            {
                do
                {
                    uint32 entryId = r->Fetch()[0].Get<uint32>();
                    if (sentIds.count(entryId))
                        continue;

                    std::string name;
                    uint32 displayId = 0;
                    uint32 creatureIdForPreview = 0;
                    uint32 itemIdForSource = 0;

                    if (ct == CollectionType::MOUNT || ct == CollectionType::PET)
                    {
                        if (SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(entryId))
                        {
                            if (spellInfo->SpellName[0])
                                name = spellInfo->SpellName[0];
                        }

                        if (ct == CollectionType::MOUNT)
                        {
                            MountedModelInfo mountedModel = ResolveMountedModelInfo(entryId);
                            displayId = mountedModel.displayId;
                            creatureIdForPreview = mountedModel.creatureId;
                            itemIdForSource = FindMountItemIdForSpell(entryId);
                            trackMountDisplay(entryId, 2, displayId > 0, displayId);
                        }
                    }
                    else if (ct == CollectionType::TOY || ct == CollectionType::HEIRLOOM)
                    {
                        if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(entryId))
                            name = proto->Name1;
                    }
                    else if (ct == CollectionType::TITLE)
                    {
                        CharTitlesEntry const* titleEntry = ResolveTitleEntryByAnyKey(entryId);
                        if (titleEntry)
                        {
                            entryId = titleEntry->ID;
                            if (titleEntry->nameMale[0])
                                name = titleEntry->nameMale[0];
                            else if (titleEntry->nameFemale[0])
                                name = titleEntry->nameFemale[0];
                        }
                    }

                    addDef(entryId, name, std::string(), 0, std::string(), -1,
                                                     itemIdForSource, displayId, creatureIdForPreview);
                    loadedAny = true;
                } while (r->NextRow());
            }
        }

        snapshot->encodedDefs = defs.Encode();
        snapshot->syncVersion = HashCuratedDefinitionsJson(snapshot->encodedDefs);
        return snapshot;
    }

    // Serves the cached snapshot while it is fresh, otherwise rebuilds it. A
    // build that loaded nothing is returned but not cached, so a DB that was
    // not ready is retried on the next request. `cached` is true when the
    // returned snapshot is (now) the cache entry.
    static std::shared_ptr<CuratedDefinitionsSnapshot const> GetOrBuildCuratedDefinitions(CollectionType ct,
        MountDisplayStats& mountStats, bool& cached)
    {
        cached = false;

        uint8 const cacheIdx = static_cast<uint8>(ct);
        auto& cacheArr = GetCuratedDefinitionsCacheArray();
        bool const cacheable = cacheIdx != 0 && cacheIdx < cacheArr.size() && ct != CollectionType::TRANSMOG;
        if (cacheable)
        {
            auto& entry = cacheArr[cacheIdx];
            std::lock_guard<std::mutex> lk(entry.mutex);
            if (entry.snapshot && (getMSTime() - entry.builtAtMs) < GetCuratedDefinitionsCacheTtlMs())
            {
                cached = true;
                return entry.snapshot;
            }
        }

        bool loadedAny = false;
        std::shared_ptr<CuratedDefinitionsSnapshot const> built =
            BuildCuratedDefinitionsSnapshot(ct, mountStats, loadedAny);
        if (!built)
            return nullptr;

        if (cacheable && loadedAny)
        {
            auto& entry = cacheArr[cacheIdx];
            std::lock_guard<std::mutex> lk(entry.mutex);
            entry.snapshot = built;
            entry.builtAtMs = getMSTime();
            cached = true;
        }

        return built;
    }

    // Startup warm-up: build the curated definition caches (and the static
    // item-source / teaching-item / pet pre-warm lookups they pull in) while
    // the server is loading, so the first players after a restart neither
    // stall the world thread nor receive a not-yet-known syncVersion.
    void WarmCuratedDefinitionsCaches()
    {
        uint32 const startMs = getMSTime();

        for (CollectionType ct : { CollectionType::MOUNT, CollectionType::PET, CollectionType::HEIRLOOM,
            CollectionType::TITLE })
        {
            MountDisplayStats mountStats;
            bool cached = false;
            std::shared_ptr<CuratedDefinitionsSnapshot const> snapshot =
                GetOrBuildCuratedDefinitions(ct, mountStats, cached);
            if (!snapshot)
                continue;

            LOG_INFO("module.dc", "DC-Collection: curated {} definitions warmed ({} entries, {} bytes, "
                "syncVersion={}, cached={})", kCollectionTypeNames[GetCollectionTypeSlot(ct)],
                static_cast<uint32>(snapshot->ids.size()), static_cast<uint32>(snapshot->encodedDefs.size()),
                snapshot->syncVersion, cached);

            if (mountStats.missing > 0)
                LOG_WARN("module.dc", "[DCCollection] Mount definitions missing displayId: total={}, "
                    "curated={}, generic={}, resolvedViaSpellScan={}", mountStats.missing,
                    mountStats.missingCurated, mountStats.missingGeneric, mountStats.resolvedViaSpellScan);
        }

        if (sConfigMgr->GetOption<bool>(Config::PET_PREWARM_CREATURE_CACHE, false))
            GetPetPrewarmCreatureIds();

        LOG_INFO("module.dc", "DC-Collection: definition caches warmed in {} ms",
            GetMSTimeDiffToNow(startMs));
    }

    // Owned-fallback + reply for a curated definitions request. Runs inline when
    // no owned-collection read is needed, otherwise from the async callback.
    static void FinishDefinitionsResponse(Player* player, CollectionType ct, std::string const& typeName,
        std::shared_ptr<CuratedDefinitionsSnapshot const> const& snapshot, uint32 syncVersion,
        std::vector<uint32> const& owned, MountDisplayStats mountStats, std::string const& requestId)
    {
        DCAddon::JsonValue additions;
        additions.SetObject();
        std::unordered_set<uint32> sentIds;

        auto addDef = [&](uint32 id, std::string const& name, std::string const& icon, uint32 rarity,
            std::string const& source, int32 extraType, uint32 itemIdForSource = 0, uint32 displayId = 0,
            uint32 creatureId = 0)
        {
            AddDefinition(ct, additions, sentIds, id, name, icon, rarity, source, extraType, itemIdForSource,
                displayId, creatureId);
        };
        auto trackMountDisplay = [&](uint32 spellId, uint8 sourceBucket, bool resolvedViaSpellScan,
            uint32 finalDisplayId)
        {
            mountStats.Track(ct, spellId, sourceBucket, resolvedViaSpellScan, finalDisplayId);
        };

        // Always ensure owned items have definitions, even if the DB table was incomplete.
        // Rows are collected in `additions`; the curated snapshot itself is never modified.
        {
            uint32 accountId = GetAccountId(player);
            if (accountId)
            {
                for (uint32 entryId : owned)
                {
                    if (snapshot->ids.count(entryId) || sentIds.count(entryId))
                        continue;

                    std::string name;
                    std::string icon;
                    uint32 rarity = 1;
                    uint32 displayId = 0;
                    uint32 creatureIdForPreview = 0;
                    uint32 itemId = 0;

                    if (ct == CollectionType::MOUNT)
                    {
                        itemId = FindMountItemIdForSpell(entryId);

                        if (SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(entryId))
                        {
                            if (spellInfo->SpellName[0])
                                name = spellInfo->SpellName[0];
                        }

                        MountedModelInfo mountedModel = ResolveMountedModelInfo(entryId);
                        displayId = mountedModel.displayId;
                        creatureIdForPreview = mountedModel.creatureId;
                        trackMountDisplay(entryId, 3, displayId > 0, displayId);
                    }
                    else if (ct == CollectionType::PET)
                    {
                        // entryId is usually itemId
                        itemId = entryId;
                        uint32 spellId = 0;
                        uint32 creatureId = 0;
                        bool isValidCompanion = false;

                        if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(entryId))
                        {
                            // Validate this is actually a companion item (Class 15, Subclass 2)
                            if (proto->Class == 15 && proto->SubClass == 2)
                            {
                                name = proto->Name1;
                                rarity = std::min<uint32>(proto->Quality, 4u);

                                // Try to find spellId -> creatureId -> displayId
                                spellId = FindCompanionSpellIdForItem(entryId);
                                if (spellId)
                                {
                                    // Verify the spell is actually a companion summon
                                    if (SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId))
                                    {
                                        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
                                        {
                                            if (spellInfo->Effects[i].Effect == SPELL_EFFECT_SUMMON ||
                                                spellInfo->Effects[i].Effect == SPELL_EFFECT_SUMMON_PET)
                                            {
                                                // Item context (player owns this Class15/SubClass2 item): accept any
                                                // SUMMON effect with a real creature; prefer MINIPET but tolerate the
                                                // missing/unresolvable SummonProperties of the custom 255 DBC. Reject
                                                // clearly-non-companion summon types so a stray guardian/totem summon
                                                // on a companion item is not misfiled.
                                                SummonPropertiesEntry const* properties = sSummonPropertiesStore.LookupEntry(spellInfo->Effects[i].MiscValueB);
                                                bool const bannedType = properties &&
                                                    properties->Type != SUMMON_TYPE_MINIPET &&
                                                    properties->Type != SUMMON_TYPE_NONE &&
                                                    properties->Type != SUMMON_TYPE_WILD2 &&
                                                    properties->Type != SUMMON_TYPE_WILD3;
                                                uint32 const effCreatureId = static_cast<uint32>(spellInfo->Effects[i].MiscValue);
                                                if (!bannedType && effCreatureId)
                                                {
                                                    if (CreatureTemplate const* cInfo = sObjectMgr->GetCreatureTemplate(effCreatureId))
                                                    {
                                                        if (CreatureModel const* m = cInfo->GetFirstValidModel())
                                                        {
                                                            isValidCompanion = true;
                                                            creatureId = effCreatureId;
                                                            displayId = m->CreatureDisplayID;

                                                            // Fallback name from creature if item name is missing/unknown
                                                            if (name.empty() || name == "Unknown")
                                                                name = cInfo->Name;

                                                            bool const isMinipet = properties && properties->Type == SUMMON_TYPE_MINIPET;
                                                            if (isMinipet)
                                                                break;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        else if (sSpellMgr->GetSpellInfo(entryId))
                        {
                            // Fallback if entryId is actually a spellId (legacy)
                            // But only if it's a valid companion summon spell
                            spellId = ResolveCompanionSummonSpellFromSpell(entryId);
                            if (!spellId)
                                spellId = entryId;

                            if (SpellInfo const* spellInfo =
                                    spellId ? sSpellMgr->GetSpellInfo(spellId)
                                            : nullptr)
                            {
                                for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
                                {
                                    if (spellInfo->Effects[i].Effect == SPELL_EFFECT_SUMMON ||
                                        spellInfo->Effects[i].Effect == SPELL_EFFECT_SUMMON_PET)
                                    {
                                        // Legacy spell-keyed owned pet: same tolerant rule as the item path.
                                        SummonPropertiesEntry const* properties = sSummonPropertiesStore.LookupEntry(spellInfo->Effects[i].MiscValueB);
                                        bool const bannedType = properties &&
                                            properties->Type != SUMMON_TYPE_MINIPET &&
                                            properties->Type != SUMMON_TYPE_NONE &&
                                            properties->Type != SUMMON_TYPE_WILD2 &&
                                            properties->Type != SUMMON_TYPE_WILD3;
                                        uint32 const effCreatureId = static_cast<uint32>(spellInfo->Effects[i].MiscValue);
                                        if (!bannedType && effCreatureId)
                                        {
                                            if (CreatureTemplate const* cInfo = sObjectMgr->GetCreatureTemplate(effCreatureId))
                                            {
                                                if (CreatureModel const* m = cInfo->GetFirstValidModel())
                                                {
                                                    isValidCompanion = true;
                                                    if (spellInfo->SpellName[0])
                                                        name = spellInfo->SpellName[0];

                                                    creatureId = effCreatureId;
                                                    displayId = m->CreatureDisplayID;

                                                    bool const isMinipet = properties && properties->Type == SUMMON_TYPE_MINIPET;
                                                    if (isMinipet)
                                                        break;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        // Skip this entry if it's not actually a valid companion
                        if (!isValidCompanion)
                        {
                            LOG_WARN("module.dc", "DC-Collection: Skipping invalid companion entry {} for account {}", entryId, accountId);
                            continue;
                        }

                        // Build the definition with all resolved IDs
                        DCAddon::JsonValue d;
                        d.SetObject();
                        if (!name.empty())
                            d.Set("name", name);
                        if (!icon.empty())
                            d.Set("icon", icon);
                        if (rarity > 0)
                            d.Set("rarity", rarity);
                        if (itemId > 0)
                            d.Set("itemId", itemId);
                        if (spellId > 0)
                            d.Set("spellId", spellId);
                        if (creatureId > 0)
                            d.Set("creatureId", creatureId);
                        if (displayId > 0)
                            d.Set("displayId", displayId);

                        additions.Set(std::to_string(entryId), d);
                        sentIds.insert(entryId);
                        continue; // Skip the generic addDef call below
                    }
                    else if (ct == CollectionType::TOY || ct == CollectionType::HEIRLOOM)
                    {
                        itemId = entryId;
                        if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(entryId))
                        {
                            name = proto->Name1;
                            rarity = std::min<uint32>(proto->Quality, 4u);
                            displayId = proto->DisplayInfoID;
                        }
                    }
                    else if (ct == CollectionType::TITLE)
                    {
                        if (CharTitlesEntry const* titleEntry = ResolveTitleEntryByAnyKey(entryId))
                        {
                            if (titleEntry->nameMale[0])
                                name = titleEntry->nameMale[0];
                            else if (titleEntry->nameFemale[0])
                                name = titleEntry->nameFemale[0];
                        }
                    }

                    addDef(entryId, name, icon, rarity, std::string(), -1, itemId, displayId, creatureIdForPreview);
                }
            }
        }

        if (ct == CollectionType::MOUNT && mountStats.missing > 0)
        {
            static std::unordered_map<uint32, uint32> lastMountDisplayWarnAtMs;

            uint32 accountId = GetAccountId(player);
            uint32 nowMs = getMSTime();
            bool shouldWarn = true;

            if (accountId)
            {
                uint32& lastWarnAt = lastMountDisplayWarnAtMs[accountId];
                if (lastWarnAt && (nowMs - lastWarnAt) < 15000)
                    shouldWarn = false;
                else
                    lastWarnAt = nowMs;
            }

            if (shouldWarn)
            {
                std::ostringstream sample;
                for (size_t i = 0; i < mountStats.missingSamples.size(); ++i)
                {
                    if (i > 0)
                        sample << ",";
                    sample << mountStats.missingSamples[i];
                }

                LOG_WARN("module.dc", "[DCCollection] Mount definitions missing displayId: total={}, curated={}, generic={}, owned={}, resolvedViaSpellScan={}, accountId={}, sampleSpellIds=[{}]",
                    mountStats.missing,
                    mountStats.missingCurated,
                    mountStats.missingGeneric,
                    mountStats.missingOwned,
                    mountStats.resolvedViaSpellScan,
                    accountId,
                    sample.str());
            }
        }

        // Owned-fallback keys are disjoint from the curated keys, so merging them
        // into a copy yields exactly the map the old in-place build produced.
        std::string mergedDefs;
        std::string const* defsJson = &snapshot->encodedDefs;
        if (!additions.AsObject().empty())
        {
            DCAddon::JsonValue merged = snapshot->defs;
            for (auto const& [key, value] : additions.AsObject())
                merged.Set(key, value);

            mergedDefs = merged.Encode();
            defsJson = &mergedDefs;
        }

        // Same bytes JsonMessage::Set("type"/"definitions"/"syncVersion") produced:
        // object keys are emitted in std::map order.
        std::string payload;
        payload.reserve(defsJson->size() + typeName.size() + 48);
        payload = "{\"definitions\":";
        payload += *defsJson;
        payload += ",\"syncVersion\":";
        payload += DCAddon::JsonValue(syncVersion).Encode();
        payload += ",\"type\":";
        payload += DCAddon::JsonValue(typeName).Encode();
        payload += "}";

        DCAddon::JsonMessage msg(MODULE, DCAddon::Opcode::Collection::SMSG_DEFINITIONS);
        msg.SetRequestId(requestId);
        msg.SetPreEncodedJson(std::move(payload));
        msg.Send(player);

        // Best-effort: pre-warm the client creature cache so not-yet-collected pets
        // render textured in the preview (gated; no-op unless the config is enabled).
        if (ct == CollectionType::PET)
            PreWarmPetCreatureCache(player);
    }

    void SendDefinitions(Player* player, uint8 type, uint32 offset = 0, uint32 limit = 0)
    {
        if (!player || !player->GetSession())
            return;

        std::string typeName;
        switch (static_cast<CollectionType>(type))
        {
            case CollectionType::MOUNT: typeName = "mounts"; break;
            case CollectionType::PET: typeName = "pets"; break;
            case CollectionType::TOY: typeName = "toys"; break;
            case CollectionType::HEIRLOOM: typeName = "heirlooms"; break;
            case CollectionType::TITLE: typeName = "titles"; break;
            case CollectionType::TRANSMOG: typeName = "transmog"; break;
            default: typeName = "unknown"; break;
        }

        if (static_cast<CollectionType>(type) == CollectionType::TRANSMOG)
        {
            SendTransmogDefinitions(player, offset, limit, typeName);
            return;
        }

        // Non-transmog: try curated per-type tables first; fall back to the generic index; fall back to owned-only.
        CollectionType ct = static_cast<CollectionType>(type);

        MountDisplayStats mountStats;
        bool cached = false;
        std::shared_ptr<CuratedDefinitionsSnapshot const> snapshot =
            GetOrBuildCuratedDefinitions(ct, mountStats, cached);
        if (!snapshot)
            return;

        uint32 const syncVersion = cached ? snapshot->syncVersion : 1;
        std::string const requestId = DCAddon::GetCurrentRequestId();

        uint32 const accountId = GetAccountId(player);
        std::string const ownedSql = accountId ? BuildPlayerCollectionQuery(accountId, ct) : std::string();
        if (ownedSql.empty())
        {
            FinishDefinitionsResponse(player, ct, typeName, snapshot, syncVersion, {}, mountStats, requestId);
            return;
        }

        // The owned-collection read was the handler's per-request synchronous
        // query; resolve the player again when the result lands.
        ObjectGuid const playerGuid = player->GetGUID();
        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(ownedSql)
            .WithCallback([playerGuid, ct, typeName, snapshot, syncVersion, mountStats, requestId](QueryResult result)
        {
            Player* target = ObjectAccessor::FindPlayer(playerGuid);
            if (!target || !target->GetSession())
                return;

            std::vector<uint32> owned;
            AppendPlayerCollectionRows(result, ct, owned);
            SortUniqueCollectionItems(owned);
            FinishDefinitionsResponse(target, ct, typeName, snapshot, syncVersion, owned, mountStats, requestId);
        }));
    }

    // ItemSet definitions from ItemSet.dbc. The DBC never changes at runtime, so the payload is
    // built once instead of walking the whole store and re-encoding it on every request.
    std::string const& GetItemSetDefinitionsPayload()
    {
        static std::string const payload = []()
        {
            DCAddon::JsonValue defs;
            defs.SetObject();

            for (uint32 entryId = 0; entryId < sItemSetStore.GetNumRows(); ++entryId)
            {
                ItemSetEntry const* setEntry = sItemSetStore.LookupEntry(entryId);
                if (!setEntry)
                    continue;

                // Get set name
                std::string name;
                if (setEntry->name[0])
                    name = setEntry->name[0];

                if (name.empty())
                    continue;

                // Build items array
                DCAddon::JsonValue itemsArr;
                itemsArr.SetArray();
                uint32 itemCount = 0;

                for (uint32 i = 0; i < MAX_ITEM_SET_ITEMS; ++i)
                {
                    uint32 itemId = setEntry->itemId[i];
                    if (itemId)
                    {
                        itemsArr.Push(DCAddon::JsonValue(itemId));
                        ++itemCount;
                    }
                }

                if (itemCount == 0)
                    continue;

                // Get first item for icon
                uint32 firstItemId = setEntry->itemId[0];
                std::string icon;
                if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(firstItemId))
                {
                    if (proto->DisplayInfoID)
                    {
                        // We don't have easy icon access, client will use GetItemInfo
                    }
                }

                DCAddon::JsonValue setDef;
                setDef.SetObject();
                setDef.Set("name", DCAddon::JsonValue(name));
                setDef.Set("items", itemsArr);
                if (setEntry->required_skill_id)
                    setDef.Set("requiredSkill", DCAddon::JsonValue(setEntry->required_skill_id));
                if (setEntry->required_skill_value)
                    setDef.Set("requiredSkillValue", DCAddon::JsonValue(setEntry->required_skill_value));

                defs.Set(std::to_string(entryId), setDef);
            }

            // Same bytes msg.Set("type"/"definitions"/"syncVersion") produced (std::map key order).
            return "{\"definitions\":" + defs.Encode() + ",\"syncVersion\":1,\"type\":\"itemSets\"}";
        }();
        return payload;
    }

    void SendItemSetDefinitions(Player* player)
    {
        if (!player || !player->GetSession())
            return;

        DCAddon::JsonMessage msg(MODULE, DCAddon::Opcode::Collection::SMSG_DEFINITIONS);
        msg.SetPreEncodedJson(GetItemSetDefinitionsPayload());
        msg.Send(player);
    }

    void SendCollectionReply(Player* player, uint8 type, OwnedCollectionSnapshot const& snapshot, uint32 accountId)
    {
        CollectionType ct = static_cast<CollectionType>(type);

        std::string typeName;
        switch (ct)
        {
            case CollectionType::MOUNT: typeName = "mounts"; break;
            case CollectionType::PET: typeName = "pets"; break;
            case CollectionType::TOY: typeName = "toys"; break;
            case CollectionType::HEIRLOOM: typeName = "heirlooms"; break;
            case CollectionType::TITLE: typeName = "titles"; break;
            case CollectionType::TRANSMOG: typeName = "transmog"; break;
            default: typeName = "unknown"; break;
        }

        // For client-side CacheMergeCollection we want an object map { id: { owned=true } }
        DCAddon::JsonValue items;
        items.SetObject();

        auto owned = GetOwnedEntries(snapshot, accountId, ct);
        uint32 titlesGranted = 0;

        if (ct == CollectionType::TITLE)
        {
            for (uint32 id : owned)
            {
                CharTitlesEntry const* titleEntry = ResolveTitleEntryByAnyKey(id);
                if (!titleEntry)
                    continue;

                if (!player->HasTitle(titleEntry))
                {
                    player->SetTitle(titleEntry, false);
                    ++titlesGranted;
                }
            }

            if (sConfigMgr->GetOption<bool>("DCCollection.TitleDebug.Enable", false, false))
                LOG_INFO("module.dc",
                    "DC-Collection[TitleDebug] SendCollection titles account={} guid={} owned={} granted={} chosenTitle={}",
                    accountId,
                    player->GetGUID().GetCounter(),
                    owned.size(),
                    titlesGranted,
                    player->GetUInt32Value(PLAYER_CHOSEN_TITLE));
        }

        // Favorites ride on each entry. Older clients store the entry as it comes, so they
        // read is_favorite too; "favoritesIncluded" tells newer clients the flags are
        // authoritative (a server without favorites sends none).
        std::vector<uint32> const favorites = GetFavoriteEntries(snapshot, ct);

        for (uint32 id : owned)
        {
            DCAddon::JsonValue entry;
            entry.SetObject();
            entry.Set("owned", true);
            if (std::binary_search(favorites.begin(), favorites.end(), id))
                entry.Set("is_favorite", true);
            items.Set(std::to_string(id), entry);
        }

        DCAddon::JsonValue payload;
        payload.SetObject();
        payload.Set("type", typeName);
        payload.Set("items", items);
        payload.Set("favoritesIncluded", true);
        SendCollectionWave1Payload(player,
            DCAddon::Opcode::Collection::SMSG_COLLECTION,
            payload.Encode());

        // Pre-warm the client creature cache here too (throttled once/session):
        // the client serves pet DEFINITIONS from local CDBC and may never send
        // CMSG_GET_DEFINITIONS (it logs "using local CDBC metadata" and returns),
        // so the definitions-handler pre-warm never fires. The pet COLLECTION is
        // per-character and always requested from the server every session, so
        // this is the reliable trigger that lets SetCreature() render textured
        // previews for not-yet-collected pets.
        if (ct == CollectionType::PET)
            PreWarmPetCreatureCache(player);
    }

    void SendCollection(Player* player, uint8 type, uint16 throttleKey)
    {
        if (!player || !player->GetSession())
            return;

        uint32 const accountId = GetAccountId(player);
        if (!accountId)
            return;

        // This type's rows only; appearances come from the wardrobe cache and their favorites table
        CollectionType const ct = static_cast<CollectionType>(type);
        std::vector<CollectionRead> reads;
        OwnedSnapshotPlan const plan = AddOwnedSnapshotReads(reads, accountId, ct, ct == CollectionType::TRANSMOG);
        RunCollectionReads(player, throttleKey, reads,
            [plan, type](Player* target, CollectionReadResults const& results)
        {
            SendCollectionReply(target, type, ReadOwnedSnapshot(plan, results), plan.accountId);
        });
    }

    // Full definition sends are throttled per session: a request without syncVersion re-sent the
    // whole mount/pet catalogue (350-580 KB) every time with no cooldown, a ~10,000x amplifier
    // into the session's send queue. One full send per (type, offset) per window; a repeat inside
    // it is dropped. Normal clients ask once per type (and transmog page) per session.
    struct DefinitionsSendThrottle : public DataMap::Base
    {
        std::unordered_map<uint64, uint32> lastSendMs;
    };

    constexpr uint32 DEFINITIONS_RESEND_WINDOW_MS = 30 * IN_MILLISECONDS;
    constexpr std::size_t DEFINITIONS_THROTTLE_MAX_KEYS = 512;

    bool AllowDefinitionsSend(Player* player, uint8 type, uint32 offset)
    {
        DefinitionsSendThrottle* throttle =
            player->CustomData.GetDefault<DefinitionsSendThrottle>("DCCollectionDefinitionsThrottle");

        uint64 const key = (uint64(type) << 32) | offset;
        uint32 const now = getMSTime();
        auto const it = throttle->lastSendMs.find(key);
        if (it != throttle->lastSendMs.end() && getMSTimeDiff(it->second, now) < DEFINITIONS_RESEND_WINDOW_MS)
        {
            LOG_DEBUG("module.dc", "DC-Collection: dropped repeated definitions request (type {}, offset {}) from {}",
                type, offset, player->GetName());
            return false;
        }

        // Offsets are client-chosen: keep the map bounded.
        if (throttle->lastSendMs.size() >= DEFINITIONS_THROTTLE_MAX_KEYS)
            throttle->lastSendMs.clear();

        throttle->lastSendMs[key] = now;
        return true;
    }

    void HandleGetDefinitionsMessage(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!DCAddon::IsJsonMessage(msg))
        {
            DCAddon::SendError(player, MODULE, "Invalid request format",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        // Client sends collType string, but we accept either string or numeric.
        uint8 type = 0;
        uint32 offset = 0;
        uint32 limit = 0;
        uint32 clientSyncVersion = 0;

        if (json.HasKey("type"))
        {
            if (json["type"].IsString())
            {
                std::string t = json["type"].AsString();
                // Accept both singular and plural forms
                if (t == "mounts" || t == "mount") type = static_cast<uint8>(CollectionType::MOUNT);
                else if (t == "pets" || t == "pet" || t == "companions" || t == "companion") type = static_cast<uint8>(CollectionType::PET);
                else if (t == "heirlooms" || t == "heirloom") type = static_cast<uint8>(CollectionType::HEIRLOOM);
                else if (t == "toys" || t == "toy") type = static_cast<uint8>(CollectionType::TOY);
                else if (t == "titles" || t == "title") type = static_cast<uint8>(CollectionType::TITLE);
                else if (t == "transmog" || t == "appearances" || t == "appearance") type = static_cast<uint8>(CollectionType::TRANSMOG);
                else if (t == "itemSets" || t == "sets" || t == "itemset" || t == "set") type = static_cast<uint8>(CollectionType::ITEM_SET);
            }
            else
            {
                type = static_cast<uint8>(json["type"].AsUInt32());
            }
        }

        if (json.HasKey("offset"))
            offset = json["offset"].AsUInt32();
        if (json.HasKey("limit"))
            limit = json["limit"].AsUInt32();

        // Optional: client can send a syncVersion/hash to skip re-downloading when unchanged.
        if (json.HasKey("syncVersion"))
            clientSyncVersion = json["syncVersion"].AsUInt32();
        else if (json.HasKey("version"))
            clientSyncVersion = json["version"].AsUInt32();

        // Handle itemSets separately (from DBC, not stored collection)
        if (type == static_cast<uint8>(CollectionType::ITEM_SET))
        {
            if (AllowDefinitionsSend(player, type, 0))
                SendItemSetDefinitions(player);
            return;
        }

        // Transmog definitions are large: allow a client syncVersion short-circuit.
        if (type == static_cast<uint8>(CollectionType::TRANSMOG))
        {
            uint32 serverSyncVersion = GetTransmogDefinitionsSyncVersionCached();
            auto const& keys = GetTransmogAppearanceVariantKeysCached();

            // Only allow syncVersion short-circuit if server actually has definitions.
            // If the server index is empty (serverSyncVersion=0), force a full send.
            if (clientSyncVersion != 0 && clientSyncVersion == serverSyncVersion && offset == 0 && !keys.empty())
            {
                DCAddon::JsonValue empty;
                empty.SetObject();

                DCAddon::JsonMessage ack(MODULE, DCAddon::Opcode::Collection::SMSG_DEFINITIONS);
                ack.Set("type", "transmog");
                ack.Set("definitions", empty);
                ack.Set("syncVersion", serverSyncVersion);
                ack.Set("upToDate", true);
                ack.Set("offset", 0);
                ack.Set("limit", limit ? limit : 0);
                ack.Set("total", static_cast<uint32>(keys.size()));
                ack.Set("more", false);
                ack.Send(player);
                return;
            }

            // If server has no definitions, warn and continue (will send empty result).
            if (keys.empty())
            {
                LOG_WARN("module.dc", "[DCCollection] Transmog definitions requested but server index is empty. "
                    "Check if item_template query succeeded at startup.");
            }
        }

        // Non-transmog short-circuit: if the client already has the
        // latest curated syncVersion, reply with an empty upToDate ACK.
        // This avoids running the expensive SQL + spell-scan rebuild,
        // and avoids re-serialising an identical payload over and over
        // whenever a player logs in or manually refreshes.
        if (clientSyncVersion != 0 && offset == 0 &&
            (type == static_cast<uint8>(CollectionType::MOUNT) ||
             type == static_cast<uint8>(CollectionType::PET) ||
             type == static_cast<uint8>(CollectionType::HEIRLOOM) ||
             type == static_cast<uint8>(CollectionType::TITLE)))
        {
            uint32 serverSyncVersion = GetCuratedDefinitionsSyncVersion(static_cast<CollectionType>(type));
            if (serverSyncVersion != 0 && serverSyncVersion == clientSyncVersion)
            {
                char const* typeName = "";
                switch (static_cast<CollectionType>(type))
                {
                    case CollectionType::MOUNT:    typeName = "mounts"; break;
                    case CollectionType::PET:      typeName = "pets"; break;
                    case CollectionType::HEIRLOOM: typeName = "heirlooms"; break;
                    case CollectionType::TITLE:    typeName = "titles"; break;
                    default: break;
                }

                DCAddon::JsonValue empty;
                empty.SetObject();

                DCAddon::JsonMessage ack(MODULE, DCAddon::Opcode::Collection::SMSG_DEFINITIONS);
                ack.Set("type", typeName);
                ack.Set("definitions", empty);
                ack.Set("syncVersion", serverSyncVersion);
                ack.Set("upToDate", true);
                ack.Set("offset", 0);
                ack.Set("limit", limit ? limit : 0);
                ack.Set("more", false);
                ack.Send(player);

                // Definitions are client-cached so we skip the full resend, but
                // the per-session client creature cache still needs warming so
                // not-yet-collected pets render textured in the 3D preview.
                // (Throttled to once per session inside the helper.) This is the
                // path that previously left pets white: SendDefinitions -- and
                // therefore the pre-warm -- never ran on the short-circuit.
                if (static_cast<CollectionType>(type) == CollectionType::PET)
                    PreWarmPetCreatureCache(player);
                return;
            }
        }

        if (type == 0)
        {
            DCAddon::SendError(player, MODULE, "Unknown collection type",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        if (type >= 1 && type <= 6 && AllowDefinitionsSend(player, type, offset))
            SendDefinitions(player, type, offset, limit);
    }

    // The collection type a GET_COLLECTION request names, 0 when it names none
    uint8 GetRequestedCollectionType(DCAddon::ParsedMessage const& msg)
    {
        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        uint8 type = 0;

        if (json.HasKey("type"))
        {
            if (json["type"].IsString())
            {
                std::string t = json["type"].AsString();
                // Accept both singular and plural forms
                if (t == "mounts" || t == "mount") type = static_cast<uint8>(CollectionType::MOUNT);
                else if (t == "pets" || t == "pet" || t == "companions" || t == "companion") type = static_cast<uint8>(CollectionType::PET);
                else if (t == "heirlooms" || t == "heirloom") type = static_cast<uint8>(CollectionType::HEIRLOOM);
                else if (t == "toys" || t == "toy") type = static_cast<uint8>(CollectionType::TOY);
                else if (t == "titles" || t == "title") type = static_cast<uint8>(CollectionType::TITLE);
                else if (t == "transmog" || t == "appearances" || t == "appearance") type = static_cast<uint8>(CollectionType::TRANSMOG);
            }
            else
            {
                type = static_cast<uint8>(json["type"].AsUInt32());
            }
        }

        return type;
    }

    void RunGetCollection(Player* player, DCAddon::ParsedMessage const& msg, uint16 throttleKey)
    {
        uint8 const type = GetRequestedCollectionType(msg);
        if (type >= 1 && type <= 6)
            SendCollection(player, type, throttleKey);
    }

    void HandleGetCollectionMessage(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!DCAddon::IsJsonMessage(msg))
        {
            DCAddon::SendError(player, MODULE, "Invalid request format",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        uint8 const type = GetRequestedCollectionType(msg);
        if (type == 0)
        {
            DCAddon::SendError(player, MODULE, "Unknown collection type",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        // A floor per collection type: the login sync asks for every type at once
        if (type >= 1 && type <= 6)
            ThrottleCollectionRead(player, msg,
                CollectionReadKey(DCAddon::Opcode::Collection::CMSG_GET_COLLECTION, type), RunGetCollection);
    }

    void HandleAddWishlistMessage(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!DCAddon::IsJsonMessage(msg))
        {
            DCAddon::SendError(player, MODULE, "Invalid request format",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        uint8 type = static_cast<uint8>(json["type"].AsUInt32());
        uint32 entryId = json["entryId"].AsUInt32();

        HandleAddWishlist(player, type, entryId);
    }

    void HandleRemoveWishlistMessage(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!DCAddon::IsJsonMessage(msg))
        {
            DCAddon::SendError(player, MODULE, "Invalid request format",
                DCAddon::ErrorCode::BAD_FORMAT, DCAddon::Opcode::Collection::SMSG_ERROR);
            return;
        }

        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        uint8 type = static_cast<uint8>(json["type"].AsUInt32());
        uint32 entryId = json["entryId"].AsUInt32();

        HandleRemoveWishlist(player, type, entryId);
    }

    void HandleSetFavoriteMessage(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!DCAddon::IsJsonMessage(msg))
            return;

        DCAddon::JsonValue json = DCAddon::GetJsonData(msg);
        uint8 type = static_cast<uint8>(json["type"].AsUInt32());
        uint32 entryId = json["entryId"].AsUInt32();
        bool favorite = json["favorite"].AsBool();

        HandleSetFavorite(player, type, entryId, favorite);
    }

    // Community handlers moved to dc_addon_wardrobe.cpp

    // =======================================================================
    // Quest reward appearances
    // =======================================================================

    // Appends every reward the quest offers - each choice and each fixed item - whose appearance
    // can be collected.
    void AppendQuestRewardAppearances(Quest const* quest, uint32 characterGuid, uint32 minQuality,
        std::vector<AppearanceUnlock>& unlocks)
    {
        auto append = [&](uint32 itemId)
        {
            ItemTemplate const* proto = itemId ? sObjectMgr->GetItemTemplate(itemId) : nullptr;
            if (proto && IsItemEligibleForTransmogUnlock(proto) && proto->Quality >= minQuality)
                unlocks.push_back({ proto->DisplayInfoID, itemId, characterGuid });
        };

        for (uint32 itemId : quest->RewardChoiceItemId)
            append(itemId);

        for (uint32 itemId : quest->RewardItemId)
            append(itemId);
    }

    // One-time pass for quests finished before turn-ins collected every reward appearance: reads
    // the rewarded quests of all the account's characters, then marks the account done.
    void BackfillQuestRewardAppearances(Player* player)
    {
        uint32 const accountId = GetAccountId(player);
        if (!accountId)
            return;

        // Relogs and character switches stop here; the migration row makes it once per account.
        static std::unordered_set<uint32> checkedThisSession;
        if (!checkedThisSession.insert(accountId).second)
            return;

        // Without the migrations table it runs once per account per uptime instead, and finds
        // nothing new after the first time.
        bool const persistent = HasCollectionMigrationsTable();

        std::string sql = Acore::StringFormat(
            "SELECT r.quest, MIN(r.guid) FROM character_queststatus_rewarded r "
            "JOIN characters c ON c.guid = r.guid WHERE c.account = {}", accountId);

        if (persistent)
            sql += Acore::StringFormat(" AND NOT EXISTS (SELECT 1 FROM dc_collection_migrations "
                "WHERE account_id = {} AND migration_key = 'quest_reward_appearances_v1')", accountId);

        sql += " GROUP BY r.quest";

        ObjectGuid const playerGuid = player->GetGUID();
        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql)
            .WithCallback([accountId, playerGuid, persistent](QueryResult result)
        {
            // No rows: already done, or no quest completed yet.
            if (!result)
                return;

            uint32 const minQuality = sConfigMgr->GetOption<uint32>(Config::TRANSMOG_MIN_QUALITY, 0);
            std::vector<AppearanceUnlock> unlocks;

            do
            {
                Field* fields = result->Fetch();
                if (Quest const* quest = sObjectMgr->GetQuestTemplate(fields[0].Get<uint32>()))
                    AppendQuestRewardAppearances(quest, fields[1].Get<uint32>(), minQuality, unlocks);
            } while (result->NextRow());

            // The marker shares the transaction, so the account is never marked without its rows.
            CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
            std::size_t const added = RecordTransmogAppearances(accountId, unlocks, "QUEST_BACKFILL", trans).size();

            if (persistent)
                trans->Append("INSERT IGNORE INTO dc_collection_migrations (account_id, migration_key, done, done_at) "
                    "VALUES ({}, 'quest_reward_appearances_v1', 1, NOW())", accountId);

            CharacterDatabase.CommitTransaction(trans);

            if (!added)
                return;

            LOG_INFO("module.dc", "DC-Collection: quest reward back-fill added {} appearances to account {}.",
                added, accountId);

            if (Player* online = ObjectAccessor::FindPlayer(playerGuid))
                ChatHandler(online->GetSession()).PSendSysMessage("DC-Collection: {} appearance{} from quests "
                    "your characters completed earlier added to your wardrobe.", added, added == 1 ? "" : "s");
        }));
    }

    // =======================================================================
    // Player Event Hooks
    // =======================================================================

    class CollectionPlayerScript : public PlayerScript
    {
    public:
        CollectionPlayerScript() : PlayerScript("dc_collection_player",
        {
            PLAYERHOOK_ON_AFTER_SET_VISIBLE_ITEM_SLOT, PLAYERHOOK_ON_EQUIP, PLAYERHOOK_ON_LEARN_SPELL,
            PLAYERHOOK_ON_LEVEL_CHANGED, PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_LOGOUT, PLAYERHOOK_ON_LOOT_ITEM,
            PLAYERHOOK_ON_PLAYER_COMPLETE_QUEST, PLAYERHOOK_ON_QUEST_REWARD_ITEM, PLAYERHOOK_ON_UPDATE
        }) {}

        struct CachedTransmogRow
        {
            uint32 fakeEntry = 0;
            uint32 realEntry = 0;
        };

        struct CharacterTransmogCache
        {
            std::unordered_map<uint8, CachedTransmogRow> bySlot;
            bool loadedOnce = false;
        };

        static std::mutex& TransmogCacheMutex()
        {
            static std::mutex m;
            return m;
        }

        static std::unordered_map<uint32, CharacterTransmogCache>& TransmogCacheByGuid()
        {
            static std::unordered_map<uint32, CharacterTransmogCache> cache;
            return cache;
        }

        // Rows read on the database threads (PreloadTransmogRows) must not refill an entry that was invalidated
        // or erased after they were read. Guarded by TransmogCacheMutex().
        struct TransmogPreloadState
        {
            uint32 inFlight = 0;
            uint64 clock = 0;
            std::unordered_map<uint32, uint64> changedAt;  // guid -> clock of its last invalidation or erase
        };

        static TransmogPreloadState& TransmogPreloads()
        {
            static TransmogPreloadState state;
            return state;
        }

        // With TransmogCacheMutex() held, whenever an entry is invalidated or erased
        static void NoteTransmogCacheChange(uint32 guid)
        {
            TransmogPreloadState& preloads = TransmogPreloads();
            if (preloads.inFlight)
                preloads.changedAt[guid] = ++preloads.clock;
        }

        // Loads the rows `sql` selects (guid, slot, fake_entry, real_entry; a NULL slot is a character without
        // rows) into the cache from the database threads, so a login finds them instead of reading them on the
        // spot. `guids` get an entry even when no row comes back. A character that is online keeps its entry:
        // its session maintains it.
        static void PreloadTransmogRows(std::string const& sql, std::vector<uint32> guids)
        {
            uint64 startClock = 0;
            {
                std::lock_guard<std::mutex> lock(TransmogCacheMutex());
                TransmogPreloadState& preloads = TransmogPreloads();
                ++preloads.inFlight;
                startClock = preloads.clock;
            }

            DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql)
                .WithCallback([guids = std::move(guids), startClock](QueryResult result)
            {
                std::unordered_map<uint32, CharacterTransmogCache> loaded;
                for (uint32 guid : guids)
                    loaded[guid].loadedOnce = true;

                if (result)
                {
                    do
                    {
                        Field* fields = result->Fetch();
                        CharacterTransmogCache& cache = loaded[fields[0].Get<uint32>()];
                        cache.loadedOnce = true;
                        if (fields[1].IsNull())
                            continue;

                        uint8 const slot = static_cast<uint8>(fields[1].Get<uint32>());
                        if (slot >= EQUIPMENT_SLOT_END)
                            continue;

                        CachedTransmogRow row;
                        row.fakeEntry = fields[2].Get<uint32>();
                        row.realEntry = fields[3].Get<uint32>();
                        cache.bySlot[slot] = row;
                    } while (result->NextRow());
                }

                std::unordered_set<uint32> online;
                for (auto const& [guid, cache] : loaded)
                {
                    if (ObjectAccessor::FindConnectedPlayer(ObjectGuid::Create<HighGuid::Player>(guid)))
                        online.insert(guid);
                }

                std::lock_guard<std::mutex> lock(TransmogCacheMutex());
                TransmogPreloadState& preloads = TransmogPreloads();
                for (auto& [guid, cache] : loaded)
                {
                    auto const changed = preloads.changedAt.find(guid);
                    if (online.count(guid) || (changed != preloads.changedAt.end() && changed->second > startClock))
                        continue;

                    TransmogCacheByGuid()[guid] = std::move(cache);
                }

                if (--preloads.inFlight == 0)
                    preloads.changedAt.clear();
            }));
        }

        // Every character of the account, when it authenticates
        static void PreloadAccountTransmogRows(uint32 accountId)
        {
            std::string const& accountCol = GetCharactersAccountColumn();
            if (accountCol.empty())
                return;

            PreloadTransmogRows(Acore::StringFormat(
                "SELECT c.guid, t.slot, t.fake_entry, t.real_entry FROM characters c "
                "LEFT JOIN dc_character_transmog t ON t.guid = c.guid WHERE c.{} = {}",
                accountCol, accountId), {});
        }

        // One character, when it logs out: back at the character list the player may pick it again
        static void PreloadCharacterTransmogRows(uint32 guid)
        {
            PreloadTransmogRows(Acore::StringFormat(
                "SELECT guid, slot, fake_entry, real_entry FROM dc_character_transmog WHERE guid = {}", guid),
                { guid });
        }

        static CharacterTransmogCache LoadCharacterTransmogCache(uint32 guid)
        {
            CharacterTransmogCache cache;
            cache.bySlot.clear();
            cache.loadedOnce = true;

            QueryResult result = CharacterDatabase.Query(
                "SELECT slot, fake_entry, real_entry FROM dc_character_transmog WHERE guid = {}",
                guid);

            if (!result)
                return cache;

            do
            {
                Field* fields = result->Fetch();
                uint8 slot = static_cast<uint8>(fields[0].Get<uint32>());
                if (slot >= EQUIPMENT_SLOT_END)
                    continue;

                CachedTransmogRow row;
                row.fakeEntry = fields[1].Get<uint32>();
                row.realEntry = fields[2].Get<uint32>();
                cache.bySlot[slot] = row;
            } while (result->NextRow());

            return cache;
        }

        static bool TryGetCachedTransmogRow(uint32 guid, uint8 slot, CachedTransmogRow& outRow)
        {
            // Fast path: the cache is authoritative for the whole session.
            //
            // This used to additionally expire after a 1s TTL, which bought nothing --
            // every write path already calls InvalidateCharacterTransmogCache, and logout
            // erases the entry. What the TTL did buy was a blocking SELECT on the world
            // thread on the first gear change of every burst more than a second apart,
            // including mid-combat weapon swaps, since this runs from
            // OnPlayerAfterSetVisibleItemSlot.
            {
                std::lock_guard<std::mutex> lock(TransmogCacheMutex());
                auto& byGuid = TransmogCacheByGuid();
                auto it = byGuid.find(guid);
                if (it != byGuid.end() && it->second.loadedOnce)
                {
                    auto itSlot = it->second.bySlot.find(slot);
                    if (itSlot == it->second.bySlot.end())
                        return false;
                    outRow = itSlot->second;
                    return true;
                }
            }

            // Slow path: a genuine miss only -- first touch of the session, or an entry
            // invalidated by a write.
            CharacterTransmogCache refreshed = LoadCharacterTransmogCache(guid);
            {
                std::lock_guard<std::mutex> lock(TransmogCacheMutex());
                TransmogCacheByGuid()[guid] = std::move(refreshed);
                auto& cache = TransmogCacheByGuid()[guid];
                auto itSlot = cache.bySlot.find(slot);
                if (itSlot == cache.bySlot.end())
                    return false;
                outRow = itSlot->second;
                return true;
            }
        }

        static void EraseCharacterTransmogCache(uint32 guid)
        {
            std::lock_guard<std::mutex> lock(TransmogCacheMutex());
            TransmogCacheByGuid().erase(guid);
            NoteTransmogCacheChange(guid);
        }

        static void ApplyCachedTransmogOnLogin(Player* player)
        {
            if (!player)
                return;

            uint32 guid = player->GetGUID().GetCounter();

            // Usually loaded already: by the preload (when the account authenticated or the character last logged
            // out), or by the first visible-item lookup while the inventory loaded. Read now only if neither did.
            CharacterTransmogCache cache;
            bool cached = false;
            {
                std::lock_guard<std::mutex> lock(TransmogCacheMutex());
                auto const it = TransmogCacheByGuid().find(guid);
                if (it != TransmogCacheByGuid().end() && it->second.loadedOnce)
                {
                    cache = it->second;
                    cached = true;
                }
            }

            if (!cached)
            {
                cache = LoadCharacterTransmogCache(guid);

                std::lock_guard<std::mutex> lock(TransmogCacheMutex());
                TransmogCacheByGuid()[guid] = cache;
            }

            if (cache.bySlot.empty())
                return;

            for (auto const& [slot, row] : cache.bySlot)
            {
                if (slot >= EQUIPMENT_SLOT_END)
                    continue;

                Item* equippedItem = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
                if (!equippedItem)
                    continue;

                uint32 currentEntry = equippedItem->GetEntry();

                if (currentEntry && row.realEntry && currentEntry != row.realEntry)
                {
                    CharacterDatabase.Execute(
                        "UPDATE dc_character_transmog SET real_entry = {} WHERE guid = {} AND slot = {}",
                        currentEntry, guid, static_cast<uint32>(slot));

                    std::lock_guard<std::mutex> lock(TransmogCacheMutex());
                    auto it = TransmogCacheByGuid().find(guid);
                    if (it != TransmogCacheByGuid().end())
                        it->second.bySlot[slot].realEntry = currentEntry;
                }

                // The visible-item fields keep the real item; WardrobeVisuals substitutes
                // the appearance per observer. A stored 0 means "hide this slot", which is
                // an appearance choice and is cached as such.
                WardrobeVisuals::SetSlot(player, slot, row.fakeEntry);
            }
        }

        void OnPlayerLogin(Player* player) override
        {
            if (!IsModuleEnabled())
                return;

            CacheMountedState(player);

            // Playerbots have no client, so account-wide collections and transmog mean nothing to them.
            // Seeding them cost about 73 INSERTs plus blocking reads per bot login (248,873 rows while
            // 3,400 bots logged in), queued on the character database ahead of real players' logins.
            if (DCAddon::IsBotRecipient(player))
            {
                UpdateMountSpeedBonus(player);
                return;
            }

            // The account's appearance list, loaded in the background so that the client's first collection
            // requests and the loot/equip unlock hooks find it cached. Normally loaded already when the account
            // authenticated (ProcessAccountLoginPreloads); a relog gets here without it, logout having dropped it.
            WarmAccountAppearanceCacheAsync(GetAccountId(player));

            // Seed account-wide collections from already-known mounts/pets/titles.
            ImportExistingCollections(player);

            // Rewards of quests completed before turn-ins collected every appearance (once per account).
            if (sConfigMgr->GetOption<bool>(Config::TRANSMOG_UNLOCK_ALL_QUEST_REWARDS, true))
                BackfillQuestRewardAppearances(player);

            // Make account-wide collections usable on this character in default UI.
            // (Mounts/Companions are spells; Titles are known-title flags.)
            SyncAccountWideCollectionsToCharacter(player);

            // Apply mount speed bonus on login
            UpdateMountSpeedBonus(player);

            // Ensure applied transmogs are reflected on the player immediately after login.
            ApplyCachedTransmogOnLogin(player);

            // Push current transmog state so the UI can show applied slots
            SendTransmogState(player);

            // Optional: scan player's equipment and bags to unlock transmogs at login
            if (!sConfigMgr->GetOption<bool>(Config::TRANSMOG_LOGIN_SCAN_ENABLED, false))
                return;

            bool includeBank = sConfigMgr->GetOption<bool>(Config::TRANSMOG_LOGIN_SCAN_INCLUDE_BANK, true);

            // Scan equipped items (slots EQUIPMENT_SLOT_START..EQUIPMENT_SLOT_END-1)
            for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
            {
                Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
                if (item)
                {
                    ItemTemplate const* proto = item->GetTemplate();
                    if (proto)
                        UnlockTransmogAppearance(player, proto, "LOGIN_SCAN", false); // Don't spam notifications
                }
            }

            // Scan normal bags
            for (uint8 bagSlot = INVENTORY_SLOT_BAG_START; bagSlot < INVENTORY_SLOT_BAG_END; ++bagSlot)
            {
                Bag* bag = player->GetBagByPos(bagSlot);
                if (!bag)
                    continue;
                for (uint32 i = 0; i < bag->GetBagSize(); ++i)
                {
                    Item* item = bag->GetItemByPos(static_cast<uint8>(i));
                    if (item)
                    {
                        ItemTemplate const* proto = item->GetTemplate();
                        if (proto)
                            UnlockTransmogAppearance(player, proto, "LOGIN_SCAN", false);
                    }
                }
            }

            // Optionally scan bank bags
            if (includeBank)
            {
                for (uint8 bankBag = BANK_SLOT_BAG_START; bankBag < BANK_SLOT_BAG_END; ++bankBag)
                {
                    Bag* bag = player->GetBagByPos(bankBag);
                    if (!bag)
                        continue;
                    for (uint32 i = 0; i < bag->GetBagSize(); ++i)
                    {
                        Item* item = bag->GetItemByPos(static_cast<uint8>(i));
                        if (item)
                        {
                            ItemTemplate const* proto = item->GetTemplate();
                            if (proto)
                                UnlockTransmogAppearance(player, proto, "LOGIN_SCAN", false);
                        }
                    }
                }
            }

            // Clear session notification cache on login
            uint32 guid = player->GetGUID().GetCounter();
            ClearSessionNotifiedAppearances(guid);
        }

        void OnPlayerUpdate(Player* player, uint32 /*p_time*/) override
        {
            if (!player)
                return;

            if (!IsModuleEnabled())
                return;

            if (HasMountedStateChanged(player))
                UpdateMountSpeedBonus(player);
        }

        void OnPlayerLevelChanged(Player* player, uint8 oldLevel) override
        {
            if (!IsModuleEnabled() || DCAddon::IsBotRecipient(player))
                return;

            // The login sync skipped mounts below the threshold, or ones whose teaching item needs a higher level
            // or more riding skill. A character that levels or is boosted past it would otherwise wait for its
            // next login. A multi-level gain runs one sync (SyncAccountWideCollectionsToCharacter coalesces).
            bool const crossedMountLevel =
                oldLevel < MOUNT_SYNC_MIN_LEVEL && player->GetLevel() >= MOUNT_SYNC_MIN_LEVEL;
            if (crossedMountLevel || (player->GetLevel() > oldLevel && IsMountSyncWaiting(player)))
                SyncAccountWideCollectionsToCharacter(player);
        }

        void OnPlayerLearnSpell(Player* player, uint32 spellId) override
        {
            if (!IsModuleEnabled())
                return;

            // Bots learn mounts and pets whenever they are geared; no client ever reads their collection.
            if (DCAddon::IsBotRecipient(player))
                return;

            // Check if this is a mount or pet spell
            // Auto-add to collection if it's a mount/pet
            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
            if (!spellInfo)
                return;

            // A riding rank may let the character ride collected mounts the last sync held back
            if (IsMountSyncWaiting(player) && TeachesRidingSkill(spellInfo))
            {
                SyncAccountWideCollectionsToCharacter(player);
                return;
            }

            uint32 accountId = GetAccountId(player);
            if (!accountId)
                return;

            // Check for mount effect
            bool isMount = false;

            for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            {
                if (spellInfo->Effects[i].Effect == SPELL_EFFECT_APPLY_AURA &&
                    (spellInfo->Effects[i].ApplyAuraName == SPELL_AURA_MOUNTED ||
                     spellInfo->Effects[i].ApplyAuraName == SPELL_AURA_MOD_INCREASE_MOUNTED_FLIGHT_SPEED))
                {
                    isMount = true;
                    break;
                }
            }

            // The spell is already on the character - the grant only has to
            // record the account-wide unlock and notify, so teaching is off.
            // Validation is skipped: this hook already established what the
            // spell is, and re-deriving it through the other resolver could
            // disagree and silently drop the unlock.
            GrantOptions options;
            options.sourceType = "LEARNED";
            options.teach = false;
            options.skipValidation = true;

            if (isMount)
            {
                GrantCollectible(player, CollectionType::MOUNT, spellId, options);
            }
            else
            {
                uint32 companionSummonSpellId = ResolveCompanionSummonSpellFromSpell(spellId);
                if (!companionSummonSpellId)
                    return;

                uint32 itemId = FindCompanionItemIdForSpell(companionSummonSpellId);
                if (!itemId)
                    return;

                GrantCollectible(player, CollectionType::PET, itemId, options);
            }
        }

        void OnPlayerAfterSetVisibleItemSlot(Player* player, uint8 slot, Item* item) override
        {
            // Apply transmog appearance by overriding the visible item entry.
            if (!player || !player->GetSession())
                return;

            // Bots have no transmog. For them the only effect here was the first cache lookup, a blocking
            // read of dc_character_transmog while their inventory loads.
            if (DCAddon::IsBotRecipient(player))
                return;

            // Only for equipment slots that use visible item fields.
            if (slot >= EQUIPMENT_SLOT_END)
                return;

            uint32 guid = player->GetGUID().GetCounter();
            CachedTransmogRow cached;
            if (!TryGetCachedTransmogRow(guid, slot, cached))
                return;

            uint32 fakeEntry = cached.fakeEntry;
            uint32 realEntry = cached.realEntry;

            // During login and some inventory update flows, the core may call SetVisibleItemSlot
            // with a null Item* even though the item is actually still equipped.
            // If we treat that as a true unequip we can accidentally delete saved transmogs
            // (commonly observed as head/shoulders 'reverting' on login).
            Item* equippedItem = (slot < EQUIPMENT_SLOT_END)
                ? player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot)
                : nullptr;

            if (!item && equippedItem)
                item = equippedItem;

            // If the currently equipped item changed, update real_entry and/or clear.
            uint32 currentEntry = item ? item->GetEntry() : 0;

            if (!currentEntry)
            {
                // Important: during LoginPlayer, visible item slots can be reset/initialized
                // before inventory items are fully loaded. In that phase, 'item' may be null
                // briefly even though an item is actually equipped.
                // If we delete here, transmogs get wiped on login.
                if (player->GetSession()->PlayerLoading())
                    return;

                // Double-check the player's inventory state before deleting. Some flows can
                // still pass a null Item* for an equipped slot even after PlayerLoading().
                if (slot < EQUIPMENT_SLOT_END && player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                    return;

                // Slot is truly empty (not during load); clear transmog for that slot.
                CharacterDatabase.Execute(
                    "DELETE FROM dc_character_transmog WHERE guid = {} AND slot = {}",
                    guid, static_cast<uint32>(slot));

                {
                    std::lock_guard<std::mutex> lock(TransmogCacheMutex());
                    auto it = TransmogCacheByGuid().find(guid);
                    if (it != TransmogCacheByGuid().end())
                        it->second.bySlot.erase(slot);
                }

                WardrobeVisuals::ClearSlot(player, slot);
                return;
            }

            // If equipped item changed, validate compatibility; clear if invalid.
            ItemTemplate const* equippedProto = item ? item->GetTemplate() : nullptr;
            ItemTemplate const* fakeProto = sObjectMgr->GetItemTemplate(fakeEntry);
            if (fakeEntry && fakeProto)
            {
                TransmogAppearanceVariant appearance;
                appearance.canonicalItemId = fakeEntry;
                appearance.displayId = fakeProto->DisplayInfoID;
                appearance.inventoryType = fakeProto->InventoryType;
                appearance.itemClass = fakeProto->Class;
                appearance.itemSubClass = fakeProto->SubClass;
                appearance.quality = fakeProto->Quality;
                appearance.itemLevel = fakeProto->ItemLevel;
                appearance.itemIds.clear();
                appearance.itemIds.push_back(fakeEntry);

                if (!IsAppearanceCompatible(slot, equippedProto, appearance))
                {
                    CharacterDatabase.Execute(
                        "DELETE FROM dc_character_transmog WHERE guid = {} AND slot = {}",
                        guid, static_cast<uint32>(slot));

                    {
                        std::lock_guard<std::mutex> lock(TransmogCacheMutex());
                        auto it = TransmogCacheByGuid().find(guid);
                        if (it != TransmogCacheByGuid().end())
                            it->second.bySlot.erase(slot);
                    }

                    WardrobeVisuals::ClearSlot(player, slot);
                    return;
                }
            }

            if (currentEntry != realEntry)
            {
                // Equipped a different item than the one this transmog was applied to.
                // Keep the appearance but update the tracked real item.
                CharacterDatabase.Execute(
                    "UPDATE dc_character_transmog SET real_entry = {} WHERE guid = {} AND slot = {}",
                    currentEntry, guid, static_cast<uint32>(slot));

                {
                    std::lock_guard<std::mutex> lock(TransmogCacheMutex());
                    auto it = TransmogCacheByGuid().find(guid);
                    if (it != TransmogCacheByGuid().end())
                        it->second.bySlot[slot].realEntry = currentEntry;
                }
            }

            // fakeEntry == 0 means "hide this slot"; both cases are an appearance the
            // observer-side patch applies, so the field itself is left holding the real item.
            WardrobeVisuals::SetSlot(player, slot, fakeEntry);
        }

        void OnPlayerEquip(Player* player, Item* it, uint8 /*bag*/, uint8 /*slot*/, bool /*update*/) override
        {
            if (!player || !it)
                return;

            if (!IsModuleEnabled())
                return;

            ItemTemplate const* proto = it->GetTemplate();
            if (!proto)
                return;

            bool unlockOnEquip = sConfigMgr->GetOption<bool>(Config::TRANSMOG_UNLOCK_ON_EQUIP, false);
            bool unlockOnSoulbind = sConfigMgr->GetOption<bool>(Config::TRANSMOG_UNLOCK_ON_SOULBIND, false);

            if (unlockOnEquip)
                UnlockTransmogAppearance(player, proto, "EQUIPPED");

            if (unlockOnSoulbind && it->IsSoulBound())
                UnlockTransmogAppearance(player, proto, "SOULBOUND");
        }

        void OnPlayerLootItem(Player* player, Item* item, uint32 /*count*/, ObjectGuid /*lootguid*/) override
        {
            if (!player || !item)
                return;

            if (!IsModuleEnabled())
                return;

            if (!sConfigMgr->GetOption<bool>(Config::TRANSMOG_UNLOCK_ON_LOOT, false))
                return;

            ItemTemplate const* proto = item->GetTemplate();
            if (proto)
                UnlockTransmogAppearance(player, proto, "LOOTED");
        }

        void OnPlayerQuestRewardItem(Player* player, Item* item, uint32 /*count*/) override
        {
            if (!player || !item)
                return;

            if (!IsModuleEnabled())
                return;

            if (!sConfigMgr->GetOption<bool>(Config::TRANSMOG_UNLOCK_ON_QUEST_REWARD, false))
                return;

            ItemTemplate const* proto = item->GetTemplate();
            if (proto)
                UnlockTransmogAppearance(player, proto, "QUEST_REWARD");
        }

        // Collects every reward the quest offers - each choice and each fixed item - not only the
        // one handed over. This runs at the end of Player::RewardQuest, so the picked item has
        // normally been collected (and announced) by the item-create hook already; the rest are
        // reported in one chat line and one push instead of one per item.
        void OnPlayerCompleteQuest(Player* player, Quest const* quest) override
        {
            if (!player || !quest)
                return;

            if (!IsModuleEnabled() || DCAddon::IsBotRecipient(player))
                return;

            if (!sConfigMgr->GetOption<bool>(Config::TRANSMOG_UNLOCK_ALL_QUEST_REWARDS, true))
                return;

            std::vector<AppearanceUnlock> unlocks;
            AppendQuestRewardAppearances(quest, player->GetGUID().GetCounter(),
                sConfigMgr->GetOption<uint32>(Config::TRANSMOG_MIN_QUALITY, 0), unlocks);

            std::vector<AppearanceUnlock> const recorded =
                RecordTransmogAppearances(GetAccountId(player), unlocks, "QUEST_REWARD");
            if (recorded.empty())
                return;

            std::vector<GrantedCollectible> collected;
            std::string itemLinks;

            for (AppearanceUnlock const& unlock : recorded)
            {
                collected.push_back({ CollectionType::TRANSMOG, unlock.displayId });

                ItemTemplate const* proto = sObjectMgr->GetItemTemplate(unlock.itemId);
                if (!proto)
                    continue;

                if (!itemLinks.empty())
                    itemLinks += ", ";

                uint32 const color = ItemQualityColors[std::min<uint32>(proto->Quality, MAX_ITEM_QUALITY - 1)];
                itemLinks += Acore::StringFormat("|c{:08x}|Hitem:{}:0:0:0:0:0:0:0:0|h[{}]|h|r",
                    color, proto->ItemId, proto->Name1);
            }

            ChatHandler(player->GetSession()).PSendSysMessage("DC-Collection: Quest reward appearance{} collected: {}.",
                recorded.size() == 1 ? "" : "s", itemLinks);

            // Without this the addon only learns about them at the next full collection sync.
            SendCollectiblesGranted(player, collected, "QUEST", Acore::StringFormat("Quest: {}", quest->GetTitle()));
        }

        void OnPlayerLogout(Player* player) override
        {
            if (!player)
                return;

            ClearMountedStateCache(player);

            // Drop per-account transmog unlock cache (rebuilt on next request/login).
            uint32 accountId = GetAccountId(player);
            if (accountId)
                InvalidateAccountUnlockedTransmogAppearances(accountId);

            // Clear session notification cache on logout
            uint32 guid = player->GetGUID().GetCounter();
            EraseSessionNotifiedAppearances(guid);

            EraseCharacterTransmogCache(guid);
            WardrobeVisuals::Erase(player->GetGUID());

            // Back at the character list the player may pick this character again: have its rows ready
            if (IsModuleEnabled() && !DCAddon::IsBotRecipient(player))
                PreloadCharacterTransmogRows(guid);

            // Allow the pet creature-cache pre-warm to fire again next session
            // (the client creature cache is cleared on relog).
            ClearPetPrewarmState(guid);
        }
    };

    void InvalidateCharacterTransmogCache(uint32 guid)
    {
        std::lock_guard<std::mutex> lock(CollectionPlayerScript::TransmogCacheMutex());
        CollectionPlayerScript::NoteTransmogCacheChange(guid);

        auto& byGuid = CollectionPlayerScript::TransmogCacheByGuid();
        auto it = byGuid.find(guid);
        if (it != byGuid.end())
        {
            it->second.loadedOnce = false;
            it->second.bySlot.clear();
        }
    }

    class CollectionMiscScript : public MiscScript
    {
    public:
        CollectionMiscScript() : MiscScript("dc_collection_misc", { MISCHOOK_ON_ITEM_CREATE }) {}

        void OnItemCreate(Item* /*item*/, ItemTemplate const* itemProto, Player const* owner) override
        {
            if (!owner)
                return;

            Player* player = const_cast<Player*>(owner);

            if (!IsModuleEnabled())
                return;

            if (sConfigMgr->GetOption<bool>(Config::TRANSMOG_UNLOCK_ON_CREATE, true))
            {
                // Unlock transmog appearances for any created item (loot, craft, vendor, mail, etc.)
                UnlockTransmogAppearance(player, itemProto, "CREATED");
            }
        }
    };

    // =======================================================================
    // Account login preload
    // =======================================================================

    namespace
    {
        // Filled on the socket's network thread (OnAccountLogin), drained on the world thread
        std::mutex s_AccountPreloadQueueMutex;
        std::vector<uint32> s_AccountPreloadQueue;

        // World thread only. An account that reconnects over and over does not get a fresh set of statements
        // each time.
        std::unordered_map<uint32, uint32> s_AccountPreloadedAtMs;
        constexpr uint32 ACCOUNT_PRELOAD_INTERVAL_MS = 10 * IN_MILLISECONDS;
    }

    // World thread (CollectionWorldScript::OnUpdate). An account that just authenticated spends a few seconds at
    // the character list at least: time enough to have in memory what its character's login would otherwise read
    // on the world thread (the appearance list, the legacy-import inputs, every character's transmog rows).
    void ProcessAccountLoginPreloads()
    {
        std::vector<uint32> accounts;
        {
            std::lock_guard<std::mutex> lock(s_AccountPreloadQueueMutex);
            if (s_AccountPreloadQueue.empty())
                return;

            accounts.swap(s_AccountPreloadQueue);
        }

        if (!IsModuleEnabled())
            return;

        uint32 const now = getMSTime();
        for (uint32 accountId : accounts)
        {
            auto const [it, first] = s_AccountPreloadedAtMs.try_emplace(accountId, now);
            if (!first)
            {
                if (getMSTimeDiff(it->second, now) < ACCOUNT_PRELOAD_INTERVAL_MS)
                    continue;

                it->second = now;
            }

            WarmAccountAppearanceCacheAsync(accountId);
            PreloadAccountImportData(accountId);
            CollectionPlayerScript::PreloadAccountTransmogRows(accountId);
        }
    }

    class CollectionAccountScript : public AccountScript
    {
    public:
        CollectionAccountScript() : AccountScript("dc_collection_account", { ACCOUNTHOOK_ON_ACCOUNT_LOGIN }) {}

        // Not the world thread: only hand the account over
        void OnAccountLogin(uint32 accountId) override
        {
            std::lock_guard<std::mutex> lock(s_AccountPreloadQueueMutex);
            s_AccountPreloadQueue.push_back(accountId);
        }
    };

    // Runs every schema check the collection reads and the login make, so that none of them is a first,
    // blocking check in the middle of a request. The checks cache their own results.
    void WarmCollectionSchemaProbes()
    {
        GetCharEntryColumn("dc_collection_items");
        ItemsCollectionTypeIsEnum();
        GetItemsCollectionTypeColumnSpec();
        BuildOwnedRowsQuery(0, std::nullopt);
        BuildLegacyTitleCollectionQuery(0);
        BuildWishlistQuery(0);
        WishlistCollectionTypeIsEnum();
        HasCollectionMigrationsTable();
        GetCharactersAccountColumn();
        CharacterTableExists(kAppearanceFavoritesTable);
        CharacterColumnExists("dc_transmog_collection", "obtained_via");

        GetShopPurchaseIdColumn();
        GetShopPurchaseShopColumn();
        GetShopPurchaseTokensColumn();
        GetShopPurchaseEmblemsColumn();
        GetShopPurchaseCharacterIdColumn();
        GetShopPurchaseCharacterNameColumn();
        GetShopPurchaseGoldColumn();
        CharacterColumnExists("dc_collection_shop_purchases", "cost_points");

        for (char const* column : { "id", "collection_type", "entry_id", "price_tokens", "price_emblems",
            "price_points", "discount_percent", "available_from", "available_until", "stock_remaining", "featured",
            "enabled" })
            CharacterColumnExists("dc_collection_shop", column);
    }

    // =======================================================================
    // World Script for Configuration
    // =======================================================================

    class CollectionWorldScript : public WorldScript
    {
    public:
        CollectionWorldScript() : WorldScript("dc_collection_world") {}

        void OnUpdate(uint32 /*diff*/) override
        {
            ProcessHeldCollectionReads();
            ProcessAccountLoginPreloads();
        }

        void OnAfterConfigLoad(bool reload) override
        {
            // Register module as enabled/disabled based on config
            bool enabled = sConfigMgr->GetOption<bool>(Config::ENABLED, true);
            ModuleEnabledFlag().store(enabled, std::memory_order_relaxed);
            DCAddon::MessageRouter::Instance().SetModuleEnabled(MODULE, enabled);

            if (enabled)
            {
                LOG_INFO("module.dc", "DC-Collection: Module enabled");
            }

            // Optional maintenance task. Run only at startup (not on config reload).
            if (!reload && enabled && sConfigMgr->GetOption<bool>(Config::PET_DEFINITIONS_REBUILD_ON_STARTUP, false))
            {
                RebuildPetDefinitionsFromLocalData();
            }

            // Non-destructive: ensure every curated pet has a persisted model id so not-owned
            // pets render in the client 3D preview. Idempotent and curation-preserving (only
            // fills rows whose display_id is still 0); also logs any unresolvable definitions.
            if (!reload && enabled && sConfigMgr->GetOption<bool>(Config::PET_DEFINITIONS_BACKFILL_DISPLAY_IDS_ON_STARTUP, false))
            {
                BackfillPetDisplayIds();
            }
        }

        void OnStartup() override
        {
            // Every schema check of the read and login paths, while nobody waits on the world thread
            WarmCollectionSchemaProbes();

            // Item/creature templates, spells and DBC stores are all loaded by
            // now; build the curated definition caches and the catalogue totals
            // before players connect.
            if (IsModuleEnabled())
            {
                WarmCuratedDefinitionsCaches();
                LoadTotalDefinitions();
            }

            // The mount gate (GetMountRefusal) reads this map from grants that quest and loot hooks issue on map
            // threads; fill it here, single-threaded, instead of on whichever thread looks first.
            FindMountItemIdForSpell(0);
            // Same for the companion map: OnPlayerLearnSpell reads it on map threads.
            FindCompanionItemIdForSpell(0);
        }
    };

}  // namespace DCCollection

class CollectionWave1NativeServerScript : public ServerScript
{
public:
    CollectionWave1NativeServerScript()
        : ServerScript("CollectionWave1NativeServerScript",
            { SERVERHOOK_CAN_PACKET_RECEIVE })
    {
    }

private:
    bool CanPacketReceive(WorldSession* session,
        WorldPacket const& packet) override
    {
        if (packet.GetOpcode() != DCCollection::BridgeOpcode::CMSG_REQUEST_WAVE1)
            return true;

        if (!session)
            return false;

        Player* player = session->GetPlayer();
        if (!player || !player->IsInWorld())
            return false;

        uint32 logicalOpcodeValue = 0;
        std::string payload;
        bool parseOk = packet.size() > 0;

        if (parseOk)
        {
            WorldPacket nativePacket(packet);
            nativePacket.rpos(0);

            try
            {
                nativePacket >> logicalOpcodeValue;
                if (nativePacket.rpos() < nativePacket.size())
                    nativePacket >> payload;
            }
            catch (ByteBufferException const&)
            {
                parseOk = false;
                logicalOpcodeValue = 0;
                payload.clear();
            }
        }

        bool handled = false;
        std::string errorMsg;
        std::string eventType;
        std::string eventMessage;

        if (!parseOk || logicalOpcodeValue > std::numeric_limits<uint8>::max())
        {
            eventType = "native_bad_format";
            eventMessage = "Malformed native collection wave1 request";
        }
        else
        {
            uint8 logicalOpcode = static_cast<uint8>(logicalOpcodeValue);
            std::string raw = std::string(DCCollection::MODULE)
                + "|" + std::to_string(static_cast<uint32>(logicalOpcode))
                + "|J|" + (payload.empty() ? "{}" : payload);
            DCAddon::ParsedMessage parsed(raw);

            if (!parsed.IsValid())
            {
                eventType = "native_bad_format";
                eventMessage =
                    "Malformed native collection wave1 JSON payload";
            }
            else
            {
                switch (logicalOpcode)
                {
                    case DCAddon::Opcode::Collection::CMSG_HANDSHAKE:
                    case DCAddon::Opcode::Collection::CMSG_GET_FULL_COLLECTION:
                    case DCAddon::Opcode::Collection::CMSG_SYNC_COLLECTION:
                    case DCAddon::Opcode::Collection::CMSG_GET_STATS:
                    case DCAddon::Opcode::Collection::CMSG_GET_BONUSES:
                    case DCAddon::Opcode::Collection::CMSG_GET_COLLECTION:
                    case DCAddon::Opcode::Collection::CMSG_GET_SHOP:
                    case DCAddon::Opcode::Collection::CMSG_BUY_ITEM:
                    case DCAddon::Opcode::Collection::CMSG_GET_CURRENCIES:
                    case DCAddon::Opcode::Collection::CMSG_GET_SHOP_HISTORY:
                    case DCAddon::Opcode::Collection::CMSG_GET_WISHLIST:
                    case DCAddon::Opcode::Collection::CMSG_ADD_WISHLIST:
                    case DCAddon::Opcode::Collection::CMSG_REMOVE_WISHLIST:
                    case DCAddon::Opcode::Collection::CMSG_GET_SAVED_OUTFITS:
                    case DCAddon::Opcode::Collection::CMSG_COMMUNITY_GET_LIST:
                    case DCAddon::Opcode::Collection::CMSG_COMMUNITY_PUBLISH:
                    case DCAddon::Opcode::Collection::CMSG_COMMUNITY_RATE:
                    case DCAddon::Opcode::Collection::CMSG_COMMUNITY_FAVORITE:
                    case DCAddon::Opcode::Collection::CMSG_COMMUNITY_VIEW:
                    case DCAddon::Opcode::Collection::CMSG_COPY_COMMUNITY_OUTFIT:
                    case DCAddon::Opcode::Collection::CMSG_COMMUNITY_UPDATE:
                    case DCAddon::Opcode::Collection::CMSG_COMMUNITY_DELETE:
                        // Through the router, as the addon channel goes: called directly these
                        // skipped the module-enabled and security checks, the exception guard
                        // and the slow-handler watchdog, and a BUY with the collection disabled
                        // took the currency for a grant that then failed.
                        handled = DCAddon::MessageRouter::Instance().Route(player, raw);
                        break;
                    default:
                        eventType = "native_unknown_logical_opcode";
                        eventMessage =
                            "Unsupported native collection wave1 logical opcode";
                        break;
                }
            }
        }

        uint8 auditedLogicalOpcode = 0;
        if (logicalOpcodeValue <= std::numeric_limits<uint8>::max())
            auditedLogicalOpcode = static_cast<uint8>(logicalOpcodeValue);

        std::string preview = "logical="
            + std::to_string(logicalOpcodeValue)
            + "|payloadBytes=" + std::to_string(payload.size());
        DCAddon::AuditNativeC2SRequest(player, DCCollection::MODULE,
            auditedLogicalOpcode,
            DCCollection::BridgeOpcode::CMSG_REQUEST_WAVE1,
            packet.size(), preview, handled, errorMsg, eventType,
            eventMessage);
        return false;
    }
};

// =======================================================================
// =======================================================================
// Script Registration
// =======================================================================

void AddSC_dc_addon_collection()
{
    using namespace DCCollection;
    using namespace DCAddon;

    // Register message handlers
    DC_REGISTER_HANDLER(MODULE, Opcode::Collection::CMSG_HANDSHAKE, HandleHandshake);
    DC_REGISTER_HANDLER(MODULE, Opcode::Collection::CMSG_GET_FULL_COLLECTION, HandleGetFullCollection);
    DC_REGISTER_HANDLER(MODULE, Opcode::Collection::CMSG_SYNC_COLLECTION, HandleSyncCollection);
    DC_REGISTER_HANDLER(MODULE, Opcode::Collection::CMSG_GET_STATS, HandleGetStats);
    DC_REGISTER_HANDLER(MODULE, Opcode::Collection::CMSG_GET_BONUSES, HandleGetBonuses);
    DC_REGISTER_HANDLER(MODULE, Opcode::Collection::CMSG_GET_DEFINITIONS, HandleGetDefinitionsMessage);
    DC_REGISTER_HANDLER(MODULE, Opcode::Collection::CMSG_GET_COLLECTION, HandleGetCollectionMessage);

    DC_REGISTER_HANDLER(MODULE, Opcode::Collection::CMSG_GET_SHOP, HandleGetShop);
    DC_REGISTER_HANDLER(MODULE, Opcode::Collection::CMSG_BUY_ITEM, HandleBuyItemMessage);
    DC_REGISTER_HANDLER(MODULE, Opcode::Collection::CMSG_GET_CURRENCIES, HandleGetCurrencies);
    DC_REGISTER_HANDLER(MODULE, Opcode::Collection::CMSG_GET_SHOP_HISTORY, HandleGetShopHistory);

    DC_REGISTER_HANDLER(MODULE, Opcode::Collection::CMSG_GET_WISHLIST, HandleGetWishlist);
    DC_REGISTER_HANDLER(MODULE, Opcode::Collection::CMSG_ADD_WISHLIST, HandleAddWishlistMessage);
    DC_REGISTER_HANDLER(MODULE, Opcode::Collection::CMSG_REMOVE_WISHLIST, HandleRemoveWishlistMessage);

    // Actions: Use item (summon mount, set title, summon heirloom, use toy)
    DC_REGISTER_HANDLER(MODULE, Opcode::Collection::CMSG_USE_ITEM, HandleUseItemMessage);
    DC_REGISTER_HANDLER(MODULE, Opcode::Collection::CMSG_SET_FAVORITE, HandleSetFavoriteMessage);

    // Register player and world scripts
    new CollectionPlayerScript();
    new CollectionMiscScript();
    new CollectionWorldScript();
    new CollectionAccountScript();
    new CollectionWave1NativeServerScript();
    new dc_toy_item();

    AddSC_dc_addon_wardrobe(); // Call Wardrobe registration

    LOG_INFO("server.loading", ">> Loaded DC-Collection addon handler");
}
