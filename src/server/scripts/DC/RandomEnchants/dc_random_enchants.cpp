/*
 * DarkChaos Random Enchants System
 *
 * Integration port of azerothcore/mod-random-enchants with DC naming,
 * stronger validation, safer enchant slot usage, and runtime data caching.
 */

#include "dc_random_enchants.h"
#include "ScriptMgr.h"
#include "Player.h"
#include "Item.h"
#include "Chat.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "DBCStores.h"
#include "Log.h"
#include "Random.h"
#include "SpellMgr.h"
#include "StringFormat.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace
{

template <typename T>
T GetCompatOption(char const* dcKey, char const* legacyKey, T const& defaultValue)
{
    T const legacyValue = sConfigMgr->GetOption<T>(legacyKey, defaultValue, false);
    return sConfigMgr->GetOption<T>(dcKey, legacyValue, false);
}

struct RandomEnchantsConfig
{
    bool enabled = true;

    bool onLoot = true;
    bool onCreate = true;
    bool onQuestReward = true;
    bool onGroupRoll = true;

    float enchantChance1 = 70.0f;
    float enchantChance2 = 65.0f;
    float enchantChance3 = 60.0f;
    uint8 maxEnchantsPerItem = 3;

    bool allowWeapons = true;
    bool allowArmor = true;
    uint8 minQuality = ITEM_QUALITY_UNCOMMON;
    uint8 maxQuality = ITEM_QUALITY_LEGENDARY;

    bool skipIfRandomPropertyPresent = true;
    bool notifyOnApply = true;
    bool debug = false;

    void Load()
    {
        enabled = GetCompatOption<bool>(
            "DC.RandomEnchants.Enable",
            "RandomEnchants.Enable",
            true);

        onLoot = GetCompatOption<bool>(
            "DC.RandomEnchants.OnLoot",
            "RandomEnchants.OnLoot",
            true);
        onCreate = GetCompatOption<bool>(
            "DC.RandomEnchants.OnCreate",
            "RandomEnchants.OnCreate",
            true);
        onQuestReward = GetCompatOption<bool>(
            "DC.RandomEnchants.OnQuestReward",
            "RandomEnchants.OnQuestReward",
            true);
        onGroupRoll = GetCompatOption<bool>(
            "DC.RandomEnchants.OnGroupRoll",
            "RandomEnchants.OnGroupRoll",
            true);

        enchantChance1 = GetCompatOption<float>(
            "DC.RandomEnchants.EnchantChance1",
            "RandomEnchants.EnchantChance1",
            70.0f);
        enchantChance2 = GetCompatOption<float>(
            "DC.RandomEnchants.EnchantChance2",
            "RandomEnchants.EnchantChance2",
            65.0f);
        enchantChance3 = GetCompatOption<float>(
            "DC.RandomEnchants.EnchantChance3",
            "RandomEnchants.EnchantChance3",
            60.0f);
        maxEnchantsPerItem = GetCompatOption<uint8>(
            "DC.RandomEnchants.MaxEnchantsPerItem",
            "RandomEnchants.MaxEnchantsPerItem",
            3);

        allowWeapons = GetCompatOption<bool>(
            "DC.RandomEnchants.AllowWeapons",
            "RandomEnchants.AllowWeapons",
            true);
        allowArmor = GetCompatOption<bool>(
            "DC.RandomEnchants.AllowArmor",
            "RandomEnchants.AllowArmor",
            true);
        minQuality = GetCompatOption<uint8>(
            "DC.RandomEnchants.MinQuality",
            "RandomEnchants.MinQuality",
            ITEM_QUALITY_UNCOMMON);
        maxQuality = GetCompatOption<uint8>(
            "DC.RandomEnchants.MaxQuality",
            "RandomEnchants.MaxQuality",
            ITEM_QUALITY_LEGENDARY);

        skipIfRandomPropertyPresent = GetCompatOption<bool>(
            "DC.RandomEnchants.SkipIfRandomPropertyPresent",
            "RandomEnchants.SkipIfRandomPropertyPresent",
            true);
        notifyOnApply = GetCompatOption<bool>(
            "DC.RandomEnchants.NotifyOnApply",
            "RandomEnchants.NotifyOnApply",
            true);
        debug = GetCompatOption<bool>(
            "DC.RandomEnchants.Debug",
            "RandomEnchants.Debug",
            false);

        enchantChance1 = std::clamp(enchantChance1, 0.0f, 100.0f);
        enchantChance2 = std::clamp(enchantChance2, 0.0f, 100.0f);
        enchantChance3 = std::clamp(enchantChance3, 0.0f, 100.0f);
        maxEnchantsPerItem = std::clamp<uint8>(maxEnchantsPerItem, 1, DarkChaos::RandomEnchants::MAX_LINES);

        minQuality = std::min<uint8>(minQuality, ITEM_QUALITY_LEGENDARY);
        maxQuality = std::min<uint8>(maxQuality, ITEM_QUALITY_LEGENDARY);
        if (minQuality > maxQuality)
            minQuality = maxQuality;

        if (debug)
        {
            LOG_INFO(
                "scripts.dc",
                "DC-RandomEnchants: cfg enabled={}, loot={}, create={}, "
                "quest={}, roll={}, chances=[{:.1f},{:.1f},{:.1f}], "
                "maxEnchants={}, quality=[{},{}], allowWeapon={}, "
                "allowArmor={}, skipExisting={}, notify={}",
                enabled,
                onLoot,
                onCreate,
                onQuestReward,
                onGroupRoll,
                enchantChance1,
                enchantChance2,
                enchantChance3,
                maxEnchantsPerItem,
                minQuality,
                maxQuality,
                allowWeapons,
                allowArmor,
                skipIfRandomPropertyPresent,
                notifyOnApply);
        }
    }
};

struct TierPools
{
    std::vector<uint32> any;
    std::vector<uint32> weapon;
    std::vector<uint32> armor;
    std::unordered_map<uint32, std::vector<uint32>> weaponBySubClass;
    std::unordered_map<uint32, std::vector<uint32>> armorBySubClass;
};

struct EnchantPools
{
    std::array<TierPools, 6> byTier;
    // Highest tier each enchant is listed under, for the reroll window's tier badge.
    std::unordered_map<uint32, uint8> tierByEnchant;
    bool loaded = false;
    uint32 loadedRows = 0;
    uint32 skippedRows = 0;

    void Clear()
    {
        for (TierPools& pools : byTier)
        {
            pools.any.clear();
            pools.weapon.clear();
            pools.armor.clear();
            pools.weaponBySubClass.clear();
            pools.armorBySubClass.clear();
        }

        tierByEnchant.clear();
        loaded = false;
        loadedRows = 0;
        skippedRows = 0;
    }
};

RandomEnchantsConfig sConfig;
EnchantPools sPools;

bool IsSpellEnchantStoreReady()
{
    return sSpellItemEnchantmentStore.GetNumRows() > 0 && sSpellMgr->GetSpellInfoStoreSize() > 0;
}

// Returns the first spell a proc/equip/use enchant effect references that the
// server does not know, or 0. Such an enchant grants nothing and makes the
// core log "unknown spell" on every equip or melee hit (e.g. the pre-3.0
// weapon-skill enchants and "Feedback 1-5").
uint32 GetMissingEnchantSpell(SpellItemEnchantmentEntry const* enchant)
{
    for (uint8 i = 0; i < MAX_SPELL_ITEM_ENCHANTMENT_EFFECTS; ++i)
    {
        switch (enchant->type[i])
        {
            case ITEM_ENCHANTMENT_TYPE_COMBAT_SPELL:
            case ITEM_ENCHANTMENT_TYPE_EQUIP_SPELL:
            case ITEM_ENCHANTMENT_TYPE_USE_SPELL:
                if (enchant->spellid[i] && !sSpellMgr->GetSpellInfo(enchant->spellid[i]))
                    return enchant->spellid[i];
                break;
            default:
                break;
        }
    }

    return 0;
}

void AppendCandidates(std::vector<uint32>& out, std::vector<uint32> const& in)
{
    out.insert(out.end(), in.begin(), in.end());
}

std::string ToUpper(std::string value)
{
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch)
    {
        return static_cast<char>(std::toupper(ch));
    });

    return value;
}

void DebugTrace(
    Player const* player,
    Item const* item,
    char const* source,
    char const* stage,
    std::string const& detail = "")
{
    if (!sConfig.debug)
        return;

    std::string const playerName = player ? player->GetName() : "<null>";
    std::string const suffix = detail.empty() ? "" : " | " + detail;

    if (!item)
    {
        LOG_INFO(
            "scripts.dc",
            "DC-RandomEnchants: [{}:{}] player={} item=<null>{}",
            source,
            stage,
            playerName,
            suffix);
        return;
    }

    ItemTemplate const* proto = item->GetTemplate();
    if (!proto)
    {
        LOG_INFO(
            "scripts.dc",
            "DC-RandomEnchants: [{}:{}] player={} itemTemplate=<null>{}",
            source,
            stage,
            playerName,
            suffix);
        return;
    }

    LOG_INFO(
        "scripts.dc",
        "DC-RandomEnchants: [{}:{}] player={} item={} ({}) q={} class={} "
        "sub={} randomProp={} slots=[{},{},{},{},{}]{}",
        source,
        stage,
        playerName,
        proto->ItemId,
        proto->Name1,
        proto->Quality,
        proto->Class,
        proto->SubClass,
        item->GetItemRandomPropertyId(),
        item->GetEnchantmentId(PROP_ENCHANTMENT_SLOT_0),
        item->GetEnchantmentId(PROP_ENCHANTMENT_SLOT_1),
        item->GetEnchantmentId(PROP_ENCHANTMENT_SLOT_2),
        item->GetEnchantmentId(PROP_ENCHANTMENT_SLOT_3),
        item->GetEnchantmentId(PROP_ENCHANTMENT_SLOT_4),
        suffix);
}

void LoadEnchantPools()
{
    sPools.Clear();

    if (!sConfig.enabled)
    {
        LOG_INFO("scripts.dc", "DC-RandomEnchants: disabled by config");
        return;
    }

    if (!IsSpellEnchantStoreReady())
    {
        LOG_INFO(
            "scripts.dc",
            "DC-RandomEnchants: SpellItemEnchantment store not ready yet; "
            "deferring pool load");
        return;
    }

    QueryResult result = WorldDatabase.Query(
        "SELECT enchantID, tier, class, exclusiveSubClass "
        "FROM dc_item_enchantment_random_tiers");

    if (!result)
    {
        LOG_WARN(
            "scripts.dc",
            "DC-RandomEnchants: Missing or empty table "
            "dc_item_enchantment_random_tiers; feature disabled");
        return;
    }

    do
    {
        Field* fields = result->Fetch();
        uint32 const enchantId = fields[0].Get<uint32>();
        uint8 const tier = fields[1].Get<uint8>();
        std::string const classToken = ToUpper(fields[2].Get<std::string>());
        int32 const subClass = fields[3].IsNull() ? -1 : fields[3].Get<int32>();

        if (tier < 1 || tier > 5)
        {
            ++sPools.skippedRows;
            continue;
        }

        SpellItemEnchantmentEntry const* enchant = sSpellItemEnchantmentStore.LookupEntry(enchantId);
        if (!enchant)
        {
            ++sPools.skippedRows;
            continue;
        }

        if (uint32 const missingSpell = GetMissingEnchantSpell(enchant))
        {
            LOG_WARN(
                "scripts.dc",
                "DC-RandomEnchants: skipping enchant {} (tier {}): it casts spell {}, which does not exist",
                enchantId,
                tier,
                missingSpell);
            ++sPools.skippedRows;
            continue;
        }

        if (classToken != "ANY" && classToken != "WEAPON" && classToken != "ARMOR")
        {
            ++sPools.skippedRows;
            continue;
        }

        TierPools& tierPools = sPools.byTier[tier];
        uint8& knownTier = sPools.tierByEnchant[enchantId];
        knownTier = std::max(knownTier, tier);
        ++sPools.loadedRows;

        if (classToken == "ANY")
            tierPools.any.push_back(enchantId);
        else if (classToken == "WEAPON")
        {
            if (subClass >= 0)
                tierPools.weaponBySubClass[static_cast<uint32>(subClass)].push_back(enchantId);
            else
                tierPools.weapon.push_back(enchantId);
        }
        else
        {
            if (subClass >= 0)
                tierPools.armorBySubClass[static_cast<uint32>(subClass)].push_back(enchantId);
            else
                tierPools.armor.push_back(enchantId);
        }
    }
    while (result->NextRow());

    sPools.loaded = (sPools.loadedRows > 0);

    if (!sPools.loaded)
    {
        LOG_WARN(
            "scripts.dc",
            "DC-RandomEnchants: No valid enchant rows found (skipped={})",
            sPools.skippedRows);
        return;
    }

    LOG_INFO(
        "scripts.dc",
        "DC-RandomEnchants: Loaded {} enchant rows (skipped={})",
        sPools.loadedRows,
        sPools.skippedRows);
}

bool IsEligibleItem(Item const* item)
{
    if (!item)
        return false;

    ItemTemplate const* proto = item->GetTemplate();
    if (!proto)
        return false;

    if (proto->Quality < sConfig.minQuality || proto->Quality > sConfig.maxQuality)
        return false;

    if (proto->Class == ITEM_CLASS_WEAPON)
        return sConfig.allowWeapons;

    if (proto->Class == ITEM_CLASS_ARMOR)
        return sConfig.allowArmor;

    return false;
}

bool HasExistingRandomEnchant(Item const* item)
{
    if (!item)
        return false;

    if (item->GetItemRandomPropertyId() != 0)
        return true;

    for (uint8 slot = PROP_ENCHANTMENT_SLOT_0; slot <= PROP_ENCHANTMENT_SLOT_4; ++slot)
    {
        if (item->GetEnchantmentId(EnchantmentSlot(slot)) != 0)
            return true;
    }

    return false;
}

uint8 RollTierForQuality(uint32 itemQuality)
{
    int32 rarityRoll = -1;
    float const roll = frand(0.0f, 1.0f);

    switch (itemQuality)
    {
        case ITEM_QUALITY_POOR:
            rarityRoll = static_cast<int32>(roll * 25.0f);
            break;
        case ITEM_QUALITY_NORMAL:
            rarityRoll = static_cast<int32>(roll * 50.0f);
            break;
        case ITEM_QUALITY_UNCOMMON:
            rarityRoll = 45 + static_cast<int32>(roll * 20.0f);
            break;
        case ITEM_QUALITY_RARE:
            rarityRoll = 65 + static_cast<int32>(roll * 15.0f);
            break;
        case ITEM_QUALITY_EPIC:
            rarityRoll = 80 + static_cast<int32>(roll * 14.0f);
            break;
        case ITEM_QUALITY_LEGENDARY:
            rarityRoll = 93 + static_cast<int32>(roll * 7.0f);
            break;
        default:
            return 0;
    }

    if (rarityRoll <= 44)
        return 1;
    if (rarityRoll <= 64)
        return 2;
    if (rarityRoll <= 79)
        return 3;
    if (rarityRoll <= 92)
        return 4;

    return 5;
}

uint32 PickRandomEnchantId(
    ItemTemplate const* proto,
    uint8 tier,
    std::unordered_set<uint32> const& blockedEnchantIds)
{
    if (!proto || tier < 1 || tier > 5 || !sPools.loaded)
        return 0;

    TierPools const& tierPools = sPools.byTier[tier];

    std::vector<uint32> candidates;
    candidates.reserve(
        tierPools.any.size() +
        tierPools.weapon.size() +
        tierPools.armor.size());

    AppendCandidates(candidates, tierPools.any);

    if (proto->Class == ITEM_CLASS_WEAPON)
    {
        AppendCandidates(candidates, tierPools.weapon);
        auto it = tierPools.weaponBySubClass.find(proto->SubClass);
        if (it != tierPools.weaponBySubClass.end())
            AppendCandidates(candidates, it->second);
    }
    else if (proto->Class == ITEM_CLASS_ARMOR)
    {
        AppendCandidates(candidates, tierPools.armor);
        auto it = tierPools.armorBySubClass.find(proto->SubClass);
        if (it != tierPools.armorBySubClass.end())
            AppendCandidates(candidates, it->second);
    }

    if (candidates.empty())
        return 0;

    for (uint8 i = 0; i < 12; ++i)
    {
        uint32 const enchantId = candidates[urand(0, static_cast<uint32>(candidates.size() - 1))];
        if (blockedEnchantIds.find(enchantId) == blockedEnchantIds.end())
            return enchantId;
    }

    for (uint32 enchantId : candidates)
    {
        if (blockedEnchantIds.find(enchantId) == blockedEnchantIds.end())
            return enchantId;
    }

    return 0;
}

EnchantmentSlot LineSlot(uint8 line)
{
    return EnchantmentSlot(PROP_ENCHANTMENT_SLOT_0 + line);
}

// Swaps one line's enchant. On an equipped item the old enchant's effects come off first and
// the new one's go on after it, which is also what keeps the upgrade scaling of the property
// slots symmetric (ItemUpgradeStatApplication records per slot what it applied).
void WriteLine(Player* player, Item* item, uint8 line, uint32 enchantId)
{
    EnchantmentSlot const slot = LineSlot(line);
    player->ApplyEnchantment(item, slot, false);
    item->SetEnchantment(slot, enchantId, 0, 0, player->GetGUID());
    player->ApplyEnchantment(item, slot, true);
}

void ApplyRandomEnchants(Player* player, Item* item, char const* source)
{
    if (!sConfig.enabled)
    {
        DebugTrace(player, item, source, "skip_disabled");
        return;
    }

    if (!player)
    {
        DebugTrace(player, item, source, "skip_no_player");
        return;
    }

    if (!item)
    {
        DebugTrace(player, item, source, "skip_no_item");
        return;
    }

    DebugTrace(player, item, source, "evaluate");

    if (!sPools.loaded)
    {
        DebugTrace(player, item, source, "skip_pool_unloaded");
        return;
    }

    if (!IsEligibleItem(item))
    {
        if (sConfig.debug)
        {
            LOG_INFO(
                "scripts.dc",
                "DC-RandomEnchants: [{}:skip_ineligible] qualityRange=[{},{}] "
                "allowWeapons={} allowArmor={}",
                source,
                sConfig.minQuality,
                sConfig.maxQuality,
                sConfig.allowWeapons,
                sConfig.allowArmor);
        }

        DebugTrace(player, item, source, "skip_ineligible");
        return;
    }

    if (sConfig.skipIfRandomPropertyPresent && HasExistingRandomEnchant(item))
    {
        DebugTrace(player, item, source, "skip_existing_random_property");
        return;
    }

    ItemTemplate const* proto = item->GetTemplate();
    if (!proto)
    {
        DebugTrace(player, item, source, "skip_no_template");
        return;
    }

    std::array<float, 3> const chances =
    {
        sConfig.enchantChance1,
        sConfig.enchantChance2,
        sConfig.enchantChance3
    };

    uint8 appliedCount = 0;
    std::unordered_set<uint32> usedEnchantIds;

    for (uint8 i = 0; i < sConfig.maxEnchantsPerItem; ++i)
    {
        if (!roll_chance_f(chances[i]))
        {
            if (sConfig.debug)
            {
                LOG_INFO(
                    "scripts.dc",
                    "DC-RandomEnchants: [{}:roll_failed] rollIndex={} chance={:.1f}",
                    source,
                    i + 1,
                    chances[i]);
            }

            DebugTrace(player, item, source, "roll_failed");
            break;
        }

        uint8 const tier = RollTierForQuality(proto->Quality);
        if (!tier)
        {
            DebugTrace(player, item, source, "skip_invalid_tier");
            break;
        }

        if (sConfig.debug)
        {
            LOG_INFO(
                "scripts.dc",
                "DC-RandomEnchants: [{}:tier_selected] rollIndex={} tier={}",
                source,
                i + 1,
                tier);
        }

        DebugTrace(player, item, source, "tier_selected");

        uint32 const enchantId = PickRandomEnchantId(proto, tier, usedEnchantIds);
        if (!enchantId)
        {
            if (sConfig.debug)
            {
                LOG_INFO(
                    "scripts.dc",
                    "DC-RandomEnchants: [{}:skip_no_candidate] rollIndex={} tier={}",
                    source,
                    i + 1,
                    tier);
            }

            DebugTrace(player, item, source, "skip_no_candidate");
            break;
        }

        if (!sSpellItemEnchantmentStore.LookupEntry(enchantId))
        {
            if (sConfig.debug)
            {
                LOG_INFO(
                    "scripts.dc",
                    "DC-RandomEnchants: [{}:skip_invalid_enchant] rollIndex={} "
                    "enchantId={}",
                    source,
                    i + 1,
                    enchantId);
            }

            DebugTrace(player, item, source, "skip_invalid_enchant");
            continue;
        }

        EnchantmentSlot const slot = LineSlot(i);
        WriteLine(player, item, i, enchantId);

        if (sConfig.debug)
        {
            LOG_INFO(
                "scripts.dc",
                "DC-RandomEnchants: [{}:enchant_applied] rollIndex={} slot={} "
                "enchantId={}",
                source,
                i + 1,
                static_cast<uint32>(slot),
                enchantId);
        }

        DebugTrace(player, item, source, "enchant_applied");

        usedEnchantIds.insert(enchantId);
        ++appliedCount;
    }

    if (!appliedCount)
    {
        DebugTrace(player, item, source, "done_no_enchant_applied");
        return;
    }

    if (sConfig.notifyOnApply)
    {
        if (WorldSession* session = player->GetSession(); session && !session->IsBot())
        {
            std::string const& itemName = proto->Name1;
            ChatHandler(session).PSendSysMessage(
                "|cff00ff00[Random Enchants]|r {} received {} random enchant{}.",
                itemName,
                appliedCount,
                appliedCount == 1 ? "" : "s");
        }
    }

    if (sConfig.debug)
    {
        LOG_INFO(
            "scripts.dc",
            "DC-RandomEnchants: Applied {} enchant(s) to item {} ({}) via {}",
            appliedCount,
            proto->ItemId,
            proto->Name1,
            source);
    }
}

} // namespace

namespace DarkChaos::RandomEnchants
{
    bool IsEnabled()
    {
        return sConfig.enabled && sPools.loaded;
    }

    uint8 GetMaxLines()
    {
        return sConfig.maxEnchantsPerItem;
    }

    Eligibility GetEligibility(Item const* item)
    {
        if (!IsEnabled())
            return Eligibility::SystemDisabled;

        ItemTemplate const* proto = item ? item->GetTemplate() : nullptr;
        if (!proto)
            return Eligibility::NotWeaponOrArmor;

        bool const classAllowed = (proto->Class == ITEM_CLASS_WEAPON && sConfig.allowWeapons)
            || (proto->Class == ITEM_CLASS_ARMOR && sConfig.allowArmor);
        if (!classAllowed)
            return Eligibility::NotWeaponOrArmor;

        if (proto->Quality < sConfig.minQuality || proto->Quality > sConfig.maxQuality)
            return Eligibility::QualityOutOfRange;

        // A random property writes PROP slots 2-4 and a suffix all five, so a rolled line would
        // overwrite (and be overwritten by) stats the client draws from the suffix itself.
        if (item->GetItemRandomPropertyId() != 0)
            return Eligibility::HasRandomProperty;

        return Eligibility::Eligible;
    }

    std::string DescribeEligibility(Eligibility eligibility)
    {
        static char const* const QUALITY_NAMES[] = { "Poor", "Common", "Uncommon", "Rare", "Epic", "Legendary" };

        switch (eligibility)
        {
            case Eligibility::Eligible:
                return "";
            case Eligibility::SystemDisabled:
                return "Random enchants are switched off on this realm.";
            case Eligibility::NotWeaponOrArmor:
                if (sConfig.allowWeapons && sConfig.allowArmor)
                    return "Only weapons and armor can carry random enchants.";
                if (sConfig.allowWeapons)
                    return "Only weapons can carry random enchants.";
                if (sConfig.allowArmor)
                    return "Only armor can carry random enchants.";
                return "No item can carry random enchants on this realm.";
            case Eligibility::QualityOutOfRange:
                // Load() clamps both bounds to ITEM_QUALITY_LEGENDARY.
                return Acore::StringFormat("Random enchants need {} to {} quality.",
                    QUALITY_NAMES[sConfig.minQuality], QUALITY_NAMES[sConfig.maxQuality]);
            case Eligibility::HasRandomProperty:
                return "Items with a random suffix keep their own stats and cannot hold random enchants.";
        }

        return "";
    }

    Lines GetLines(Item const* item)
    {
        Lines lines{};
        if (!item)
            return lines;

        for (uint8 i = 0; i < MAX_LINES; ++i)
            lines[i] = item->GetEnchantmentId(LineSlot(i));

        return lines;
    }

    uint8 GetEnchantTier(uint32 enchantId)
    {
        auto itr = sPools.tierByEnchant.find(enchantId);
        return itr != sPools.tierByEnchant.end() ? itr->second : 0;
    }

    uint32 RollLine(Item const* item, std::unordered_set<uint32> const& exclude)
    {
        ItemTemplate const* proto = item ? item->GetTemplate() : nullptr;
        if (!proto || !IsEnabled())
            return 0;

        uint8 const tier = RollTierForQuality(proto->Quality);
        if (!tier)
            return 0;

        return PickRandomEnchantId(proto, tier, exclude);
    }

    void SetLine(Player* player, Item* item, uint8 index, uint32 enchantId)
    {
        if (!player || !item || index >= MAX_LINES)
            return;

        WriteLine(player, item, index, enchantId);
    }
}

class DCRandomEnchantsPlayerScript : public PlayerScript
{
public:
    DCRandomEnchantsPlayerScript() : PlayerScript("DCRandomEnchantsPlayerScript",
    {
        PLAYERHOOK_ON_CREATE_ITEM, PLAYERHOOK_ON_GROUP_ROLL_REWARD_ITEM, PLAYERHOOK_ON_LOOT_ITEM,
        PLAYERHOOK_ON_QUEST_REWARD_ITEM
    }) {}

    void OnPlayerLootItem(Player* player, Item* item, uint32 count, ObjectGuid /*lootguid*/) override
    {
        if (sConfig.debug)
        {
            LOG_INFO(
                "scripts.dc",
                "DC-RandomEnchants: [loot:hook_fired] count={} sourceEnabled={}",
                count,
                sConfig.onLoot);
            DebugTrace(player, item, "loot", "hook_fired");
        }

        if (!sConfig.onLoot)
            return;

        ApplyRandomEnchants(player, item, "loot");
    }

    void OnPlayerCreateItem(Player* player, Item* item, uint32 count) override
    {
        if (sConfig.debug)
        {
            LOG_INFO(
                "scripts.dc",
                "DC-RandomEnchants: [create:hook_fired] count={} sourceEnabled={}",
                count,
                sConfig.onCreate);
            DebugTrace(player, item, "create", "hook_fired");
        }

        if (!sConfig.onCreate)
            return;

        ApplyRandomEnchants(player, item, "create");
    }

    void OnPlayerQuestRewardItem(Player* player, Item* item, uint32 count) override
    {
        if (sConfig.debug)
        {
            LOG_INFO(
                "scripts.dc",
                "DC-RandomEnchants: [quest_reward:hook_fired] count={} "
                "sourceEnabled={}",
                count,
                sConfig.onQuestReward);
            DebugTrace(player, item, "quest_reward", "hook_fired");
        }

        if (!sConfig.onQuestReward)
            return;

        ApplyRandomEnchants(player, item, "quest_reward");
    }

    void OnPlayerGroupRollRewardItem(
        Player* player,
        Item* item,
        uint32 count,
        RollVote /*voteType*/,
        Roll* /*roll*/) override
    {
        if (sConfig.debug)
        {
            LOG_INFO(
                "scripts.dc",
                "DC-RandomEnchants: [group_roll:hook_fired] count={} "
                "sourceEnabled={}",
                count,
                sConfig.onGroupRoll);
            DebugTrace(player, item, "group_roll", "hook_fired");
        }

        if (!sConfig.onGroupRoll)
            return;

        ApplyRandomEnchants(player, item, "group_roll");
    }
};

class DCRandomEnchantsWorldScript : public WorldScript
{
public:
    DCRandomEnchantsWorldScript() : WorldScript("DCRandomEnchantsWorldScript") {}

    void OnAfterConfigLoad(bool /*reload*/) override
    {
        sConfig.Load();
        LoadEnchantPools();
    }

    void OnStartup() override
    {
        if (!sConfig.enabled || sPools.loaded)
            return;

        LoadEnchantPools();
    }
};

void AddSC_dc_random_enchants()
{
    new DCRandomEnchantsPlayerScript();
    new DCRandomEnchantsWorldScript();
}
