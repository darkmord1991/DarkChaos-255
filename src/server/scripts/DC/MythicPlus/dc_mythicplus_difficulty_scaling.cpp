/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license
 * Copyright (C) 2025+ DarkChaos-255 Custom Scripts
 */

#include "dc_mythicplus_difficulty_scaling.h"
#include "dc_mythicplus_run_manager.h"
#include "dc_mythicplus_constants.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "Group.h"
#include "Log.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "StringFormat.h"
#include "DC/CrossSystem/CrossSystemDbSchema.h"
#include "DC/DungeonQuests/DungeonQuestConstants.h"
#include "DC/Seasons/SeasonalSystem.h"
#include "DC/CrossSystem/CrossSystemSeasonHelper.h"
#include <algorithm>
#include <string>
#include <cmath>
#include <unordered_set>

MythicDifficultyScaling* MythicDifficultyScaling::instance()
{
    static MythicDifficultyScaling instance;
    return &instance;
}

void MythicDifficultyScaling::LoadDungeonProfiles()
{
    LOG_INFO("server.loading", "Loading Mythic+ dungeon profiles...");

    // Built off to the side and published whole at the end; the snapshot the map
    // threads are reading is never touched (see ScalingData).
    std::unique_ptr<ScalingData> data = std::make_unique<ScalingData>();

    QueryResult result = WorldDatabase.Query("SELECT map_id, name, heroic_enabled, mythic_enabled, "
                                             "base_health_mult, base_damage_mult, "
                                             "heroic_level_normal, heroic_level_elite, heroic_level_boss, "
                                             "mythic_level_normal, mythic_level_elite, mythic_level_boss, "
                                             "death_budget, wipe_budget, loot_ilvl, token_reward "
                                             "FROM dc_dungeon_mythic_profile");

    if (!result)
    {
        // Nothing is published, so a reload keeps the profiles already loaded.
        LOG_WARN("server.loading", ">> No dungeon profiles found in dc_dungeon_mythic_profile");
        return;
    }

    // Optional column: maps above level 200 whose creature rows stand far below 255 need more
    // health in Heroic than the usual step (Broken Isles, 09_FIVE_MANS.md).
    std::unordered_map<uint32, float> heroicHealth;
    if (WorldDatabase.Query("SELECT 1 FROM information_schema.COLUMNS WHERE TABLE_SCHEMA = DATABASE() "
                            "AND TABLE_NAME = 'dc_dungeon_mythic_profile' AND COLUMN_NAME = 'heroic_health_mult'"))
        if (QueryResult extra = WorldDatabase.Query("SELECT map_id, heroic_health_mult FROM dc_dungeon_mythic_profile "
                                                    "WHERE heroic_health_mult > 1"))
            do
            {
                Field* fields = extra->Fetch();
                heroicHealth[fields[0].Get<uint32>()] = fields[1].Get<float>();
            } while (extra->NextRow());

    // Optional column: seconds a key's timer gets for longer boss fights (2026_12_24_15_boss_health.sql).
    std::unordered_map<uint32, uint32> bossExtraSeconds;
    if (WorldDatabase.Query("SELECT 1 FROM information_schema.COLUMNS WHERE TABLE_SCHEMA = DATABASE() "
                            "AND TABLE_NAME = 'dc_dungeon_mythic_profile' AND COLUMN_NAME = 'boss_extra_seconds'"))
        if (QueryResult extra = WorldDatabase.Query("SELECT map_id, boss_extra_seconds FROM dc_dungeon_mythic_profile "
                                                    "WHERE boss_extra_seconds > 0"))
            do
            {
                Field* fields = extra->Fetch();
                bossExtraSeconds[fields[0].Get<uint32>()] = fields[1].Get<uint32>();
            } while (extra->NextRow());

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();
        DungeonProfile profile;

        profile.mapId = fields[0].Get<uint32>();
        profile.name = fields[1].Get<std::string>();
        profile.heroicEnabled = fields[2].Get<bool>();
        profile.mythicEnabled = fields[3].Get<bool>();
        profile.baseHealthMult = fields[4].Get<float>();
        profile.baseDamageMult = fields[5].Get<float>();
        profile.heroicLevelNormal = fields[6].Get<uint8>();
        profile.heroicLevelElite = fields[7].Get<uint8>();
        profile.heroicLevelBoss = fields[8].Get<uint16>();
        profile.mythicLevelNormal = fields[9].Get<uint8>();
        profile.mythicLevelElite = fields[10].Get<uint8>();
        profile.mythicLevelBoss = fields[11].Get<uint16>();
        profile.deathBudget = fields[12].Get<uint8>();
        profile.wipeBudget = fields[13].Get<uint8>();
        profile.lootItemLevel = fields[14].Get<uint32>();
        profile.tokenReward = fields[15].Get<uint32>();

        // Determine expansion from map ID
        profile.expansion = GetExpansionForMap(profile.mapId);

        // Set multipliers based on expansion and database values
        if (profile.expansion == EXPANSION_VANILLA || profile.expansion == EXPANSION_TBC)
        {
            // Classic and TBC now run Heroic and Mythic at WotLK heroic
            // levels (80/81/82, set by dc_heroic_classic_tbc_scaling.sql),
            // and the creature spawn path normalises them onto the WotLK
            // stat curve first. So the multipliers here are the same
            // modest step the WotLK maps use.
            //
            // The old fallbacks were 3.0x HP / 2.0x damage. Those existed
            // to paper over the exp0/exp1 stat columns, and only half
            // worked: at level 81 the columns read 5492 / 9474 / 13033 HP
            // and 47.9 / 133.0 / 169.0 damage, so 3.0x roughly closed the
            // HP gap while 2.0x left Classic bosses swinging for a
            // quarter of a WotLK boss. Now that the curve itself is
            // normalised, keeping them would overshoot instead.
            profile.heroicHealthMult = 1.15f;
            profile.heroicDamageMult = 1.10f;
            profile.mythicHealthMult = profile.baseHealthMult > 1.0f ? profile.baseHealthMult : 1.35f;
            profile.mythicDamageMult = profile.baseDamageMult > 1.0f ? profile.baseDamageMult : 1.20f;
        }
        else // EXPANSION_WOTLK
        {
            // WotLK: Keep existing scaling, modest Mythic boost
            profile.heroicHealthMult = 1.15f;
            profile.heroicDamageMult = 1.10f;
            // Use database multipliers for Mythic
            profile.mythicHealthMult = profile.baseHealthMult > 1.0f ? profile.baseHealthMult : 1.35f;
            profile.mythicDamageMult = profile.baseDamageMult > 1.0f ? profile.baseDamageMult : 1.20f;
        }

        if (auto itr = heroicHealth.find(profile.mapId); itr != heroicHealth.end())
            profile.heroicHealthMult = itr->second;

        if (auto itr = bossExtraSeconds.find(profile.mapId); itr != bossExtraSeconds.end())
            profile.bossExtraSeconds = itr->second;

        data->dungeonProfiles[profile.mapId] = profile;
        ++count;

    } while (result->NextRow());

    LOG_INFO("server.loading", ">> Loaded {} Mythic+ dungeon profiles", count);

    LoadScalingMultipliers(*data);
    LoadDungeonSetup(*data);
    LoadBossEntries(*data);
    LoadDifficultyVariantEntries(*data);
    LoadRewardBands(*data);
    LoadRaidVaultItemLevels(*data);

    // Use unified season helper for consistent season ID across all systems
    data->activeSeasonId = DarkChaos::GetActiveSeasonId();
    LOG_INFO("server.loading", ">> Active Mythic+ season (ID {})", data->activeSeasonId);

    // Publish. The previous snapshot stays in _snapshots: a map thread may still
    // be reading it or hold a DungeonProfile* into it.
    std::lock_guard<std::mutex> guard(_loadLock);
    ScalingData* published = data.get();
    _snapshots.push_back(std::move(data));
    _data.store(published, std::memory_order_release);
}

uint32 MythicDifficultyScaling::GetActiveSeasonId() const
{
    ScalingData const* data = _data.load(std::memory_order_acquire);
    return data ? data->activeSeasonId : 0;
}

namespace
{
// Fallback curve used for any keystone level the database does not define.
// Kept out of CalculateMythicPlusMultipliers so that function can stay const:
// it used to lazily insert misses into _scalingMultipliers, which meant the
// damage path mutated a shared unordered_map from several map threads.
float GetFallbackMultiplier(uint32 keystoneLevel)
{
    static constexpr float TABLE[] = {
        1.00f, 1.14f, 1.23f, 1.31f, 1.40f, 1.50f, 1.61f, 1.72f, 1.84f,
        2.02f, 2.22f, 2.45f, 2.69f, 2.96f, 3.26f, 3.58f, 3.94f, 4.33f, 4.76f
    };

    constexpr uint32 FIRST_LEVEL = 2;
    constexpr uint32 LAST_LEVEL = 20;
    constexpr float M20_BASELINE = 4.76f;

    if (keystoneLevel < FIRST_LEVEL)
        return 1.0f;

    if (keystoneLevel <= LAST_LEVEL)
        return TABLE[keystoneLevel - FIRST_LEVEL];

    // Continue growth beyond +20 at ~10% per level.
    int32 levelDelta = static_cast<int32>(keystoneLevel) - static_cast<int32>(LAST_LEVEL);
    float fallback = M20_BASELINE * std::pow(1.10f, static_cast<float>(levelDelta));
    return fallback < 1.0f ? 1.0f : fallback;
}

// Precompute up to here so a forced GM key (capped at 30) never misses.
constexpr uint32 MAX_PRECOMPUTED_KEYSTONE_LEVEL = 40;
}

void MythicDifficultyScaling::LoadScalingMultipliers(ScalingData& data)
{
    std::unordered_map<uint32, std::pair<float, float>>& multipliers = data.scalingMultipliers;

    uint32 dbRows = 0;
    if (QueryResult result = WorldDatabase.Query(
            "SELECT keystoneLevel, hpMultiplier, damageMultiplier FROM dc_mplus_scale_multipliers"))
    {
        do
        {
            Field* fields = result->Fetch();
            uint32 level = fields[0].Get<uint32>();
            float hp = fields[1].Get<float>();
            float damage = fields[2].Get<float>();
            multipliers[level] = { hp, damage };
            ++dbRows;
        }
        while (result->NextRow());
    }
    else
    {
        LOG_WARN("server.loading", ">> No rows found in dc_mplus_scale_multipliers; fallback math will be used");
    }

    // Fill every remaining level now, on the world thread, so the map threads
    // only ever read from this map.
    uint32 filled = 0;
    for (uint32 level = MythicPlusConstants::MIN_KEYSTONE_LEVEL; level <= MAX_PRECOMPUTED_KEYSTONE_LEVEL; ++level)
    {
        if (multipliers.find(level) != multipliers.end())
            continue;

        float fallback = GetFallbackMultiplier(level);
        multipliers[level] = { fallback, fallback };
        ++filled;
    }

    LOG_INFO("server.loading", ">> Cached {} Mythic+ scaling entries ({} from DB, {} from fallback curve)",
             multipliers.size(), dbRows, filled);
}

void MythicDifficultyScaling::LoadDungeonSetup(ScalingData& data)
{
    QueryResult result = WorldDatabase.Query(
        "SELECT map_id, is_unlocked, mythic_plus_enabled, IFNULL(season_lock, 0) FROM dc_dungeon_setup");

    if (!result)
    {
        LOG_WARN("server.loading", ">> No rows found in dc_dungeon_setup; no dungeon will be treated as featured");
        return;
    }

    do
    {
        Field* fields = result->Fetch();
        DungeonSetupEntry entry;
        uint32 mapId = fields[0].Get<uint32>();
        entry.unlocked = fields[1].Get<bool>();
        entry.mythicPlusEnabled = fields[2].Get<bool>();
        entry.seasonLock = fields[3].Get<uint32>();
        data.dungeonSetup[mapId] = entry;
    }
    while (result->NextRow());

    LOG_INFO("server.loading", ">> Cached {} dc_dungeon_setup rows", data.dungeonSetup.size());
}

bool MythicDifficultyScaling::IsDungeonFeatured(uint32 mapId, uint32 seasonId) const
{
    ScalingData const* data = _data.load(std::memory_order_acquire);
    if (!data)
        return false;

    auto itr = data->dungeonSetup.find(mapId);
    if (itr == data->dungeonSetup.end())
        return false;

    DungeonSetupEntry const& entry = itr->second;
    bool seasonMatches = entry.seasonLock == 0 || entry.seasonLock == seasonId;
    return entry.unlocked && entry.mythicPlusEnabled && seasonMatches;
}

void MythicDifficultyScaling::LoadBossEntries(ScalingData& data)
{
    // creditType 0 is a creature kill credit, so creditEntry is a
    // creature_template entry. creditType 1 is a spell/script credit and
    // carries no creature to scale.
    QueryResult result = WorldDatabase.Query(
        "SELECT DISTINCT creditEntry FROM instance_encounters WHERE creditType = 0 AND creditEntry > 0");

    if (!result)
    {
        LOG_WARN("server.loading",
                 ">> No rows in instance_encounters; boss levels will fall back to creature_template.rank");
        return;
    }

    do
    {
        data.bossEntries.insert(result->Fetch()[0].Get<uint32>());
    } while (result->NextRow());

    LOG_INFO("server.loading", ">> Cached {} dungeon boss entries from instance_encounters", data.bossEntries.size());
}

bool MythicDifficultyScaling::IsBossEntry(uint32 creatureEntry) const
{
    ScalingData const* data = _data.load(std::memory_order_acquire);
    return data && data->bossEntries.find(creatureEntry) != data->bossEntries.end();
}

void MythicDifficultyScaling::LoadDifficultyVariantEntries(ScalingData& data)
{
    QueryResult result = WorldDatabase.Query(
        "SELECT difficulty_entry_1 FROM creature_template WHERE difficulty_entry_1 > 0 "
        "UNION SELECT difficulty_entry_2 FROM creature_template WHERE difficulty_entry_2 > 0 "
        "UNION SELECT difficulty_entry_3 FROM creature_template WHERE difficulty_entry_3 > 0");

    if (!result)
    {
        LOG_INFO("server.loading", ">> No difficulty templates found; every legacy dungeon creature gets the heroic stand-in");
        return;
    }

    do
    {
        data.difficultyVariantEntries.insert(result->Fetch()[0].Get<uint32>());
    } while (result->NextRow());

    LOG_INFO("server.loading", ">> Cached {} difficulty template entries", data.difficultyVariantEntries.size());
}

bool MythicDifficultyScaling::IsDifficultyVariantEntry(uint32 creatureEntry) const
{
    ScalingData const* data = _data.load(std::memory_order_acquire);
    return data && data->difficultyVariantEntries.find(creatureEntry) != data->difficultyVariantEntries.end();
}

bool MythicDifficultyScaling::UsesLegacyStatCurve(uint32 mapId) const
{
    uint8 expansion = GetExpansionForMap(mapId);
    return expansion == EXPANSION_VANILLA || expansion == EXPANSION_TBC;
}

namespace
{
// Item level of a band's Mythic loot at a keystone level: the last step it reaches.
uint32 GetBandMythicItemLevel(RewardBand const& band, uint8 keystoneLevel)
{
    uint32 itemLevel = band.mythicSteps.front().second;
    for (auto const& [firstKeystoneLevel, stepItemLevel] : band.mythicSteps)
        if (keystoneLevel >= firstKeystoneLevel)
            itemLevel = stepItemLevel;

    return itemLevel;
}

// How much harder a creature of toLevel hits than one of fromLevel. A boss level above 255 counts as 255.
float GetCreatureDamageGrowth(uint8 fromLevel, uint16 bossLevel)
{
    uint8 const toLevel = static_cast<uint8>(std::min<uint16>(bossLevel, STRONG_MAX_LEVEL));
    if (!fromLevel || toLevel <= fromLevel)
        return 1.0f;

    CreatureBaseStats const* from = sObjectMgr->GetCreatureBaseStats(fromLevel, CLASS_WARRIOR);
    CreatureBaseStats const* to = sObjectMgr->GetCreatureBaseStats(toLevel, CLASS_WARRIOR);
    float const fromDamage = from ? from->BaseDamage[EXPANSION_WRATH_OF_THE_LICH_KING] : 0.0f;
    float const toDamage = to ? to->BaseDamage[EXPANSION_WRATH_OF_THE_LICH_KING] : 0.0f;
    return fromDamage > 0.0f && toDamage > fromDamage ? toDamage / fromDamage : 1.0f;
}
}

void MythicDifficultyScaling::LoadRewardBands(ScalingData& data)
{
    // One file adds the table and both profile columns, spell_level last. Without it every dungeon keeps the
    // WotLK item levels.
    if (!DC::DbSchema::WorldTableExists("dc_mplus_reward_band")
        || !DC::DbSchema::WorldColumnExists("dc_dungeon_mythic_profile", "spell_level"))
        return;

    if (QueryResult result = WorldDatabase.Query("SELECT band_id, difficulty, min_keystone, item_level "
            "FROM dc_mplus_reward_band ORDER BY band_id, difficulty, min_keystone"))
    {
        do
        {
            Field* fields = result->Fetch();
            RewardBand& band = data.rewardBands[fields[0].Get<uint8>()];
            uint32 const itemLevel = fields[3].Get<uint32>();
            if (fields[1].Get<uint8>() == DUNGEON_DIFFICULTY_HEROIC)
                band.heroicItemLevel = itemLevel;
            else
                band.mythicSteps.emplace_back(fields[2].Get<uint8>(), itemLevel);
        } while (result->NextRow());
    }

    uint32 dungeons = 0;
    if (QueryResult result = WorldDatabase.Query("SELECT map_id, reward_band, spell_level "
            "FROM dc_dungeon_mythic_profile WHERE reward_band > 0 OR spell_level > 0"))
    {
        do
        {
            Field* fields = result->Fetch();
            auto itr = data.dungeonProfiles.find(fields[0].Get<uint32>());
            if (itr == data.dungeonProfiles.end())
                continue;

            DungeonProfile& profile = itr->second;
            uint8 const spellLevel = fields[2].Get<uint8>();
            profile.heroicSpellGrowth = GetCreatureDamageGrowth(spellLevel, profile.heroicLevelBoss);
            profile.mythicSpellGrowth = GetCreatureDamageGrowth(spellLevel, profile.mythicLevelBoss);

            uint8 const bandId = fields[1].Get<uint8>();
            if (!bandId)
                continue;

            auto band = data.rewardBands.find(bandId);
            if (band == data.rewardBands.end() || !band->second.heroicItemLevel || band->second.mythicSteps.empty())
            {
                LOG_ERROR("server.loading", ">> Dungeon {} (map {}) uses reward band {}, which has no heroic or no "
                    "Mythic row in dc_mplus_reward_band; it pays the WotLK item levels", profile.name, profile.mapId,
                    bandId);
                continue;
            }

            profile.rewardBand = bandId;
            band->second.dungeonLevel = profile.mythicLevelNormal;
            ++dungeons;
        } while (result->NextRow());
    }

    LOG_INFO("server.loading", ">> Loaded {} reward bands, used by {} dungeons", data.rewardBands.size(), dungeons);
}

void MythicDifficultyScaling::LoadRaidVaultItemLevels(ScalingData& data)
{
    if (!DC::DbSchema::WorldTableExists("dc_vault_raid_item_level"))
        return;

    QueryResult result = WorldDatabase.Query("SELECT map_id, difficulty, item_level FROM dc_vault_raid_item_level");
    if (!result)
        return;

    do
    {
        Field* fields = result->Fetch();
        data.raidVaultItemLevels[{ fields[0].Get<uint32>(), fields[1].Get<uint8>() }] = fields[2].Get<uint32>();
    } while (result->NextRow());

    LOG_INFO("server.loading", ">> Loaded {} Great Vault raid item levels", data.raidVaultItemLevels.size());
}

RewardBand const* MythicDifficultyScaling::FindRewardBand(ScalingData const* data, uint32 mapId)
{
    if (!data)
        return nullptr;

    auto profile = data->dungeonProfiles.find(mapId);
    if (profile == data->dungeonProfiles.end() || !profile->second.rewardBand)
        return nullptr;

    auto band = data->rewardBands.find(profile->second.rewardBand);
    return band != data->rewardBands.end() ? &band->second : nullptr;
}

bool MythicDifficultyScaling::UsesRewardBand(uint32 mapId) const
{
    return FindRewardBand(_data.load(std::memory_order_acquire), mapId) != nullptr;
}

uint32 MythicDifficultyScaling::GetHeroicItemLevel(uint32 mapId) const
{
    ScalingData const* data = _data.load(std::memory_order_acquire);
    if (RewardBand const* band = FindRewardBand(data, mapId))
        return band->heroicItemLevel;

    uint32 profileItemLevel = 0;
    if (data)
    {
        auto itr = data->dungeonProfiles.find(mapId);
        if (itr != data->dungeonProfiles.end())
            profileItemLevel = itr->second.lootItemLevel;
    }

    return MythicPlusConstants::GetHeroicItemLevel(profileItemLevel);
}

uint32 MythicDifficultyScaling::GetMythicItemLevel(uint32 mapId, uint8 keystoneLevel) const
{
    if (RewardBand const* band = FindRewardBand(_data.load(std::memory_order_acquire), mapId))
        return GetBandMythicItemLevel(*band, keystoneLevel);

    return MythicPlusConstants::GetItemLevelForKeystoneLevel(keystoneLevel);
}

std::vector<uint32> MythicDifficultyScaling::GetRewardBandItemLevels() const
{
    std::vector<uint32> itemLevels;
    ScalingData const* data = _data.load(std::memory_order_acquire);
    if (!data)
        return itemLevels;

    for (auto const& [bandId, band] : data->rewardBands)
    {
        if (band.heroicItemLevel)
            itemLevels.push_back(band.heroicItemLevel);
        for (auto const& [firstKeystoneLevel, itemLevel] : band.mythicSteps)
            itemLevels.push_back(itemLevel);
    }

    return itemLevels;
}

std::string MythicDifficultyScaling::FormatMythicItemLevels(uint8 keystoneLevel) const
{
    std::string text = std::to_string(MythicPlusConstants::GetItemLevelForKeystoneLevel(keystoneLevel));
    ScalingData const* data = _data.load(std::memory_order_acquire);
    if (!data)
        return text;

    // dungeonLevel is only set once a dungeon uses the band.
    for (auto const& [bandId, band] : data->rewardBands)
        if (band.dungeonLevel)
            text += Acore::StringFormat(" (level {} dungeons: {})", band.dungeonLevel,
                GetBandMythicItemLevel(band, keystoneLevel));

    return text;
}

uint32 MythicDifficultyScaling::GetRaidVaultItemLevel(uint32 mapId, uint8 difficulty, uint32 fallback) const
{
    ScalingData const* data = _data.load(std::memory_order_acquire);
    if (!data)
        return fallback;

    auto itr = data->raidVaultItemLevels.find({ mapId, difficulty });
    return itr != data->raidVaultItemLevels.end() ? itr->second : fallback;
}

DungeonProfile* MythicDifficultyScaling::GetDungeonProfile(uint32 mapId)
{
    ScalingData* data = _data.load(std::memory_order_acquire);
    if (!data)
        return nullptr;

    auto itr = data->dungeonProfiles.find(mapId);
    if (itr != data->dungeonProfiles.end())
        return &itr->second;
    return nullptr;
}

uint8 MythicDifficultyScaling::GetExpansionForMap(uint32 mapId)
{
    // The previous version tested the Vanilla range (33-560) first, which
    // swallowed every TBC map and made the TBC branch below it unreachable;
    // anything outside both ranges (Black Temple 564, Gruul 565, Zul'Aman 568,
    // Sunwell 580) fell through to the WotLK default and received a fraction of
    // the intended Mythic scaling.
    //
    // Ranges cannot express this correctly: TBC and WotLK instance ids are
    // interleaved (580 and 585 are TBC, 574-578 are WotLK), so the TBC set is
    // enumerated explicitly.
    static const std::unordered_set<uint32> tbcMaps = {
        269, // The Black Morass
        540, // The Shattered Halls
        542, // The Blood Furnace
        543, // Hellfire Ramparts
        544, // Magtheridon's Lair
        545, // The Steamvault
        546, // The Underbog
        547, // The Slave Pens
        548, // Serpentshrine Cavern
        550, // Tempest Keep
        552, // The Arcatraz
        553, // The Botanica
        554, // The Mechanar
        555, // Shadow Labyrinth
        556, // Sethekk Halls
        557, // Mana-Tombs
        558, // Auchenai Crypts
        560, // Old Hillsbrad Foothills
        564, // Black Temple
        565, // Gruul's Lair
        568, // Zul'Aman
        580, // Sunwell Plateau
        585  // Magisters' Terrace
    };

    if (tbcMaps.find(mapId) != tbcMaps.end())
        return EXPANSION_TBC;

    // Vanilla: the classic instance block, which tops out at Dire Maul (429)
    // plus the level-60 raids that sit above it.
    if ((mapId >= 33 && mapId <= 429) || mapId == 469 || mapId == 509 || mapId == 531)
        return EXPANSION_VANILLA;

    // DarkChaos re-imports of Classic dungeons. They sit in the 8xx custom
    // map range but their creatures carry creature_template.exp = 0 and
    // Classic-era levels, so they need the same exp0 -> exp2 curve
    // normalisation as the maps above. Without this they fall through to
    // the WotLK default and get none of it.
    //
    // Only these two. The rest of the 8xx block is genuinely different
    // content: 820 Blackfathom Deeps (Ashenvale) and 823 Crescent Grove are
    // level-125/130 on the Ashenvale band, 819 and 824 are raids, and 825
    // Shadowfang Keep (Cataclysm) is an 85-tier dungeon with its own access
    // rows.
    if (mapId == 821 || mapId == 822)
        return EXPANSION_VANILLA;

    return EXPANSION_WOTLK; // Northrend instances and anything unrecognised
}

// NOTE: ScaleCreature/CalculateCreatureLevel/ApplyMultipliers used to live here.
// They were an unreferenced second implementation of the scaling that
// MythicPlusCreatureScript already performs through the OnBeforeCreatureSelectLevel
// and OnCreatureSelectLevel hooks, and had drifted (they scaled UNIT_MOD_DAMAGE_*
// where the live path scales UNIT_FIELD_MINDAMAGE). Removed rather than kept as a
// trap for the next reader.

uint32 MythicDifficultyScaling::GetKeystoneLevel(Map* map)
{
    if (!map)
        return 0;

    return sMythicRuns->GetKeystoneLevel(map);
}

Difficulty MythicDifficultyScaling::ResolveDungeonDifficulty(Map* map) const
{
    if (!map)
        return DUNGEON_DIFFICULTY_NORMAL;

    Difficulty difficulty = map->GetDifficulty();
    if (difficulty <= DUNGEON_DIFFICULTY_EPIC)
        return difficulty;

    uint8 spawnMode = map->GetSpawnMode();
    if (spawnMode > DUNGEON_DIFFICULTY_EPIC)
        spawnMode = DUNGEON_DIFFICULTY_EPIC;

    return Difficulty(spawnMode);
}

void MythicDifficultyScaling::CalculateMythicPlusMultipliers(uint32 keystoneLevel, float& hpMult, float& damageMult) const
{
    if (keystoneLevel < MythicPlusConstants::MIN_KEYSTONE_LEVEL)
    {
        hpMult = 1.0f;
        damageMult = 1.0f;
        return;
    }

    if (ScalingData const* data = _data.load(std::memory_order_acquire))
    {
        if (auto itr = data->scalingMultipliers.find(keystoneLevel); itr != data->scalingMultipliers.end())
        {
            hpMult = itr->second.first;
            damageMult = itr->second.second;
            return;
        }
    }

    // Beyond the precomputed range. Compute without touching the map: this runs
    // on the damage path across several map threads, so it must stay read-only.
    hpMult = damageMult = GetFallbackMultiplier(keystoneLevel);
}
