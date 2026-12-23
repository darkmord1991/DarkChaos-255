/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license
 * Copyright (C) 2025+ DarkChaos-255 Custom Scripts
 *
 * Mythic+ Token Vendor - Exchange tokens for class/spec appropriate gear
 */

#include "ScriptMgr.h"
#include "Player.h"
#include "ScriptedGossip.h"
#include "Item.h"
#include "ItemTemplate.h"
#include "Chat.h"
#include "ObjectMgr.h"
#include "DatabaseEnv.h"
#include "DC/AddonExtension/dc_addon_namespace.h"
#include "DC/ItemUpgrades/ItemUpgradeManager.h"
#include "DC/ItemUpgrades/ItemUpgradeExchange.h"
#include "DC/CrossSystem/CrossSystemUtilities.h"
#include "DC/AddonExtension/dc_addon_transmutation.h"
#include "SharedDefines.h"
#include "StringFormat.h"
#include "ObjectAccessor.h"
#include <algorithm>
#include <map>
#include <mutex>
#include <vector>
#include <sstream>
#include <unordered_map>

#include "Config.h"

// Token item ID (DC Item Upgrade Token)
// Resolved from ItemUpgrade/CrossSystem config helpers.
// uint32 GetMythicTokenId() - Removed, using shared function

// Currency exchange rates are NOT defined here. They live in exactly one place,
// TransmutationManager::GetExchangeRateTable(), and every exchange on this
// vendor goes through TransmutationManager::ExchangeCurrency(). A local rate
// constant used to sit here (ESSENCE_PER_TOKEN = 500) while the exchange window
// traded at 2 tokens per essence -- the two disagreed by a factor of ~1000, and
// because these currencies are inventory items the round trip minted them.

// Look a conversion up in the single shared rate table.
static bool FindVendorExchangeRate(DarkChaos::ItemUpgrade::CurrencyType from,
    DarkChaos::ItemUpgrade::CurrencyType to,
    DarkChaos::ItemUpgrade::CurrencyExchangeRate& out)
{
    auto* transMgr = DarkChaos::ItemUpgrade::GetTransmutationManager();
    if (!transMgr)
        return false;

    for (auto const& row : transMgr->GetExchangeRateTable())
    {
        if (row.from == from && row.to == to)
        {
            out = row;
            return true;
        }
    }
    return false;
}

// Gossip offers a single trade or five of each conversion.
constexpr uint32 GOSSIP_EXCHANGE_MULTIPLIERS[] = { 1, 5 };
constexpr uint32 GOSSIP_EXCHANGE_MULTIPLIER_COUNT =
    sizeof(GOSSIP_EXCHANGE_MULTIPLIERS) / sizeof(GOSSIP_EXCHANGE_MULTIPLIERS[0]);

// Exchange gossip actions occupy 2100-2199, clear of the item-level tiers
// (200-600), the vendor menus (1000/2000) and the UI actions (9000/9100/9999).
// Layout: base + from*10 + to*2 + multiplierIndex. `from`/`to` are 1-3 and
// to*2+multiplierIndex is at most 7, so every triple maps to a distinct id.
constexpr uint32 GOSSIP_ACTION_EXCHANGE_BASE = 2100;
constexpr uint32 GOSSIP_ACTION_EXCHANGE_SPAN = 100;

static uint32 EncodeExchangeAction(DarkChaos::ItemUpgrade::CurrencyType from,
    DarkChaos::ItemUpgrade::CurrencyType to, uint32 multiplierIndex)
{
    return GOSSIP_ACTION_EXCHANGE_BASE
        + static_cast<uint32>(from) * 10
        + static_cast<uint32>(to) * 2
        + multiplierIndex;
}

static bool DecodeExchangeAction(uint32 action, DarkChaos::ItemUpgrade::CurrencyType& from,
    DarkChaos::ItemUpgrade::CurrencyType& to, uint32& multiplierIndex)
{
    using namespace DarkChaos::ItemUpgrade;

    uint32 value = action - GOSSIP_ACTION_EXCHANGE_BASE;
    uint32 fromRaw = value / 10;
    uint32 remainder = value % 10;
    uint32 toRaw = remainder / 2;
    multiplierIndex = remainder % 2;

    if (fromRaw < CURRENCY_UPGRADE_TOKEN || fromRaw > CURRENCY_FRONTIER_SAP
        || toRaw < CURRENCY_UPGRADE_TOKEN || toRaw > CURRENCY_FRONTIER_SAP
        || fromRaw == toRaw || multiplierIndex >= GOSSIP_EXCHANGE_MULTIPLIER_COUNT)
    {
        return false;
    }

    from = static_cast<CurrencyType>(fromRaw);
    to = static_cast<CurrencyType>(toRaw);
    return true;
}

static char const* GetCurrencyDisplayName(DarkChaos::ItemUpgrade::CurrencyType currency)
{
    using namespace DarkChaos::ItemUpgrade;
    switch (currency)
    {
        case CURRENCY_ARTIFACT_ESSENCE: return "Artifact Essence";
        case CURRENCY_FRONTIER_SAP:     return "Emberwood Sap";
        case CURRENCY_UPGRADE_TOKEN:    return "Upgrade Tokens";
        default:                        return "currency";
    }
}

static uint32 GetVendorCurrencyBalance(Player* player, DarkChaos::ItemUpgrade::CurrencyType currency)
{
    using namespace DarkChaos::ItemUpgrade;
    switch (currency)
    {
        case CURRENCY_ARTIFACT_ESSENCE: return GetPlayerEssence(player);
        case CURRENCY_FRONTIER_SAP:     return GetPlayerFrontierSap(player);
        case CURRENCY_UPGRADE_TOKEN:    return GetPlayerTokens(player);
        default:                        return 0;
    }
}

// Gear slot categories
enum TokenGearSlot : uint8
{
    TOKEN_SLOT_HEAD = 1,
    TOKEN_SLOT_NECK = 2,
    TOKEN_SLOT_SHOULDERS = 3,
    TOKEN_SLOT_BACK = 4,
    TOKEN_SLOT_CHEST = 5,
    TOKEN_SLOT_WRIST = 6,
    TOKEN_SLOT_HANDS = 7,
    TOKEN_SLOT_WAIST = 8,
    TOKEN_SLOT_LEGS = 9,
    TOKEN_SLOT_FEET = 10,
    TOKEN_SLOT_FINGER = 11,
    TOKEN_SLOT_TRINKET = 12,
    TOKEN_SLOT_WEAPON = 13,
    TOKEN_SLOT_OFFHAND = 14
};

// NOTE: `TokenCost` and `ClassGearPool` structs used to sit here. Neither was
// ever instantiated - GetTokenCost() below is the real cost ladder, and the
// gear pool is queried from item_template - so they were removed.

enum class VendorRoleHint : uint8
{
    Any = 0,
    Melee,
    Ranged,
    Tank,
    Caster,
    Healer
};

static uint32 GetClassMask(uint8 playerClass)
{
    if (playerClass == 0)
        return 0;
    return 1u << (playerClass - 1u);
}

static VendorRoleHint GetRoleHint(Player* player)
{
    if (!player)
        return VendorRoleHint::Any;

    // Use existing spec heuristics from core.
    if (player->HasHealSpec())
        return VendorRoleHint::Healer;
    if (player->HasTankSpec())
        return VendorRoleHint::Tank;
    if (player->HasCasterSpec())
        return VendorRoleHint::Caster;
    if (player->HasMeleeSpec())
        return VendorRoleHint::Melee;

    // Fallback: class-based defaults.
    switch (player->getClass())
    {
        case CLASS_HUNTER:
            return VendorRoleHint::Ranged;
        case CLASS_MAGE:
        case CLASS_WARLOCK:
            return VendorRoleHint::Caster;
        case CLASS_PRIEST:
            return VendorRoleHint::Healer;
        default:
            return VendorRoleHint::Melee;
    }
}

static bool HasItemStat(ItemTemplate const* proto, ItemModType mod)
{
    if (!proto)
        return false;
    uint32 count = std::min<uint32>(proto->StatsCount, MAX_ITEM_PROTO_STATS);
    for (uint32 i = 0; i < count; ++i)
        if (proto->ItemStat[i].ItemStatType == uint32(mod) && proto->ItemStat[i].ItemStatValue != 0)
            return true;
    return false;
}

static bool IsRoleFit(ItemTemplate const* proto, VendorRoleHint role)
{
    if (!proto || role == VendorRoleHint::Any)
        return true;

    bool hasInt = HasItemStat(proto, ITEM_MOD_INTELLECT);
    bool hasSpi = HasItemStat(proto, ITEM_MOD_SPIRIT);
    bool hasStr = HasItemStat(proto, ITEM_MOD_STRENGTH);
    bool hasAgi = HasItemStat(proto, ITEM_MOD_AGILITY);
    bool hasAP = HasItemStat(proto, ITEM_MOD_ATTACK_POWER) || HasItemStat(proto, ITEM_MOD_RANGED_ATTACK_POWER);
    bool hasSP = HasItemStat(proto, ITEM_MOD_SPELL_POWER);

    switch (role)
    {
        case VendorRoleHint::Melee:
        case VendorRoleHint::Ranged:
        {
            // Reject obvious caster/healer gear unless it also has a physical primary stat.
            bool looksCaster = hasInt || hasSpi || hasSP;
            bool looksPhysical = hasStr || hasAgi || hasAP;
            return !looksCaster || looksPhysical;
        }
        case VendorRoleHint::Caster:
        {
            bool looksPhysical = hasStr || hasAgi || hasAP;
            bool looksCaster = hasInt || hasSP;
            return looksCaster && !looksPhysical;
        }
        case VendorRoleHint::Healer:
        {
            bool looksPhysical = hasStr || hasAgi || hasAP;
            // Healers can have INT/SPI (and sometimes SP) but should not be STR/AGI/AP.
            return !looksPhysical && (hasInt || hasSpi || hasSP);
        }
        case VendorRoleHint::Tank:
        {
            // Tanks shouldn't get pure caster items.
            if (hasInt || hasSP)
                return false;
            // Defense is a strong hint but not required.
            return true;
        }
        default:
            break;
    }

    return true;
}

// Get class-appropriate armor subclass
uint8 GetArmorSubclassForClass(uint8 playerClass)
{
    switch (playerClass)
    {
        case CLASS_WARRIOR:
        case CLASS_PALADIN:
        case CLASS_DEATH_KNIGHT:
            return ITEM_SUBCLASS_ARMOR_PLATE;
        case CLASS_HUNTER:
        case CLASS_SHAMAN:
            return ITEM_SUBCLASS_ARMOR_MAIL;
        case CLASS_ROGUE:
        case CLASS_DRUID:
            return ITEM_SUBCLASS_ARMOR_LEATHER;
        case CLASS_PRIEST:
        case CLASS_MAGE:
        case CLASS_WARLOCK:
            return ITEM_SUBCLASS_ARMOR_CLOTH;
        default:
            return ITEM_SUBCLASS_ARMOR_MISC;
    }
}

// Get class-appropriate armor type name
std::string GetArmorTypeForClass(uint8 playerClass)
{
    switch (playerClass)
    {
        case CLASS_WARRIOR:
        case CLASS_PALADIN:
        case CLASS_DEATH_KNIGHT:
            return "Plate";
        case CLASS_HUNTER:
        case CLASS_SHAMAN:
            return "Mail";
        case CLASS_ROGUE:
        case CLASS_DRUID:
            return "Leather";
        case CLASS_PRIEST:
        case CLASS_MAGE:
        case CLASS_WARLOCK:
            return "Cloth";
        default:
            return "Unknown";
    }
}

// Convert token slot to InventoryType
uint8 TokenSlotToInventoryType(uint8 tokenSlot)
{
    switch (tokenSlot)
    {
        case TOKEN_SLOT_HEAD:      return INVTYPE_HEAD;
        case TOKEN_SLOT_NECK:      return INVTYPE_NECK;
        case TOKEN_SLOT_SHOULDERS: return INVTYPE_SHOULDERS;
        case TOKEN_SLOT_BACK:      return INVTYPE_CLOAK;
        case TOKEN_SLOT_CHEST:     return INVTYPE_CHEST;
        case TOKEN_SLOT_WRIST:     return INVTYPE_WRISTS;
        case TOKEN_SLOT_HANDS:     return INVTYPE_HANDS;
        case TOKEN_SLOT_WAIST:     return INVTYPE_WAIST;
        case TOKEN_SLOT_LEGS:      return INVTYPE_LEGS;
        case TOKEN_SLOT_FEET:      return INVTYPE_FEET;
        case TOKEN_SLOT_FINGER:    return INVTYPE_FINGER;
        case TOKEN_SLOT_TRINKET:   return INVTYPE_TRINKET;
        case TOKEN_SLOT_WEAPON:    return INVTYPE_WEAPON;
        case TOKEN_SLOT_OFFHAND:   return INVTYPE_SHIELD;
        default:                   return INVTYPE_NON_EQUIP;
    }
}

// Structure to hold item choices
struct ItemChoice
{
    uint32 itemId;
    std::string name;
    uint32 itemLevel;
    std::string stats;
};

// Get item link for gossip display
std::string GetItemLink(uint32 itemId, ItemTemplate const* proto)
{
    std::ostringstream ss;
    ss << "|c" << std::hex << ItemQualityColors[proto->Quality] << std::dec;
    ss << "|Hitem:" << itemId << ":0:0:0:0:0:0:0:0|h[" << proto->Name1 << "]|h|r";
    return ss.str();
}

// Creature entry of the level-130 endgame quartermaster. The level-80 Mythic+
// quartermaster is 100051; both run this same script.
constexpr uint32 VENDOR_ENTRY_ENDGAME = 100052;

// Token cost for an item, from the rung its item level falls in.
//
// 🔴 THRESHOLDS ARE rung-2, NOT the rung value. The vendor selects stock with
// `ItemLevel BETWEEN rung-2 AND rung+2` but this is handed the ITEM's level, so testing
// `>= rung` misprices the bottom of every band. That was not hypothetical: the 252 rung
// is 464 ilvl-251 items out of 473, so 98% of the TOP rung was charged 14 tokens instead
// of 15. The bands do not overlap (202 < 211, 215 < 224, 228 < 243, 247 < 250), so
// rung-2 is unambiguous.
uint32 GetTokenCost(uint32 itemLevel)
{
    if (itemLevel >= 250)        // 252 rung, band 250-254
        return 15;
    if (itemLevel >= 243)        // 245 rung, band 243-247
        return 14;
    if (itemLevel >= 224)        // 226 rung, band 224-228
        return 13;
    if (itemLevel >= 211)        // 213 rung, band 211-215
        return 12;
    return 11;                   // 200 rung, band 198-202
}

// Which item-level rungs a given vendor offers.
//
// The gear pool is queried live from `item_template` by class / armour subclass /
// InventoryType / ItemLevel +-2, so a new rung needs NO item data and no vendor
// table -- only an entry here and a cost above. That is why the level-130 tier
// works off the 400230-400707 set without a single row being written.
//
// 🔴 The rung value IS the gossip action id (see OnGossipSelect), so every rung
// must be > the reserved action ids (1000 info, 2000 exchange) or it collides.
std::vector<uint32> GetVendorTiers(uint32 vendorEntry)
{
    // 🔴 ilvl 510 is NOT a rung. Entries 300253-300310 are 58 Icecrown weapons
    // (Cryptmaker, Heartpierce, Nibelung, Zod's Repeating Longbow ...) re-stamped
    // to 510 as placeholders -- weapons only, no armour at any slot. Selling them
    // would put a 510 weapon next to 412 armour and skip the tier entirely.
    if (vendorEntry == VENDOR_ENTRY_ENDGAME)
        return { 412, 450 };

    // 🔴 245, NOT 239. The ladder was built as an even +13 step, but WotLK item
    // levels cluster at 232 / 245 / 251 / 258 / 264 and the 237-241 band is a trough:
    // 93 items against 722 at 243-247. That left 19 class/slot pairs with NOTHING and
    // 46 more with a single item, so this rung offered one choice or none where every
    // other rung offers three. Pick rungs where the items are, not on an even grid.
    return { 200, 213, 226, 245, 252 };
}

// Which ITEM a vendor charges in. The level-80 Mythic+ quartermaster takes DC
// Upgrade Tokens; the level-130 endgame quartermaster takes Emberwood Sap --
// the Frontier currency, which 326_ gave a quest tap and 320_ made the T4/T5
// upgrade cost.
uint32 GetVendorCurrencyItemId(uint32 vendorEntry)
{
    if (vendorEntry == VENDOR_ENTRY_ENDGAME)
        return DarkChaos::ItemUpgrade::GetFrontierSapItemId();

    return DarkChaos::ItemUpgrade::GetUpgradeTokenItemId();
}

char const* GetVendorCurrencyName(uint32 vendorEntry)
{
    return vendorEntry == VENDOR_ENTRY_ENDGAME ? "Emberwood Sap" : "Tokens";
}

// The RequiredLevel the gear at a given item-level rung actually carries.
// Read from item_template rather than hardcoded so it cannot drift from the
// pool: the vendor's rungs are ItemLevels, but what gates a player is the
// RequiredLevel those items happen to have (412 -> 130, 252 -> 80, ...).
// World thread only (gossip select). Asked once per rung: item_template has no index on ItemLevel, so the query
// reads all of its 200,000 rows (about 90 ms).
uint32 GetTierRequiredLevel(uint32 itemLevel)
{
    static std::unordered_map<uint32 /*itemLevel*/, uint32> s_requiredLevels;
    if (auto const known = s_requiredLevels.find(itemLevel); known != s_requiredLevels.end())
        return known->second;

    uint32 requiredLevel = 0;
    if (QueryResult result = WorldDatabase.Query(
        "SELECT MIN(RequiredLevel) FROM item_template "
        "WHERE ItemLevel BETWEEN {} AND {} AND class IN (2, 4) "
        "AND InventoryType > 0 AND Quality >= 3",
        itemLevel - 2, itemLevel + 2))
        requiredLevel = (*result)[0].Get<uint32>();

    s_requiredLevels.emplace(itemLevel, requiredLevel);
    return requiredLevel;
}

// Price of one piece at `itemLevel` from `vendorEntry`.
//
// 🔴 THE TWO LADDERS ARE IN DIFFERENT CURRENCIES AND ARE NOT COMPARABLE:
// 11-15 tokens against 120-450 sap. Tokens are the high-throughput currency
// (~26,700 per continent run from quests); sap is the scarce one (2,955 per run
// from quests, ~0.19 per kill from drops). Never "convert" one ladder into the
// other by ratio -- price each against its own income.
//
// Sap prices sit deliberately UNDER a full T5 upgrade path (600 sap per item):
// acquiring a piece is the cheap half, improving it is the expensive half. A
// full 16-slot ilvl-412 set is 1,920 sap, about two thirds of one quest run.
uint32 GetItemCost(uint32 vendorEntry, uint32 itemLevel)
{
    if (vendorEntry == VENDOR_ENTRY_ENDGAME)
    {
        if (itemLevel >= 450)
            return 250;

        return 120;
    }

    return GetTokenCost(itemLevel);
}

namespace
{
    constexpr uint32 GOSSIP_ACTION_OPEN_VENDOR_UI = 9000;
    // Opens the Transmutation / Exchange addon window (token <-> essence).
    // Same service the standalone Transmutation Master (190004) provides --
    // offered here so the quartermaster is a one-stop endgame NPC.
    constexpr uint32 GOSSIP_ACTION_OPEN_TRANSMUTATION = 9100;
    constexpr uint32 VENDOR_UI_DISTANCE = 12; // yards
    constexpr time_t VENDOR_UI_SESSION_SECONDS = 60;

    struct VendorUiSession
    {
        ObjectGuid creatureGuid;
        time_t expiresAt = 0;
        // Last choice list handed to this player, so a purchase can be
        // validated against it without re-running the item_template scan.
        uint32 offeredItemLevel = 0;
        uint32 offeredSlot = 0;
        std::vector<uint32> offeredItemIds;
    };

    static std::unordered_map<uint32, VendorUiSession> s_vendorUiSessions;
    // Sessions are opened from gossip hello on map workers of different hub maps: every access takes this lock.
    static std::mutex s_vendorUiSessionsLock;

    // Drop every session that has aged out. Entries were only ever cleaned
    // lazily when the same player came back, so a player who opened the vendor
    // once and never returned left a permanent entry. Caller holds s_vendorUiSessionsLock.
    static void PruneExpiredVendorSessionsLocked()
    {
        time_t now = time(nullptr);
        for (auto it = s_vendorUiSessions.begin(); it != s_vendorUiSessions.end(); )
        {
            if (now > it->second.expiresAt)
                it = s_vendorUiSessions.erase(it);
            else
                ++it;
        }
    }

    static void StartVendorSession(Player* player, Creature* creature)
    {
        VendorUiSession session;
        session.creatureGuid = creature->GetGUID();
        session.expiresAt = time(nullptr) + VENDOR_UI_SESSION_SECONDS;

        std::lock_guard<std::mutex> lock(s_vendorUiSessionsLock);
        PruneExpiredVendorSessionsLocked();
        s_vendorUiSessions[player->GetGUID().GetCounter()] = std::move(session);
    }

    static bool IsVendorSessionValid(Player* player, Creature** outCreature = nullptr)
    {
        if (!player)
            return false;

        uint32 key = player->GetGUID().GetCounter();
        ObjectGuid creatureGuid;
        {
            std::lock_guard<std::mutex> lock(s_vendorUiSessionsLock);
            auto it = s_vendorUiSessions.find(key);
            if (it == s_vendorUiSessions.end())
                return false;

            time_t now = time(nullptr);
            if (now > it->second.expiresAt)
            {
                s_vendorUiSessions.erase(it);
                return false;
            }

            creatureGuid = it->second.creatureGuid;
        }

        Creature* creature = ObjectAccessor::GetCreature(*player, creatureGuid);
        if (!creature)
            return false;

        if (!player->IsWithinDistInMap(creature, float(VENDOR_UI_DISTANCE)))
            return false;

        // Still at the vendor and using it: the time starts again.
        {
            std::lock_guard<std::mutex> lock(s_vendorUiSessionsLock);
            auto it = s_vendorUiSessions.find(key);
            if (it != s_vendorUiSessions.end())
                it->second.expiresAt = time(nullptr) + VENDOR_UI_SESSION_SECONDS;
        }

        if (outCreature)
            *outCreature = creature;

        return true;
    }

    static std::string GetWeaponFilterForClass(uint8 playerClass, uint8 slot)
    {
        std::ostringstream filter;

        if (slot == TOKEN_SLOT_OFFHAND)
        {
            // Shields for plate/mail tanks, off-hand for others
            if (playerClass == CLASS_WARRIOR || playerClass == CLASS_PALADIN || playerClass == CLASS_SHAMAN)
            {
                filter << "class = " << ITEM_CLASS_ARMOR << " AND subclass = " << ITEM_SUBCLASS_ARMOR_SHIELD;
            }
            else
            {
                filter << "(InventoryType = " << INVTYPE_WEAPONOFFHAND << " OR InventoryType = " << INVTYPE_HOLDABLE << ")";
            }
        }
        else
        {
            // Main hand weapons - allow various types based on class
            std::vector<uint8> allowedTypes;

            // 🔴 These are the 3.3.5 WEAPON PROFICIENCIES, class by class. They
            // were previously grouped for brevity and that produced weapons the
            // class cannot equip at all:
            //   * Paladin inherited POLEARM from the Warrior/DK group -- Paladins
            //     have no polearm skill in WotLK.
            //   * Priest inherited SWORD from the Mage/Warlock group -- Priests
            //     have no sword skill, and their 1H MACE was missing entirely.
            //   * Shaman was missing DAGGER, Druid was missing FIST, and Hunter
            //     was missing the two-handed axe/sword it actually uses.
            // Grouping classes that merely look similar is what caused all of it,
            // so every class now gets its own list even where two repeat.
            switch (playerClass)
            {
                case CLASS_WARRIOR:
                    allowedTypes = { ITEM_SUBCLASS_WEAPON_AXE, ITEM_SUBCLASS_WEAPON_AXE2,
                        ITEM_SUBCLASS_WEAPON_MACE, ITEM_SUBCLASS_WEAPON_MACE2,
                        ITEM_SUBCLASS_WEAPON_SWORD, ITEM_SUBCLASS_WEAPON_SWORD2,
                        ITEM_SUBCLASS_WEAPON_POLEARM, ITEM_SUBCLASS_WEAPON_STAFF,
                        ITEM_SUBCLASS_WEAPON_DAGGER, ITEM_SUBCLASS_WEAPON_FIST };
                    break;
                case CLASS_PALADIN:
                    // No polearm, staff, dagger or fist.
                    allowedTypes = { ITEM_SUBCLASS_WEAPON_AXE, ITEM_SUBCLASS_WEAPON_AXE2,
                        ITEM_SUBCLASS_WEAPON_MACE, ITEM_SUBCLASS_WEAPON_MACE2,
                        ITEM_SUBCLASS_WEAPON_SWORD, ITEM_SUBCLASS_WEAPON_SWORD2 };
                    break;
                case CLASS_DEATH_KNIGHT:
                    // Polearm yes; no staff, dagger or fist.
                    allowedTypes = { ITEM_SUBCLASS_WEAPON_AXE, ITEM_SUBCLASS_WEAPON_AXE2,
                        ITEM_SUBCLASS_WEAPON_MACE, ITEM_SUBCLASS_WEAPON_MACE2,
                        ITEM_SUBCLASS_WEAPON_SWORD, ITEM_SUBCLASS_WEAPON_SWORD2,
                        ITEM_SUBCLASS_WEAPON_POLEARM };
                    break;
                case CLASS_HUNTER:
                    // No mace of any kind.
                    allowedTypes = { ITEM_SUBCLASS_WEAPON_AXE, ITEM_SUBCLASS_WEAPON_AXE2,
                        ITEM_SUBCLASS_WEAPON_SWORD, ITEM_SUBCLASS_WEAPON_SWORD2,
                        ITEM_SUBCLASS_WEAPON_POLEARM, ITEM_SUBCLASS_WEAPON_STAFF,
                        ITEM_SUBCLASS_WEAPON_DAGGER, ITEM_SUBCLASS_WEAPON_FIST };
                    break;
                case CLASS_ROGUE:
                    // One-handed only -- no two-handed weapon of any kind.
                    allowedTypes = { ITEM_SUBCLASS_WEAPON_DAGGER, ITEM_SUBCLASS_WEAPON_SWORD,
                        ITEM_SUBCLASS_WEAPON_MACE, ITEM_SUBCLASS_WEAPON_AXE,
                        ITEM_SUBCLASS_WEAPON_FIST };
                    break;
                case CLASS_DRUID:
                    // No axe, sword or bow of any kind.
                    allowedTypes = { ITEM_SUBCLASS_WEAPON_MACE, ITEM_SUBCLASS_WEAPON_MACE2,
                        ITEM_SUBCLASS_WEAPON_DAGGER, ITEM_SUBCLASS_WEAPON_STAFF,
                        ITEM_SUBCLASS_WEAPON_POLEARM, ITEM_SUBCLASS_WEAPON_FIST };
                    break;
                case CLASS_SHAMAN:
                    // Axes and fist weapons ARE correct for Shaman in 3.3.5;
                    // dagger was the one genuinely missing. No sword, no polearm.
                    allowedTypes = { ITEM_SUBCLASS_WEAPON_AXE, ITEM_SUBCLASS_WEAPON_AXE2,
                        ITEM_SUBCLASS_WEAPON_MACE, ITEM_SUBCLASS_WEAPON_MACE2,
                        ITEM_SUBCLASS_WEAPON_STAFF, ITEM_SUBCLASS_WEAPON_FIST,
                        ITEM_SUBCLASS_WEAPON_DAGGER };
                    break;
                case CLASS_PRIEST:
                    // Dagger, one-handed mace, staff, wand. NO sword.
                    allowedTypes = { ITEM_SUBCLASS_WEAPON_STAFF, ITEM_SUBCLASS_WEAPON_DAGGER,
                        ITEM_SUBCLASS_WEAPON_MACE, ITEM_SUBCLASS_WEAPON_WAND };
                    break;
                case CLASS_MAGE:
                case CLASS_WARLOCK:
                    // Dagger, one-handed sword, staff, wand. NO mace.
                    allowedTypes = { ITEM_SUBCLASS_WEAPON_STAFF, ITEM_SUBCLASS_WEAPON_DAGGER,
                        ITEM_SUBCLASS_WEAPON_SWORD, ITEM_SUBCLASS_WEAPON_WAND };
                    break;
                default:
                    break;
            }

            filter << "class = " << ITEM_CLASS_WEAPON << " AND (";
            for (size_t i = 0; i < allowedTypes.size(); ++i)
            {
                if (i > 0)
                    filter << " OR ";
                filter << "subclass = " << uint32(allowedTypes[i]);
            }
            filter << ")";
        }

        return filter.str();
    }

    static std::vector<ItemChoice> GetItemsForSlotAndClass(Player* player, uint8 slot, uint32 itemLevel)
    {
        std::vector<ItemChoice> choices;

        if (!player)
            return choices;

        uint8 playerClass = player->getClass();
        uint32 classMask = GetClassMask(playerClass);
        VendorRoleHint roleHint = GetRoleHint(player);

        uint8 invType = TokenSlotToInventoryType(slot);
        if (invType == INVTYPE_NON_EQUIP)
            return choices;

        std::string query;

        // For armor slots, filter by armor subclass
        if (slot >= TOKEN_SLOT_HEAD && slot <= TOKEN_SLOT_FEET && slot != TOKEN_SLOT_NECK && slot != TOKEN_SLOT_BACK)
        {
            uint8 armorSubclass = GetArmorSubclassForClass(playerClass);
            query = "SELECT entry, name, ItemLevel FROM item_template "
                "WHERE class = " + std::to_string(ITEM_CLASS_ARMOR) + " "
                "AND subclass = " + std::to_string(armorSubclass) + " "
                "AND InventoryType = " + std::to_string(invType) + " "
                "AND ItemLevel BETWEEN " + std::to_string(itemLevel - 2) + " AND " + std::to_string(itemLevel + 2) + " "
                "AND (AllowableClass = 0 OR (AllowableClass & " + std::to_string(classMask) + ") != 0) "
                "AND Quality >= 3 "
                "ORDER BY ItemLevel DESC, name ASC "
                "LIMIT 60";
        }
        else if (slot == TOKEN_SLOT_NECK || slot == TOKEN_SLOT_BACK || slot == TOKEN_SLOT_FINGER || slot == TOKEN_SLOT_TRINKET)
        {
            query = "SELECT entry, name, ItemLevel FROM item_template "
                "WHERE InventoryType = " + std::to_string(invType) + " "
                "AND ItemLevel BETWEEN " + std::to_string(itemLevel - 2) + " AND " + std::to_string(itemLevel + 2) + " "
                "AND (AllowableClass = 0 OR (AllowableClass & " + std::to_string(classMask) + ") != 0) "
                "AND Quality >= 3 "
                "ORDER BY ItemLevel DESC, name ASC "
                "LIMIT 80";
        }
        else if (slot == TOKEN_SLOT_WEAPON || slot == TOKEN_SLOT_OFFHAND)
        {
            std::string weaponFilter = GetWeaponFilterForClass(playerClass, slot);
            if (!weaponFilter.empty())
            {
                query = "SELECT entry, name, ItemLevel FROM item_template "
                    "WHERE (" + weaponFilter + ") "
                    "AND ItemLevel BETWEEN " + std::to_string(itemLevel - 2) + " AND " + std::to_string(itemLevel + 2) + " "
                    "AND (AllowableClass = 0 OR (AllowableClass & " + std::to_string(classMask) + ") != 0) "
                    "AND Quality >= 3 "
                    "ORDER BY ItemLevel DESC, name ASC "
                    "LIMIT 80";
            }
        }

        if (query.empty())
            return choices;

        QueryResult result = WorldDatabase.Query(query.c_str());
        if (!result)
            return choices;

        do
        {
            Field* fields = result->Fetch();
            uint32 entry = fields[0].Get<uint32>();

            ItemTemplate const* proto = sObjectMgr->GetItemTemplate(entry);
            if (!proto)
                continue;

            // Hard class gating (set pieces etc).
            if (proto->AllowableClass != 0 && (proto->AllowableClass & classMask) == 0)
                continue;

            // Ensure the player can actually use the item.
            if (player->CanUseItem(proto) != EQUIP_ERR_OK)
                continue;

            // Spec/role fitment (avoid obvious mismatches).
            if (!IsRoleFit(proto, roleHint))
                continue;

            ItemChoice choice;
            choice.itemId = entry;
            choice.name = fields[1].Get<std::string>();
            choice.itemLevel = fields[2].Get<uint32>();
            choices.push_back(choice);

            if (choices.size() >= 3)
                break;
        } while (result->NextRow());

        return choices;
    }

    static void SendVendorState(Player* player)
    {
        if (!player)
            return;
        auto* upgradeMgr = DarkChaos::ItemUpgrade::GetUpgradeManager();
        if (!upgradeMgr)
            return;

        uint32 currentEssence = upgradeMgr->GetCurrency(player->GetGUID().GetCounter(), DarkChaos::ItemUpgrade::CURRENCY_ARTIFACT_ESSENCE);
        // Resolve the vendor from the creature itself. A helper used to do this and
        // answered 0 on a lookup miss; GetVendorCurrencyItemId(0) silently means
        // "Upgrade Token", so a miss flipped the sap vendor's icon and label on a
        // refresh. All three handlers now read the validated creature instead.
        Creature* stateVendor = nullptr;
        uint32 const stateVendorEntry =
            (IsVendorSessionValid(player, &stateVendor) && stateVendor) ? stateVendor->GetEntry() : 0;
        uint32 const stateCurrencyId = GetVendorCurrencyItemId(stateVendorEntry);
        uint32 tokenCount = player->GetItemCount(stateCurrencyId, true);

        DCAddon::JsonMessage msg(DCAddon::Module::MYTHIC_PLUS, DCAddon::Opcode::MPlus::SMSG_TOKEN_VENDOR_STATE);
        msg.Set("essence", currentEssence);
        msg.Set("tokens", tokenCount);
        msg.Set("currencyItemId", stateCurrencyId);
        msg.Set("currencyName", GetVendorCurrencyName(stateVendorEntry));
        msg.Send(player);
    }

    static void SendVendorResult(Player* player, bool success, std::string const& message)
    {
        DCAddon::JsonMessage msg(DCAddon::Module::MYTHIC_PLUS, DCAddon::Opcode::MPlus::SMSG_TOKEN_VENDOR_RESULT);
        msg.Set("success", success);
        msg.Set("message", message);
        msg.Send(player);
        SendVendorState(player);
    }

    static void HandleTokenVendorChoices(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player)
            return;

        uint32 itemLevel = 0;
        uint32 slot = 0;
        if (DCAddon::IsJsonMessage(msg))
        {
            DCAddon::JsonValue req = DCAddon::GetJsonData(msg);
            if (req.IsObject())
            {
                if (req.HasKey("itemLevel") && req["itemLevel"].IsNumber())
                    itemLevel = req["itemLevel"].AsUInt32();
                if (req.HasKey("slot") && req["slot"].IsNumber())
                    slot = req["slot"].AsUInt32();
            }
        }

        if (slot == 0 || itemLevel == 0)
        {
            SendVendorResult(player, false, "Invalid selection.");
            return;
        }

        // 🔴 Take the vendor from the creature we just validated, NOT from a second
        // session lookup. The old helper returned 0 when the lookup missed, and
        // GetVendorCurrencyItemId(0) silently answers "Upgrade Token" -- so a miss here
        // made the sap vendor report the level-80 token (the icon visibly flipped after
        // the first slot click). One lookup, no fallback path, and the currency cannot
        // disagree with the OPEN packet.
        Creature* vendorCreature = nullptr;
        if (!IsVendorSessionValid(player, &vendorCreature) || !vendorCreature)
        {
            SendVendorResult(player, false, "Please talk to the vendor again.");
            return;
        }

        uint32 const vendorEntry = vendorCreature->GetEntry();

        // 🔴 Validate the rung against THIS vendor's ladder, never a hardcoded
        // range. This check used to read `itemLevel < 200 || itemLevel > 252`,
        // which silently rejected the level-130 vendor's 412/450 rungs: the addon
        // UI opened, drew the tier buttons from the server's own payload, and
        // then got "Invalid selection." for every one of them -- an empty item
        // list with no visible cause. Deriving the valid set from GetVendorTiers
        // means adding a rung can never again leave this behind.
        {
            std::vector<uint32> const validTiers = GetVendorTiers(vendorEntry);
            if (std::find(validTiers.begin(), validTiers.end(), itemLevel) == validTiers.end())
            {
                SendVendorResult(player, false, Acore::StringFormat(
                    "Item level {} is not sold here.", itemLevel));
                return;
            }
        }
        uint32 tokenCount = player->GetItemCount(GetVendorCurrencyItemId(vendorEntry), true);
        uint32 cost = GetItemCost(vendorEntry, itemLevel);

        std::vector<ItemChoice> choices = GetItemsForSlotAndClass(player, uint8(slot), itemLevel);

        // Remember what we offered. HandleTokenVendorBuy validates against this
        // instead of re-running the scan, which halves the item_template
        // filesorts a single purchase costs.
        std::vector<uint32> offeredItemIds;
        offeredItemIds.reserve(choices.size());
        for (auto const& choice : choices)
            offeredItemIds.push_back(choice.itemId);

        {
            std::lock_guard<std::mutex> lock(s_vendorUiSessionsLock);
            if (auto sessionItr = s_vendorUiSessions.find(player->GetGUID().GetCounter());
                sessionItr != s_vendorUiSessions.end())
            {
                VendorUiSession& session = sessionItr->second;
                session.offeredItemLevel = itemLevel;
                session.offeredSlot = slot;
                session.offeredItemIds = std::move(offeredItemIds);
            }
        }

        DCAddon::JsonMessage resp(DCAddon::Module::MYTHIC_PLUS, DCAddon::Opcode::MPlus::SMSG_TOKEN_VENDOR_CHOICES);
        resp.Set("itemLevel", itemLevel);
        resp.Set("slot", slot);
        resp.Set("cost", cost);
        resp.Set("tokens", tokenCount);
        resp.Set("currencyItemId", GetVendorCurrencyItemId(vendorEntry));
        resp.Set("currencyName", GetVendorCurrencyName(vendorEntry));

        DCAddon::JsonValue arr;
        arr.SetArray();
        for (auto const& choice : choices)
        {
            if (ItemTemplate const* proto = sObjectMgr->GetItemTemplate(choice.itemId))
            {
                DCAddon::JsonValue obj;
                obj.SetObject();
                obj.Set("itemId", DCAddon::JsonValue(choice.itemId));
                obj.Set("name", DCAddon::JsonValue(std::string(proto->Name1)));
                obj.Set("itemLevel", DCAddon::JsonValue(choice.itemLevel));
                obj.Set("quality", DCAddon::JsonValue(uint32(proto->Quality)));
                arr.Push(obj);
            }
        }
        resp.Set("items", arr);
        resp.Send(player);
    }

    static void HandleTokenVendorBuy(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player)
            return;

        uint32 itemId = 0;
        uint32 itemLevel = 0;
        uint32 slot = 0;
        if (DCAddon::IsJsonMessage(msg))
        {
            DCAddon::JsonValue req = DCAddon::GetJsonData(msg);
            if (req.IsObject())
            {
                if (req.HasKey("itemId") && req["itemId"].IsNumber())
                    itemId = req["itemId"].AsUInt32();
                if (req.HasKey("itemLevel") && req["itemLevel"].IsNumber())
                    itemLevel = req["itemLevel"].AsUInt32();
                if (req.HasKey("slot") && req["slot"].IsNumber())
                    slot = req["slot"].AsUInt32();
            }
        }

        if (!itemId || !itemLevel || !slot)
        {
            SendVendorResult(player, false, "Invalid purchase request.");
            return;
        }

        // 🔴 Resolve the vendor HERE, from the creature we validate, and carry it
        // down. This is the PURCHASE path: re-deriving the entry lower down from the
        // session would answer 0 on a lookup miss, and GetVendorCurrencyItemId(0) /
        // GetItemCost(0, ...) both fall back to the level-80 Upgrade Token -- charging
        // 15 tokens for a 120-sap item: wrong currency AND wrong price, in the buyer's
        // favour. Never re-derive the vendor after validating it.
        Creature* buyVendor = nullptr;
        if (!IsVendorSessionValid(player, &buyVendor) || !buyVendor)
        {
            SendVendorResult(player, false, "Please talk to the vendor again.");
            return;
        }

        uint32 const vendorEntry = buyVendor->GetEntry();

        // Security: only allow purchases from the choice list we actually
        // offered this player, for the same slot and tier they asked about.
        // Validated against the cached list rather than a second scan.
        bool allowed = false;
        {
            std::lock_guard<std::mutex> lock(s_vendorUiSessionsLock);
            if (auto sessionItr = s_vendorUiSessions.find(player->GetGUID().GetCounter());
                sessionItr != s_vendorUiSessions.end())
            {
                VendorUiSession const& session = sessionItr->second;
                if (session.offeredItemLevel == itemLevel && session.offeredSlot == slot)
                {
                    allowed = std::find(session.offeredItemIds.begin(),
                                        session.offeredItemIds.end(),
                                        itemId) != session.offeredItemIds.end();
                }
            }
        }

        if (!allowed)
        {
            SendVendorResult(player, false, "That item is not available for this selection.");
            return;
        }

        ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(itemId);
        if (!itemTemplate)
        {
            SendVendorResult(player, false, "Item template not found.");
            return;
        }

        uint32 const currencyId = GetVendorCurrencyItemId(vendorEntry);
        uint32 cost = GetItemCost(vendorEntry, itemTemplate->ItemLevel);
        // Not counting a stack in an open trade window, which DestroyItemCount skips
        uint32 tokenCount = DarkChaos::ItemUpgrade::GetSpendableItemCount(player, currencyId, true);
        if (tokenCount < cost)
        {
            SendVendorResult(player, false, Acore::StringFormat("You need {} {} but only have {}.",
                cost, GetVendorCurrencyName(vendorEntry), tokenCount));
            return;
        }

        // A unique item the player already owns could only be mailed, and never taken out of the mail.
        if (player->CanTakeMoreSimilarItems(itemId, 1) != EQUIP_ERR_OK)
        {
            SendVendorResult(player, false, "You cannot carry any more of that item.");
            return;
        }

        player->DestroyItemCount(currencyId, cost, true);

        ItemPosCountVec dest;
        uint8 canStore = player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, itemId, 1);
        if (canStore == EQUIP_ERR_OK)
        {
            if (Item* item = player->StoreNewItem(dest, itemId, true))
            {
                player->SendNewItem(item, 1, true, false);
                SendVendorResult(player, true, Acore::StringFormat("Purchased [{}] for {} {}!",
                    itemTemplate->Name1, cost, GetVendorCurrencyName(vendorEntry)));
                return;
            }
        }

        // Inventory full or failed to store: mail
        player->SendItemRetrievalMail(itemId, 1);
        SendVendorResult(player, true, Acore::StringFormat("Inventory full. [{}] mailed!", itemTemplate->Name1));
    }

    static void HandleTokenVendorExchange(Player* player, DCAddon::ParsedMessage const& msg)
    {
        if (!player)
            return;

        if (!IsVendorSessionValid(player))
        {
            SendVendorResult(player, false, "Please talk to the vendor again.");
            return;
        }

        std::string direction;
        uint32 amount = 0;
        if (DCAddon::IsJsonMessage(msg))
        {
            DCAddon::JsonValue req = DCAddon::GetJsonData(msg);
            if (req.IsObject())
            {
                if (req.HasKey("direction") && req["direction"].IsString())
                    direction = req["direction"].AsString();
                if (req.HasKey("amount") && req["amount"].IsNumber())
                    amount = req["amount"].AsUInt32();
            }
        }

        // `amount` is a number of TRADES, not a currency amount -- the UI offers
        // a single trade or five.
        if (!(amount == 1 || amount == 5))
        {
            SendVendorResult(player, false, "Invalid exchange amount.");
            return;
        }

        using namespace DarkChaos::ItemUpgrade;

        CurrencyType from;
        CurrencyType to;
        if (direction == "token_to_essence")
        {
            from = CURRENCY_UPGRADE_TOKEN;
            to = CURRENCY_ARTIFACT_ESSENCE;
        }
        else if (direction == "essence_to_token")
        {
            from = CURRENCY_ARTIFACT_ESSENCE;
            to = CURRENCY_UPGRADE_TOKEN;
        }
        else
        {
            SendVendorResult(player, false, "Invalid exchange direction.");
            return;
        }

        CurrencyExchangeRate rate;
        if (!FindVendorExchangeRate(from, to, rate))
        {
            SendVendorResult(player, false, "That exchange is not available.");
            return;
        }

        auto* transMgr = GetTransmutationManager();
        if (!transMgr)
        {
            SendVendorResult(player, false, "Exchange manager not available.");
            return;
        }

        // One authority for the maths: ExchangeCurrency validates the balance and
        // the bag space, and moves both sides. Nothing is computed twice here.
        uint32 spend = rate.from_units * amount;
        if (!transMgr->ExchangeCurrency(player->GetGUID().GetCounter(), from, to, spend))
        {
            SendVendorResult(player, false, "Exchange failed - not enough currency or bag space.");
            return;
        }

        DCAddon::Upgrade::SendCurrencyUpdate(player);
        SendVendorResult(player, true, Acore::StringFormat("Exchanged {} for {}.",
            spend, rate.to_units * amount));
    }

    static void SendVendorOpen(Player* player, uint32 vendorEntry)
    {
        auto* upgradeMgr = DarkChaos::ItemUpgrade::GetUpgradeManager();
        if (!upgradeMgr)
            return;

        uint32 currentEssence = upgradeMgr->GetCurrency(player->GetGUID().GetCounter(), DarkChaos::ItemUpgrade::CURRENCY_ARTIFACT_ESSENCE);
        uint32 tokenCount = player->GetItemCount(GetVendorCurrencyItemId(vendorEntry), true);
        std::string armorType = GetArmorTypeForClass(player->getClass());

        DCAddon::JsonMessage open(DCAddon::Module::MYTHIC_PLUS, DCAddon::Opcode::MPlus::SMSG_TOKEN_VENDOR_OPEN);
        // `tokens` carries THIS VENDOR's currency balance, whichever it is -- the
        // field name is historical. currencyItemId/currencyName say which, so the
        // UI can draw the right icon and label instead of assuming the Mythic+
        // token; without them a sap balance renders under a coin icon.
        open.Set("tokens", tokenCount);
        open.Set("essence", currentEssence);
        open.Set("armorType", armorType);
        open.Set("currencyItemId", GetVendorCurrencyItemId(vendorEntry));
        open.Set("currencyName", GetVendorCurrencyName(vendorEntry));

        // Tier definitions (for UI rendering)
        DCAddon::JsonValue tiers;
        tiers.SetArray();
        auto addTier = [&](uint32 ilvl)
        {
            DCAddon::JsonValue t;
            t.SetObject();
            t.Set("itemLevel", DCAddon::JsonValue(ilvl));
            t.Set("cost", DCAddon::JsonValue(GetItemCost(vendorEntry, ilvl)));
            tiers.Push(t);
        };
        for (uint32 ilvl : GetVendorTiers(vendorEntry))
            addTier(ilvl);
        open.Set("tiers", tiers);

        open.Send(player);
    }
}

class npc_mythic_token_vendor : public CreatureScript
{
public:
    npc_mythic_token_vendor() : CreatureScript("npc_mythic_token_vendor") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (!player || !creature)
            return false;

        bool protocolEnabled = sConfigMgr->GetOption<bool>("DC.AddonProtocol.MythicPlus.Enable", true);
        static bool didLogMissingAutoOpenConfigOnce = false;
        bool autoOpenUi = sConfigMgr->GetOption<int32>(
            "DC.MythicPlus.AddonUI.AutoOpen",
            1,
            !didLogMissingAutoOpenConfigOnce) != 0;
        didLogMissingAutoOpenConfigOnce = true;
        if (protocolEnabled && autoOpenUi)
        {
            StartVendorSession(player, creature);
            SendVendorOpen(player, creature->GetEntry());
            CloseGossipMenuFor(player);
            return true;
        }

        ClearGossipMenuFor(player);

        // Count player's tokens
        uint32 const vendorEntry = creature->GetEntry();
        uint32 tokenCount = player->GetItemCount(GetVendorCurrencyItemId(vendorEntry));
        std::string armorType = GetArmorTypeForClass(player->getClass());

        bool const isEndgame = creature->GetEntry() == VENDOR_ENTRY_ENDGAME;
        AddGossipItemFor(player, GOSSIP_ICON_CHAT,
            isEndgame ? "|cffff8000=== Frontier Endgame Quartermaster ===|r"
                      : "|cffff8000=== Mythic+ Token Vendor ===|r",
            GOSSIP_SENDER_MAIN, 0);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT,
            std::string("|cffffffffYour ") + GetVendorCurrencyName(vendorEntry) + ":|r " + std::to_string(tokenCount),
            GOSSIP_SENDER_MAIN, 0);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "|cffffffffArmor Type:|r " + armorType, GOSSIP_SENDER_MAIN, 0);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, 0);

        // Addon UI entry (recommended)
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "|cff32c4ff[UI]|r Open Token Vendor UI", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_OPEN_VENDOR_UI);
        AddGossipItemFor(player, GOSSIP_ICON_TABARD, "|cff32c4ff[UI]|r Transmutation / Currency Exchange", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_OPEN_TRANSMUTATION);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, 0);

        // Item level tiers -- driven by the vendor, so the same script serves
        // both the level-80 Mythic+ quartermaster and the level-130 endgame one.
        std::vector<uint32> const tierList = GetVendorTiers(vendorEntry);
        for (size_t i = 0; i < tierList.size(); ++i)
        {
            uint32 const ilvl = tierList[i];
            // Top two rungs of any ladder get the orange "best" colour.
            char const* colour = (i + 2 >= tierList.size()) ? "|cffff8000" : "|cff00ff00";
            AddGossipItemFor(player, GOSSIP_ICON_VENDOR,
                std::string(colour) + "Item Level " + std::to_string(ilvl) + " Gear|r ("
                    + std::to_string(GetItemCost(vendorEntry, ilvl)) + " " + GetVendorCurrencyName(vendorEntry) + ")",
                GOSSIP_SENDER_MAIN, ilvl);
        }

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, 0);
        // 🔴 Offered on BOTH vendors. Token <-> Essence trades the PLAYER's own
        // currencies and has nothing to do with which currency this vendor
        // charges -- an earlier revision hid it on the sap vendor, which only
        // forced a walk back to a level-80 NPC to do a global trade.
        AddGossipItemFor(player, GOSSIP_ICON_MONEY_BAG, "|cffffd700Currency Exchange (Tokens <-> Essence)|r", GOSSIP_SENDER_MAIN, 2000);
        AddGossipItemFor(player, GOSSIP_ICON_TALK, "|cffaaaaaa[Info] How do tokens work?|r", GOSSIP_SENDER_MAIN, 1000);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Close", GOSSIP_SENDER_MAIN, 0);

        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        (void)sender;  // Currently unused

        if (!player || !creature)
            return false;

        ClearGossipMenuFor(player);

        // Transmutation / Exchange -- the same addon window the standalone
        // Transmutation Master opens. Needs no vendor session of its own: it
        // trades the player's own currencies, not this vendor's stock.
        if (action == GOSSIP_ACTION_OPEN_TRANSMUTATION)
        {
            DCAddon::Upgrade::SendOpenTransmutationUI(player);
            CloseGossipMenuFor(player);
            return true;
        }

        // Open Addon UI
        if (action == GOSSIP_ACTION_OPEN_VENDOR_UI)
        {
            StartVendorSession(player, creature);
            SendVendorOpen(player, creature->GetEntry());
            CloseGossipMenuFor(player);
            return true;
        }

        // Show info
        if (action == 1000)
        {
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "|cff00ff00=== Token System ===|r", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Tokens are earned from the Great Vault", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "for completing Mythic+ dungeons each week.", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Exchange tokens for gear appropriate to", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "your class, spec, and chosen item level.", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "|cffffffffToken Cost:|r", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "  ilvl 200: 11 tokens", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "  ilvl 213: 12 tokens", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "  ilvl 226: 13 tokens", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "  ilvl 245: 14 tokens", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "  ilvl 252: 15 tokens", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1, "<< Back", GOSSIP_SENDER_MAIN, 9999);
            SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
            return true;
        }

        // Currency Exchange Menu
        //
        // Rates and execution both come from TransmutationManager. The gossip
        // offers one trade or five of each conversion the rate table lists, so
        // adding or retiring a pair in the table changes this menu with no code
        // change here -- and nothing on this NPC can charge a rate the exchange
        // window does not also quote.
        if (action == 2000)
        {
            using namespace DarkChaos::ItemUpgrade;

            auto* transMgr = GetTransmutationManager();
            if (!transMgr)
                return true;

            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "|cffff8000=== Currency Exchange ===|r", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_MONEY_BAG,
                "Upgrade Tokens: |cffffffff" + std::to_string(GetPlayerTokens(player)) + "|r",
                GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_MONEY_BAG,
                "Artifact Essence: |cffffffff" + std::to_string(GetPlayerEssence(player)) + "|r",
                GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_MONEY_BAG,
                "Emberwood Sap: |cffffffff" + std::to_string(GetPlayerFrontierSap(player)) + "|r",
                GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, 0);

            bool anyOffered = false;
            for (auto const& rate : transMgr->GetExchangeRateTable())
            {
                if (rate.from_units == 0)
                    continue;

                uint32 balance = GetVendorCurrencyBalance(player, rate.from);

                for (uint32 i = 0; i < GOSSIP_EXCHANGE_MULTIPLIER_COUNT; ++i)
                {
                    uint32 multiplier = GOSSIP_EXCHANGE_MULTIPLIERS[i];
                    uint32 spend = rate.from_units * multiplier;

                    // Only offer what the player can actually pay for; an
                    // unaffordable row is just a failed click.
                    if (balance < spend)
                        continue;

                    AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1,
                        "Exchange " + std::to_string(spend) + " " + GetCurrencyDisplayName(rate.from)
                        + " for " + std::to_string(rate.to_units * multiplier) + " " + GetCurrencyDisplayName(rate.to),
                        GOSSIP_SENDER_MAIN, EncodeExchangeAction(rate.from, rate.to, i));
                    anyOffered = true;
                }
            }

            if (!anyOffered)
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "|cff888888Nothing to exchange right now.|r", GOSSIP_SENDER_MAIN, 0);

            AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1, "<< Back", GOSSIP_SENDER_MAIN, 9999);

            SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
            return true;
        }

        // Perform Exchange
        if (action >= GOSSIP_ACTION_EXCHANGE_BASE
            && action < GOSSIP_ACTION_EXCHANGE_BASE + GOSSIP_ACTION_EXCHANGE_SPAN)
        {
            using namespace DarkChaos::ItemUpgrade;

            // The currency pair travels in the action id rather than an index
            // into the rate table, so a config reload that reorders or retires
            // rows between drawing the menu and clicking it can never silently
            // execute a different trade than the one on the button.
            CurrencyType from;
            CurrencyType to;
            uint32 multiplierIndex;
            if (!DecodeExchangeAction(action, from, to, multiplierIndex))
                return OnGossipSelect(player, creature, sender, 2000);

            CurrencyExchangeRate rate;
            auto* transMgr = GetTransmutationManager();
            if (!transMgr || !FindVendorExchangeRate(from, to, rate))
            {
                ChatHandler(player->GetSession()).SendSysMessage("That exchange is no longer available.");
                return OnGossipSelect(player, creature, sender, 2000);
            }

            uint32 multiplier = GOSSIP_EXCHANGE_MULTIPLIERS[multiplierIndex];
            uint32 spend = rate.from_units * multiplier;

            if (transMgr->ExchangeCurrency(player->GetGUID().GetCounter(), from, to, spend))
            {
                ChatHandler(player->GetSession()).PSendSysMessage("Exchanged {} {} for {} {}.",
                    spend, GetCurrencyDisplayName(from),
                    rate.to_units * multiplier, GetCurrencyDisplayName(to));
                DCAddon::Upgrade::SendCurrencyUpdate(player);
            }
            else
                ChatHandler(player->GetSession()).SendSysMessage("Exchange failed - not enough currency or bag space.");

            // Return to exchange menu
            return OnGossipSelect(player, creature, sender, 2000);
        }

        // Back to main menu
        if (action == 9999)
        {
            return OnGossipHello(player, creature);
        }

        // Select item level tier
        // 🔴 Upper bound is 600, not 300: the endgame vendor's rungs are 412/450/
        // 510, and the original 300 cap silently dropped them through to the
        // purchase branch. 600 stays clear of the reserved actions above
        // (1000 info, 2000 exchange, 9000 open-UI, 9999 back).
        if (action >= 200 && action <= 600)
        {
            uint32 selectedIlvl = action;
            ShowGearSlotMenu(player, creature, selectedIlvl);
            return true;
        }

        // Show item choices for slot (action format: ilvl * 1000 + slot)
        // Upper bound widened for the same reason -- ilvl 510 slot actions run to
        // 510014. Still far below the 5000000 purchase band.
        if (action >= 200000 && action < 600000)
        {
            uint32 itemLevel = action / 1000;
            uint8 slot = action % 1000;

            ShowItemChoices(player, creature, itemLevel, slot);
            return true;
        }

        // Purchase gear (action format: 5000000 + itemId)
        if (action >= 5000000)
        {
            uint32 itemId = action - 5000000;
            PurchaseGear(player, creature, itemId);
            return true;
        }

        CloseGossipMenuFor(player);
        return true;
    }

private:
    void ShowGearSlotMenu(Player* player, Creature* creature, uint32 itemLevel)
    {
        ClearGossipMenuFor(player);

        uint32 const vendorEntry = creature->GetEntry();
        uint32 tokenCount = player->GetItemCount(GetVendorCurrencyItemId(vendorEntry));
        uint32 cost = GetItemCost(vendorEntry, itemLevel);
        std::string armorType = GetArmorTypeForClass(player->getClass());

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "|cffff8000Item Level " + std::to_string(itemLevel) + " Gear|r", GOSSIP_SENDER_MAIN, 0);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "|cffffffffCost:|r " + std::to_string(cost) + " "
            + GetVendorCurrencyName(vendorEntry) + " | |cffffffffYou have:|r " + std::to_string(tokenCount), GOSSIP_SENDER_MAIN, 0);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, 0);

        // Gear slots
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Head (" + armorType + ")", GOSSIP_SENDER_MAIN, itemLevel * 1000 + TOKEN_SLOT_HEAD);
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Neck", GOSSIP_SENDER_MAIN, itemLevel * 1000 + TOKEN_SLOT_NECK);
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Shoulders (" + armorType + ")", GOSSIP_SENDER_MAIN, itemLevel * 1000 + TOKEN_SLOT_SHOULDERS);
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Back", GOSSIP_SENDER_MAIN, itemLevel * 1000 + TOKEN_SLOT_BACK);
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Chest (" + armorType + ")", GOSSIP_SENDER_MAIN, itemLevel * 1000 + TOKEN_SLOT_CHEST);
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Wrist (" + armorType + ")", GOSSIP_SENDER_MAIN, itemLevel * 1000 + TOKEN_SLOT_WRIST);
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Hands (" + armorType + ")", GOSSIP_SENDER_MAIN, itemLevel * 1000 + TOKEN_SLOT_HANDS);
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Waist (" + armorType + ")", GOSSIP_SENDER_MAIN, itemLevel * 1000 + TOKEN_SLOT_WAIST);
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Legs (" + armorType + ")", GOSSIP_SENDER_MAIN, itemLevel * 1000 + TOKEN_SLOT_LEGS);
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Feet (" + armorType + ")", GOSSIP_SENDER_MAIN, itemLevel * 1000 + TOKEN_SLOT_FEET);
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Finger (Ring)", GOSSIP_SENDER_MAIN, itemLevel * 1000 + TOKEN_SLOT_FINGER);
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Trinket", GOSSIP_SENDER_MAIN, itemLevel * 1000 + TOKEN_SLOT_TRINKET);
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Weapon", GOSSIP_SENDER_MAIN, itemLevel * 1000 + TOKEN_SLOT_WEAPON);
        AddGossipItemFor(player, GOSSIP_ICON_VENDOR, "Off-hand / Shield", GOSSIP_SENDER_MAIN, itemLevel * 1000 + TOKEN_SLOT_OFFHAND);

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, 0);
        AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1, "<< Back", GOSSIP_SENDER_MAIN, 9999);

        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
    }

    void ShowItemChoices(Player* player, Creature* creature, uint32 itemLevel, uint8 slot)
    {
        ClearGossipMenuFor(player);

        uint32 const vendorEntry = creature->GetEntry();
        uint32 tokenCount = player->GetItemCount(GetVendorCurrencyItemId(vendorEntry));
        uint32 cost = GetItemCost(vendorEntry, itemLevel);

        // Query item_template for suitable items
        std::vector<ItemChoice> choices = ::GetItemsForSlotAndClass(player, slot, itemLevel);

        if (choices.empty())
        {
            // 🔴 The commonest cause by far is the player's LEVEL, not a missing
            // pool: GetItemsForSlotAndClass drops everything CanUseItem() rejects
            // and that rejects on RequiredLevel (PlayerStorage.cpp:2395). A
            // level-80 character at the ilvl-412 rung sees an empty list and a
            // bare "No items found!" reads as a broken vendor. Say which it is.
            uint32 const tierReqLevel = GetTierRequiredLevel(itemLevel);
            if (player->GetLevel() < tierReqLevel)
            {
                AddGossipItemFor(player, GOSSIP_ICON_CHAT,
                    "|cffff0000You must be level " + std::to_string(tierReqLevel)
                        + " to use item level " + std::to_string(itemLevel) + " gear.|r",
                    GOSSIP_SENDER_MAIN, 0);
                AddGossipItemFor(player, GOSSIP_ICON_CHAT,
                    "|cffaaaaaaYou are level " + std::to_string(player->GetLevel()) + ".|r",
                    GOSSIP_SENDER_MAIN, 0);
            }
            else
            {
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "|cffff0000No items found for your class and slot.|r", GOSSIP_SENDER_MAIN, 0);
            }
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "No suitable items found for your class,", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "slot, and item level combination.", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, 0);
            AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1, "<< Back", GOSSIP_SENDER_MAIN, itemLevel);
            SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
            return;
        }

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "|cffff8000Choose Your Item|r", GOSSIP_SENDER_MAIN, 0);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "|cffffffffCost:|r " + std::to_string(cost) + " "
            + GetVendorCurrencyName(vendorEntry) + " | |cffffffffYou have:|r " + std::to_string(tokenCount), GOSSIP_SENDER_MAIN, 0);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, 0);

        // Show up to 3 item choices with preview
        for (size_t i = 0; i < choices.size() && i < 3; ++i)
        {
            ItemChoice const& choice = choices[i];
            ItemTemplate const* proto = sObjectMgr->GetItemTemplate(choice.itemId);
            if (!proto)
                continue;

            std::string itemLink = GetItemLink(choice.itemId, proto);
            std::string displayText = itemLink + " (ilvl " + std::to_string(choice.itemLevel) + ")";

            AddGossipItemFor(player, GOSSIP_ICON_VENDOR, displayText, GOSSIP_SENDER_MAIN, 5000000 + choice.itemId);
        }

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, " ", GOSSIP_SENDER_MAIN, 0);
        AddGossipItemFor(player, GOSSIP_ICON_INTERACT_1, "<< Back", GOSSIP_SENDER_MAIN, itemLevel);

        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
    }

    void PurchaseGear(Player* player, Creature* creature, uint32 itemId)
    {
        (void)creature;

        // Verify item template exists
        ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(itemId);
        if (!itemTemplate)
        {
            ChatHandler(player->GetSession()).SendSysMessage("|cffff0000Error:|r Item template not found.");
            CloseGossipMenuFor(player);
            return;
        }

        uint32 const vendorEntry = creature->GetEntry();
        uint32 const currencyId = GetVendorCurrencyItemId(vendorEntry);
        uint32 cost = GetItemCost(vendorEntry, itemTemplate->ItemLevel);
        // Not counting a stack in an open trade window, which DestroyItemCount skips
        uint32 tokenCount = DarkChaos::ItemUpgrade::GetSpendableItemCount(player, currencyId);

        // Check affordability in THIS vendor's currency
        if (tokenCount < cost)
        {
            ChatHandler(player->GetSession()).SendSysMessage(Acore::StringFormat(
                "|cffff0000Error:|r You need {} {} but only have {}.",
                cost, GetVendorCurrencyName(vendorEntry), tokenCount));
            CloseGossipMenuFor(player);
            return;
        }

        // A unique item the player already owns could only be mailed, and never taken out of the mail.
        if (player->CanTakeMoreSimilarItems(itemId, 1) != EQUIP_ERR_OK)
        {
            ChatHandler(player->GetSession()).SendSysMessage(
                "|cffff0000Error:|r You cannot carry any more of that item.");
            CloseGossipMenuFor(player);
            return;
        }

        player->DestroyItemCount(currencyId, cost, true);

        // Give item
        ItemPosCountVec dest;
        uint8 msg = player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, itemId, 1);

        if (msg == EQUIP_ERR_OK)
        {
            if (Item* item = player->StoreNewItem(dest, itemId, true))
            {
                player->SendNewItem(item, 1, true, false);
                ChatHandler(player->GetSession()).SendSysMessage(Acore::StringFormat(
                    "|cff00ff00Success:|r Purchased [{}] for {} {}!",
                    itemTemplate->Name1, cost, GetVendorCurrencyName(vendorEntry)));
            }
        }
        else
        {
            player->SendItemRetrievalMail(itemId, 1);
            std::string mailMsg = "|cff00ff00Success:|r Inventory full. [" + std::string(itemTemplate->Name1) + "] mailed!";
            ChatHandler(player->GetSession()).SendSysMessage(mailMsg.c_str());
        }

        CloseGossipMenuFor(player);
    }

    // Note: item selection queries are implemented in file-scope helpers for reuse
};

void AddSC_npc_mythic_token_vendor()
{
    new npc_mythic_token_vendor();

    // DCAddonProtocol handlers for UI
    bool enabled = sConfigMgr->GetOption<bool>("DC.AddonProtocol.MythicPlus.Enable", true);
    if (enabled)
    {
        DCAddon::MessageRouter::Instance().RegisterHandler(DCAddon::Module::MYTHIC_PLUS, DCAddon::Opcode::MPlus::CMSG_TOKEN_VENDOR_CHOICES, HandleTokenVendorChoices);
        DCAddon::MessageRouter::Instance().RegisterHandler(DCAddon::Module::MYTHIC_PLUS, DCAddon::Opcode::MPlus::CMSG_TOKEN_VENDOR_BUY, HandleTokenVendorBuy);
        DCAddon::MessageRouter::Instance().RegisterHandler(DCAddon::Module::MYTHIC_PLUS, DCAddon::Opcode::MPlus::CMSG_TOKEN_VENDOR_EXCHANGE, HandleTokenVendorExchange);
    }
}
